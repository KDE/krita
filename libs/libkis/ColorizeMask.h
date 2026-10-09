/*
 *  SPDX-FileCopyrightText: 2017 Wolthera van Hövell tot Westerflier <griffinvalley@gmail.com>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */
#ifndef LIBKIS_COLORIZEMASK_H
#define LIBKIS_COLORIZEMASK_H

#include <QObject>
#include "Node.h"
#include "ManagedColor.h"

#include <kis_types.h>

#include "kritalibkis_export.h"
#include "libkis.h"

/*!
 * \class ColorizeMask
 * \inmodule KritaLibKIS
 * \brief The ColorizeMask class is a mask Node for coloring in line art.
 * 
 * \code [Python]
 * window = Krita.instance().activeWindow()
 * doc = Krita.instance().createDocument(10, 3, "Test", "RGBA", "U8", "", 120.0)
 * window.addView(doc)
 * root = doc.rootNode()
 * node = doc.createNode("layer", "paintLayer")
 * root.addChildNode(node, None)
 * nodeData = QByteArray.fromBase64(b"AAAAAAAAAAAAAAAAEQYMBhEGDP8RBgz/EQYMAgAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAARBgz5EQYM/xEGDAEAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAEQYMAhEGDAkRBgwCAAAAAAAAAAAAAAAA")
 * node.setPixelData(nodeData, 0, 0, 10, 3)
 *
 * cols = [ ManagedColor('RGBA', 'U8', ''), ManagedColor('RGBA', 'U8', '') ]
 * cols[0].setComponents([0.65490198135376, 0.345098048448563, 0.474509805440903, 1.0])
 * cols[1].setComponents([0.52549022436142, 0.666666686534882, 1.0, 1.0])
 * keys = [
 *  QByteArray.fromBase64(b"/48AAAAAAAAAAAAAAAAAAAAAAACmCwAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"),
 *  QByteArray.fromBase64(b"AAAAAAAAAACO9ocAAAAAAAAAAAAAAAAAAAAAAMD/uQAAAAAAAAAAAAAAAAAAAAAAGoMTAAAAAAAAAAAA")
 * ]
 *
 * mask = doc.createColorizeMask('c1')
 * node.addChildNode(mask, None)
 * mask.setEditKeyStrokes(True)
 * 
 * mask.setUseEdgeDetection(True)
 * mask.setEdgeDetectionSize(4.0)
 * mask.setCleanUpAmount(70.0)
 * mask.setLimitToDeviceBounds(True)
 * mask.initializeKeyStrokeColors(cols)
 *
 * for col, key in zip(cols, keys):
 *     mask.setKeyStrokePixelData(key, col, 0, 0, 20, 3)
 *
 * mask.updateMask()
 * mask.setEditKeyStrokes(False)
 * mask.setShowOutput(True)
 * \endcode
 * \sa Document::createColorizeMask
 */
class KRITALIBKIS_EXPORT ColorizeMask : public Node
{
    Q_OBJECT
    Q_DISABLE_COPY(ColorizeMask)

public:
    explicit ColorizeMask(KisImageSP image, QString name, QObject *parent = 0);
    explicit ColorizeMask(KisImageSP image, KisColorizeMaskSP mask, QObject *parent = 0);
    ~ColorizeMask() override;
public Q_SLOTS:

    /*!
     * Returns "colorizemask", this node's type.
     * \sa Node::type()
     */
    virtual QString type() const override;

    /*!
     * Returns a list of this colorize mask's keystroke colors.
     */
    QList<ManagedColor*> keyStrokesColors() const;

    /*!
     * Sets the list of this colorize mask's keystroke colors to \a colors.
     * \a transparentIndex is the index of the color that should be marked as transparent.
     */
    void initializeKeyStrokeColors(QList<ManagedColor*> colors, int transparentIndex = -1);

    /*!
     * Removes the color \a color from this Colorize Mask's keystrokes.
     */
    void removeKeyStroke(ManagedColor* color);

    /*!
     * Returns the index of the color marked as transparent.
     */
    int transparencyIndex() const;

    /*!
     * Reads the rectangle given by position \a x, \a y and width \a w, height \a h
     * from the image data of the keystroke with the color \a color,
     * and returns the pixel data as a byte array which may be empty.
     * The pixel data starts top-left, and is ordered row-first.
     * \sa Node::pixelData
     */
    QByteArray keyStrokePixelData(ManagedColor* color, int x, int y, int w, int h) const;

    /*!
     * Writes the bytes \a data, which must have enough data for
     * (width \a w * height \a h) pixels containing data of colorDepth
     * for each channel in colorModel,
     * into the keystroke with the color \a color, at position \a x, \a y,
     * overwriting the existing pixels.
     * Returns \c False if the keystroke is invalid or if \a data is too short.
     * \sa Node::setPixelData
     */
    bool setKeyStrokePixelData(QByteArray data, ManagedColor* color, int x, int y, int w, int h);

    /*!
     * Sets whether edge detection is enabled to \a value.
     * Activate this for line art with large solid areas, for example shadows on an object.
     */
    void setUseEdgeDetection(bool value);

    /*!
     * Returns whether edge detection is enabled.
     * \sa edgeDetectionSize
     */
    bool useEdgeDetection() const;

    /*!
     * Sets the edge detection size to \a value in pixels.
     * Set the value to the thinnest line on the image.
     */
    void setEdgeDetectionSize(qreal value);

    /*!
     * Returns the edge detection size in pixels.
     * \sa useEdgeDetection
     */
    qreal edgeDetectionSize() const;

    /*!
     * Sets the clean up amount to \a value.
     * This will attempt to handle messy strokes that overlap the line art where they shouldn't.
     */
    void setCleanUpAmount(qreal value);

    /*!
     * Returns the clean up amount,
     * where 0 is no cleanup and 100 is the most aggressive.
     */
    qreal cleanUpAmount() const;

    /*!
     * Sets whether the colorize mask is limited to the
     * combined layer bounds of the strokes and the line art it is filling to \a value.
     * This can speed up the use of the mask on complicated compositions, such as comic pages.
     */
    void setLimitToDeviceBounds(bool value);

    /*!
     * Returns whether the colorize mask is limited to the
     * combined layer bounds of the strokes and the line art it is filling.
     */
    bool limitToDeviceBounds() const;

    /*!
     * Processes the Colorize Mask's keystrokes and generates a projection of the computed colors.
     * \a force forces an update.
     */
    void updateMask(bool force = false);

    /*!
     * Resets the cache.
     */
    void resetCache();

    /*!
     * Returns whether the coloring output of the colorize mask is shown.
     */
    bool showOutput() const;

    /*!
     * Sets whether the coloring output of the colorize mask is shown to \a enabled.
     */
    void setShowOutput(bool enabled);

    /*!
     * Returns whether edit keystrokes mode, which allows the user to modify keystrokes,
     * is active.
     */
    bool editKeyStrokes() const;

    /*!
     * Sets whether edit keystrokes mode, which allows the user to modify keystrokes,
     * is active to \a enabled.
     */
    void setEditKeyStrokes(bool enabled);

};

#endif // LIBKIS_COLORIZEMASK_H


