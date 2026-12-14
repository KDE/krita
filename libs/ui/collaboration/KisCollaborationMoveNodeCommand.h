/*
 *  SPDX-FileCopyrightText: 2026 Krita Developers
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#ifndef KISCOLLABORATIONMOVENODECOMMAND_H
#define KISCOLLABORATIONMOVENODECOMMAND_H

#include <commands/kis_image_command.h>
#include <kis_types.h>

/**
 * Moves a node like KisImageLayerMoveCommand, but does not activate it:
 * the layer selected by the local user should not follow the moves made
 * by the other users.
 */
class KisCollaborationMoveNodeCommand : public KisImageCommand
{
public:
    /**
     * @param newAbove the node that will be right below the moved node,
     *                 null to move the node to the bottom of \p newParent
     */
    KisCollaborationMoveNodeCommand(KisImageWSP image, KisNodeSP node, KisNodeSP newParent, KisNodeSP newAbove);

    void redo() override;
    void undo() override;

private:
    void moveNode(KisNodeSP parent, KisNodeSP above, KisNodeSP oldParent);

private:
    KisNodeSP m_node;
    KisNodeSP m_prevParent;
    KisNodeSP m_prevAbove;
    KisNodeSP m_newParent;
    KisNodeSP m_newAbove;
};

#endif // KISCOLLABORATIONMOVENODECOMMAND_H
