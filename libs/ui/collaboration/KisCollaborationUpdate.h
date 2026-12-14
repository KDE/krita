/*
 *  SPDX-FileCopyrightText: 2026 Krita Developers
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#ifndef KISCOLLABORATIONUPDATE_H
#define KISCOLLABORATIONUPDATE_H

#include <QByteArray>
#include <QPoint>
#include <QString>
#include <QUuid>
#include <QVariantMap>
#include <QVector>

#include <kritaui_export.h>

/**
 * KisCollaborationUpdate describes the state of the parts of a document
 * that have changed since the last update. It never describes operations,
 * only resulting values, so applying an update twice is harmless and the
 * last update to touch a value always wins.
 *
 * Nodes are identified by their uuid. A null uuid means the root node.
 */
struct KRITAUI_EXPORT KisCollaborationUpdate
{
    /**
     * Position of a node in the layer stack: the node is a child of
     * \p parent and is placed right above its sibling \p above. A null
     * \p above means the bottom of the parent.
     */
    struct NodePlacement {
        QUuid uuid;
        QUuid parent;
        QUuid above;
    };

    /**
     * Changed simple properties of a node, see KisCollaborationUtils::nodeProperties()
     */
    struct NodeProperties {
        QUuid uuid;
        QVariantMap properties;
    };

    /**
     * The full content of a node (without its children) serialized into
     * a .kra file. It is used for new nodes and for the changes that cannot
     * be expressed with properties and tiles, e.g. vector shapes or filter
     * configurations.
     */
    struct NodeContent {
        QUuid uuid;
        QByteArray data;
    };

    struct Tile {
        qint32 col {0};
        qint32 row {0};
        /// qCompress()'ed pixels of the tile, empty if the tile has only default pixels
        QByteArray data;
        /**
         * qCompress()'ed byte per pixel, non-zero for the changed pixels: only
         * they should be written. Empty if all the pixels have changed.
         */
        QByteArray mask;
    };

    /**
     * Changed tiles of the paint device of a node. For animated devices
     * every frame is sent separately and is identified by the time of its
     * first keyframe; \p frameTime is -1 for devices without animation.
     */
    struct DeviceTiles {
        QUuid uuid;
        qint32 frameTime {-1};
        QPoint offset;
        QByteArray defaultPixel;
        QVector<Tile> tiles;
    };

    /// The name of the action that produced the update, shown in the undo history
    QString actionName;

    QVariantMap imageProperties;

    QVector<NodeContent> nodeContents;

    /**
     * When structureIsSnapshot is true, nodePlacements list all the nodes
     * of the document in the depth-first order. Otherwise they list only
     * the nodes that were added or moved, and removedNodes lists the nodes
     * that were removed.
     */
    bool hasStructure {false};
    bool structureIsSnapshot {false};
    QVector<NodePlacement> nodePlacements;
    QVector<QUuid> removedNodes;

    QVector<NodeProperties> nodeProperties;

    QVector<DeviceTiles> devices;

    bool isEmpty() const;

    QByteArray serialize() const;
    static bool deserialize(const QByteArray &data, KisCollaborationUpdate *update);
};

#endif // KISCOLLABORATIONUPDATE_H
