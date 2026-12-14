/*
 *  SPDX-FileCopyrightText: 2026 Krita Developers
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#ifndef KISCOLLABORATIONNODEPROPERTIESCOMMAND_H
#define KISCOLLABORATIONNODEPROPERTIESCOMMAND_H

#include <QScopedPointer>
#include <QVariantMap>

#include <kundo2command.h>
#include <kis_types.h>

/**
 * Sets the properties of a node received from another peer.
 * The keys are the ones of KisCollaborationUtils::nodeProperties().
 */
class KisCollaborationNodePropertiesCommand : public KUndo2Command
{
public:
    KisCollaborationNodePropertiesCommand(KisNodeSP node,
                                          const QVariantMap &properties,
                                          KUndo2Command *parent = nullptr);
    ~KisCollaborationNodePropertiesCommand() override;

    void redo() override;
    void undo() override;

private:
    void setProperties(const QVariantMap &properties);

private:
    KisNodeSP m_node;
    QVariantMap m_newProperties;
    QVariantMap m_oldProperties;
    QScopedPointer<KUndo2Command> m_sectionPropertiesCommand;
};

#endif // KISCOLLABORATIONNODEPROPERTIESCOMMAND_H
