/*
 *  SPDX-FileCopyrightText: 2026 Krita Developers
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#ifndef KISCOLLABORATIONSYNCHRONIZER_H
#define KISCOLLABORATIONSYNCHRONIZER_H

#include <QObject>
#include <QScopedPointer>

#include <kis_types.h>
#include <kritaui_export.h>

#include "KisCollaborationUpdate.h"

class KisDocument;

/**
 * KisCollaborationSynchronizer keeps a document in sync with the copies
 * of the same document owned by other users.
 *
 * It remembers the "synchronized state" of the document, i.e. the state
 * all the other users know about. captureChanges() compares the document
 * with this state and returns the difference, applyUpdate() applies the
 * difference received from another user. All the methods must be called
 * from the GUI thread while the image is locked with a barrier lock.
 *
 * Pixels are compared tile by tile. The synchronized state keeps shallow
 * copies of the paint devices that share the tile data with the original
 * devices, so an unchanged tile is recognized by its tile data being shared
 * with the copy, without comparing any pixels.
 *
 * The changes received from other users are applied with an undo command,
 * so they are shown in the undo history and can be undone as any other
 * action. Undoing them is a new change that is sent to everybody.
 *
 * Conflicts are resolved by the host: it applies the updates in the order
 * they arrive and sends them to everybody in that order. A client applies
 * its own changes immediately, so it has to ignore the changes of other
 * users that touch the same values until the host confirms its own update
 * (see addPendingUpdate()). Since the host applies the updates in the same
 * order, the last update to a value wins everywhere.
 */
class KRITAUI_EXPORT KisCollaborationSynchronizer : public QObject
{
    Q_OBJECT
public:
    explicit KisCollaborationSynchronizer(KisDocument *document, QObject *parent = nullptr);
    ~KisCollaborationSynchronizer() override;

    /**
     * Takes the current state of the document as the synchronized one
     */
    void resetSynchronizedState();

    /**
     * @return the changes made to the document since the last call, the
     *         changes become a part of the synchronized state.
     *
     * @param checkContent if true, the content that cannot be compared
     *        cheaply (vector shapes, filter configurations, animation
     *        keyframes...) is compared as well. It should be done after
     *        every new action in the undo stack.
     */
    KisCollaborationUpdate captureChanges(bool checkContent);

    /**
     * Adds a full description of the layer structure to \p update
     */
    void addStructureSnapshot(KisCollaborationUpdate *update) const;

    /**
     * Applies the changes received from another user
     */
    void applyUpdate(const KisCollaborationUpdate &update, const QString &authorName);

    /**
     * Remembers the changes of \p update sent to the host with the
     * number \p sequence as not yet confirmed by the host
     */
    void addPendingUpdate(const KisCollaborationUpdate &update, quint32 sequence);

    /**
     * The host has applied all the updates up to \p sequence
     */
    void confirmPendingUpdates(quint32 sequence);

    bool hasPendingUpdates() const;

private:
    struct Private;
    const QScopedPointer<Private> m_d;
};

#endif // KISCOLLABORATIONSYNCHRONIZER_H
