/*
 *  SPDX-FileCopyrightText: 2017 Wolthera van Hövell tot Westerflier <griffinvalley@gmail.com>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */
#ifndef LIBKIS_FILTERLAYER_H
#define LIBKIS_FILTERLAYER_H

#include <QObject>
#include "Node.h"
#include <Filter.h>
#include <Selection.h>

#include <kis_types.h>

#include "kritalibkis_export.h"
#include "libkis.h"
/*!
 * \class FilterLayer
 * \inmodule KritaLibKIS
 * \brief The FilterLayer class provides a layer Node that applies a Filter below it.
 *
 * A FilterLayer is a layer that applies a filter to the layers below it in the stack.
 * \sa Document::createFilterLayer
 */
class KRITALIBKIS_EXPORT FilterLayer : public Node
{
    Q_OBJECT
    Q_DISABLE_COPY(FilterLayer)

public:
    explicit FilterLayer(KisImageSP image, QString name, Filter &filter, Selection &selection, QObject *parent = 0);
    explicit FilterLayer(KisAdjustmentLayerSP layer, QObject *parent = 0);
    ~FilterLayer() override;
public Q_SLOTS:

    /*!
     * \fn QString FilterLayer::type() const
     * \brief Returns "filterlayer", this node's type.
     */
    QString type() const override;

    /*!
     * \fn void FilterLayer::setFilter(Filter &filter)
     * \brief Sets the filter to \a filter.
     */
    void setFilter(Filter &filter);

    /*!
     * \fn Filter * FilterLayer::filter()
     * \brief Returns the filter.
     */
    Filter * filter();
};

#endif // LIBKIS_FILTERLAYER_H

