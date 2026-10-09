/*
 *  SPDX-FileCopyrightText: 2015 Cyrille Berger <cberger@cberger.net>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */

#ifndef LIBKIS_DOCKWIDGETFACTORY_H
#define LIBKIS_DOCKWIDGETFACTORY_H

#include <QString>
#include <KoDockFactoryBase.h>

#include "kritalibkis_export.h"

/*!
 * \class DockWidgetFactoryBase
 * \inmodule KritaLibKIS
 * \brief The DockWidgetFactoryBase class is the base class for adding a DockWidget to every window.
 *
 * You do not need to implement this class yourself,
 * but create a DockWidget implementation and then add the DockWidgetFactory
 * to the Krita instance like this:
 *
 * \code [Python]
 * class HelloDocker(DockWidget):
 *     def __init__(self):
 *         super().__init__()
 *         label = QLabel("Hello", self)
 *         self.setWidget(label)
 *         self.label = label
 *
 *     def canvasChanged(self, canvas):
 *         self.label.setText("Hellodocker: canvas changed");
 *
 * Application.addDockWidgetFactory(DockWidgetFactory("hello", DockWidgetFactoryBase.DockPosition.DockRight, HelloDocker))
 *
 * \endcode
 */
class KRITALIBKIS_EXPORT DockWidgetFactoryBase : public KoDockFactoryBase
{
public:
    /*! 
     * Creates a new DockWidgetFactoryBase.
     * \a _id is the identifying string of your docker,
     * \a _dockPosition is where the docker will be docked by default.
     */
    DockWidgetFactoryBase(const QString& _id, DockPosition _dockPosition);
    ~DockWidgetFactoryBase() override;

    /*!
     * Returns the ID string of this factory's docker.
     */
    QString id() const override;

    /*!
     * Returns the position this factory's docker will be docked in by default.
     *
     * \list
     * \li \c{DockTornOff}: Floating as its own top level window
     * \li \c{DockTop}: Above the central widget
     * \li \c{DockBottom}: Below the central widget
     * \li \c{DockRight}: Right of the central widget
     * \li \c{DockLeft}: Left of the central widget
     * \li \c{DockMinimized}: Not docked, but reachable via the menu
     * \endlist
     */
    DockPosition defaultDockPosition() const override;

private:
    QString m_id;
    DockPosition m_dockPosition;
};

#endif
