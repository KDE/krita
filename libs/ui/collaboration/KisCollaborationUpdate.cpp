/*
 *  SPDX-FileCopyrightText: 2026 Krita Developers
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "KisCollaborationUpdate.h"

#include <QDataStream>
#include <QIODevice>

#include "KisCollaborationProtocol.h"

// these operators must be in the global namespace to be found by QVector streaming

static QDataStream &operator<<(QDataStream &stream, const KisCollaborationUpdate::NodePlacement &placement)
{
    return stream << placement.uuid << placement.parent << placement.above;
}

static QDataStream &operator>>(QDataStream &stream, KisCollaborationUpdate::NodePlacement &placement)
{
    return stream >> placement.uuid >> placement.parent >> placement.above;
}

static QDataStream &operator<<(QDataStream &stream, const KisCollaborationUpdate::NodeProperties &properties)
{
    return stream << properties.uuid << properties.properties;
}

static QDataStream &operator>>(QDataStream &stream, KisCollaborationUpdate::NodeProperties &properties)
{
    return stream >> properties.uuid >> properties.properties;
}

static QDataStream &operator<<(QDataStream &stream, const KisCollaborationUpdate::NodeContent &content)
{
    return stream << content.uuid << content.data;
}

static QDataStream &operator>>(QDataStream &stream, KisCollaborationUpdate::NodeContent &content)
{
    return stream >> content.uuid >> content.data;
}

static QDataStream &operator<<(QDataStream &stream, const KisCollaborationUpdate::Tile &tile)
{
    return stream << tile.col << tile.row << tile.data << tile.mask;
}

static QDataStream &operator>>(QDataStream &stream, KisCollaborationUpdate::Tile &tile)
{
    return stream >> tile.col >> tile.row >> tile.data >> tile.mask;
}

static QDataStream &operator<<(QDataStream &stream, const KisCollaborationUpdate::DeviceTiles &device)
{
    return stream << device.uuid << device.frameTime << device.offset << device.defaultPixel << device.tiles;
}

static QDataStream &operator>>(QDataStream &stream, KisCollaborationUpdate::DeviceTiles &device)
{
    return stream >> device.uuid >> device.frameTime >> device.offset >> device.defaultPixel >> device.tiles;
}

bool KisCollaborationUpdate::isEmpty() const
{
    return imageProperties.isEmpty() &&
        nodeContents.isEmpty() &&
        !hasStructure &&
        nodeProperties.isEmpty() &&
        devices.isEmpty();
}

QByteArray KisCollaborationUpdate::serialize() const
{
    QByteArray result;
    QDataStream stream(&result, QIODevice::WriteOnly);
    stream.setVersion(KisCollaborationProtocol::StreamVersion);

    stream << actionName
           << imageProperties
           << nodeContents
           << hasStructure
           << structureIsSnapshot
           << nodePlacements
           << removedNodes
           << nodeProperties
           << devices;

    return result;
}

bool KisCollaborationUpdate::deserialize(const QByteArray &data, KisCollaborationUpdate *update)
{
    QDataStream stream(data);
    stream.setVersion(KisCollaborationProtocol::StreamVersion);

    stream >> update->actionName
           >> update->imageProperties
           >> update->nodeContents
           >> update->hasStructure
           >> update->structureIsSnapshot
           >> update->nodePlacements
           >> update->removedNodes
           >> update->nodeProperties
           >> update->devices;

    return stream.status() == QDataStream::Ok;
}
