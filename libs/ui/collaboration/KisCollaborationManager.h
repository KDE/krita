/*
 *  SPDX-FileCopyrightText: 2026 Krita Developers
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#ifndef KISCOLLABORATIONMANAGER_H
#define KISCOLLABORATIONMANAGER_H

#include <QMap>
#include <QObject>
#include <QPointer>

#include "KisView.h"

class KisAction;
class KisActionManager;
class KisCollaborationSession;
class KisDocument;
class KisViewManager;

/**
 * Connects the collaboration sessions to the user interface: the actions
 * to host, join and leave a session, the cursors of the other users and
 * the messages about the users joining and leaving.
 */
class KisCollaborationManager : public QObject
{
    Q_OBJECT
public:
    KisCollaborationManager(KisViewManager *viewManager);
    ~KisCollaborationManager() override;

    void setup(KisActionManager *actionManager);
    void setView(QPointer<KisView> imageView);

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private Q_SLOTS:
    void slotHost();
    void slotJoin();
    void slotLeave();
    void slotDocumentReceived(KisDocument *document);
    void slotPeersChanged();
    void slotCursorsChanged();
    void slotSessionEnded(const QString &reason);

private:
    void updateSession();

private:
    KisViewManager *m_viewManager {nullptr};
    QPointer<KisView> m_imageView;
    QPointer<QWidget> m_canvasWidget;
    QPointer<KisCollaborationSession> m_session;
    QMap<quint32, QString> m_peerNames;
    QPointF m_cursorPosition;

    KisAction *m_hostAction {nullptr};
    KisAction *m_joinAction {nullptr};
    KisAction *m_leaveAction {nullptr};
};

#endif // KISCOLLABORATIONMANAGER_H
