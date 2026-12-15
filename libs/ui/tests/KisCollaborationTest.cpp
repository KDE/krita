/*
 *  SPDX-FileCopyrightText: 2026 Krita Developers
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "KisCollaborationTest.h"

#include <QScopedPointer>
#include <QSignalSpy>

#include <KoColor.h>
#include <KoColorSpaceRegistry.h>

#include <KisDocument.h>
#include <KisPart.h>
#include <kis_group_layer.h>
#include <kis_image.h>
#include <kis_paint_device.h>
#include <kis_paint_layer.h>
#include <kis_transaction.h>
#include <kis_undo_adapter.h>
#include <KoShapeControllerBase.h>
#include <flake/kis_dummies_facade_base.h>
#include <kundo2stack.h>
#include <commands/kis_image_layer_add_command.h>
#include <commands/kis_image_layer_move_command.h>
#include <commands/kis_image_layer_remove_command.h>
#include <commands/kis_node_opacity_command.h>
#include <commands/KisNodeRenameCommand.h>
#include <commands/kis_node_property_list_command.h>
#include <KoPathShape.h>
#include <KoShapeMoveCommand.h>
#include <kis_guides_config.h>
#include <kis_keyframe_channel.h>
#include <kis_raster_keyframe_channel.h>
#include <kis_shape_layer.h>
#include <kis_transparency_mask.h>
#include <kis_layer_properties_icons.h>

#include <collaboration/KisCollaborationSession.h>
#include <collaboration/KisCollaborationUpdate.h>
#include <collaboration/KisCollaborationUtils.h>

#include <testui.h>

namespace {

const int Timeout = 15000;

KisDocument *createDocument()
{
    KisDocument *document = KisPart::instance()->createDocument();
    document->newImage("test", 300, 200, KoColorSpaceRegistry::instance()->rgb8(),
                       KoColor(), KisConfig::RASTER_LAYER, 1, "", 72);
    return document;
}

KisNodeSP findNode(KisImageSP image, const QUuid &uuid)
{
    Q_FOREACH (KisNodeSP node, KisCollaborationUtils::synchronizedNodes(image->root())) {
        if (node->uuid() == uuid) {
            return node;
        }
    }
    return KisNodeSP();
}

KisNodeSP findNodeByName(KisImageSP image, const QString &name)
{
    Q_FOREACH (KisNodeSP node, KisCollaborationUtils::synchronizedNodes(image->root())) {
        if (node->name() == name) {
            return node;
        }
    }
    return KisNodeSP();
}

/**
 * Locks the image for reading: the devices are written by the update jobs
 */
struct ReadLocker {
    ReadLocker(KisImageSP image) : m_image(image) { m_image->barrierLock(true); }
    ~ReadLocker() { m_image->unlock(); }
    KisImageSP m_image;
};

void fillRect(KisImageSP image, KisNodeSP node, const QRect &rect, const QColor &color)
{
    KisPaintDeviceSP device = node->paintDevice();

    // the devices are written by the update jobs as well
    image->barrierLock();
    KisTransaction transaction(kundo2_noi18n("fill"), device);
    device->fill(rect, KoColor(color, device->colorSpace()));
    transaction.commit(image->undoAdapter());
    image->unlock();

    node->setDirty(rect);
}

/**
 * Executes a command the way Krita's strokes do: while no update job runs
 */
void execute(KisImageSP image, KUndo2Command *command)
{
    image->barrierLock();
    image->undoAdapter()->addCommand(command);
    image->unlock();
}

QColor pixelColor(KisNodeSP node, const QPoint &point)
{
    ReadLocker locker(node->image());

    QColor color;
    node->paintDevice()->pixel(point.x(), point.y(), &color);
    return color;
}

/**
 * @return a description of the first difference between the images or
 *         an empty string if the images are the same
 */
