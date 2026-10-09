/*
 *  SPDX-FileCopyrightText: 2017 Wolthera van Hövell tot Westerflier <griffinvalley@gmail.com>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */

#ifndef LIBKIS_PALETTE_H
#define LIBKIS_PALETTE_H

#include <QObject>

#include "kritalibkis_export.h"
#include "libkis.h"
#include "Resource.h"
#include "KoColorSet.h"
#include <Swatch.h>

class ManagedColor;


/*!
 * \class Palette
 * \inmodule KritaLibKIS
 * \brief The Palette class is a Resource for storing colors.
 *
 * Palettes may store a single grid of colors or be organized into groups.
 *
 * An example for printing all the palettes and the entries:
 *
 * \code [Python]
 * resources = Application.resources("palette")
 *
 * for (key, value) in resources.items():
 *     print(key)
 *     palette = Palette(value)
 *     for i in range(palette.numberOfEntries()):
 *     entry = palette.colorSetEntryByIndex(i)
 *     print(i, entry.name(), entry.id(), entry.spotColor())
 * \endcode
 */
class KRITALIBKIS_EXPORT Palette : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY(Palette)

public:
    /*!
     * Creates a new Palette from \a resource, with \a parent as its parent.
     */
    explicit Palette(Resource *resource, QObject *parent = 0);
    ~Palette() override;

    bool operator==(const Palette &other) const;
    bool operator!=(const Palette &other) const;

public Q_SLOTS:

    /*!
     * Returns the number of filled color swatches in this palette.
     * \note Exactly the same as colorsCountTotal.
     */
    int numberOfEntries() const;

    /*!
     * Returns the number of columns in this palette's grid.
     */
    int columnCount();

    /*!
     * Sets the number of columns in this palette's grid to \a columns.
     */
    void setColumnCount(int columns);

    /*!
     * Returns the number of rows in this palette's grid.
     * If the palette has groups, the number of rows is the sum of the groups' row counts.
     * Otherwise, it's the number of entries divided by the number of columns, rounded up.
     */
    int rowCount();

    /*!
     * Returns the number of rows in the group named \a name.
     */
    int rowCountGroup(QString name);

    /*!
     * Sets the number of rows in the group named \a name to \a rows.
     */
    void setRowCountGroup(int rows, QString name);

    /*!
     * Returns this palette's comment string.
     */
    QString comment();

    /*!
     * Sets this palette's comment string to \a comment.
     */
    void setComment(QString comment);

    /*!
     * Returns a list of this palette's groups' names.
     */
    QStringList groupNames() const;

    /*!
     * Adds a new group named \a name to this palette.
     */
    void addGroup(QString name);

    /*!
     * Removes the group named \a name from this palette.
     * If \a keepColors is true, the colors inside the named group
     * will be moved into the default group rather than being deleted.
     */
    void removeGroup(QString name, bool keepColors = true);

    /*!
     * Returns the number of filled color swatches in this palette.
     * \note Exactly the same as numberOfEntries.
     */
    int colorsCountTotal();

    /*!
     * Returns the number of filled color swatches in the group named \a name.
     * If \a name is empty, uses the default group.
     */
     int colorsCountGroup(QString name);

    /*!
     * Returns the total number of slots for swatches in this palette,
     * including any unfilled slots.
     */
    int slotCount();

    /*!
     * Returns the total number of slots for swatches in the group named \a name,
     * including any unfilled slots.
     * If \a name is empty, uses the default group.
     */
    int slotCountGroup(QString name);

    /*!
     * \deprecated use entryByIndex instead
     * Returns the Swatch at the global index \a index.
     */
    Q_DECL_DEPRECATED Swatch *colorSetEntryByIndex(int index);

    /*!
     * Returns the Swatch at the global index \a index.
     */
    Swatch *entryByIndex(int index);

    /*!
     * \deprecated use entryByIndexFromGroup instead
     * Returns the Swatch at the index \a index in the group named \a groupName.
     */
    Q_DECL_DEPRECATED Swatch *colorSetEntryFromGroup(int index, const QString &groupName);

    /*!
     * Returns the Swatch at the index \a index in the group named \a groupName.
     */
    Swatch *entryByIndexFromGroup(int index, const QString &groupName);

    /*!
     * Appends the Swatch \a entry to the group named \a groupName.
     */
    void addEntry(Swatch entry, QString groupName = QString());

    /*!
     * Removes the swatch at global index \a index in this palette.
     */
     void removeEntry(int index);

    /*!
     * Removes the swatch at the index \a index in the group named \a groupName.
     */
    void removeEntryFromGroup(int index, const QString &groupName);

    /*!
     * \deprecated use renameGroup() instead
     * Renames the group named \a oldGroupName to \a newGroupName.
     */
    Q_DECL_DEPRECATED void changeGroupName(QString oldGroupName, QString newGroupName);

    /*!
     * Renames the group named \a oldGroupName to \a newGroupName.
     */
    void renameGroup(QString oldGroupName, QString newGroupName);

    /*!
     * Moves the group named \a groupName to the position
     * before the group named \a groupNameInsertBefore.
     */
    void moveGroup(const QString &groupName, const QString &groupNameInsertBefore = QString());

    /*!
     * Saves the palette.
     * \warning This method does nothing, because it is unimplemented!
     *
     * Returns \c False.
     */
    bool save();

private:
    friend class PaletteView;
    struct Private;
    Private *const d;

    /*!
     * Returns a KoColorSet object back.
     */
    KoColorSetSP colorSet();

};

#endif // LIBKIS_PALETTE_H
