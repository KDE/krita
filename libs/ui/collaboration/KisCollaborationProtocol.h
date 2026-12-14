/*
 *  SPDX-FileCopyrightText: 2026 Krita Developers
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#ifndef KISCOLLABORATIONPROTOCOL_H
#define KISCOLLABORATIONPROTOCOL_H

#include <QtGlobal>
#include <QDataStream>

/**
 * Constants shared by both sides of a collaboration session.
 *
 * Every message is a QDataStream blob that starts with a MessageType.
 * The host is the only node that talks to everybody: clients send
 * their messages to the host, and the host relays them to the other
 * clients in the order it has applied them to its own document.
 */
namespace KisCollaborationProtocol
{

/// Increase every time the format of any message changes
const quint32 Version = 1;

const quint16 DefaultPort = 47474;

const QDataStream::Version StreamVersion = QDataStream::Qt_5_15;

enum MessageType : quint8 {
    /// client -> host: quint32 version, QString userName
    Hello = 1,
    /// host -> client: quint32 peerId, QByteArray document, peer list
    Welcome,
    /// host -> client: QString reason, the connection is closed afterwards
    Reject,
    /// host -> clients: quint32 peerId, QString userName, QColor color
    PeerJoined,
    /// host -> clients: quint32 peerId
    PeerLeft,
    /// client -> host: quint32 sequence, QByteArray update
    /// host -> clients: quint32 authorId, quint32 sequence, QByteArray update
    Update,
    /// client -> host and host -> clients: quint32 peerId, bool visible, QPointF imagePos
    Cursor
};

}

#endif // KISCOLLABORATIONPROTOCOL_H
