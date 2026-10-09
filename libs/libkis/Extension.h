/*
 *  SPDX-FileCopyrightText: 2015 Cyrille Berger <cberger@cberger.net>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */

#ifndef LIBKIS_EXTENSION_H
#define LIBKIS_EXTENSION_H

#include "kritalibkis_export.h"

#include <QObject>
#include <Window.h>

/*!
 * \class Extension
 * \inmodule KritaLibKIS
 * \brief The Extension class is the base for classes that extend Krita.
 *
 * An Extension is loaded on startup, when its setup() method will be executed.
 *
 * The extension instance should be added to the Krita Application object
 * using \l{Krita::addExtension}{Krita.instance().addExtension}.
 *
 * Example:
 *
 * \code [Python]
 * class HelloExtension(Extension):
 *
 *     def __init__(self, parent):
 *         super().__init__(parent)
 *
 *     def hello(self):
 *         QMessageBox.information(QWidget(), "Test", "Hello! This is Krita " + Application.version())
 *
 *     def setup(self):
 *         qDebug("Hello Setup")
 *
 *     def createActions(self, window)
 *         action = window.createAction("hello")
 *         action.triggered.connect(self.hello)
 *
 * Krita.instance().addExtension(HelloExtension(Krita.instance()))
 *
 * \endcode
 */
class KRITALIBKIS_EXPORT Extension : public QObject
{
    Q_OBJECT
public:

    /*!
     * Creates a new Extension, owned by \a parent.
     */
    explicit Extension(QObject *parent = 0);
    ~Extension() override;

    /*!
     * Override this function to setup your Extension. You can use it to integrate
     * with the Krita application instance.
     * This function will be called after Extensions are loaded during Krita's startup.
     */
    virtual void setup() = 0;

    /*!
     * Override this function to call \l {Window::createAction}{Window.createAction} for \a window.
     * This function will be called while the main window is being created.
     * \sa Window::createAction
     */
    virtual void createActions(Window *window) = 0;

};


#endif
