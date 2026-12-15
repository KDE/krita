/*
 *  SPDX-FileCopyrightText: 2026 Krita Developers
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "KisCollaborationUtils.h"

#include <QBuffer>
#include <QCryptographicHash>
#include <QDomDocument>

#include <KoColorSpace.h>
#include <KoColorProfile.h>
#include <KoColorSpaceRegistry.h>
#include <KoProperties.h>
#include <KoShapeLayer.h>
#include <SvgWriter.h>

#include <kis_image.h>
#include <kis_node.h>
#include <kis_layer.h>
#include <kis_paint_layer.h>
#include <kis_paint_device.h>
#include <kis_datamanager.h>
#include <kis_selection.h>
#include <kis_selection_mask.h>
#include <kis_selection_based_layer.h>
#include <kis_pixel_selection.h>
#include <kis_mask.h>
#include <kis_clone_layer.h>
#include <kis_transform_mask.h>
#include <kis_transform_mask_params_interface.h>
#include <kis_node_filter_interface.h>
#include <kis_filter_configuration.h>
#include <kis_keyframe_channel.h>
#include <kis_raster_keyframe_channel.h>
#include <kis_layer_properties_icons.h>
#include <kis_layer_utils.h>
#include <kis_psd_layer_style.h>
#include <kis_asl_layer_style_serializer.h>
#include <lazybrush/kis_colorize_mask.h>
#include <lazybrush/kis_lazy_fill_tools.h>

#include "KisDocument.h"
#include "KisPart.h"
#include "KisImportExportManager.h"
#include "KisImportExportFilter.h"
#include "kis_file_layer.h"
#include "flake/kis_shape_layer.h"
#include "flake/kis_shape_selection.h"

namespace {

const QString SectionPropertyPrefix = QStringLiteral("section:");

QByteArray shapesFingerprint(const QList<KoShape*> &shapes)
{
    QBuffer buffer;
    buffer.open(QIODevice::WriteOnly);

    QList<KoShape*> sortedShapes = shapes;
    std::sort(sortedShapes.begin(), sortedShapes.end(), KoShape::compareShapeZIndex);

    SvgWriter writer(sortedShapes);
    writer.saveDetached(buffer);

    return buffer.data();
}

QByteArray deviceHash(KisPaintDeviceSP device)
{
    QCryptographicHash hash(QCryptographicHash::Md5);

    const QRect rect = device->exactBounds();
    QByteArray pixels(rect.width() * rect.height() * device->pixelSize(), 0);
    device->readBytes(reinterpret_cast<quint8*>(pixels.data()), rect);

    hash.addData(QByteArray::number(rect.x()) + "," + QByteArray::number(rect.y()) + ",");
    hash.addData(QByteArray::number(rect.width()) + "," + QByteArray::number(rect.height()) + ",");
    hash.addData(pixels);
    hash.addData(QByteArray(reinterpret_cast<const char*>(device->defaultPixel().data()), device->pixelSize()));

    return hash.result().toHex();
}

QByteArray domElementToByteArray(const QDomElement &element)
{
    QDomDocument document;
    document.appendChild(document.importNode(element, true));
    return document.toByteArray(-1);
}

KisNodeSP findNodeByUuid(KisNodeSP root, const QUuid &uuid)
{
    return KisLayerUtils::findNodeByUuid(root, uuid);
}

}

namespace KisCollaborationUtils
{

bool isSynchronizedNode(KisNodeSP node)
{
    if (node->isFakeNode()) return false;
    if (node->nodeProperties().boolProperty("temporary", false)) return false;

    // the global selection belongs to every user separately
    if (node->inherits("KisSelectionMask") && node->parent() && !node->parent()->parent()) {
        return false;
    }

    return true;
}

static void collectSynchronizedNodes(KisNodeSP parent, KisNodeList *nodes)
{
    KisNodeSP child = parent->firstChild();
    while (child) {
        if (isSynchronizedNode(child)) {
            nodes->append(child);
            collectSynchronizedNodes(child, nodes);
        }
        child = child->nextSibling();
    }
}

KisNodeList synchronizedNodes(KisNodeSP root)
{
    KisNodeList nodes;
    collectSynchronizedNodes(root, &nodes);
    return nodes;
}

KisNodeSP synchronizedSiblingBelow(KisNodeSP node)
{
    KisNodeSP sibling = node->prevSibling();
    while (sibling && !isSynchronizedNode(sibling)) {
        sibling = sibling->prevSibling();
    }
    return sibling;
}

QVariantMap nodeProperties(KisNodeSP node)
{
    QVariantMap properties;

    properties["name"] = node->name();
    properties["compositeOp"] = node->compositeOpId();
    properties["colorLabel"] = node->colorLabelIndex();
    properties["pinnedToTimeline"] = node->isPinnedToTimeline();

    // animated opacity is a part of the keyframe channels
    if (!node->keyframeChannels().contains(KisKeyframeChannel::Opacity.id())) {
        properties["opacity"] = int(node->opacity());
    }

    // the position of vector shapes is stored in the shapes themselves and
    // every frame of an animated device has its own position
    KisPaintDeviceSP device = node->paintDevice();
    if (!node->inherits("KisShapeLayer") && !(device && device->keyframeChannel())) {
        properties["x"] = node->x();
        properties["y"] = node->y();
    }

    KisLayer *layer = qobject_cast<KisLayer*>(node.data());
    if (layer) {
        properties["channelFlags"] = layer->channelFlags();
    }

    Q_FOREACH (const KisBaseNode::Property &property, node->sectionModelProperties()) {
        if (!property.isMutable || KisLayerPropertiesIcons::isStatelessProperty(property.id)) continue;
        properties[SectionPropertyPrefix + property.id] = property.state;
    }

    return properties;
}

void setNodeProperties(KisNodeSP node, const QVariantMap &properties)
{
    if (properties.contains("name")) {
        node->setName(properties["name"].toString());
    }

    if (properties.contains("compositeOp")) {
        node->setCompositeOpId(properties["compositeOp"].toString());
    }

    if (properties.contains("colorLabel")) {
        node->setColorLabelIndex(properties["colorLabel"].toInt());
    }

    if (properties.contains("pinnedToTimeline")) {
        node->setPinnedToTimeline(properties["pinnedToTimeline"].toBool());
    }

    if (properties.contains("opacity")) {
        node->setOpacity(quint8(properties["opacity"].toInt()));
    }

    if (properties.contains("x")) {
        node->setX(properties["x"].toInt());
    }

    if (properties.contains("y")) {
        node->setY(properties["y"].toInt());
    }

    KisLayer *layer = qobject_cast<KisLayer*>(node.data());
    if (layer && properties.contains("channelFlags")) {
        layer->setChannelFlags(properties["channelFlags"].toBitArray());
    }
}

KisBaseNode::PropertyList sectionPropertiesWith(KisNodeSP node, const QVariantMap &properties)
{
    KisBaseNode::PropertyList sectionProperties = node->sectionModelProperties();

    for (auto it = sectionProperties.begin(); it != sectionProperties.end(); ++it) {
        const QString key = SectionPropertyPrefix + it->id;
        if (properties.contains(key)) {
            it->state = properties[key];
        }
    }

    return sectionProperties;
}

QByteArray nodeFingerprint(KisNodeSP node)
{
    QByteArray result;

    result += node->metaObject()->className();
    result += '\n';

    const KoColorSpace *colorSpace = node->colorSpace();
    if (colorSpace) {
        result += colorSpace->id().toUtf8();
        result += colorSpace->profile() ? colorSpace->profile()->name().toUtf8() : QByteArray();
        result += '\n';
    }

    QMap<QString, KisKeyframeChannel*> channels = node->keyframeChannels();
    for (auto it = channels.constBegin(); it != channels.constEnd(); ++it) {
        QDomDocument document;
        result += domElementToByteArray(it.value()->toXML(document, "frame"));
        result += '\n';
    }

    KisLayer *layer = qobject_cast<KisLayer*>(node.data());
    if (layer && layer->layerStyle()) {
        KisAslLayerStyleSerializer serializer;
        serializer.setStyles({layer->layerStyle()});
        result += serializer.formXmlDocument().toByteArray(-1);
        result += '\n';
    }

    KisNodeFilterInterface *filterInterface = dynamic_cast<KisNodeFilterInterface*>(node.data());
    if (filterInterface && filterInterface->filter()) {
        result += filterInterface->filter()->toXML().toUtf8();
        result += '\n';
    }

    KisSelectionSP selection;
    if (KisMask *mask = qobject_cast<KisMask*>(node.data())) {
        selection = mask->selection();
    } else if (KisSelectionBasedLayer *selectionLayer = qobject_cast<KisSelectionBasedLayer*>(node.data())) {
        selection = selectionLayer->internalSelection();
    }

    if (selection && selection->hasShapeSelection()) {
        KisShapeSelection *shapeSelection = dynamic_cast<KisShapeSelection*>(selection->shapeSelection());
        if (shapeSelection) {
            result += shapesFingerprint(shapeSelection->shapes());
            result += '\n';
        }
    }

    if (KisShapeLayer *shapeLayer = qobject_cast<KisShapeLayer*>(node.data())) {
        result += shapesFingerprint(shapeLayer->shapes());
        result += '\n';
    }

    if (KisTransformMask *transformMask = qobject_cast<KisTransformMask*>(node.data())) {
        QDomDocument document;
        QDomElement element = document.createElement("params");
        transformMask->transformParams()->toXML(&element);
        result += domElementToByteArray(element);
        result += '\n';
    }

    if (KisCloneLayer *cloneLayer = qobject_cast<KisCloneLayer*>(node.data())) {
        result += cloneLayer->copyFromInfo().uuid().toByteArray();
        result += QByteArray::number(int(cloneLayer->copyType()));
        result += '\n';
    }

    if (KisFileLayer *fileLayer = qobject_cast<KisFileLayer*>(node.data())) {
        result += fileLayer->path().toUtf8();
        result += QByteArray::number(int(fileLayer->scalingMethod()));
        result += '\n';
    }

    if (KisColorizeMask *colorizeMask = qobject_cast<KisColorizeMask*>(node.data())) {
        result += QByteArray::number(colorizeMask->useEdgeDetection());
        result += QByteArray::number(colorizeMask->edgeDetectionSize());
        result += QByteArray::number(colorizeMask->fuzzyRadius());
        result += QByteArray::number(colorizeMask->cleanUpAmount());
        result += QByteArray::number(colorizeMask->limitToDeviceBounds());

        Q_FOREACH (const KisLazyFillTools::KeyStroke &stroke, colorizeMask->fetchKeyStrokesDirect()) {
            result += QByteArray(reinterpret_cast<const char*>(stroke.color.data()), stroke.color.colorSpace()->pixelSize());
            result += QByteArray::number(stroke.isTransparent);
            result += deviceHash(stroke.dev);
        }
        result += '\n';
    }

    return result;
}

KisPaintDeviceSP synchronizedDevice(KisNodeSP node)
{
    // the key strokes of a colorize mask are stored in separate devices
    if (node->inherits("KisColorizeMask")) return nullptr;

    KisPaintDeviceSP device = node->paintDevice();
    if (!device) return nullptr;

    // the pixels of a vector selection are generated from its shapes
    KisPixelSelection *pixelSelection = dynamic_cast<KisPixelSelection*>(device.data());
    if (pixelSelection) {
        KisSelectionSP selection = pixelSelection->parentSelection();
        if (selection && selection->hasShapeSelection()) return nullptr;
    }

    return device;
}

QMap<int, int> deviceFrames(KisPaintDeviceSP device)
{
    QMap<int, int> frames;

    KisRasterKeyframeChannel *channel = device->keyframeChannel();
    if (!channel) {
        frames.insert(-1, -1);
        return frames;
    }

    QSet<int> knownFrameIds;

    QList<int> times = channel->allKeyframeTimes().values();
    std::sort(times.begin(), times.end());

    Q_FOREACH (int time, times) {
        KisRasterKeyframeSP keyframe = channel->keyframeAt<KisRasterKeyframe>(time);
        if (!keyframe || knownFrameIds.contains(keyframe->frameID())) continue;

        knownFrameIds.insert(keyframe->frameID());
        frames.insert(time, keyframe->frameID());
    }

    return frames;
}

bool loadDocument(KisDocument *document, const QByteArray &data)
{
    QScopedPointer<KisImportExportFilter> filter(
        KisImportExportManager::filterForMimeType(KisDocument::nativeFormatMimeType(),
                                                  KisImportExportManager::Import));
    KIS_SAFE_ASSERT_RECOVER_RETURN_VALUE(filter, false);

    filter->setBatchMode(true);
    filter->setMimeType(KisDocument::nativeFormatMimeType());

    QByteArray buffer = data;
    QBuffer device(&buffer);
    device.open(QIODevice::ReadOnly);

    return filter->convert(document, &device).isOk() && document->image();
}

/**
 * Replaces the image of the work document with an empty one, so that the
 * copied nodes do not stay in memory until the next use of the document
 */
