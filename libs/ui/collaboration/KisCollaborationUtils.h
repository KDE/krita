/*
 *  SPDX-FileCopyrightText: 2026 Krita Developers
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#ifndef KISCOLLABORATIONUTILS_H
#define KISCOLLABORATIONUTILS_H

#include <QByteArray>
#include <QMap>
#include <QVariantMap>

#include <kis_types.h>
#include <kis_base_node.h>
#include <kritaui_export.h>

class KoShapeControllerBase;
class KisDocument;

/**
 * Helpers that describe the parts of a node that are synchronized
 * by KisCollaborationSynchronizer.
 */
namespace KisCollaborationUtils
{

/**
 * @return true if \p node is shared with the other peers. Fake nodes,
 * temporary nodes and the global selection are local to every peer.
 */
KRITAUI_EXPORT bool isSynchronizedNode(KisNodeSP node);

/**
 * @return all synchronized nodes of the image in the depth-first order,
 * children are listed from the bottom to the top. The root is not listed.
 */
KRITAUI_EXPORT KisNodeList synchronizedNodes(KisNodeSP root);

/**
 * @return the closest synchronized sibling below \p node or null if
 * there is none.
 */
KRITAUI_EXPORT KisNodeSP synchronizedSiblingBelow(KisNodeSP node);

/**
 * The simple properties of a node: name, opacity, blending mode,
 * visibility, locks and so on.
 */
KRITAUI_EXPORT QVariantMap nodeProperties(KisNodeSP node);

/**
 * Sets the properties of \p node listed in \p properties. The keys
 * are the ones returned by nodeProperties(). The properties shown in
 * the layers docker (visibility, locks...) are not set here, they are
 * applied with sectionPropertiesWith().
 */
KRITAUI_EXPORT void setNodeProperties(KisNodeSP node, const QVariantMap &properties);

/**
 * @return the list of the layers docker properties of \p node with
 * the values from \p properties
 */
KRITAUI_EXPORT KisBaseNode::PropertyList sectionPropertiesWith(KisNodeSP node, const QVariantMap &properties);

/**
 * A description of everything in the node that is neither a simple
 * property nor pixels of its paint device: the type of the node, its
 * color space, animation channels, filter configurations, vector shapes,
 * layer style and so on. If the fingerprint of a node changes, the node
 * is sent as a whole.
 */
KRITAUI_EXPORT QByteArray nodeFingerprint(KisNodeSP node);

/**
 * @return the paint device whose pixels are synchronized tile by tile,
 * or null if the node is always sent as a whole.
 */
KRITAUI_EXPORT KisPaintDeviceSP synchronizedDevice(KisNodeSP node);

/**
 * @return the frames of \p device: the time of the first keyframe of
 * every frame mapped to the id of the frame. A device without animation
 * has a single frame with time -1 and id -1.
 */
KRITAUI_EXPORT QMap<int, int> deviceFrames(KisPaintDeviceSP device);

/**
 * Loads a .kra file from \p data into \p document
 */
KRITAUI_EXPORT bool loadDocument(KisDocument *document, const QByteArray &data);

/**
 * Saves \p node without its children into a .kra file in memory.
 *
 * @param workDocument a temporary document to do the work in. It should
 *        live as long as the session: every deleted document releases the
 *        memory pools of the tiles, which is not safe while other images
 *        are being updated.
 */
KRITAUI_EXPORT QByteArray serializeNode(KisNodeSP node, KisDocument *workDocument);

/**
 * Loads the node with \p uuid from the data written by serializeNode().
 * The returned node is not connected to any image yet.
 *
 * @param workDocument a temporary document to do the work in, see serializeNode()
 */
KRITAUI_EXPORT KisNodeSP deserializeNode(const QByteArray &data,
                                         const QUuid &uuid,
                                         KisImageSP image,
                                         KoShapeControllerBase *shapeController,
                                         KisDocument *workDocument);

}

#endif // KISCOLLABORATIONUTILS_H