QString imageDifference(KisImageSP image1, KisImageSP image2)
{
    ReadLocker locker1(image1);
    ReadLocker locker2(image2);

    if (image1->bounds() != image2->bounds()) {
        return "image size";
    }

    const KisNodeList nodes1 = KisCollaborationUtils::synchronizedNodes(image1->root());
    const KisNodeList nodes2 = KisCollaborationUtils::synchronizedNodes(image2->root());

    if (nodes1.size() != nodes2.size()) {
        return QString("node count %1 != %2").arg(nodes1.size()).arg(nodes2.size());
    }

    for (int i = 0; i < nodes1.size(); i++) {
        KisNodeSP node1 = nodes1[i];
        KisNodeSP node2 = nodes2[i];

        // the root nodes of the images have different uuids
        const QUuid parent1 = node1->parent() == image1->root() ? QUuid() : node1->parent()->uuid();
        const QUuid parent2 = node2->parent() == image2->root() ? QUuid() : node2->parent()->uuid();

        if (node1->uuid() != node2->uuid() || parent1 != parent2) {

            return QString("structure at %1: %2 != %3").arg(i).arg(node1->name()).arg(node2->name());
        }

        if (KisCollaborationUtils::nodeProperties(node1) != KisCollaborationUtils::nodeProperties(node2)) {
            return QString("properties of %1").arg(node1->name());
        }

        KisPaintDeviceSP device1 = KisCollaborationUtils::synchronizedDevice(node1);
        KisPaintDeviceSP device2 = KisCollaborationUtils::synchronizedDevice(node2);

        if (bool(device1) != bool(device2)) {
            return QString("device of %1").arg(node1->name());
        }

        if (device1) {
            const QRect rect = device1->exactBounds() | device2->exactBounds();
            const int pixelSize = device1->pixelSize();

            QByteArray bytes1(rect.width() * rect.height() * pixelSize, 0);
            QByteArray bytes2(rect.width() * rect.height() * pixelSize, 0);
            device1->readBytes(reinterpret_cast<quint8*>(bytes1.data()), rect);
            device2->readBytes(reinterpret_cast<quint8*>(bytes2.data()), rect);

            if (bytes1 != bytes2) {
                return QString("pixels of %1").arg(node1->name());
            }
        }
    }

    return QString();
}

/**
 * A host and clients connected to it over the loopback interface
 */
struct Session
{
    Session(int clientsCount = 1, const QString &password = QString())
    {
        hostDocument = createDocument();
        host = new KisCollaborationSession("Host");

        QString errorMessage;
        bool result = host->startHosting(hostDocument, 0, password, &errorMessage);
        KIS_ASSERT(result);

        for (int i = 0; i < clientsCount; i++) {
            KisCollaborationSession *client = new KisCollaborationSession(QString("Client %1").arg(i + 1));
            client->join("127.0.0.1", host->port(), password);
            clients.append(client);
        }
    }

    ~Session()
    {
        Q_FOREACH (KisDocument *document, clientDocuments) {
            delete document;
        }
        delete hostDocument;

        Q_FOREACH (KisCollaborationSession *client, clients) {
            if (client && !client->document()) {
                delete client;
            }
        }
    }

    bool waitForClients()
    {
        for (int i = 0; i < Timeout / 20; i++) {
            bool allJoined = true;
            Q_FOREACH (KisCollaborationSession *client, clients) {
                allJoined &= client && client->isActive();
            }

            if (allJoined) {
                clientDocuments.clear();
                Q_FOREACH (KisCollaborationSession *client, clients) {
                    clientDocuments.append(client->document());
                }
                return true;
            }
            QTest::qWait(20);
        }
        return false;
    }

    QString difference() const
    {
        Q_FOREACH (KisDocument *document, clientDocuments) {
            const QString difference = imageDifference(hostDocument->image(), document->image());
            if (!difference.isEmpty()) {
                return difference;
            }
        }
        return QString();
    }

    KisImageSP clientImage(int index = 0) const
    {
        return clientDocuments[index]->image();
    }

    KisDocument *hostDocument {nullptr};
    KisCollaborationSession *host {nullptr};
    QList<QPointer<KisCollaborationSession>> clients;
    QList<KisDocument*> clientDocuments;
};

#define WAIT_FOR_SAME_IMAGES(session) QTRY_COMPARE_WITH_TIMEOUT((session).difference(), QString(), Timeout)

}

