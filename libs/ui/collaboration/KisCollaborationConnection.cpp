/*
 *  SPDX-FileCopyrightText: 2026 Krita Developers
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "KisCollaborationConnection.h"

#include <QHostAddress>
#include <QTcpSocket>
#include <QtEndian>

#include <klocalizedstring.h>

const quint32 KisCollaborationConnection::MaxMessageSize = 1024 * 1024 * 1024;

KisCollaborationConnection::KisCollaborationConnection(QTcpSocket *socket, QObject *parent)
    : QObject(parent)
    , m_socket(socket)
{
    m_socket->setParent(this);
    m_socket->setSocketOption(QAbstractSocket::LowDelayOption, 1);

    connect(m_socket, SIGNAL(readyRead()), SLOT(slotReadyRead()));
    connect(m_socket, SIGNAL(disconnected()), SLOT(slotDisconnected()));
    connect(m_socket, SIGNAL(errorOccurred(QAbstractSocket::SocketError)), SLOT(slotDisconnected()));
}

KisCollaborationConnection::~KisCollaborationConnection()
{
    m_socket->disconnect(this);
}

void KisCollaborationConnection::sendMessage(const QByteArray &message)
{
    // while connecting, the socket keeps the data until the connection is established
    if (m_socket->state() == QAbstractSocket::UnconnectedState) return;

    const quint32 size = qToBigEndian(quint32(message.size()));
    m_socket->write(reinterpret_cast<const char*>(&size), sizeof(size));
    m_socket->write(message);
}

void KisCollaborationConnection::close()
{
    m_socket->disconnectFromHost();
}

bool KisCollaborationConnection::isConnected() const
{
    return m_socket->state() == QAbstractSocket::ConnectedState;
}

QString KisCollaborationConnection::peerAddress() const
{
    return m_socket->peerAddress().toString();
}

void KisCollaborationConnection::slotReadyRead()
{
    m_buffer.append(m_socket->readAll());

    while (m_buffer.size() >= int(sizeof(quint32))) {
        const quint32 size = qFromBigEndian<quint32>(reinterpret_cast<const uchar*>(m_buffer.constData()));

        if (size > MaxMessageSize) {
            m_errorString = i18n("Received a message that is too big");
            m_buffer.clear();
            m_socket->abort();
            slotDisconnected();
            return;
        }

        if (quint32(m_buffer.size()) < sizeof(quint32) + size) break;

        const QByteArray message = m_buffer.mid(sizeof(quint32), size);
        m_buffer.remove(0, sizeof(quint32) + size);

        Q_EMIT sigMessageReceived(message);

        // the connection may have been closed by the receiver of the message
        if (m_disconnectReported) break;
    }
}

void KisCollaborationConnection::slotDisconnected()
{
    if (m_disconnectReported) return;

    if (m_socket->state() == QAbstractSocket::ConnectedState) {
        // an error that did not break the connection
        return;
    }

    m_disconnectReported = true;

    if (m_errorString.isEmpty() &&
        m_socket->error() != QAbstractSocket::RemoteHostClosedError &&
        m_socket->error() != QAbstractSocket::UnknownSocketError) {

        m_errorString = m_socket->errorString();
    }

    Q_EMIT sigDisconnected(m_errorString);
}
