/*
 *  SPDX-FileCopyrightText: 2016 Boudewijn Rempt <boud@valdyas.org>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */
#ifndef LIBKIS_CANVAS_H
#define LIBKIS_CANVAS_H

#include <QObject>

#include "kritalibkis_export.h"
#include "libkis.h"

class KoCanvasBase;
class KisDisplayColorConverter;
class KoZoomState;

/*!
 * \class Canvas
 * \inmodule KritaLibKIS
 * \brief The Canvas controls the View on a Document.
 *
 * The class is responsible for the view parameters of the document:
 * zoom, rotation, mirror, wraparound, and instant preview.
 */
class KRITALIBKIS_EXPORT Canvas : public QObject
{
    Q_OBJECT

public:
    /*!
     * \enum Canvas::ZoomMode
     * \value ZOOM_CONSTANT
     *        Use a specific zoom level 
     * \value ZOOM_PAGE
     *        Automatically fit to width and height
     * \value ZOOM_WIDTH
     *        Automatically fit to width
     * \value ZOOM_HEIGHT
     *        Automatically fit to height
     */
    enum ZoomMode
    {
        ZOOM_CONSTANT = 0,
        ZOOM_PAGE     = 1,
        ZOOM_WIDTH    = 2,
        ZOOM_HEIGHT   = 16,
    };

    explicit Canvas(KoCanvasBase *canvas, QObject *parent = 0);
    ~Canvas() override;

    bool operator==(const Canvas &other) const;
    bool operator!=(const Canvas &other) const;

public Q_SLOTS:

    /*!
     * Returns the current zoom level, where 1.0 is 100%.
     */
    qreal zoomLevel() const;

    /*!
     * Sets the zoom level to \a value.
     */
    void setZoomLevel(qreal value);

    /*!
     * Centers the image pixel at \a imagePos in the current view.
     */
    void setPreferredCenter(const QPointF& imagePos);

    /*!
     * Returns the position of the image pixel that the current view is centered on.
     */
    QPointF preferredCenter() const;

    /*!
     * Pans the current view by \a offset in pixels.
     */
    void pan(const QPoint& offset);

    /*!
     * Resets the zoom level to 100%.
     */
    void resetZoom();

    /*!
     * Returns the rotation of the canvas in degrees.
     */
    qreal rotation() const;

    /*!
     * Sets the rotation of the canvas to \a angle in degrees.
     */
    void setRotation(qreal angle);

    /*!
     * Resets the canvas rotation to 0 degrees.
     */
    void resetRotation();

    /*!
     * Returns whether the canvas is mirrored horizontally.
     */
    bool mirror() const;

    /*!
     * Sets whether the canvas is mirrored horizontally to \a value.
     */
    void setMirror(bool value);

    /*!
     * Returns whether wrap around mode is active.
     * \note Wrap around mode is only available when OpenGL is enabled.
     */
    bool wrapAroundMode() const;

    /*!
     * Sets whether wrap around mode is active to \a enable.
     */
    void setWrapAroundMode(bool enable);

    /*!
     * Returns whether Instant Preview mode is active.
     * \note Instant Preview mode is only available when OpenGL is enabled.
     */
    bool levelOfDetailMode() const;

    /*!
     * Sets whether Instant Preview is active to \a enable.
     */
    void setLevelOfDetailMode(bool enable);

    /*!
     * Returns the View that holds this canvas.
     */
    View *view() const;

private Q_SLOTS:
    void emitZoomStateChanged(const KoZoomState &zoomState);

Q_SIGNALS:

/*!
 * Emitted when this canvas is about to be removed.
 */
void removed();

/*!
 * Emitted when the canvas is panned.
 * \sa documentOffsetChanged
 */
void offsetChanged();

/*!
 * Emitted when the cursor is moved over the canvas widget to
 * \a position in view pixel coordinates.
 * \sa documentCursorPositionChanged
 */
void cursorPositionChanged(const QPoint &position);

/*!
 * Emitted when the cursor is moved over the canvas widget to
 * \a position in document pixel coordinates.
 * \sa cursorPositionChanged
 */
void documentCursorPositionChanged(const QPointF &position);

/*!
 * Emitted when the viewport size changes to \a size in widget pixels.
 */
void sizeChanged(const QSize &size);

/*!
 * Emitted whenever the canvas is panned from the old top-left point \a oldOffset
 * to the new top-left point \a newOffset.
 */
void documentOffsetChanged(const QPointF &oldOffset, const QPointF &newOffset);

/*!
 * Emitted whenever the effective zoom level changes to \a effectiveZoom.
 *
 * In pixel size display mode, \a effectiveZoom = (zoom * 1 / display scaling).
 * In print size display mode, \a effectiveZoom = (zoom * display DPI / image PPI).
 */
void effectiveZoomChanged(qreal effectiveZoom);

/*!
 * Emitted whenever the zoom state changes to the ZoomMode \a zoomMode,
 * zoom level \a zoom, minimum zoom level \a minZoom, and maximum zoom level \a maxZoom.
 */
void zoomStateChanged(const ZoomMode zoomMode, qreal zoom, qreal minZoom, qreal maxZoom);

/*!
 * Emitted whenever the document's position or size within the viewport widget changes.
 *
 * \a documentRectInWidgetPixels is a rect with the position of documentOffset
 * and size of (document size * effective zoom).
 */
void documentRectInWidgetPixelsChanged(const QRectF &documentRectInWidgetPixels);

/*!
 * Emitted when rotation changes to \a angle degrees.
 */
void rotationChanged(qreal angle);

/*!
 * Emitted when the canvas's view's mirrored status changes to
 * horizontally mirrored (reversed) \a mirrorX, vertically mirrored (inverted) \a mirrorY.
 */
void mirrorChanged(bool mirrorX, bool mirrorY);

/*!
 * Emitted when this canvas's zoom, rotation, mirror, offset, or viewport change.
 */
void stateChanged();

private:

    friend class ManagedColor;

    KisDisplayColorConverter *displayColorConverter() const;

    struct Private;
    Private *const d;

};

#endif // LIBKIS_CANVAS_H
