/*
 *  SPDX-FileCopyrightText: 2020 Scott Petrovic <scottpetrovic@gmail.com>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */
#ifndef LIBKIS_SCRATCHPAD_H
#define LIBKIS_SCRATCHPAD_H

#include <QObject>
#include <QColor>
#include <QWidget>

#include <kis_types.h>

#include "libkis.h"
#include "View.h"

#include "kritalibkis_export.h"


class KoCanvasBase;
class Canvas; // This comes from Python. This would be maybe better
class KisView;

/*!
 * \class Scratchpad
 * \inmodule KritaLibKIS
 * \brief The Scratchpad class provides a limited type of canvas.
 *
 * A limited type of canvas area that can be painted on.
 */
class KRITALIBKIS_EXPORT Scratchpad: public QWidget
{
    Q_OBJECT
public:
    Scratchpad(View *view, const QColor & defaultColor, QWidget *parent = 0);
    ~Scratchpad();

public Q_SLOTS:

    /*!
     * Fills the scratchpad with its default color.
     * \note Exactly the same as fillDefault.
     * \sa setFillColor
     */
    void clear();

    /*!
     * Fills the scratchpad with its default color.
     * \note Exactly the same as clear.
     * \sa setFillColor
     */
    void fillDefault();

    /*!
     * Fills the scratchpad with the current gradient,
     * starting at \a gradientVectorStart and ending at \a gradientVectorEnd.
     * If both \a gradientVectorStart and \a gradientVectorEnd are (0,0),
     * they will be set to the top-left and bottom-right.
     * \a gradientShape can be:
     * \list
     * \li \c{linear}
     * \li \c{bilinear}
     * \li \c{radial}
     * \li \c{square}
     * \li \c{conical}
     * \li \c{conicalSymmetric}
     * \li \c{spiral}
     * \li \c{reverseSpiral}
     * \li \c{polygonal}
     * \endlist
     * \a gradientRepeat can be:
     * \list
     * \li \c{none}
     * \li \c{alternate}
     * \li \c{forwards}
     * \endlist
     * \a reverseGradient is whether the gradient should be reversed.
     * \a dither is whether the gradient should be dithered.
     */
    void fillGradient(const QPoint &gradientVectorStart = QPoint(),
                      const QPoint &gradientVectorEnd = QPoint(),
                      const QString &gradientShape = "linear",
                      const QString &gradientRepeat = "none",
                      bool reverseGradient = false,
                      bool dither = false);

    /*!
     * Fills the scratchpad with the current background color.
     * \sa fillForeground
     */
    void fillBackground();

    /*!
     * Fills the scratchpad with current foreground color.
     * \sa fillBackground
     */
    void fillForeground();

    /*!
     * Fills the scratchpad with transparency.
     */
    void fillTransparent();

    /*!
     * Fills the scratchpad with the contents of the current document.
     * If \a fullContent is false, only the portion of the document that fits within the viewport
     * will be used rather than the entire thing.
     * \sa fillLayer
     */
    void fillDocument(bool fullContent = true);

    /*!
     * Fills the scratchpad with the contents of the current layer.
     * If \a fullContent is false, only the portion of the layer that fits within the viewport
     * will be used rather than the entire thing.
     * \sa fillDocument
     */
    void fillLayer(bool fullContent = true);

    /*!
     * Fills the scratchpad with the current pattern.
     * \a transform will be applied to the pattern.
     */
    void fillPattern(QTransform transform = QTransform());

    /*!
     * Sets the scratchpad's default fill color to \a color.
     * \sa clear, fillDefault
     */
    void setFillColor(QColor color);

    /*!
     * Sets whether the scratchpad's mode should be set manually
     * with setMode or determined by mouse events, to \a value.
     * \sa setMode
     */
    void setModeManually(bool value);

    /*!
     * Sets the scratchpad's mode to \a modeName, unless setModeManually is disabled.
     * \list
     * \li \c{painting}
     * \li \c{panning}
     * \li \c{colorsampling}
     * \endlist
     * \sa setModeManually
     */
    void setMode(QString modeName);

    /*!
     * \deprecated use setCanvasZoomLink() instead
     * Returns whether the scratchpad's zoom level is synced with that of the canvas.
     */
    void linkCanvasZoom(bool value);

    /*!
     * Returns whether the scratchpad's zoom level is synced with that of the canvas.
     */
    bool canvasZoomLink();

    /*!
     * Sets whether the scratchpad's zoom level should be synced with that of the canvas to \a value.
     */
    void setCanvasZoomLink(bool value);

    /*!
     * Returns the zoom level of the scratchpad (1.00 = 100%).
     */
    qreal scale();

    /*!
     * Sets the zoom level of the scratchpad to \a scale, unless canvasZoomLink is enabled.
     * Returns whether the scratchpad was scaled successfully.
     * \sa scaleToFit, scaleReset
     */
    bool setScale(qreal scale) const;

    /*!
     * Sets the scale to fit the scratchpad's contents in its viewport,
     * unless canvasZoomLink is enabled.
     * \sa setScale
     */
    void scaleToFit();

    /*!
     * Resets scale to 1 and pans to the origin, unless canvasZoomLink is enabled.
     * \sa setScale, panTo, panCenter
     */
    void scaleReset();

    /*!
     * Pans the scratchpad so that the content position \a x, \a y 
     * is at top-left of the viewport.
     * \sa panCenter
     */
    void panTo(qint32 x, qint32 y);

    /*!
     * Pans the scratchpad to center its content in its viewport.
     * \sa panTo, scaleReset
     */
    void panCenter();

    /*!
     * Loads the image \a image to the scratchpad.
     * \sa copyScratchpadImageData
     */
    void loadScratchpadImage(QImage image);

    /*!
     * Returns the scratchpad's contents as a QImage.
     * \sa loadScratchpadImage
     */
    QImage copyScratchpadImageData();

    /*!
     * Returns the bounds of the content visible within the scratchpad's viewport.
     * This takes into account scale and pan,
     * meaning the size will be (viewport size / \l scale) and the position will be the panned position.
     * \sa contentBounds
     */
    QRect viewportBounds() const;

    /*!
     * Returns the bounds of the contents of the scratchpad.
     * \sa viewportBounds
     */
    QRect contentBounds() const;

Q_SIGNALS:
    /*!
     * Emitted when the \a scale is changed.
     */
    void scaleChanged(qreal scale);

    /*!
     * Emitted when the content is changed.
     */
    void contentChanged();

    /*!
     * Emitted when viewport bounds have changed to \a rect, such as by panning or zooming.
     */
    void viewportChanged(const QRect rect);

private:
    struct Private;
    const QScopedPointer<Private> d;

};

#endif // LIBKIS_SCRATCHPAD_H

