/*
 *  SPDX-FileCopyrightText: 2026 Krita Developers
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "KisCollaborationTilesCommand.h"

#include <QDebug>

#include <kis_image.h>
#include <kis_node.h>
#include <kis_pixel_selection.h>
#include <kis_selection.h>
#include <kis_datamanager.h>
#include <kis_paint_device_frames_interface.h>
#include <kis_raster_keyframe_channel.h>
#include <kis_time_span.h>

KisCollaborationTilesCommand::KisCollaborationTilesCommand(KisNodeSP node,
                                                           KisPaintDeviceSP device,
                                                           int frameId,
                                                           const KisCollaborationUpdate::DeviceTiles &tiles,
                                                           KUndo2Command *parent)
    : KUndo2Command(parent)
    , m_node(node)
    , m_device(device)
    , m_frameId(frameId)
    , m_tiles(tiles)
{
    m_dataManager = m_frameId >= 0 ?
        m_device->framesInterface()->frameDataManager(m_frameId) :
        m_device->dataManager();

    m_oldOffset = m_frameId >= 0 ?
        m_device->framesInterface()->frameOffset(m_frameId) :
        m_device->offset();
}

KisCollaborationTilesCommand::~KisCollaborationTilesCommand()
{
    if (m_memento) {
        m_dataManager->purgeHistory(m_memento);
    }
}

void KisCollaborationTilesCommand::redo()
{
    if (m_firstRedo) {
        m_firstRedo = false;

        m_memento = m_dataManager->getMemento();
        writeTiles();
        m_dataManager->commit();

        // the pixels now live in the tiles history
        m_tiles.tiles.clear();
    } else {
        m_dataManager->rollforward(m_memento);
    }

    if (m_frameId >= 0) {
        setOffset(m_tiles.offset);
    }

    notifyChanged();
}

void KisCollaborationTilesCommand::undo()
{
    m_dataManager->rollback(m_memento);

    if (m_frameId >= 0) {
        setOffset(m_oldOffset);
    }

    notifyChanged();
}

void KisCollaborationTilesCommand::writeTiles()
{
    const int pixelSize = m_dataManager->pixelSize();
    const int pixelsCount = KisTileData::WIDTH * KisTileData::HEIGHT;
    const int tileBytes = pixelsCount * pixelSize;

    if (m_tiles.defaultPixel.size() == pixelSize &&
        memcmp(m_tiles.defaultPixel.constData(), m_dataManager->defaultPixel(), pixelSize) != 0) {

        m_dataManager->setDefaultPixel(reinterpret_cast<const quint8*>(m_tiles.defaultPixel.constData()));
        m_updateWholeDevice = true;
    }

    Q_FOREACH (const KisCollaborationUpdate::Tile &tile, m_tiles.tiles) {
        const QRect tileRect(tile.col * KisTileData::WIDTH,
                             tile.row * KisTileData::HEIGHT,
                             KisTileData::WIDTH,
                             KisTileData::HEIGHT);

        if (tile.mask.isEmpty() && tile.data.isEmpty()) {
            m_dataManager->clear(tileRect.x(), tileRect.y(), tileRect.width(), tileRect.height(),
                                 m_dataManager->defaultPixel());
            m_dirtyRect |= tileRect;
            continue;
        }

        QByteArray pixels;
        if (tile.data.isEmpty()) {
            const QByteArray defaultPixel(reinterpret_cast<const char*>(m_dataManager->defaultPixel()), pixelSize);
            pixels = defaultPixel.repeated(pixelsCount);
        } else {
            pixels = qUncompress(tile.data);
        }

        const QByteArray mask = tile.mask.isEmpty() ? QByteArray() : qUncompress(tile.mask);

        if (pixels.size() != tileBytes || (!tile.mask.isEmpty() && mask.size() != pixelsCount)) {
            qWarning() << "KisCollaborationTilesCommand: skipping a broken tile" << tile.col << tile.row;
            continue;
        }

        if (!tile.mask.isEmpty()) {
            // only the changed pixels are written, the others keep the changes of other users
            QByteArray currentPixels(tileBytes, 0);
            m_dataManager->readBytes(reinterpret_cast<quint8*>(currentPixels.data()),
                                     tileRect.x(), tileRect.y(), tileRect.width(), tileRect.height());

            for (int i = 0; i < pixelsCount; i++) {
                if (mask[i]) {
                    memcpy(currentPixels.data() + i * pixelSize, pixels.constData() + i * pixelSize, pixelSize);
                }
            }

            pixels = currentPixels;
        }

        m_dataManager->writeBytes(reinterpret_cast<const quint8*>(pixels.constData()),
                                  tileRect.x(), tileRect.y(),
                                  tileRect.width(), tileRect.height());

        m_dirtyRect |= tileRect;
    }
}

void KisCollaborationTilesCommand::setOffset(const QPoint &offset)
{
    const QPoint currentOffset = m_device->framesInterface()->frameOffset(m_frameId);
    if (currentOffset == offset) return;

    m_device->framesInterface()->setFrameOffset(m_frameId, offset);
    m_updateWholeDevice = true;
}

void KisCollaborationTilesCommand::notifyChanged()
{
    KisPixelSelectionSP pixelSelection = dynamic_cast<KisPixelSelection*>(m_device.data());
    if (pixelSelection) {
        pixelSelection->invalidateOutlineCache();
        KisSelectionSP selection = pixelSelection->parentSelection();
        if (selection) {
            selection->notifySelectionChanged();
        }
    }

    const bool isCurrentFrame =
        m_frameId < 0 || m_frameId == m_device->framesInterface()->currentFrameId();

    if (isCurrentFrame) {
        if (m_updateWholeDevice) {
            m_device->setDirty();
        } else {
            m_device->setDirty(m_dirtyRect.translated(m_device->offset()));
        }
    } else {
        m_device->framesInterface()->invalidateFrameCache(m_frameId);

        KisRasterKeyframeChannel *channel = m_device->keyframeChannel();
        KisImageSP image = m_node->image();
        if (channel && image) {
            Q_FOREACH (int time, channel->timesForFrameID(m_frameId)) {
                m_node->invalidateFrames(channel->affectedFrames(time), image->bounds());
            }
        }
    }
}
