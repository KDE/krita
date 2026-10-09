/*
 *  SPDX-FileCopyrightText: 2016 Boudewijn Rempt <boud@valdyas.org>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */
#ifndef LIBKIS_RESOURCE_H
#define LIBKIS_RESOURCE_H

#include <QObject>
#include <QScopedPointer>
#include <kis_types.h>
#include "kritalibkis_export.h"
#include "libkis.h"
#include <KoResource.h>

/*!
 * \class Resource
 * \inmodule KritaLibKIS
 * \brief The Resource class provides a resource such as a brush or pattern.
 * 
 * \code [Python]
 * allPresets = Application.resources("preset")
 * for preset in allPresets:
 *     print(preset.name())
 * \endcode
 * 
 * Resources are identified by their type, name and filename.
 */
class KRITALIBKIS_EXPORT Resource : public QObject
{
    Q_OBJECT

public:
    /*!
     * Creates a new Resource with \a resourceId, \a type, \a name, \a filename, \a image, \a parent.
     * \sa type, name, filename, image
     */
    Resource(int resourceId, const QString &type, const QString &name, const QString &filename, const QImage &image, QObject *parent = 0);
    Resource(KoResourceSP resource, const QString &type, QObject *parent = 0);
    ~Resource() override;
    Resource(const Resource &rhs);

    bool operator==(const Resource &other) const;
    bool operator!=(const Resource &other) const;
    Resource operator=(const Resource &rhs);


public Q_SLOTS:

    /*!
     * Returns this resource's type.
     * Valid types are:
     * \list
     * \li \c{pattern}: a raster image representing a pattern
     * \li \c{gradient}: a gradient
     * \li \c{brush}: a brush tip
     * \li \c{preset}: a brush preset
     * \li \c{palette}: a color set
     * \li \c{workspace}: a workspace definition.
     * \endlist
     */
    QString type() const;

    /*!
     * Returns the user-visible name of this resource.
     */
    QString name() const;

    /*!
     * Sets the user-visible name of this resource to \a value.
     */
    void setName(QString value);

    /*!
     * Returns the filename of this resource.
     * May be empty, as not all resources are loaded from files.
     */
    QString filename() const;

    /*!
     * Returns an image for representing the resource in the UI.
     * For some resources, like patterns, the image is the resource, for others it's an icon.
     */
    QImage image() const;

    /*!
     * Sets the image representing this resource to \a image.
     */
    void setImage(QImage image);

private:

    friend class PresetChooser;
    friend class View;
    friend class Palette;
    friend class Preset;
    KoResourceSP resource() const;

    struct Private;
    QScopedPointer<Private> d;

};

#endif // LIBKIS_RESOURCE_H
