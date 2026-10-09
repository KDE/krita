/*
 *  SPDX-FileCopyrightText: 2016 Boudewijn Rempt <boud@valdyas.org>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */
#ifndef LIBKIS_WINDOW_H
#define LIBKIS_WINDOW_H

#include <QObject>
#include <QAction>
#include <QMainWindow>

#include "kritalibkis_export.h"
#include "libkis.h"

class KisMainWindow;

/*!
 * \class Window
 * \inmodule KritaLibKIS
 * \brief The Window class represents a Krita main window. 
 *
 * A Window can have any number of views open on any number of documents.
 */
class KRITALIBKIS_EXPORT Window : public QObject
{
    Q_OBJECT

public:
    explicit Window(KisMainWindow *window, QObject *parent = 0);
    ~Window() override;

    bool operator==(const Window &other) const;
    bool operator!=(const Window &other) const;

public Q_SLOTS:

    /*!
     * Returns the window as a QMainWindow.
     * This can be used to, for example, parent dialog boxes and message boxes.
     */
    QMainWindow *qwindow() const;

    /*!
     * Returns a list of all the dockers belonging to this window.
     */
    QList<QDockWidget *> dockers() const;

    /*!
     * Returns a list of the open Views in this window.
     */
    QList<View*> views() const;

    /*!
     * Opens a new View on the Document \a document in this window.
     */
    View *addView(Document *document);

    /*!
     * Makes the View \a v active in this window, if it belongs to this window.
     */
    void showView(View *v);

    /*!
     * Returns the currently active View, or \c None if no View is active.
     */
    View *activeView() const;

    /*!
     * Activates this Window.
     */
    void activate();

    /*!
     * Closes this window and all of its Views.
     * \note If this results in a Document having no Views left, that Document will be closed.
     */
    void close();

    /*!
     * Creates an action, adds it to this window's action manager, and returns it.
     * The unique ID \a id will be used to propertize the action if any .action file is present.
     * \a text is the user-visible text of the action. If empty, it will be loaded from the .action file.
     * The action will be placed in \a menuLocation, a \c{/}-separated string of menu and submenu names.
     */
    QAction *createAction(const QString &id, const QString &text = QString(), const QString &menuLocation = QString("tools/scripts"));

Q_SIGNALS:
    /*!
     * Emitted when the window is closed.
     */
    void windowClosed();

    /*!
     * Emitted when the color theme is changed.
     */
    void themeChanged();

    /*!
     * Emitted when the active view changes.
     */
    void activeViewChanged();

private:
    struct Private;
    Private *const d;

};

#endif // LIBKIS_WINDOW_H
