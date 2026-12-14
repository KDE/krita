/*
 *  SPDX-FileCopyrightText: 2026 Krita Developers
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#ifndef KISCOLLABORATIONSESSION_H
#define KISCOLLABORATIONSESSION_H

#include <QColor>
#include <QObject>
#include <QPointer>
#include <QPointF>
#include <QScopedPointer>

#include <kritaui_export.h>

class KisDocument;

/**
 * A collaboration session lets several users edit the same document
 * over the network at the same time.
 *
 * One of the users hosts the session: Krita listens on a TCP port and
 * shares the current document with everybody who connects to it. The
 * other users join the session: they receive a copy of the document and
 * from then on every change made by any user is sent to all the others,
 * see KisCollaborationSynchronizer. The users also see the cursors of
 * each other.
 *
 * The session of a document is a child of the document and ends together
 * with it.
 */
class KRITAUI_EXPORT KisCollaborationSession : public QObject
{
    Q_OBJECT
public:
    struct Peer {
        quint32 id {0};
        QString name;
        QColor color;
        bool cursorVisible {false};
        QPointF cursorPosition;
    };

public:
    KisCollaborationSession(const QString &userName, QObject *parent = nullptr);
    ~KisCollaborationSession() override;

    /**
     * Starts sharing \p document with the users that connect to \p port.
     * If \p password is not empty, the users should know it to join.
     */
    bool startHosting(KisDocument *document, quint16 port, const QString &password, QString *errorMessage);

    /**
     * Connects to a session hosted on \p address. sigDocumentReceived()
     * is emitted when the copy of the shared document has arrived.
     */
    void join(const QString &address, quint16 port, const QString &password);

    /**
     * Ends the session. The document stays open, but stops being shared.
     */
    void leave();

    /**
     * @return the session that shares \p document or null
     */
    static KisCollaborationSession *sessionForDocument(KisDocument *document);

    bool isHost() const;
    bool isActive() const;

    KisDocument *document() const;
    QString userName() const;

    /// @return the port the host is listening on
    quint16 port() const;

    /// @return the other users of the session
    QList<Peer> peers() const;

    /**
     * Tells the other users where the cursor of this user is,
     * \p position is in image pixels.
     */
    void setCursor(const QPointF &position, bool visible);

    /**
     * Sends the local changes and applies the remote ones right away
     * if the image is idle. Normally it happens automatically, the
     * function is mostly useful for testing.
     *
     * @return false if the image is busy and the synchronization has
     *         been postponed
     */
    bool synchronize();

Q_SIGNALS:
    /// The client has received the shared document, the session is active now
    void sigDocumentReceived(KisDocument *document);

    void sigPeersChanged();
    void sigCursorsChanged();

    /// The session has ended, \p reason is empty if it was ended by the user
    void sigSessionEnded(const QString &reason);

private Q_SLOTS:
    void slotNewConnection();
    void slotMessageReceived(const QByteArray &message);
    void slotConnectionClosed(const QString &errorString);
    void slotUndoIndexChanged(int index);
    void slotRequestSynchronization();
    void slotSynchronize();
    void slotSendCursor();
    void slotDocumentDestroyed();

private:
    void welcomeJoiningPeers(const QByteArray &documentData);

private:
    struct Private;
    const QScopedPointer<Private> m_d;
};

#endif // KISCOLLABORATIONSESSION_H
