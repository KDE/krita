/*
 *  SPDX-FileCopyrightText: 2026 Krita Developers
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#ifndef KISCOLLABORATIONCONNECTION_H
#define KISCOLLABORATIONCONNECTION_H

#include <QObject>
#include <QByteArray>

#include <kritaui_export.h>

class QTcpSocket;

/**
 * A message-oriented wrapper around a TCP socket. Every message
 * is sent as a 32-bit big-endian size followed by the message
 * body, so the receiver always gets whole messages.
 */
class KRITAUI_EXPORT KisCollaborationConnection : public QObject
{
    Q_OBJECT
public:
    /**
     * Takes ownership of \p socket. The socket must already be
     * connected or connecting, the messages sent while connecting
     * are delivered as soon as the connection is established.
     */
    KisCollaborationConnection(QTcpSocket *socket, QObject *parent = nullptr);
    ~KisCollaborationConnection() override;

    void sendMessage(const QByteArray &message);

    /**
     * Closes the connection after all pending messages have been
     * written. sigDisconnected() is emitted afterwards.
     */
    void close();

    bool isConnected() const;

    QString peerAddress() const;

    /**
     * The largest message we accept. Bigger messages are treated as
     * a protocol error and close the connection.
     */
    static const quint32 MaxMessageSize;

Q_SIGNALS:
    void sigMessageReceived(const QByteArray &message);
    void sigDisconnected(const QString &errorString);

private Q_SLOTS:
    void slotReadyRead();
    void slotDisconnected();

private:
    QTcpSocket *m_socket {nullptr};
    QByteArray m_buffer;
    QString m_errorString;
    bool m_disconnectReported {false};
};

#endif // KISCOLLABORATIONCONNECTION_H
