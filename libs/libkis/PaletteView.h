/*
 *  SPDX-FileCopyrightText: 2017 Wolthera van Hövell tot Westerflier <griffinvalley@gmail.com>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */

#ifndef LIBKIS_PALETTE_VIEW_H
#define LIBKIS_PALETTE_VIEW_H

#include <QObject>
#include <QScopedPointer>
#include "kritalibkis_export.h"
#include "libkis.h"
#include "Palette.h"
#include "ManagedColor.h"
#include <kis_palette_view.h>
#include <KisPaletteModel.h>

#include <Swatch.h>

class KisSwatch;

/*!
 * \class PaletteView
 * \inmodule KritaLibKIS
 * \brief The PaletteView class provides a widget for displaying Palettes.
 *
 * This class is a wrapper around KisPaletteView, which is a QTableView.
 * It is a widget that can display a Palette, allowing re-arranging,
 * editing, adding, and removing color swatch entries.
 */
class KRITALIBKIS_EXPORT PaletteView : public QWidget
{
    Q_OBJECT
public:
    PaletteView(QWidget *parent = 0);
    ~PaletteView();
public Q_SLOTS:
    /*!
     * Sets this view's palette to \a palette.
     */
    void setPalette(Palette *palette);

    /*!
     * Shows a dialog for adding a color to the palette
     * that has options for setting the name, id, and group, and adds the color if accepted.
     * The default color will be \a color.
     * Returns \c True if the dialog was accepted,
     * \c False if the dialog was rejected or if this view has no palette.
     */
    bool addEntryWithDialog(ManagedColor *color);

    /*!
     * Shows a dialog asking for a name for a new group to add to the palette,
     * and adds the group if accepted.
     * Returns \c True if the dialog was accepted,
     * \c False if the dialog was rejected or if this view has no palette.
     */
    bool addGroupWithDialog();

    /*!
     * Removes the selected entry, and if the entry is a group,
     * shows a dialog asking whether to remove the colors in the group,
     * cancelling if the dialog was rejected.
     * Returns \c True if the dialog was accepted,
     * \c False if the dialog was rejected or if this view has no palette.
     */
    bool removeSelectedEntryWithDialog();

    /*!
     * Selects in the palette the closest color to \a color.
     * It does not change the active color in the View.
     */
    void trySelectClosestColor(ManagedColor *color);

Q_SIGNALS:
    /*!
     * Emitted when the swatch \a entry is selected with left click,
     * which selects it as the foreground color.
     */
    void entrySelectedForeGround(Swatch entry);

    /*!
     * Emitted when the swatch \a entry is selected with right click,
     * which selects it as the background color.
     * \warning This signal is never emitted, it is unimplemented!
     */
    void entrySelectedBackGround(Swatch entry);

private Q_SLOTS:

    void fgSelected(QModelIndex index);

private:

    struct Private;
    const QScopedPointer<Private> d;
};

#endif // LIBKIS_PALETTE_VIEW_H
