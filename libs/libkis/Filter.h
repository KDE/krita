/*
 *  SPDX-FileCopyrightText: 2016 Boudewijn Rempt <boud@valdyas.org>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */
#ifndef LIBKIS_FILTER_H
#define LIBKIS_FILTER_H

#include <QObject>

#include "kritalibkis_export.h"
#include "libkis.h"
#include <kis_filter_configuration.h>

/*!
 * \class Filter
 * \inmodule KritaLibKIS
 * \brief The Filter class provides a filter and its configuration.
 *
 * A filter is identified by an internal name.
 * The configuration for each filter is defined as an InfoObject.
 *
 * The list of available filters can be found by calling \l {Krita::filters}{Krita.filters}.
 */
class KRITALIBKIS_EXPORT Filter : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY(Filter)

public:
    /*!
     * Creates an empty filter object.
     * Until a name is set, the filter cannot be applied.
     */
    explicit Filter();
    ~Filter() override;

    bool operator==(const Filter &other) const;
    bool operator!=(const Filter &other) const;

public Q_SLOTS:

    /*!
     * Returns the internal name of this filter.
     */
    QString name() const;

    /*!
     * Sets this filter to use the filter identified by \a name.
     */
    void setName(const QString &name);

    /*!
     * Returns this filter's configuration.
     */
    InfoObject* configuration() const;

    /*!
     * Sets this filter's configuration to \a value.
     */
    void setConfiguration(InfoObject* value);

    /*!
     * Applies this filter to \a node in a rectangle
     * described by position \a x, \a y and width \a w and height \a h,
     * where the position is in image coordinates and not relative to the node.
     * Returns \c True if the filter was applied successfully, or
     * \c False if the filter could not be applied because the node is locked or
     * does not have an editable paint device.
     */
    bool apply(Node *node, int x, int y, int w, int h);

    /*!
     * Starts this filter on \a node in a rectangle
     * described by position \a x, \a y and width \a w and height \a h,
     * where the position is in image coordinates and not relative to the node.
     * Returns \c False if the filter could not be applied.
     */
    bool startFilter(Node *node, int x, int y, int w, int h);

private:
    friend class FilterLayer;
    friend class FilterMask;

    struct Private;
    Private *const d;

    KisFilterConfigurationSP filterConfig();

};

#endif // LIBKIS_FILTER_H