void KisCollaborationTest::initTestCase()
{
    qRegisterMetaType<KisDocument*>("KisDocument*");
}

void KisCollaborationTest::testUpdateSerialization()
{
    KisCollaborationUpdate update;
    QVERIFY(update.isEmpty());

    update.actionName = "Paint";
    update.imageProperties["width"] = 100;
    update.hasStructure = true;
    update.structureIsSnapshot = true;

    KisCollaborationUpdate::NodePlacement placement;
    placement.uuid = QUuid::createUuid();
    placement.above = QUuid::createUuid();
    update.nodePlacements.append(placement);
    update.removedNodes.append(QUuid::createUuid());

    KisCollaborationUpdate::NodeProperties properties;
    properties.uuid = placement.uuid;
    properties.properties["name"] = "Layer";
    update.nodeProperties.append(properties);

    KisCollaborationUpdate::DeviceTiles device;
    device.uuid = placement.uuid;
    device.frameTime = 3;
    device.offset = QPoint(1, 2);
    device.defaultPixel = QByteArray(4, 0);

    KisCollaborationUpdate::Tile tile;
    tile.col = -1;
    tile.row = 2;
    tile.data = qCompress(QByteArray(64 * 64 * 4, 7));
    tile.mask = qCompress(QByteArray(64 * 64, 1));
    device.tiles.append(tile);
    update.devices.append(device);

    QVERIFY(!update.isEmpty());

    KisCollaborationUpdate result;
    QVERIFY(KisCollaborationUpdate::deserialize(update.serialize(), &result));

    QCOMPARE(result.actionName, update.actionName);
    QCOMPARE(result.imageProperties, update.imageProperties);
    QCOMPARE(result.hasStructure, true);
    QCOMPARE(result.structureIsSnapshot, true);
    QCOMPARE(result.nodePlacements.size(), 1);
    QCOMPARE(result.nodePlacements[0].uuid, placement.uuid);
    QCOMPARE(result.nodePlacements[0].parent, QUuid());
    QCOMPARE(result.nodePlacements[0].above, placement.above);
    QCOMPARE(result.removedNodes, update.removedNodes);
    QCOMPARE(result.nodeProperties.size(), 1);
    QCOMPARE(result.nodeProperties[0].properties, properties.properties);
    QCOMPARE(result.devices.size(), 1);
    QCOMPARE(result.devices[0].frameTime, 3);
    QCOMPARE(result.devices[0].offset, QPoint(1, 2));
    QCOMPARE(result.devices[0].tiles.size(), 1);
    QCOMPARE(result.devices[0].tiles[0].col, -1);
    QCOMPARE(result.devices[0].tiles[0].data, tile.data);
    QCOMPARE(result.devices[0].tiles[0].mask, tile.mask);

    QVERIFY(!KisCollaborationUpdate::deserialize(QByteArray("broken"), &result));
}

void KisCollaborationTest::testJoin()
{
    KisDocument *hostDocument = createDocument();
    KisImageSP hostImage = hostDocument->image();
    KisNodeSP layer = hostImage->root()->firstChild();
    fillRect(hostImage, layer, QRect(10, 10, 100, 50), Qt::red);

    QScopedPointer<KisCollaborationSession> host(new KisCollaborationSession("Host"));
    QString errorMessage;
    QVERIFY(host->startHosting(hostDocument, 0, QString(), &errorMessage));
    QVERIFY(host->isHost());
    QVERIFY(host->isActive());
    QCOMPARE(KisCollaborationSession::sessionForDocument(hostDocument), host.data());

    // the session is owned by the document
    host.take();

    KisCollaborationSession *client = new KisCollaborationSession("Client");
    QSignalSpy documentSpy(client, SIGNAL(sigDocumentReceived(KisDocument*)));
    client->join("127.0.0.1", KisCollaborationSession::sessionForDocument(hostDocument)->port(), QString());

    QTRY_COMPARE_WITH_TIMEOUT(documentSpy.count(), 1, Timeout);

    QScopedPointer<KisDocument> clientDocument(client->document());
    QVERIFY(clientDocument);
    QVERIFY(client->isActive());
    QVERIFY(!client->isHost());

    QCOMPARE(imageDifference(hostImage, clientDocument->image()), QString());
    QCOMPARE(pixelColor(findNode(clientDocument->image(), layer->uuid()), QPoint(20, 20)), QColor(Qt::red));

    // the users know each other
    QCOMPARE(client->peers().size(), 1);
    QCOMPARE(client->peers().first().name, QString("Host"));

    KisCollaborationSession *hostSession = KisCollaborationSession::sessionForDocument(hostDocument);
    QTRY_COMPARE_WITH_TIMEOUT(hostSession->peers().size(), 1, Timeout);
    QCOMPARE(hostSession->peers().first().name, QString("Client"));

    clientDocument.reset();
    QTRY_COMPARE_WITH_TIMEOUT(hostSession->peers().size(), 0, Timeout);

    // the image should be released before the document is deleted
    layer.clear();
    hostImage.clear();
    delete hostDocument;
}

