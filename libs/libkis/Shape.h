/*
 *  SPDX-FileCopyrightText: 2017 Wolthera van Hövell tot Westerflier <griffinvalley@gmail.com>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */
#ifndef LIBKIS_SHAPE_H
#define LIBKIS_SHAPE_H

#include <QObject>
#include <KoShape.h>

#include "kritalibkis_export.h"
#include "libkis.h"
#include <kis_types.h>

/*!
 * \class Shape
 * \inmodule KritaLibKIS
 * \brief The Shape class provides a vector shape.
 *
 * Some example code to parse through interesting information in a given vector layer with shapes.
 * \code [Python]
 * doc = Application.activeDocument()
 * root = doc.rootNode()
 *
 * for layer in root.childNodes():
 *     print(f"{layer.type()} {layer.name()}")
 *     if (layer.type() == "vectorlayer"):
 *         for shape in layer.shapes():
 *             print(shape.name())
 *             print(shape.toSvg())
 * \endcode
 */
class KRITALIBKIS_EXPORT Shape : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY(Shape)

public:
    explicit Shape(KoShape *shape, QObject *parent = 0);
    ~Shape();

    bool operator==(const Shape &other) const;
    bool operator!=(const Shape &other) const;

public Q_SLOTS:

    /*!
     * Returns the name of this shape.
     */
    QString name() const;

    /*!
     * Sets the name of this shape to \a name.
     */
    void setName(const QString &name);

    /*!
     * Returns the type of shape.
     * \list
     * \li \c{ImageShape}
     * \li \c{EllipseShape}
     * \li \c{RectangleShape}
     * \li \c{SpiralShape}
     * \li \c{StarShape}
     * \endlist
     */
    virtual QString type() const;

    /*!
     * Returns the z-index of the shape.
     */
    int zIndex() const;

    /*!
     * Sets the z-index of the shape to \a zindex.
     */
    void setZIndex(int zindex);

    /*!
     * Returns whether the shape is user selectable.
     */
    bool selectable() const;

    /*!
     * Sets whether the shape should be user selectable to \a selectable.
     */
    void setSelectable(bool selectable);

    /*!
     * Returns whether the shape is protected from the user changing the shape geometry.
     */
    bool geometryProtected() const;

    /*!
     * Sets whether the shape should be protected
     * from the user changing the shape geometry to \a protect.
     */
    void setGeometryProtected(bool protect);

    /*!
     * Returns whether the shape is visible.
     */
    bool visible() const;

    /*!
     * Sets whether the shape should be visible to \a visible.
     */
    void setVisible(bool visible);

    /*!
     * Returns the bounding box of the shape in points.
     */
    QRectF boundingBox() const;

    /*!
     * Returns the position of the shape in points.
     */
    QPointF position() const;

    /*!
     * Set the position of the shape to \a point in points.
     */
    void setPosition(QPointF point);

    /*!
     * Returns the 2D transformation matrix of the shape.
     */
    QTransform transformation() const;

    /*!
     * Sets the 2D transformation matrix of the shape to \a matrix.
     */
    void setTransformation(QTransform matrix);

    /*!
     * Returns the 2D transformation matrix of the shape
     * including all grandparent transforms.
     */
    QTransform absoluteTransformation() const;

    /*!
     * Deletes the shape, and
     * returns whether the shape was removed successfully.
     */
    bool remove();

    /*!
     * Queues the shape update.
     */
    void update();

    /*!
     * Queues the shape update in the rectangle \a box.
     */
    void updateAbsolute(QRectF box);

    /*!
     * Returns the shape converted to a SVG string, without including style definitions.
     * Style data will be prepended if \a prependStyles is true.
     * Text will be stripped if \a stripTextMode is true.
     */
    QString toSvg(bool prependStyles = false, bool stripTextMode = true);

    /*!
     * Selects the shape.
     */
    void select();

    /*!
     * Deselects the shape.
     */
    void deselect();

    /*!
     * Returns whether the shape is selected.
     */
    bool isSelected();

    /*!
     * Returns the parent GroupShape of this shape as a Shape,
     * or \c None if this shape has no parent shape.
     */
    Shape* parentShape() const;

private:
    friend class GroupShape;
    friend class VectorLayer;

    struct Private;
    Private *const d;

    KoShape *shape();
};

#endif // LIBKIS_SHAPE_H
