/*
 *  SPDX-FileCopyrightText: 2016 Boudewijn Rempt <boud@valdyas.org>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */
#ifndef LIBKIS_SELECTION_H
#define LIBKIS_SELECTION_H

#include <QObject>

#include "kritalibkis_export.h"
#include "libkis.h"
#include <kis_types.h>

/*!
 * \class Selection
 * \inmodule KritaLibKIS
 * \brief The Selection class provides a selection of image data.
 * 
 * A selection is not necessarily associated with a particular Node or Image.
 *
 * The selection may be raster or vector, though
 * the API only supports raster selections.
 * 
 * \code [Python]
 * doc = Application.activeDocument()
 * node = doc.activeNode()
 * rect = node.bounds() 
 * selection = Selection()
 * selection.select(rect.width() / 3, rect.height() / 3, rect.width() / 3, rect.height() / 3, 255)
 * selection.cut(node)
 * \endcode
 */
class KRITALIBKIS_EXPORT Selection : public QObject
{
    Q_OBJECT


public:

    // For internal use only.
    Selection(KisSelectionSP selection, QObject *parent = 0);

    /*!
     * Creates a new, empty selection object with \a parent.
     */
    explicit Selection(QObject *parent = 0);
    ~Selection() override;

    bool operator==(const Selection &other) const;
    bool operator!=(const Selection &other) const;

public Q_SLOTS:

    /*!
     * Returns a duplicate of the selection.
     */
    Selection *duplicate() const;

    /*!
     * Returns the width of the selection.
     */
    int width() const;

    /*!
     * Returns the height of the selection.
     */
    int height() const;

    /*!
     * Returns the left-hand position of the selection.
     */
    int x() const;

    /*!
     * = Returns the top position of the selection.
     */
    int y() const;

    /*!
     * Moves the selection's top-left corner to the given \a x \a y coordinates.
     */
    void move(int x, int y);

    /*!
     * Deselects the entire selection.
     */
    void clear();

    /*!
     * Makes the selection's width and height smaller by \a value.
     * This will not move the selection's top-left position.
     */
    void contract(int value);

    /*!
     * Copies the area defined by the selection from \a node to the clipboard.
     */
    void copy(Node *node);

    /*!
     * Erases the area defined by the selection from \a node and puts a copy on the clipboard.
     */
    void cut(Node *node);

    /*!
     * Pastes the contents of the clipboard to the node \a destination
     * at the position \a x, \a y,  limited by the area of the current selection.
     */
    void paste(Node *destination, int x, int y);

    /*!
     * Erodes the selection by a radius of 1 pixel.
     */
    void erode();

    /*!
     * Dilates the selection by a radius of 1 pixel.
     */
    void dilate();

    /*!
     * Borders the selection by \a xRadius and \a yRadius.
     */
    void border(int xRadius, int yRadius);

    /*!
     * Feathers the selection by \a radius.
     */
    void feather(int radius);

    /*!
     * \brief Grows the selection by \a xRadius and \a yRadius.
     */
    void grow(int xRadius, int yRadius);

    /*!
     * Shrinks the selection by \a xRadius and \a yRadius.
     * If \a edgeLock is true, pixels outside the region are assumed to be identical to
     * the edge pixels, if false they are assumed to be 0.
     */
    void shrink(int xRadius, int yRadius, bool edgeLock);

    /*!
     * Smooths the selection.
     */
    void smooth();

    /*!
     * Inverts the selection.
     */
    void invert();

    /*!
     * Resizes the selection to the width \a w and height \a h.
     * The top-left position will not be moved.
     */
    void resize(int w, int h);

    /*!
     * Selects the area given by position \a x, \a y and width \a w and height \a h.
     * The selection \a value can be between 0 and 255, where
     * 0 is totally unselected, 255 is totally selected.
     */ 
    void select(int x, int y, int w, int h, int value);

    /*!
     * Selects all pixels in \a node.
     * The selection \a value can be between 0 and 255, where
     * 0 is totally unselected, 255 is totally selected.
     */
    void selectAll(Node *node, int value);

    /*!
     * Replaces this Selection's selection with the one of \a selection.
     */
    void replace(Selection *selection);

    /*!
     * Adds \a {selection}'s selected pixels to this selection.
     */
    void add(Selection *selection);

    /*!
     * Subtracts \a {selection}'s selected pixels from this selection.
     */
    void subtract(Selection *selection);

    /*!
     * Intersects \a selection with this selection.
     */
    void intersect(Selection *selection);

    /*!
     * Intersects the inverse of \a selection with this selection.
     */
    void symmetricdifference(Selection *selection);

    /*!
     * Reads the rectangle given by position \a x, \a y and width \a w, height \a h
     * from this Selection's mask and returns the pixel data as a byte array which may be empty.
     * The pixel data starts top-left, and is ordered row-first.
     * Reading outside the Selection's boundaries will result in unselected pixels.
     *
     * The byte array will contain one byte for every pixel, representing the selectedness. 0
     * is totally unselected, 255 is fully selected.
     */
    QByteArray pixelData(int x, int y, int w, int h) const;

    /*!
     * Writes the bytes \a data, which must have enough data for
     * (width \a w * height \a h) pixels containing data of one byte representing
     * the selectedness into the Selection at position \a x, \a y.
     */
    void setPixelData(QByteArray data, int x, int y, int w, int h);

private:
    friend class Document;
    friend class FilterLayer;
    friend class FillLayer;
    friend class SelectionMask;
    friend class TransparencyMask;
    friend class FilterMask;

    KisSelectionSP selection() const;

    struct Private;
    Private *const d;

};

#endif // LIBKIS_SELECTION_H
