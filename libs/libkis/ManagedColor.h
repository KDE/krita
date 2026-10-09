/*
 * SPDX-FileCopyrightText: 2017 Boudewijn Rempt <boud@valdyas.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#ifndef MANAGEDCOLOR_H
#define MANAGEDCOLOR_H

#include <QObject>
#include <QVector>
#include <QScopedPointer>

#include "kritalibkis_export.h"
#include "libkis.h"

class KoColor;

/*!
 * \class ManagedColor
 * \inmodule KritaLibKIS
 * \brief The ManagedColor class provides a color-managed color.
 * 
 * A managed color is a color of which we know the model(RGB, LAB, CMYK, etc), the bitdepth and
 * the specific properties of its colorspace, such as the whitepoint, chromaticities, trc, etc, as represented
 * by the color profile.
 *
 * Krita has two color management systems. LCMS (Little CMS) and OCIO (OpenColorIO).
 * LCMS is the one handling the ICC profile stuff, and the major one handling that ManagedColor deals with.
 * OCIO support is only in the display of the colors. ManagedColor has some support for it in colorForCanvas().
 *
 * All colors in Krita are color managed. QColors are understood as RGB-type colors in the sRGB space.
 *
 * We recommend you make a color like this:
 *
 * \code [Python]
 * colorYellow = ManagedColor("RGBA", "U8", "")
 * yellowComponents: list[float] = colorYellow.components()
 * yellowComponents[0] = 1.0
 * yellowComponents[1] = 1.0
 * yellowComponents[2] = 0
 * yellowComponents[3] = 1.0
 *
 * colorYellow.setComponents(yellowComponents)
 * yellow: QColor = colorYellow.colorForCanvas(canvas)
 * \endcode
 */
class KRITALIBKIS_EXPORT ManagedColor : public QObject
{
    Q_OBJECT
public:
    /*!
     * Creates a ManagedColor that is black and transparent, with parent \a parent.
     */
    explicit ManagedColor(QObject *parent = 0);
    /*!
     * Creates a managed color with \a colorModel, \a colorDepth, \a colorProfile, and \a parent.
     * \sa setColorSpace()
     */
    ManagedColor(const QString &colorModel, const QString &colorDepth, const QString &colorProfile, QObject *parent = 0);
    ManagedColor(KoColor color, QObject *parent = 0);
    ~ManagedColor() override;

    bool operator==(const ManagedColor &other) const;

    /*!
     * Returns this color as it would be managed by the Canvas \a canvas's
     * active OCIO configuration.
     * \sa fromQColor
     */
    QColor colorForCanvas(Canvas *canvas) const;

    /*!
     * Returns a ManagedColor from the QColor \a qcolor using the Canvas \a canvas's
     * color management. This approximately reverses colorForCanvas.
     * \sa colorForCanvas
     */
    static ManagedColor *fromQColor(const QColor &qcolor, Canvas *canvas = 0);

    /*!
     * Returns a string describing the color depth of this ManagedColor,
     * which is the size of each channel.
     * \sa Krita::colorDepths
     */
    QString colorDepth() const;

    /*!
     * Returns a string describing the color model of this ManagedColor,
     * which is the list of color channels.
     * \sa Krita::colorModels
     */
    QString colorModel() const;

    /*!
     * Returns the name of this ManagedColor's color profile.
     */
    QString colorProfile() const;

    /*!
     * Sets the color profile of this ManagedCollor to \a colorProfile,
     * which must be registered with Krita and compatible with
     * this ManagedColor's color model and depth.
     * Returns whether the color profile was assigned successfully.
     * \sa Krita::profiles, colorModel, colorDepth, setColorSpace
     */
    bool setColorProfile(const QString &colorProfile);

    /*!
     * Converts the ManagedColor to the colorspace given by \a colorModel, \a colorDepth, and \a colorProfile.
     * The conversion is done with Perceptual as intent, High Quality and No LCMS Optimizations as flags
     * and no blackpoint compensation.
     * Returns \c False if setting the colorspace failed.
     * \sa colorModel, colorDepth, colorProfile
     */
    bool setColorSpace(const QString &colorModel, const QString &colorDepth, const QString &colorProfile);

    /*!
     * Returns the channel components of this color, normalized to values between 0 and 1.
     */
    QVector<float> components() const;

    /*!
     * Returns the channel components of this color, normalized to values between 0 and 1,
     * and ordered in the user-visible display order.
     */
    QVector<float> componentsOrdered() const;

    /*!
     * Sets the channel components to \a values.
     * For integer colorspaces, the values should be between 0 and 1,
     * but for floating point colorspaces, 2.4 or 103.5 are still meaningful (if bright) values.
     */
    void setComponents(const QVector<float> &values);

    /*!
     * Returns this color serialized to an XML string
     * following Create's swatch color specification available
     * at https://web.archive.org/web/20110826002520/http://create.freedesktop.org/wiki/Swatches_-_color_file_format/Draft
     * \sa fromXML
     */
    QString toXML() const;

    /*!
     * Deserializes the color from the XML string \a xml
     * following Create's swatch color specification available
     * at https://web.archive.org/web/20110826002520/http://create.freedesktop.org/wiki/Swatches_-_color_file_format/Draft
     * \sa toXML
     */
    void fromXML(const QString &xml);

    /*!
     * Returns a string which can be used to display this color's channel names
     * and their values to the user.
     */
    QString toQString();


private:

    friend class View;
    friend class PaletteView;
    friend class Swatch;
    friend class ColorizeMask;

    KoColor color() const;

    struct Private;
    const QScopedPointer<Private> d;

};

#endif // MANAGEDCOLOR_H
