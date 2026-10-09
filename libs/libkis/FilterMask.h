/*
 *  SPDX-FileCopyrightText: 2017 Wolthera van Hövell tot Westerflier <griffinvalley@gmail.com>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */
#ifndef LIBKIS_FILTERMASK_H
#define LIBKIS_FILTERMASK_H

#include <QObject>
#include "Node.h"
#include "Filter.h"

#include <kis_types.h>

#include "kritalibkis_export.h"
#include "libkis.h"

/*!
 * \class FilterMask
 * \inmodule KritaLibKIS
 * \brief The FilterMask class is a Node that applies a Filter to an attached layer.
 *
 * A FilterMask is a mask that applies a filter to the layer it is attached to.
 * \sa Document::createFilterMask
 */

class KRITALIBKIS_EXPORT FilterMask : public Node
{
    Q_OBJECT
    Q_DISABLE_COPY(FilterMask)

public:
    explicit FilterMask(KisImageSP image, QString name, Filter &filter, QObject *parent = 0);
    explicit FilterMask(KisImageSP image, KisFilterMaskSP mask, QObject *parent=0);
    ~FilterMask() override;
public Q_SLOTS:

    /*!
     * Returns "filtermask", this node's type.
     */
    QString type() const override;

    /*!
     * Sets the filter to \a filter.
     */
    void setFilter(Filter &filter);

    /*!
     * Returns the filter.
     */
    Filter *filter();
};

#endif // LIBKIS_FILTERMASK_H