void KisCollaborationTest::testWrongPassword()
{
    QScopedPointer<KisDocument> hostDocument(createDocument());

    KisCollaborationSession *host = new KisCollaborationSession("Host");
    QString errorMessage;
    QVERIFY(host->startHosting(hostDocument.data(), 0, "secret", &errorMessage));

    QPointer<KisCollaborationSession> client = new KisCollaborationSession("Client");
    QSignalSpy endSpy(client.data(), SIGNAL(sigSessionEnded(QString)));
    client->join("127.0.0.1", host->port(), "wrong");

    QTRY_COMPARE_WITH_TIMEOUT(endSpy.count(), 1, Timeout);
    QVERIFY(!endSpy.first().first().toString().isEmpty());
    QVERIFY(!client || !client->isActive());
    QCOMPARE(host->peers().size(), 0);

    // the session deletes itself
    QTRY_VERIFY_WITH_TIMEOUT(!client, Timeout);
}

void KisCollaborationTest::testPainting()
{
    Session session;
    QVERIFY(session.waitForClients());

    KisImageSP hostImage = session.hostDocument->image();
    KisImageSP clientImage = session.clientImage();
    KisNodeSP hostLayer = hostImage->root()->firstChild();
    KisNodeSP clientLayer = findNode(clientImage, hostLayer->uuid());
    QVERIFY(clientLayer);

    fillRect(hostImage, hostLayer, QRect(0, 0, 70, 70), Qt::blue);
    QTRY_COMPARE_WITH_TIMEOUT(pixelColor(clientLayer, QPoint(65, 65)), QColor(Qt::blue), Timeout);
    WAIT_FOR_SAME_IMAGES(session);

    fillRect(clientImage, clientLayer, QRect(100, 100, 150, 50), Qt::green);
    QTRY_COMPARE_WITH_TIMEOUT(pixelColor(hostLayer, QPoint(240, 140)), QColor(Qt::green), Timeout);
    WAIT_FOR_SAME_IMAGES(session);

    // the remote changes are added to the history of the image
    QTRY_COMPARE_WITH_TIMEOUT(session.hostDocument->undoStack()->count(), 2, Timeout);
    QTRY_COMPARE_WITH_TIMEOUT(session.clientDocuments[0]->undoStack()->count(), 2, Timeout);
}