static void releaseWorkImage(KisDocument *document)
{
    KisImageSP emptyImage = new KisImage(document->createUndoStore(), 1, 1,
                                         KoColorSpaceRegistry::instance()->rgb8(), "collaboration");
    document->setCurrentImage(emptyImage);
}

QByteArray serializeNode(KisNodeSP node, KisDocument *document)
{
    KisImageSP image = node->image();
    KIS_SAFE_ASSERT_RECOVER_RETURN_VALUE(image, QByteArray());

    KisImageSP tempImage = new KisImage(document->createUndoStore(),
                                        image->width(),
                                        image->height(),
                                        image->colorSpace(),
                                        "collaboration");
    tempImage->setResolution(image->xRes(), image->yRes());
    document->setCurrentImage(tempImage);

    KisNodeSP copy;
    if (KisShapeLayer *shapeLayer = qobject_cast<KisShapeLayer*>(node.data())) {
        copy = new KisShapeLayer(*shapeLayer, document->shapeController());
    } else {
        copy = node->clone();
    }
    copy->setUuid(node->uuid());

    // a mask cannot be a child of the root, it is saved inside an empty stand-in layer
    KisNodeSP parent = tempImage->root();
    if (copy->inherits("KisMask")) {
        parent = new KisPaintLayer(tempImage, "parent", OPACITY_OPAQUE_U8);
        tempImage->addNode(parent, tempImage->root());
    }

    tempImage->addNode(copy, parent);

    while (copy->firstChild()) {
        tempImage->removeNode(copy->firstChild());
    }

    /**
     * A clone layer is saved together with an empty stand-in of its
     * source, so that the loader could keep the link to the source.
     */
    if (KisCloneLayer *cloneLayer = qobject_cast<KisCloneLayer*>(copy.data())) {
        KisPaintLayerSP source = new KisPaintLayer(tempImage, "source", OPACITY_OPAQUE_U8);
        source->setUuid(cloneLayer->copyFromInfo().uuid());
        tempImage->addNode(source, tempImage->root(), KisNodeSP());
        cloneLayer->setCopyFrom(source);
    }

    tempImage->waitForDone();

    const QByteArray data = document->serializeToNativeByteArray();
    releaseWorkImage(document);

    return data;
}

