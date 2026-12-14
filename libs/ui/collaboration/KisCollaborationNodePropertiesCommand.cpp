/*
 *  SPDX-FileCopyrightText: 2026 Krita Developers
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "KisCollaborationNodePropertiesCommand.h"

#include <kis_node.h>
#include <kis_selection_mask.h>
#include <kis_abstract_projection_plane.h>
#include <commands/kis_node_property_list_command.h>

#include "KisCollaborationUtils.h"

KisCollaborationNodePropertiesCommand::KisCollaborationNodePropertiesCommand(KisNodeSP node,
                                                                             const QVariantMap &properties,
                                                                             KUndo2Command *parent)
    : KUndo2Command(parent)
    , m_node(node)
{
    const QVariantMap currentProperties = KisCollaborationUtils::nodeProperties(node);

    for (auto it = properties.constBegin(); it != properties.constEnd(); ++it) {
        if (!currentProperties.contains(it.key()) || currentProperties[it.key()] == it.value()) continue;

        m_newProperties.insert(it.key(), it.value());
        m_oldProperties.insert(it.key(), currentProperties[it.key()]);
    }

    const KisBaseNode::PropertyList sectionProperties =
        KisCollaborationUtils::sectionPropertiesWith(node, m_newProperties);

    if (sectionProperties != node->sectionModelProperties()) {
        m_sectionPropertiesCommand.reset(new KisNodePropertyListCommand(node, sectionProperties));
    }
}

KisCollaborationNodePropertiesCommand::~KisCollaborationNodePropertiesCommand()
{
}

void KisCollaborationNodePropertiesCommand::redo()
{
    setProperties(m_newProperties);

    if (m_sectionPropertiesCommand) {
        m_sectionPropertiesCommand->redo();
    }
}

void KisCollaborationNodePropertiesCommand::undo()
{
    if (m_sectionPropertiesCommand) {
        m_sectionPropertiesCommand->undo();
    }

    setProperties(m_oldProperties);
}

void KisCollaborationNodePropertiesCommand::setProperties(const QVariantMap &properties)
{
    if (properties.isEmpty()) return;

    const QRect oldBounds = m_node->projectionPlane()->tightUserVisibleBounds();

    KisCollaborationUtils::setNodeProperties(m_node, properties);

    if (properties.contains("x") || properties.contains("y")) {
        KisSelectionMask *mask = qobject_cast<KisSelectionMask*>(m_node.data());
        if (mask) {
            mask->notifySelectionChangedCompressed();
        }
    }

    const QStringList visualProperties = {"opacity", "compositeOp", "x", "y", "channelFlags"};
    Q_FOREACH (const QString &key, visualProperties) {
        if (properties.contains(key)) {
            m_node->setDirty(oldBounds | m_node->projectionPlane()->tightUserVisibleBounds());
            break;
        }
    }
}