void KisCollaborationTest::testLayerStructure()
{
    Session session;
    QVERIFY(session.waitForClients());

    KisImageSP hostImage = session.hostDocument->image();
    KisImageSP clientImage = session.clientImage();

    // the client adds a group with a layer inside
    KisGroupLayerSP group = new KisGroupLayer(clientImage, "Group", OPACITY_OPAQUE_U8);
    execute(clientImage,
        new KisImageLayerAddCommand(clientImage, group, clientImage->root(), clientImage->root()->lastChild()));

    KisPaintLayerSP layer = new KisPaintLayer(clientImage, "Inner", OPACITY_OPAQUE_U8);
    execute(clientImage, new KisImageLayerAddCommand(clientImage, layer, group, KisNodeSP()));
    fillRect(clientImage, layer, QRect(30, 30, 20, 20), Qt::yellow);

    QTRY_VERIFY_WITH_TIMEOUT(findNode(hostImage, layer->uuid()), Timeout);
    WAIT_FOR_SAME_IMAGES(session);

    KisNodeSP hostLayer = findNode(hostImage, layer->uuid());
    QCOMPARE(hostLayer->parent()->uuid(), group->uuid());
    QCOMPARE(pixelColor(hostLayer, QPoint(35, 35)), QColor(Qt::yellow));

    // the client works on the group
    KisDummiesFacadeBase *clientDummies =
        dynamic_cast<KisDummiesFacadeBase*>(session.clientDocuments[0]->shapeController());
    QVERIFY(clientDummies);
    clientDummies->setLastActivatedNode(group);

    // the host moves the layer out of the group to the bottom
    execute(hostImage,
        new KisImageLayerMoveCommand(hostImage, hostLayer, hostImage->root(), KisNodeSP()));

    QTRY_COMPARE_WITH_TIMEOUT(layer->parent().data(), clientImage->root().data(), Timeout);
    QCOMPARE(clientImage->root()->firstChild().data(), layer.data());
    WAIT_FOR_SAME_IMAGES(session);

    // the moves of the others do not change the active layer
    QCOMPARE(clientDummies->lastActivatedNode().data(), static_cast<KisNode*>(group.data()));

    // the client removes the group
    execute(clientImage, new KisImageLayerRemoveCommand(clientImage, group));

    QTRY_VERIFY_WITH_TIMEOUT(!findNode(hostImage, group->uuid()), Timeout);
    WAIT_FOR_SAME_IMAGES(session);
}

void KisCollaborationTest::testNodeProperties()
{
    Session session;
    QVERIFY(session.waitForClients());

    KisImageSP hostImage = session.hostDocument->image();
    KisImageSP clientImage = session.clientImage();
    KisNodeSP hostLayer = hostImage->root()->firstChild();
    KisNodeSP clientLayer = findNode(clientImage, hostLayer->uuid());

    execute(hostImage, new KisNodeRenameCommand(hostLayer, hostLayer->name(), "Renamed"));
    execute(hostImage, new KisNodeOpacityCommand(hostLayer, 100));

    QTRY_COMPARE_WITH_TIMEOUT(clientLayer->name(), QString("Renamed"), Timeout);
    QTRY_COMPARE_WITH_TIMEOUT(int(clientLayer->opacity()), 100, Timeout);

    // visibility is a section property
    KisBaseNode::PropertyList properties = clientLayer->sectionModelProperties();
    for (int i = 0; i < properties.size(); i++) {
        if (properties[i].id == KisLayerPropertiesIcons::visible.id()) {
            properties[i].state = false;
        }
    }
    execute(clientImage, new KisNodePropertyListCommand(clientLayer, properties));

    QTRY_VERIFY_WITH_TIMEOUT(!hostLayer->visible(), Timeout);
    WAIT_FOR_SAME_IMAGES(session);
}

void KisCollaborationTest::testUndo()
{
    Session session;
    QVERIFY(session.waitForClients());

    KisImageSP hostImage = session.hostDocument->image();
    KisImageSP clientImage = session.clientImage();
    KisNodeSP hostLayer = hostImage->root()->firstChild();
    KisNodeSP clientLayer = findNode(clientImage, hostLayer->uuid());

    fillRect(clientImage, clientLayer, QRect(0, 0, 300, 200), Qt::magenta);
    QTRY_COMPARE_WITH_TIMEOUT(pixelColor(hostLayer, QPoint(150, 150)), QColor(Qt::magenta), Timeout);
    WAIT_FOR_SAME_IMAGES(session);

    // the host undoes the change of the client
    session.hostDocument->undoStack()->undo();
    QTRY_VERIFY_WITH_TIMEOUT(pixelColor(clientLayer, QPoint(150, 150)) != QColor(Qt::magenta), Timeout);
    WAIT_FOR_SAME_IMAGES(session);

    // the undo of the host is an ordinary action for the client,
    // undoing it brings the change back for everybody
    QTRY_COMPARE_WITH_TIMEOUT(session.clientDocuments[0]->undoStack()->count(), 2, Timeout);
    session.clientDocuments[0]->undoStack()->undo();
    QTRY_COMPARE_WITH_TIMEOUT(pixelColor(hostLayer, QPoint(150, 150)), QColor(Qt::magenta), Timeout);
    WAIT_FOR_SAME_IMAGES(session);
}

