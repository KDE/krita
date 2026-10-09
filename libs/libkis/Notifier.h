/*
 *  SPDX-FileCopyrightText: 2016 Boudewijn Rempt <boud@valdyas.org>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */
#ifndef LIBKIS_NOTIFIER_H
#define LIBKIS_NOTIFIER_H

#include <QObject>

#include "kritalibkis_export.h"
#include <kis_types.h>
#include "libkis.h"
#include <KisView.h>

class KisMainWindow;
class KisDocument;

/*!
 * \class Notifier
 * \inmodule KritaLibKIS
 * \brief The Notifier class informs of state changes in the Krita application.
 *
 * Notifier emits signals when documents are opened and closed,
 * the configuration changes, views are opened and closed, or windows are opened.
 */
class KRITALIBKIS_EXPORT Notifier : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY(Notifier)

    //Q_PROPERTY(bool Active READ active WRITE setActive)

public:
    explicit Notifier(QObject *parent = 0);
    ~Notifier() override;

    /*!
     * Returns whether the Notifier is active.
     */
    bool active() const;

    /*!
     * Sets whether the Notifier is active to \a value.
     */
    void setActive(bool value);

Q_SIGNALS:

    /*!
     * Emitted when the application is about to close. This happens
     * after any documents and windows are closed.
     */
    void applicationClosing();

    /*!
     * Emitted whenever a new image \a image is created and registered with the application.
     */
    void imageCreated(Document *image);

    /*!
     * Emitted whenever a document with filename \a filename is saved.
     */
    void imageSaved(const QString &filename);

    /*!
     * Emitted whenever the last view on an image with filename \a filename
     * is closed and the image no longer exists.
     */
    void imageClosed(const QString &filename);

    /*!
     * Emitted whenever a new view \a view is created.
     */
    void viewCreated(View *view);

    /*!
     * Emitted whenever the view \a view is closed.
     */
    void viewClosed(View *view);

    /*!
     * Emitted whenever a window \a window is being created.
     * This is called from the constructor of the window, before the XMLGUI file is loaded.
     */
    void windowIsBeingCreated(Window *window);

    /*!
     * Emitted after a main window is completely created.
     */
    void windowCreated();

    /*!
     * Emitted every time Krita's configuration has changed.
     */
    void configurationChanged();

private Q_SLOTS:

    void imageCreated(KisDocument *document);

    void viewCreated(KisView *view);
    void viewClosed(KisView *view);

    void windowIsBeingCreated(KisMainWindow *window);


private:
    struct Private;
    Private *const d;

};

#endif // LIBKIS_NOTIFIER_H
