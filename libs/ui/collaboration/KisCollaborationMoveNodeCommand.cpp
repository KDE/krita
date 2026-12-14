/*
 *  SPDX-FileCopyrightText: 2026 Krita Developers
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "KisCollaborationMoveNodeCommand.h"

#include <kis_image.h>
#include <kis_node.h>

KisCollaborationMoveNodeCommand::KisCollaborationMoveNodeCommand(KisImageWSP image,
                                                                 KisNodeSP node,
                                                                 KisNodeSP newParent,
                                                                 KisNodeSP newAbove)
    : KisImageCommand(kundo2_i18n("Move Layer"), image)
    , m_node(node)
    , m_prevParent(node->parent())
    , m_prevAbove(node->prevSibling())
    , m_newParent(newParent)
    , m_newAbove(newAbove)
{
}

void KisCollaborationMoveNodeCommand::redo()
{
    moveNode(m_newParent, m_newAbove, m_prevParent);
}

void KisCollaborationMoveNodeCommand::undo()
{
    moveNode(m_prevParent, m_prevAbove, m_newParent);
}

void KisCollaborationMoveNodeCommand::moveNode(KisNodeSP parent, KisNodeSP above, KisNodeSP oldParent)
{
    KisImageSP image = m_image.toStrongRef();
    if (!image) return;

    // KisImage::moveNode() does the same, but without the flag
    image->removeNode(m_node);
    image->addNode(m_node, parent, above, KisNodeAdditionFlag::DontActivateNode);

    image->refreshGraphAsync(oldParent, KisProjectionUpdateFlag::NoFilthy);
    if (parent != oldParent) {
        m_node->setDirty(image->bounds());
    }
}