void KisCollaborationTest::testConcurrentPainting()
{
    Session session;
    QVERIFY(session.waitForClients());

    KisImageSP hostImage = session.hostDocument->image();
    KisImageSP clientImage = session.clientImage();
    KisNodeSP hostLayer = hostImage->root()->firstChild();
    KisNodeSP clientLayer = findNode(clientImage, hostLayer->uuid());

    const QColor background = pixelColor(hostLayer, QPoint(35, 80));

    // both users paint at the same time in the same tiles, the rows
    // 90-99 are painted by both of them
    for (int i = 0; i < 5; i++) {
        fillRect(hostImage, hostLayer, QRect(i * 40, 0, 30, 100), Qt::red);
        fillRect(clientImage, clientLayer, QRect(i * 40, 90, 30, 100), Qt::blue);
        session.host->synchronize();
        session.clients[0]->synchronize();
    }

    WAIT_FOR_SAME_IMAGES(session);

    // the changes of both users are kept, even inside the same tiles
    for (int i = 0; i < 5; i++) {
        QCOMPARE(pixelColor(hostLayer, QPoint(i * 40 + 5, 80)), QColor(Qt::red));
        QCOMPARE(pixelColor(hostLayer, QPoint(i * 40 + 5, 110)), QColor(Qt::blue));
        QCOMPARE(pixelColor(hostLayer, QPoint(i * 40 + 35, 80)), background);
    }
}

void KisCollaborationTest::testThreeUsers()
{
    Session session(2);
    QVERIFY(session.waitForClients());

    KisImageSP hostImage = session.hostDocument->image();

    KisPaintLayerSP layer = new KisPaintLayer(session.clientImage(0), "From client 1", OPACITY_OPAQUE_U8);
    execute(session.clientImage(0),
        new KisImageLayerAddCommand(session.clientImage(0), layer, session.clientImage(0)->root(), KisNodeSP()));

    QTRY_VERIFY_WITH_TIMEOUT(findNode(session.clientImage(1), layer->uuid()), Timeout);

    KisNodeSP otherLayer = findNode(session.clientImage(1), layer->uuid());
    fillRect(session.clientImage(1), otherLayer, QRect(50, 50, 10, 10), Qt::cyan);

    QTRY_COMPARE_WITH_TIMEOUT(pixelColor(layer, QPoint(55, 55)), QColor(Qt::cyan), Timeout);
    WAIT_FOR_SAME_IMAGES(session);

    QVERIFY(findNodeByName(hostImage, "From client 1"));
    QTRY_COMPARE_WITH_TIMEOUT(session.clients[1]->peers().size(), 2, Timeout);
}

void KisCollaborationTest::testImageSizeAndColorSpace()
{
    Session session;
    QVERIFY(session.waitForClients());

    KisImageSP hostImage = session.hostDocument->image();
    KisImageSP clientImage = session.clientImage();
    KisNodeSP hostLayer = hostImage->root()->firstChild();

    fillRect(hostImage, hostLayer, QRect(0, 0, 300, 200), Qt::red);
    WAIT_FOR_SAME_IMAGES(session);

    hostImage->resizeImage(QRect(-20, -10, 400, 250));
    hostImage->waitForDone();

    QTRY_COMPARE_WITH_TIMEOUT(clientImage->size(), QSize(400, 250), Timeout);
    WAIT_FOR_SAME_IMAGES(session);

    const KoColorSpace *colorSpace = KoColorSpaceRegistry::instance()->rgb16();
    hostImage->convertImageColorSpace(colorSpace,
                                      KoColorConversionTransformation::internalRenderingIntent(),
                                      KoColorConversionTransformation::internalConversionFlags());
    hostImage->waitForDone();

    QTRY_VERIFY_WITH_TIMEOUT(*clientImage->colorSpace() == *colorSpace, Timeout);
    WAIT_FOR_SAME_IMAGES(session);

    KisNodeSP clientLayer = findNode(clientImage, hostLayer->uuid());
    QCOMPARE(clientLayer->colorSpace()->id(), colorSpace->id());
    QCOMPARE(pixelColor(clientLayer, QPoint(30, 30)), QColor(Qt::red));
}

