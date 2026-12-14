/*
 *  SPDX-FileCopyrightText: 2026 Krita Developers
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "KisCollaborationManager.h"

#include <QApplication>
#include <QEvent>
#include <QHostAddress>
#include <QMessageBox>
#include <QMouseEvent>
#include <QNetworkInterface>
#include <QTabletEvent>

#include <klocalizedstring.h>
#include <KoDocumentInfo.h>

#include "kis_action.h"
#include "kis_action_manager.h"
#include "kis_canvas2.h"
#include "kis_coordinates_converter.h"
#include "KisDocument.h"
#include "KisMainWindow.h"
#include "KisPart.h"
#include "KisViewManager.h"

#include "KisCollaborationCursorsDecoration.h"
#include "KisCollaborationSession.h"
#include "KisDlgCollaboration.h"

namespace {

QStringList localAddresses()
{
    QStringList addresses;
    Q_FOREACH (const QHostAddress &address, QNetworkInterface::allAddresses()) {
        if (address.protocol() == QAbstractSocket::IPv4Protocol && !address.isLoopback()) {
            addresses.append(address.toString());
        }
    }
    return addresses;
}

}

KisCollaborationManager::KisCollaborationManager(KisViewManager *viewManager)
    : QObject(viewManager)
    , m_viewManager(viewManager)
{
}

KisCollaborationManager::~KisCollaborationManager()
{
}

void KisCollaborationManager::setup(KisActionManager *actionManager)
{
    m_hostAction = actionManager->createAction("collaboration_host");
    connect(m_hostAction, SIGNAL(triggered()), SLOT(slotHost()));

    m_joinAction = actionManager->createAction("collaboration_join");
    connect(m_joinAction, SIGNAL(triggered()), SLOT(slotJoin()));

    m_leaveAction = actionManager->createAction("collaboration_leave");
    connect(m_leaveAction, SIGNAL(triggered()), SLOT(slotLeave()));
}

void KisCollaborationManager::setView(QPointer<KisView> imageView)
{
    m_canvasWidget = nullptr;
    m_imageView = imageView;

    if (m_imageView && m_imageView->canvasBase()) {
        KisCanvas2 *canvas = m_imageView->canvasBase();

        if (!canvas->decoration(KisCollaborationCursorsDecoration::Id)) {
            canvas->addDecoration(new KisCollaborationCursorsDecoration(m_imageView));
        }

        m_canvasWidget = canvas->canvasWidget();
    }

    updateSession();
}

bool KisCollaborationManager::eventFilter(QObject *watched, QEvent *event)
{
    if (!m_session || !m_imageView || watched != m_canvasWidget) {
        return QObject::eventFilter(watched, event);
    }

    bool cursorChanged = true;
    bool cursorVisible = true;

    switch (event->type()) {
    case QEvent::MouseMove:
    case QEvent::MouseButtonPress:
        m_cursorPosition = static_cast<QMouseEvent*>(event)->localPos();
        break;
    case QEvent::TabletMove:
    case QEvent::TabletPress:
        m_cursorPosition = static_cast<QTabletEvent*>(event)->posF();
        break;
    case QEvent::Leave:
        cursorVisible = false;
        break;
    default:
        cursorChanged = false;
        break;
    }

    if (cursorChanged) {
        const KisCoordinatesConverter *converter = m_imageView->canvasBase()->coordinatesConverter();
        m_session->setCursor(converter->widgetToImage(m_cursorPosition), cursorVisible);
    }

    return QObject::eventFilter(watched, event);
}

void KisCollaborationManager::slotHost()
{
    if (!m_imageView) return;

    KisDocument *document = m_imageView->document();

    if (KisCollaborationSession::sessionForDocument(document)) {
        m_viewManager->showFloatingMessage(i18n("The image is already shared"), QIcon());
        return;
    }

    KisDlgCollaboration dialog(KisDlgCollaboration::Host, m_viewManager->mainWindow());
    if (dialog.exec() != QDialog::Accepted || !m_imageView) return;

    KisCollaborationSession *session = new KisCollaborationSession(dialog.userName(), this);

    QString errorMessage;
    if (!session->startHosting(document, dialog.port(), dialog.password(), &errorMessage)) {
        delete session;
        QMessageBox::warning(m_viewManager->mainWindow(),
                             i18nc("@title:window", "Krita"),
                             i18n("Could not start the collaboration session: %1", errorMessage));
        return;
    }

    updateSession();

    const QStringList addresses = localAddresses();
    const QString message = addresses.isEmpty() ?
        i18n("The image is shared on port %1.", QString::number(session->port())) :
        i18n("The image is shared on port %1. Other users can join it using one of these addresses: %2",
             QString::number(session->port()), addresses.join(", "));

    QMessageBox::information(m_viewManager->mainWindow(), i18nc("@title:window", "Krita"), message);
}

void KisCollaborationManager::slotJoin()
{
    KisDlgCollaboration dialog(KisDlgCollaboration::Join, m_viewManager->mainWindow());
    if (dialog.exec() != QDialog::Accepted) return;

    KisCollaborationSession *session = new KisCollaborationSession(dialog.userName(), this);
    connect(session, SIGNAL(sigDocumentReceived(KisDocument*)), SLOT(slotDocumentReceived(KisDocument*)));
    connect(session, SIGNAL(sigSessionEnded(QString)), SLOT(slotSessionEnded(QString)));

    session->join(dialog.address(), dialog.port(), dialog.password());

    m_viewManager->showFloatingMessage(i18n("Connecting to %1...", dialog.address()), QIcon());
}

void KisCollaborationManager::slotLeave()
{
    if (!m_session) {
        m_viewManager->showFloatingMessage(i18n("The image is not shared"), QIcon());
        return;
    }

    m_session->leave();
}

void KisCollaborationManager::slotDocumentReceived(KisDocument *document)
{
    KisCollaborationSession *session = qobject_cast<KisCollaborationSession*>(sender());
    if (session) {
        // from now on the session is followed through the view of the document
        session->disconnect(this);
    }

    if (document->documentInfo()->aboutInfo("title").isEmpty()) {
        document->documentInfo()->setAboutInfo("title", i18n("Shared Image"));
    }

    KisPart::instance()->addDocument(document);
    m_viewManager->mainWindow()->addViewAndNotifyLoadingCompleted(document);
}

void KisCollaborationManager::updateSession()
{
    KisCollaborationSession *session = m_imageView ?
        KisCollaborationSession::sessionForDocument(m_imageView->document()) : nullptr;

    if (session == m_session) return;

    if (m_session) {
        m_session->disconnect(this);
    }

    m_session = session;
    m_peerNames.clear();

    // The input manager eats the canvas events while a stroke is running,
    // so the cursor is tracked by an application-wide event filter instead
    if (m_session) {
        qApp->installEventFilter(this);
    } else {
        qApp->removeEventFilter(this);
    }

    if (m_session) {
        connect(m_session, SIGNAL(sigPeersChanged()), SLOT(slotPeersChanged()));
        connect(m_session, SIGNAL(sigCursorsChanged()), SLOT(slotCursorsChanged()));
        connect(m_session, SIGNAL(sigSessionEnded(QString)), SLOT(slotSessionEnded(QString)));

        Q_FOREACH (const KisCollaborationSession::Peer &peer, m_session->peers()) {
            m_peerNames.insert(peer.id, peer.name);
        }
    }

    slotCursorsChanged();
}

void KisCollaborationManager::slotPeersChanged()
{
    if (!m_session) return;

    QMap<quint32, QString> peerNames;
    Q_FOREACH (const KisCollaborationSession::Peer &peer, m_session->peers()) {
        peerNames.insert(peer.id, peer.name);

        if (!m_peerNames.contains(peer.id)) {
            m_viewManager->showFloatingMessage(i18n("%1 has joined the session", peer.name), QIcon());
        }
    }

    for (QMap<quint32, QString>::const_iterator it = m_peerNames.constBegin(); it != m_peerNames.constEnd(); ++it) {
        if (!peerNames.contains(it.key())) {
            m_viewManager->showFloatingMessage(i18n("%1 has left the session", it.value()), QIcon());
        }
    }

    m_peerNames = peerNames;
}

void KisCollaborationManager::slotCursorsChanged()
{
    if (m_imageView && m_imageView->canvasBase()) {
        m_imageView->canvasBase()->updateCanvas();
    }
}

void KisCollaborationManager::slotSessionEnded(const QString &reason)
{
    KisCollaborationSession *session = qobject_cast<KisCollaborationSession*>(sender());
    if (session) {
        session->disconnect(this);
    }
    if (session == m_session) {
        m_session = nullptr;
        qApp->removeEventFilter(this);
    }

    if (reason.isEmpty()) {
        m_viewManager->showFloatingMessage(i18n("The collaboration session has ended"), QIcon());
    } else {
        QMessageBox::warning(m_viewManager->mainWindow(),
                             i18nc("@title:window", "Krita"),
                             i18n("The collaboration session has ended: %1", reason));
    }

    m_peerNames.clear();
    slotCursorsChanged();
}
