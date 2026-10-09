/*
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef SWATCH_H
#define SWATCH_H

#include "ManagedColor.h"

#include "kritalibkis_export.h"
#include "libkis.h"

class KisSwatch;

/*!
 * \class Swatch
 * \inmodule KritaLibKIS
 * \brief The Swatch class is a color that is part of a Palette.
 *
 * A Swatch is a single color that is part of a Palette, has a name
 * and an ID, and can be a spot color.
 */
class KRITALIBKIS_EXPORT Swatch : public QObject
{
    Q_OBJECT

private:
    friend class Palette;
    friend class PaletteView;
    Swatch(const KisSwatch &kisSwatch, QObject *parent = 0);
public:
    explicit Swatch(QObject *parent = 0);
    virtual ~Swatch();
    Swatch(const Swatch &rhs, QObject *parent = 0);
    Swatch &operator=(const Swatch &rhs);

    bool operator==(const Swatch &other) const;
    bool operator!=(const Swatch &other) const;

public Q_SLOTS:
    /*!
     * Returns this swatch's name.
     */
    QString name() const;

    /*!
     * Sets this swatch's name to \a name.
     */
    void setName(const QString &name);

    /*!
     * Returns this swatch's ID.
     */
    QString id() const;
    /*!
     * Sets this swatch's ID to \a id.
     */
    void setId(const QString &id);

    /*!
     * Returns this swatch's color.
     */
    ManagedColor *color() const;
    /*!
     * Sets this swatch's color to \a color.
     */
    void setColor(ManagedColor *color);

    /*!
     * Returns whether this swatch is a spot color.
     */
    bool spotColor() const;
    /*!
     * Sets whether this swatch is a spot color to \a spotColor.
     */
    void setSpotColor(bool spotColor);

    /*!
     * Returns whether this swatch is valid.
     */
    bool isValid() const;

private:
    friend class Palette;
    KisSwatch kisSwatch() const;

    struct Private;
    Private *const d;
};

#endif // SWATCH_H