void KisCollaborationTest::testGuides()
{
    Session session;
    QVERIFY(session.waitForClients());

    KisDocument *hostDocument = session.hostDocument;
    KisDocument *clientDocument = session.clientDocuments[0];

    KisGuidesConfig guides = hostDocument->guidesConfig();
    guides.addGuideLine(Qt::Horizontal, 42);
    guides.addGuideLine(Qt::Vertical, 17);
    hostDocument->setGuidesConfig(guides);

    QTRY_COMPARE_WITH_TIMEOUT(clientDocument->guidesConfig().horizontalGuideLines(), QList<qreal>({42}), Timeout);
    QCOMPARE(clientDocument->guidesConfig().verticalGuideLines(), QList<qreal>({17}));

    // the visibility of the guides is a personal setting
    KisGuidesConfig hiddenGuides = clientDocument->guidesConfig();
    hiddenGuides.setShowGuides(false);
    clientDocument->setGuidesConfig(hiddenGuides);
    QTest::qWait(200);
    QCOMPARE(hostDocument->guidesConfig().showGuides(), guides.showGuides());
}

void KisCollaborationTest::testMasks()
{
    Session session;
    QVERIFY(session.waitForClients());

    KisImageSP hostImage = session.hostDocument->image();
    KisImageSP clientImage = session.clientImage();
    KisLayerSP hostLayer = qobject_cast<KisLayer*>(hostImage->root()->firstChild().data());

    KisTransparencyMaskSP mask = new KisTransparencyMask(hostImage, "Mask");
    mask->initSelection(hostLayer);
    execute(hostImage, new KisImageLayerAddCommand(hostImage, mask, hostLayer, KisNodeSP()));

    QTRY_VERIFY_WITH_TIMEOUT(findNode(clientImage, mask->uuid()), Timeout);
    WAIT_FOR_SAME_IMAGES(session);

    // the client paints on the mask
    KisNodeSP clientMask = findNode(clientImage, mask->uuid());
    QCOMPARE(clientMask->parent()->uuid(), hostLayer->uuid());
    fillRect(clientImage, clientMask, QRect(0, 0, 100, 100), Qt::black);

    WAIT_FOR_SAME_IMAGES(session);
    QCOMPARE(pixelColor(mask, QPoint(50, 50)), pixelColor(clientMask, QPoint(50, 50)));
}

void KisCollaborationTest::testVectorLayer()
{
    Session session;
    QVERIFY(session.waitForClients());

    KisImageSP hostImage = session.hostDocument->image();
    KisImageSP clientImage = session.clientImage();

    KisShapeLayerSP layer = new KisShapeLayer(session.hostDocument->shapeController(), hostImage, "Vector", OPACITY_OPAQUE_U8);

    KoPathShape *shape = new KoPathShape();
    shape->moveTo(QPointF(10, 10));
    shape->lineTo(QPointF(50, 10));
    shape->lineTo(QPointF(50, 50));
    shape->close();
    shape->normalize();
    layer->addShape(shape);

    execute(hostImage,
        new KisImageLayerAddCommand(hostImage, layer, hostImage->root(), hostImage->root()->lastChild()));

    QTRY_VERIFY_WITH_TIMEOUT(findNode(clientImage, layer->uuid()), Timeout);

    KisShapeLayer *clientLayer = qobject_cast<KisShapeLayer*>(findNode(clientImage, layer->uuid()).data());
    QVERIFY(clientLayer);
    QCOMPARE(clientLayer->shapeCount(), 1);
    QCOMPARE(clientLayer->shapes().first()->absolutePosition(), shape->absolutePosition());

    // the host moves the shape
    execute(hostImage, new KoShapeMoveCommand({shape}, QPointF(20, 5)));

    QTRY_COMPARE_WITH_TIMEOUT(qobject_cast<KisShapeLayer*>(findNode(clientImage, layer->uuid()).data())->shapes().first()->absolutePosition(),
                              shape->absolutePosition(), Timeout);
    WAIT_FOR_SAME_IMAGES(session);
}

