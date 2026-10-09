/*
 *  SPDX-FileCopyrightText: 2016 Boudewijn Rempt <boud@valdyas.org>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */
#ifndef LIBKIS_INFOOBJECT_H
#define LIBKIS_INFOOBJECT_H

#include <QObject>
#include <kis_properties_configuration.h>

#include "kritalibkis_export.h"
#include "libkis.h"

/*!
 * \class InfoObject
 * \inmodule KritaLibKIS
 * \brief The InfoOject class provides a configuration properties map.
 *
 * InfoObject is used to set Filter or export configurations.
 * It is a wrapper around KisPropertiesConfiguration.
 * \sa Document::exportImage
 */
class KRITALIBKIS_EXPORT InfoObject : public QObject
{
    Q_OBJECT

public:
    InfoObject(KisPropertiesConfigurationSP configuration);

    /*!
     * Creates a new, empty InfoObject.
     */
    explicit InfoObject(QObject *parent = 0);
    ~InfoObject() override;

    bool operator==(const InfoObject &other) const;
    bool operator!=(const InfoObject &other) const;
    /*!
     * Returns all properties this InfoObject manages.
     */
    QMap<QString, QVariant> properties() const;

    /*!
     * Adds all properties in \a propertyMap to this InfoObject.
     */
    void setProperties(QMap<QString, QVariant> propertyMap);

public Q_SLOTS:
    /*!
     * Sets the property identified by \a key to \a value.
     *
     * \note A property representing a color can be created with a QColor
     * or a string compatible with QColor::fromString().
     */
    void setProperty(const QString &key, QVariant value);

    /*!
     * Returns the value for the property identified by \a key,
     * or \c None if there is no such key.
     */
    QVariant property(const QString &key);

private:

    friend class Filter;
    friend class Document;
    friend class Node;
    /*!
     * Returns the internal configuration object.
     */
    KisPropertiesConfigurationSP configuration() const;

    struct Private;
    Private *d;

};

#endif // LIBKIS_INFOOBJECT_H
