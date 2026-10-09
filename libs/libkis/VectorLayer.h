/*
 *  SPDX-FileCopyrightText: 2017 Wolthera van Hövell tot Westerflier <griffinvalley@gmail.com>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */
#ifndef LIBKIS_VECTORLAYER_H
#define LIBKIS_VECTORLAYER_H

#include <QObject>

#include <kis_types.h>

#include "kritalibkis_export.h"
#include "libkis.h"

#include <KoShapeControllerBase.h>

#include "Node.h"
#include "Shape.h"

/*!
 * \class VectorLayer
 * \inmodule KritaLibKIS
 * \brief The VectorLayer class provides a layer Node for vector shapes.
 *
 * Vector shapes all have their coordinates in points, which
 * is a unit that represents 1/72th of an inch. Keep this in
 * mind when parsing the bounding box and position data.
 * \sa Document::createVectorLayer
 */

class KRITALIBKIS_EXPORT VectorLayer : public Node
{
    Q_OBJECT
    Q_DISABLE_COPY(VectorLayer)

public:
    explicit VectorLayer(KoShapeControllerBase* shapeController, KisImageSP image, QString name, QObject *parent = 0);
    explicit VectorLayer(KisShapeLayerSP layer, QObject *parent = 0);
    ~VectorLayer() override;
public Q_SLOTS:

    /*!
     * Returns "vectorlayer", this node's type.
     */
    virtual QString type() const override;

    /*!
     * Returns the list of top-level shapes in this vector layer.
     */
    QList<Shape *> shapes() const;

    /*!
     * Returns the shapes in this layer as an SVG string.
     */
    QString toSvg();

    /*!
     * Adds shapes to this layer from the valid SVG string \a svgData
     * and returns the list of Shapes added.
     */
    QList<Shape *> addShapesFromSvg(const QString &svgData);

    /*!
     * Returns the non-group Shape at \a position on this layer,
     * or \c None if no shape was found.
     */
    Shape* shapeAtPosition(const QPointF &position) const;

    /*!
     * Returns a list of non-group Shapes contained within,
     * and if \a containedMode is false, intersecting, the rectangle \a rect.
     * If \a omitHiddenShapes is true, non-visible shapes are excluded.
     */
    QList<Shape *> shapesInRect(const QRectF &rect, bool omitHiddenShapes = true, bool containedMode = false) const;

    /*!
     * Returns a new GroupShape as a Shape from
     * the list of top-level shapes \a shapes and named \a name,
     * or \c None if creating the GroupShape failed.
     */
    Shape* createGroupShape(const QString &name, QList<Shape *> shapes) const;

    /*!
     * Returns whether this layer has anti-aliasing active.
     */
    bool isAntialiased() const;

    /*!
     * Sets whether this layer has anti-aliasing active to \a antialiased.
     */
    void setAntialiased(const bool antialiased);
};

#endif // LIBKIS_VECTORLAYER_H

