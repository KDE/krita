/*
 *  SPDX-FileCopyrightText: 2017 Wolthera van Hövell tot Westerflier <griffinvalley@gmail.com>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */
#ifndef LIBKIS_TRANSFORMMASK_H
#define LIBKIS_TRANSFORMMASK_H

#include <QObject>
#include "Node.h"

#include <kis_types.h>

#include "kritalibkis_export.h"
#include "libkis.h"

/*!
 * \class TransformMask
 * \inmodule KritaLibKIS
 * \brief The TransformMask class provides a mask Node that stores a transformation.
 * \sa Document::createTransformMask
 */
class KRITALIBKIS_EXPORT TransformMask : public Node
{
    Q_OBJECT
    Q_DISABLE_COPY(TransformMask)

public:
    explicit TransformMask(KisImageSP image, QString name, QObject *parent = 0);
    explicit TransformMask(KisImageSP image, KisTransformMaskSP mask, QObject *parent = 0);
    ~TransformMask() override;
public Q_SLOTS:

    /*!
     * Returns "transformmask", this node's type.
     */
    virtual QString type() const override;

    /*!
     * Returns the tranformation.
     */
    QTransform finalAffineTransform() const;

    /*!
     * Returns a string containing the XML formatted transform parameters.
     * \sa fromXML
     */
    QString toXML() const;

    /*!
     * Sets this transform mask's transform from the XML formatted data \a xml.
     * Returns whether it was successful.
     * The XML must have a valid id:
     * \list
     * \li dumbparams - placeholder for static transform masks
     * \li tooltransformparams - static transform mask
     * \li animatedtransformparams - animated transform mask
     * \endlist
     * \code [XML]
     * <!DOCTYPE transform_params>
     * <transform_params>
     *   <main id="tooltransformparams"/>
     *   <data mode="0">
     *    <free_transform>
     *     <transformedCenter type="pointf" x="12.3102137276208" y="11.0727768562035"/>
     *     <originalCenter type="pointf" x="20" y="20"/>
     *     <rotationCenterOffset type="pointf" x="0" y="0"/>
     *     <transformAroundRotationCenter value="0" type="value"/>
     *     <aX value="0" type="value"/>
     *     <aY value="0" type="value"/>
     *     <aZ value="0" type="value"/>
     *     <cameraPos z="1024" type="vector3d" x="0" y="0"/>
     *     <scaleX value="1" type="value"/>
     *     <scaleY value="1" type="value"/>
     *     <shearX value="0" type="value"/>
     *     <shearY value="0" type="value"/>
     *     <keepAspectRatio value="0" type="value"/>
     *     <flattenedPerspectiveTransform m23="0" m31="0" m32="0" type="transform" m33="1" m12="0" m13="0" m22="1" m11="1" m21="0"/>
     *     <filterId value="Bicubic" type="value"/>
     *    </free_transform>
     *   </data>
     * </transform_params>
     * \endcode
     * \sa toXML
     */
    bool fromXML(const QString &xml);

};

#endif // LIBKIS_TRANSFORMMASK_H

