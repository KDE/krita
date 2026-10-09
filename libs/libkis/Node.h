/*
 *  SPDX-FileCopyrightText: 2016 Boudewijn Rempt <boud@valdyas.org>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */
#ifndef LIBKIS_NODE_H
#define LIBKIS_NODE_H

#include <QObject>

#include <kis_types.h>

#include "kritalibkis_export.h"
#include "libkis.h"

#include "PaintingResources.h"
#include "StrokePoint.h"

/*!
 * \class Node
 * \inmodule KritaLibKIS
 * \brief The Node class provides a layer or mask.
 *
 * A Node is a layer or mask of an image.
 * Layers can contain masks, and GroupLayers can also contain other layers.
 *
 * You may get the node's image data with pixelData, manipulate it,
 * and replace it back with setPixelData.
 *
 * \sa Document::createNode
 */
class KRITALIBKIS_EXPORT Node : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY(Node)

public:
    static Node *createNode(KisImageSP image, KisNodeSP node, QObject *parent = 0);
    ~Node() override;
    bool operator==(const Node &other) const;
    bool operator!=(const Node &other) const;

public Q_SLOTS:

    /*!
     * Returns a clone of this node. The returned node is not associated with any image.
     */
    Node *clone() const;

    /*!
     * Returns whether a paint layer is alpha locked,
     * or \c False if this node is not a paint layer.
     */
    bool alphaLocked() const;

    /*!
     * Sets the layer's alpha locked state to \a value if the node is a paint layer.
     */
    void setAlphaLocked(bool value);

    /*!
     * Returns the ID string of this node's blending mode.
     * The blending mode IDs are defined in KoCompositeOpRegistry.h.
     */
    QString blendingMode() const;

    /*!
     * Sets this node's blending mode to the one represented by the ID \a value.
     */
    void setBlendingMode(QString value);

    /*!
     * Returns a list of Channels ordered according to the color model,
     * or an empty list if this node is a mask.
     * \sa Krita::colorModels
     */
    QList<Channel*> channels() const;

    /*!
     * Returns a list of this node's child nodes.
     * The nodes are ordered from the bottommost up. The function is not recursive.
     */
    QList<Node*> childNodes() const;

    /*!
     * Returns a list of this node's descendant nodes matching the search criteria.
     * Searches for children whose name is \a name, or if \a partialMatch is enabled
     * whose name contains a case insensitive match for \a name, unless \a name is empty.
     * Finds all descendants if \a recursive is enabled, or only direct children if it is false.
     * Returns nodes of \a type unless \a type is empty.
     * Returns nodes assigned to the color label at \a colorLabelIndex unless it is 0.
     */
    QList<Node*> findChildNodes(const QString &name = QString(), bool recursive = false, bool partialMatch = false, const QString &type = QString(), int colorLabelIndex = 0) const;

    /*!
     * Adds the node \a child to this node's list of children
     * above the node \a above.
     * Returns \c False if adding the node failed.
     */
    bool addChildNode(Node *child, Node *above);

    /*!
     * Removes the node \a child from the list of children.
     * Returns \c False if removing the node failed.
     */
    bool removeChildNode(Node *child);

    /*!
     * Replaces this node's list of child nodes with \a nodes.
     * The list is ordered bottom-up, meaning the first node
     * is the bottom-most node in the stack.
     */
    void setChildNodes(QList<Node*> nodes);

    /*!
     * Returns a string describing the color depth of this node,
     * which is the size of each channel in a pixel.
     * \sa Krita::colorDepths
     */
    QString colorDepth() const;

    /*!
     * Returns a string describing the color model of this node,
     * which is the list of color channels.
     * \sa Krita::colorModels
     */
    QString colorModel() const;

    /*!
     * Returns the name of this node's color profile.
     * \sa Krita::profiles
     */
    QString colorProfile() const;

    /*!
     * Sets the color profile of this node to \a colorProfile,
     * which must be registered with Krita and compatible with
     * this node's color model and depth; the image data is e{not} converted.
     * Returns whether the color profile was assigned successfully.
     * \sa Krita::profiles, colorModel, colorDepth, setColorSpace
     */
    bool setColorProfile(const QString &colorProfile);

    /*!
     * Converts the node to the colorspace given by \a colorModel, \a colorDepth, and \a colorProfile.
     * Returns \c False if setting the colorspace failed.
     * \sa colorModel, colorDepth, colorProfile
     */
    bool setColorSpace(const QString &colorModel, const QString &colorDepth, const QString &colorProfile);

    /*!
     * Returns \c True if the node has animation enabled.
     */
    bool animated() const;

    /*!
     * Enables animation on this node, so it can have frames.
     */
    void enableAnimation() const;

    /*!
     * Sets whether or not this node should be \a pinned to the Timeline Docker,
     * regardless of selection activity.
     */
    void setPinnedToTimeline(bool pinned) const;

    /*!
     * Returns \c true if this node is pinned to the Timeline Docker or \c False if it is not.
     */
    bool isPinnedToTimeline() const;

    /*!
     * Sets whether this node is shown collapsed in the Layers docker to \a collapsed.
     */
    void setCollapsed(bool collapsed);

    /*!
     * Returns whether this node is shown collapsed in the Layers docker.
     */
    bool collapsed() const;

    /*!
     * Returns the index of the color label associated to this node.
     * \note The color and number of available color labels are part of Krita's configuration.
     */
    int colorLabel() const;

    /*!
     * Sets this node's associated color label to the one at \a index.
     * \note The color and number of available color labels are part of Krita's configuration.
     */
    void setColorLabel(int index);

    /*!
     * Returns whether this node has the inherit alpha flag set.
     */
    bool inheritAlpha() const;

    /*!
     * Sets the Inherit Alpha flag to \a value.
     */
    void setInheritAlpha(bool value);

    /*!
     * Returns whether this Node is locked. A locked node cannot be changed.
     */
    bool locked() const;

    /*!
     * Sets this node's Locked flag to \a value.
     */
    void setLocked(bool value);

    /*!
     * Returns whether the extents of the contents of this node are empty,
     * that is, whether the node has any content.
     */
    bool hasExtents();

    /*!
     * Returns the user-visible name of this node.
     */
    QString name() const;

    /*!
     * enames this Node to \a name.
     */
    void setName(QString name);

    /*!
     * Return the opacity of this Node.
     */
    int opacity() const;

    /*!
     * Sets the opacity of this Node to \a value, which should be between 0 and 255.
     */
    void setOpacity(int value);

    /*!
     * Returns this node's parent Node, or \c None if this node is the root node.
     */
    Node* parentNode() const;

    /*!
     * Returns the type of this node, or an empty string if this node is invalid.
     *
     * Valid types are:
     * \list
     *  \li \c paintlayer
     *  \li \c grouplayer
     *  \li \c filelayer
     *  \li \c filterlayer
     *  \li \c filllayer
     *  \li \c clonelayer
     *  \li \c vectorlayer
     *  \li \c transparencymask
     *  \li \c filtermask
     *  \li \c transformmask
     *  \li \c selectionmask
     *  \li \c colorizemask
     * \endlist
     */
    virtual QString type() const;

    /*!
     * Returns the icon associated with this node.
     */
    QIcon icon() const;

    /*!
     * Returns whether this Node is visible in the layer stack.
     */
    bool visible() const;

    /*!
     * Returns whether frame number \a frameNumber of this node is a keyframe.
     */
    bool hasKeyframeAtTime(int frameNumber);

    /*!
     * Sets the visibility of this node to \a visible.
     */
    void setVisible(bool visible);

    /*!
     * Reads the rectangle given by position \a x, \a y and width \a w, height \a h
     * from the Node's paintable pixels, if those exist, 
     * and returns the pixel data as a byte array which may be empty.
     * The pixel data starts top-left, and is ordered row-first.
     * Reading outside the node's boundaries will result in transparent black pixels.
     *
     * The byte array should be interpreted according to this node's colorModel and colorDepth.
     *
     * \sa projectionPixelData, pixelDataAtTime
     */
    QByteArray pixelData(int x, int y, int w, int h) const;

    /*!
     * Returns the pixel data of the rectangle given by position \a x, \a y and width \a w, height \a h
     * from an animated node at the frame number \a time as a byte array which may be empty.
     * \sa pixelData, projectionPixelData
     */
    QByteArray pixelDataAtTime(int x, int y, int w, int h, int time) const;

    /*!
     * Reads the rectangle given by position \a x, \a y and width \a w, height \a h 
     * from the Node's projection (that is, what the node looks like after all sub-Nodes 
     * (like layers in a group or masks on a layer) have been applied,
     * and returns the pixel data as a byte array which may be empty.
     * \sa pixelData, pixelDataAtTime
     */
    QByteArray projectionPixelData(int x, int y, int w, int h) const;

    /*!
     * Writes the bytes \a data, which must have enough data for
     * (width \a w * height \a h) pixels containing data of colorDepth
     * for each channel in colorModel,
     * into the Node at position \a x, \a y, if the Node has writable pixel data.
     *
     * A paint layer's pixels will be overwritten, while
     * a FilterLayer, FillLayer, or mask will have its selection's
     * pixels overwritten. Other types of nodes cannot be written to.
     *
     * \note Calling this function on a node that cannot be written to will
     * silently do nothing.
     *
     * Returns \c False if this node is invalid or if \a data is too short.
     */
    bool setPixelData(QByteArray data, int x, int y, int w, int h);

    /*!
     * Returns the exact bounds of the node's paint device,
     * or an empty QRect if the node has no paint device or is empty.
     */
    QRect bounds() const;

    /*!
     * Moves the node to the position \a x, \a y in image coordinates.
     * \sa position()
     */
    void move(int x, int y);

    /*!
     * Returns the position of this node in image coordinates. The position is
     * always (0,0) unless the layer has been moved. For the topleft position of
     * the rectangle around the actual non-transparent pixels in the node, use bounds().
     */
    QPoint position() const;

    /*!
     * Removes this node from its parent image.
     * Returns \c False if removing the node failed.
     */
    bool remove();

    /*!
     * Returns a clone of this node. The returned node is not associated with any image.
     * Returns \c None if this node is invalid.
     */
    Node* duplicate();

    /*!
     * Exports this node to the path \a filename, whose extension determines the file type.
     * \a xRes and \a yRes are the horizontal and vertical resolution, respectively,
     * in pixels per point. There are 72 points in an inch.
     * \a exportConfiguration should be an InfoObject with the appropriate configuration
     * for the file type.
     * \a exportRect is the bounds of the node that will be saved,
     * if it is empty the exactBounds of the node's data will be used.
     * To save the node aligned to the image, set \a exportRect to \l {Document::bounds}{Document.bounds}.
     * Returns whether saving succeeded.
     * \sa Document::exportImage
     */
    bool save(const QString &filename, double xRes, double yRes, const InfoObject &exportConfiguration, const QRect &exportRect = QRect());

    /*!
     * Merges this node with the first visible node underneath it in the layer stack
     * and returns the merged node.
     * This will drop all per-layer metadata.
     */
    Node *mergeDown();

    /*!
     * Scales this node from the origin point \a origin to \a width and \a height
     * using the \l {Krita::filterStrategies}{filter strategy} \a strategy.
     */
    void scaleNode(QPointF origin, int width, int height, QString strategy);

    /*!
     * Rotates this node by \a radians.
     */
    void rotateNode(double radians);

    /*!
     * Crops this node to the rectangle described by \a x, \a y and
     * width \a w and height \a h.
     */
    void cropNode(int x, int y, int w, int h);

    /*!
     * Shears this node by \a angleX and \a angleY degrees.
     */
    void shearNode(double angleX, double angleY);

    /*!
     * Returns a thumbnail of width \a w and height \a h
     * representing this node's contents.
     * If this node cannot generate a thumbnail, a transparent image
     * of the requested size is returned.
     * Returns a null QImage if the requested size is too big.
     */
    QImage thumbnail(int w, int h);

    /*!
     * Returns this node's layer style in ASL format.
     */
    QString layerStyleToAsl();

    /*!
     * Sets this node's layer style from the string \a aslContent
     * containing the layer style in ASL format.
     * Returns \c False if setting the layer style failed.
     */
    bool setLayerStyleFromAsl(const QString &aslContent);

    /*!
     * Returns the index of this node inside its parent.
     */
    int index() const;

    /*!
     * Returns the unique ID of this node.
     */
    QUuid uniqueId() const;

    /*!
     * Paints a line on this node with the current brush preset
     * from the starting point \a pointOne with pressure \a pressureOne 
     * to \a pointTwo with pressure \a pressureTwo.
     * \a strokeStyle is the appearance of the outline, represented by a string from PaintingResources::StrokeStyle.
     * If \a strokeStyle is None, uses Foreground Color instead,
     * since the line would be invisible otherwise.
     * \sa paintPolylineStroke, paintPath
     */
    void paintLine(const QPointF pointOne,
                   const QPointF pointTwo,
                   double pressureOne = 1.0,
                   double pressureTwo = 1.0,
                   const QString strokeStyle = PaintingResources::defaultStrokeStyle);

    /*!
     * Paints one continuous brush stroke with complete input
     * information for every point in \a points. 
     * \a strokeStyle is the appearance of the outline, represented by a string from PaintingResources::StrokeStyle.
     * Uses the current brush preset.
     *
     * The stroke is submitted as one undoable freehand stroke, so brush
     * spacing, randomness, and distance-based sensors are continuous across
     * all segments. A single point paints one dab.
     * \sa paintLine, paintPath
     */
    void paintPolylineStroke(const QList<StrokePoint> &points,
                     const QString strokeStyle = PaintingResources::defaultStrokeStyle);

    /*!
     * Paints the rectangle \a rect on this node using the current brush preset.
     * \a strokeStyle is the appearance of the outline, represented by a string from PaintingResources::StrokeStyle.
     * \a fillStyle is the appearance of the fill, represented by a string from PaintingResources::FillStyle.
     * \sa paintPolygon, paintEllipse
     */
    void paintRectangle(const QRectF &rect,
                        const QString strokeStyle = PaintingResources::defaultStrokeStyle,
                        const QString fillStyle = PaintingResources::defaultFillStyle);

    /*!
     * Paints the polygon desribed by \a points on this node using the current brush preset.
     * \a strokeStyle is the appearance of the outline, represented by a string from PaintingResources::StrokeStyle.
     * \a fillStyle is the appearance of the fill, represented by a string from PaintingResources::FillStyle.
     * \sa paintRectangle, paintEllipse
     */
    void paintPolygon(const QList<QPointF> points,
                      const QString strokeStyle = PaintingResources::defaultStrokeStyle,
                      const QString fillStyle = PaintingResources::defaultFillStyle);

    /*!
     * Paints the ellipse described by \a rect on this node using the current brush preset.
     * \a strokeStyle is the appearance of the outline, represented by a string from PaintingResources::StrokeStyle.
     * \a fillStyle is the appearance of the fill, represented by a string from PaintingResources::FillStyle.
     * \sa paintRectangle, paintPolygon
     */
    void paintEllipse(const QRectF &rect,
                      const QString strokeStyle = PaintingResources::defaultStrokeStyle,
                      const QString fillStyle = PaintingResources::defaultFillStyle);

    /*!
     * Paints the custom path \a path on the canvas using the current brush preset.
     * \a strokeStyle is the appearance of the outline, represented by a string from PaintingResources::StrokeStyle.
     * \a fillStyle is the appearance of the fill, represented by a string from PaintingResources::FillStyle.
     * \sa paintLine, paintPolylineStroke
     */
    void paintPath(const QPainterPath &path,
                   const QString strokeStyle = PaintingResources::defaultStrokeStyle,
                   const QString fillStyle = PaintingResources::defaultFillStyle);

    /*!
     * Returns a string describing whether this node can be painted on
     * by the current brush preset.
     * One of the following:
     * \list
     * \li \c{VECTOR} - This node is vector-based.
     * \li \c{CLONE} - This node is a Clone Layer.
     * \li \c{PAINT} - This node is paintable by the current brush preset.
     * \li \c{UNPAINTABLE} - This node is not paintable, or a null preset is somehow selected.
     * \li \c{MYPAINTBRUSH_UNPAINTABLE} - This node's non-RGBA colorspace cannot be painted on by the currently selected MyPaint brush.
     * \endlist
     */
    QString paintAbility();

private:

    friend class Filter;
    friend class Document;
    friend class Selection;
    friend class GroupLayer;
    friend class FileLayer;
    friend class FilterLayer;
    friend class FillLayer;
    friend class VectorLayer;
    friend class FilterMask;
    friend class SelectionMask;
    friend class TransparencyMask;
    friend class TransformMask;
    friend class ColorizeMask;
    friend class CloneLayer;

    explicit Node(KisImageSP image, KisNodeSP node, QObject *parent = 0);

    /*!
     * Returns the internal paint device of this Node,
     * or 0 if the node does not have an editable paint device.
     */
    KisPaintDeviceSP paintDevice() const;
    KisImageSP image() const;
    KisNodeSP node() const;

    struct Private;
    Private *const d;

};

typedef QSharedPointer<Node> NodeSP;

#endif // LIBKIS_NODE_H