void KisCollaborationTest::testAnimationFrames()
{
    Session session;
    QVERIFY(session.waitForClients());

    KisImageSP hostImage = session.hostDocument->image();
    KisImageSP clientImage = session.clientImage();
    KisNodeSP hostLayer = hostImage->root()->firstChild();

    hostImage->barrierLock();
    hostLayer->enableAnimation();
    KisKeyframeChannel *channel = hostLayer->getKeyframeChannel(KisKeyframeChannel::Raster.id(), true);
    KUndo2Command *command = new KUndo2Command();
    if (channel) {
        channel->addKeyframe(10, command);
    }
    hostImage->postExecutionUndoAdapter()->addCommand(KUndo2CommandSP(command));
    hostImage->unlock();
    QVERIFY(channel);

    QTRY_VERIFY_WITH_TIMEOUT(findNode(clientImage, hostLayer->uuid())->getKeyframeChannel(KisKeyframeChannel::Raster.id()) &&
                             findNode(clientImage, hostLayer->uuid())->getKeyframeChannel(KisKeyframeChannel::Raster.id())->keyframeAt(10),
                             Timeout);
    WAIT_FOR_SAME_IMAGES(session);

    // the client paints on the current frame
    KisNodeSP clientLayer = findNode(clientImage, hostLayer->uuid());
    fillRect(clientImage, clientLayer, QRect(0, 0, 64, 64), Qt::green);

    QTRY_COMPARE_WITH_TIMEOUT(pixelColor(hostLayer, QPoint(10, 10)), QColor(Qt::green), Timeout);
    WAIT_FOR_SAME_IMAGES(session);
}

void KisCollaborationTest::testCursors()
{
    Session session(2);
    QVERIFY(session.waitForClients());

    session.clients[0]->setCursor(QPointF(12, 34), true);

    QTRY_VERIFY_WITH_TIMEOUT(!session.clients[1]->peers().isEmpty() &&
                             session.clients[1]->peers().last().cursorVisible, Timeout);

    Q_FOREACH (const KisCollaborationSession::Peer &peer, session.clients[1]->peers()) {
        if (peer.name == "Client 1") {
            QVERIFY(peer.cursorVisible);
            QCOMPARE(peer.cursorPosition, QPointF(12, 34));
        }
    }

    session.host->setCursor(QPointF(1, 2), true);
    QTRY_VERIFY_WITH_TIMEOUT(session.clients[0]->peers().first().cursorVisible, Timeout);
    QCOMPARE(session.clients[0]->peers().first().cursorPosition, QPointF(1, 2));
}

void KisCollaborationTest::testLeave()
{
    Session session;
    QVERIFY(session.waitForClients());

    KisImageSP clientImage = session.clientImage();
    KisNodeSP hostLayer = session.hostDocument->image()->root()->firstChild();
    KisNodeSP clientLayer = findNode(clientImage, hostLayer->uuid());

    QSignalSpy endSpy(session.clients[0].data(), SIGNAL(sigSessionEnded(QString)));
    session.host->leave();

    QTRY_COMPARE_WITH_TIMEOUT(endSpy.count(), 1, Timeout);
    QVERIFY(!KisCollaborationSession::sessionForDocument(session.hostDocument));
    QVERIFY(!KisCollaborationSession::sessionForDocument(session.clientDocuments[0]));

    // the documents stay usable
    fillRect(clientImage, clientLayer, QRect(0, 0, 10, 10), Qt::red);
    QTest::qWait(200);
    QVERIFY(pixelColor(hostLayer, QPoint(5, 5)) != QColor(Qt::red));
}

KISTEST_MAIN(KisCollaborationTest)
