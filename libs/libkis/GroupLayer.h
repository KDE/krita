/*
 *  SPDX-FileCopyrightText: 2017 Wolthera van Hövell tot Westerflier <griffinvalley@gmail.com>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */
#ifndef LIBKIS_GROUPLAYER_H
#define LIBKIS_GROUPLAYER_H

#include <QObject>
#include "Node.h"

#include <kis_types.h>

#include "kritalibkis_export.h"
#include "libkis.h"

/*!
 * \class GroupLayer
 * \inmodule KritaLibKIS
 * \brief The GroupLayer class provides a Node that can contain other layers.
 *
 * A GroupLayer contains other layers.
 * How the layers are composited depends on the value of passThroughMode.
 * \sa Document::createGroupLayer
 */
class KRITALIBKIS_EXPORT GroupLayer : public Node
{
    Q_OBJECT
    Q_DISABLE_COPY(GroupLayer)

public:
    explicit GroupLayer(KisImageSP image, QString name, QObject *parent = 0);
    explicit GroupLayer(KisGroupLayerSP layer, QObject *parent = 0);
    ~GroupLayer() override;
public Q_SLOTS:

    /*!
     * Returns "grouplayer", this node's type.
     */
    virtual QString type() const override;

    /*!
     * Sets passthrough mode to \a passthrough.
     * When passthrough mode is disabled, layers in the group
     * are composited together in isolation before being composited with the rest of the stack.
     * When it is enabled, the layers are composited normally with the rest of the stack.
     */
    void setPassThroughMode(bool passthrough);

    /*!
     * Returns whether passthrough mode is enabled.
     */
    bool passThroughMode() const;
};

#endif // LIBKIS_GROUPLAYER_H

