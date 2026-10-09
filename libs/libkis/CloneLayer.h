/*
 *  SPDX-FileCopyrightText: 2017 Wolthera van Hövell tot Westerflier <griffinvalley@gmail.com>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */
#ifndef LIBKIS_CLONELAYER_H
#define LIBKIS_CLONELAYER_H

#include <QObject>
#include "Node.h"

#include <kis_types.h>

#include "kritalibkis_export.h"
#include "libkis.h"

/*!
 * \class CloneLayer
 * \inmodule KritaLibKIS
 * \brief The CloneLayer class provides a layer Node that is a clone of another.
 *
 * A CloneLayer is a reference to another layer in the image.
 * If the original layer is updated, the clone layer will update too.
 * \sa Document::createCloneLayer
 */

class KRITALIBKIS_EXPORT CloneLayer : public Node
{
    Q_OBJECT
    Q_DISABLE_COPY(CloneLayer)

public:
    explicit CloneLayer(KisImageSP image, QString name, KisLayerSP source, QObject *parent = 0);

    /*!
     * \internal
     * Creates a CloneLayer from the KisCloneLayerSP \a layer with the parent \a parent.
     */
    explicit CloneLayer(KisCloneLayerSP layer, QObject *parent = 0);
    ~CloneLayer() override;
public Q_SLOTS:

    /*!
     * Returns "clonelayer", this node's type.
     */
    virtual QString type() const override;

    /*!
     * Returns the Node this clone layer is referencing.
     */
    Node* sourceNode() const;

    /*!
     * Sets the reference source of this clone layer to \a node.
     */
    void setSourceNode(Node* node);
};

#endif // LIBKIS_PAINTLAYER_H