KisNodeSP deserializeNode(const QByteArray &data,
                          const QUuid &uuid,
                          KisImageSP image,
                          KoShapeControllerBase *shapeController,
                          KisDocument *document)
{
    if (!loadDocument(document, data)) {
        qWarning() << "KisCollaborationUtils: failed to load a node received from another user";
        releaseWorkImage(document);
        return KisNodeSP();
    }

    KisImageSP tempImage = document->image();
    tempImage->waitForDone();

    KisNodeSP node = findNodeByUuid(tempImage->root(), uuid);
    if (!node || node == tempImage->root()) {
        qWarning() << "KisCollaborationUtils: the received node is missing in the data";
        releaseWorkImage(document);
        return KisNodeSP();
    }

    KisCloneLayerSP cloneLayer = qobject_cast<KisCloneLayer*>(node.data());
    const QUuid cloneSourceUuid = cloneLayer ? cloneLayer->copyFromInfo().uuid() : QUuid();

    tempImage->removeNode(node);

    if (KisShapeLayer *shapeLayer = qobject_cast<KisShapeLayer*>(node.data())) {
        node = new KisShapeLayer(*shapeLayer, shapeController);
        node->setUuid(uuid);
    }

    if (cloneLayer) {
        KisLayerSP source = qobject_cast<KisLayer*>(findNodeByUuid(image->root(), cloneSourceUuid).data());
        if (source) {
            cloneLayer->setCopyFrom(source);
        }
    }

    tempImage = 0;
    releaseWorkImage(document);

    return node;
}

}
