/*
 *  SPDX-FileCopyrightText: 2016 Boudewijn Rempt <boud@valdyas.org>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */
#ifndef LIBKIS_VIEW_H
#define LIBKIS_VIEW_H

#include <QObject>

#include "kritalibkis_export.h"
#include "libkis.h"

class ManagedColor;
class Resource;
class Scratchpad;
class Node;
class KisView;

/*!
 * \class View
 * \inmodule KritaLibKIS
 * \brief The View class provides a view on a Document.
 * 
 * A document can be shown in more than one view at a time.
 */
class KRITALIBKIS_EXPORT View : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY(View)

public:
    explicit View(KisView *view, QObject *parent = 0);
    ~View() override;

    bool operator==(const View &other) const;
    bool operator!=(const View &other) const;

public Q_SLOTS:

    /*!
     * Returns the window this view is shown in.
     */
    Window* window() const;

    /*!
     * Returns the document this view is showing.
     */
    Document* document() const;

    /*!
     * Resets the view to show \a document.
     */
    void setDocument(Document *document);

    /*!
     * Returns whether this view is visible.
     */
    bool visible() const;

    /*!
     * Makes this view visible.
     */
    void setVisible();

    /*!
     * Returns the canvas this view is showing.
     */
    Canvas* canvas() const;

    /*!
     * Activates the resource \a resource in this view.
     */
    void activateResource(Resource *resource);

    /*!
     * Returns the current foreground color.
     * This is nominally per canvas/view, but in practice per main window.
     *
     * \code [Python]
     * color = Application.activeWindow().activeView().foregroundColor()
     * components = color.components()
     * components[0] = 1.0
     * components[1] = 0.6
     * components[2] = 0.7
     * color.setComponents(components)
     * Application.activeWindow().activeView().setForeGroundColor(color)
     * \endcode
     * \sa backgroundColor
     */
    ManagedColor *foregroundColor() const;

    /*!
     * Sets the foreground color to \a color.
     * \sa setBackGroundColor
     */
    void setForeGroundColor(ManagedColor *color);

    /*!
     * \fn ManagedColor *View::backgroundColor() const
     * \brief Returns the current background color.
     * This is nominally per canvas/view, but in practice per main window.
     * \sa foregroundColor
     */
    ManagedColor *backgroundColor() const;

    /*!
     * Sets the background color to \a color.
     * \sa setForeGroundColor
     */
    void setBackGroundColor(ManagedColor *color);

    /*!
     * Returns the current brush preset as a Resource.
     */
    Resource *currentBrushPreset() const;

    /*!
     * Sets the current brush preset to \a resource.
     */
    void setCurrentBrushPreset(Resource *resource);

    /*!
     * Returns the current pattern as a Resource.
     */
    Resource *currentPattern() const;

    /*!
     * Sets the current pattern to \a resource.
     */
    void setCurrentPattern(Resource *resource);

    /*!
     * Returns the current gradient as a Resource.
     */
    Resource *currentGradient() const;

    /*!
     * Sets the current gradient to \a resource.
     */
    void setCurrentGradient(Resource *resource);

    /*!
     * Returns a string representing the current brush preset blending mode.
     */
    QString currentBlendingMode() const;

    /*!
     * Sets the current brush preset blending mode to the one represented
     * by the ID string \a blendingMode.
     */
    void setCurrentBlendingMode(const QString &blendingMode);

    /*!
     * Returns the current HDR Exposure value.
     */
    float HDRExposure() const;

    /*!
     * Sets the current HDR Exposure value to \a exposure.
     */
    void setHDRExposure(float exposure);

    /*!
     * Returns the current HDR Gamma value.
     */
    float HDRGamma() const;

    /*!
     * Sets the current HDR Gamma value to \a gamma.
     */
    void setHDRGamma(float gamma);

    /*!
     * Returns the current brush preset opacity.
     */
    qreal paintingOpacity() const;

    /*!
     * Sets the current brush preset opacity to \a opacity.
     * 0 is fully transparent, 1 is fully opaque.
     */
    void setPaintingOpacity(qreal opacity);

    /*!
     * Returns the current brush preset size in pixels.
     */
    qreal brushSize() const;

    /*!
     * Sets the current brush preset size to \a brushSize in pixels.
     */
    void setBrushSize(qreal brushSize);

    /*!
     * Returns the current brush fade.
     */
    qreal brushFade() const;

    /*!
     * Sets the current brush fade to \a brushFade, which should be between 0 and 1.
     */
    void setBrushFade(qreal brushFade);

    /*!
     * Returns the current brush rotation in degrees.
     */
    qreal brushRotation() const;

    /*!
     * Set the current brush rotation to \a brushRotation in degrees.
     */
    void setBrushRotation(qreal brushRotation);

    /*!
     * Returns the current brush position on the canvas, in canvas
     * widget coordinates, or (0,0) if no stroke is active.
     * This is where the brush actually is during a
     * stroke, which lags the pointer when brush smoothing is active.
     */
    QPointF brushPosition() const;

    /*!
     * Returns the current brush preset flow.
     */
    qreal paintingFlow() const;

    /*!
     * Sets the current brush preset flow value to \a flow.
     */
    void setPaintingFlow(qreal flow);

    /*!
     * Returns the current brush preset pattern size.
     */
    qreal patternSize() const;

    /*!
     * Sets the current brush preset pattern size to \a size.
     */
    void setPatternSize(qreal size);

    /*!
     * Returns whether eraser mode is active.
     */
    bool eraserMode() const;

    /*!
     * Sets whether eraser mode is active to \a value.
     */
    void setEraserMode(bool value);

    /*!
     * Returns whether the global alpha lock mode is active.
     */
    bool globalAlphaLock() const;

    /*!
     * Sets whether the global alpha lock mode is active to \a value.
     */
    void setGlobalAlphaLock(bool value);

    /*!
     * Returns whether pressure is disabled.
     */
    bool disablePressure() const;

    /*!
     * Sets whether pressure is disabled to \a value.
     */
    void setDisablePressure(bool value);

    /*!
     * Displays a floating message box on the top-left corner of the canvas,
     * with the text \a message and icon \a icon, for \a timeout milliseconds.
     * \a priority: 0 = High, 1 = Medium, 2 = Low. Higher priority
     * messages will be displayed in place of lower priority messages
     */
    void showFloatingMessage(const QString &message, const QIcon& icon, int timeout, int priority);

    /*!
     * Returns a list of Nodes that are selected in this View.
     *
     * \code [Python]
     * window = Krita.instance().activeWindow()
     * view = window.activeView()
     * selectedNodes = view.selectedNodes()
     * print(selectedNodes)
     * \endcode
     *
     */
    QList<Node *> selectedNodes() const;

    /*!
     * Returns the transformation of the document
     * relative to the view without rotation and mirroring.
     */
    QTransform flakeToDocumentTransform() const;

    /*!
     * Returns the transformation of the canvas
     * relative to the view without rotation and mirroring.
     */
    QTransform flakeToCanvasTransform() const;

    /*!
     * Returns the transformation of the image
     * relative to the view without rotation and mirroring.
     */
    QTransform flakeToImageTransform() const;

Q_SIGNALS:
    /*!
     * Emitted when the active tool for this view changes to
     * the one identified by \a toolId.
     */
    void currentToolChanged(const QString &toolId);

    /*!
     * Emitted when the current brush preset for this view changes.
     */
    void currentBrushPresetChanged();

    /*!
     * Emitted when this view's foreground color changes.
     */
    void foregroundColorChanged();

    /*!
     * Emitted when this view's background color changes.
     */
    void backgroundColorChanged();
private:

    friend class Window;
    friend class Scratchpad;


    KisView *view();

    struct Private;
    Private *const d;

};

#endif // LIBKIS_VIEW_H
