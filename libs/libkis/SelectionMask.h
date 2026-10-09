/*
 *  SPDX-FileCopyrightText: 2017 Wolthera van Hövell tot Westerflier <griffinvalley@gmail.com>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */
#ifndef LIBKIS_SELECTIONMASK_H
#define LIBKIS_SELECTIONMASK_H

#include <QObject>
#include "Node.h"

#include <kis_types.h>

#include "kritalibkis_export.h"
#include "libkis.h"

/*!
 * \class SelectionMask
 * \inmodule KritaLibKIS
 * \brief The SelectionMask class provides a mask Node that stores a Selection.
 *
 * A SelectionMask stores a local selection.
 * \sa Document::createSelectionMask
 */
class KRITALIBKIS_EXPORT SelectionMask : public Node
{
    Q_OBJECT
    Q_DISABLE_COPY(SelectionMask)

public:
    explicit SelectionMask(KisImageSP image, QString name, QObject *parent = 0);
    explicit SelectionMask(KisImageSP image, KisSelectionMaskSP mask, QObject *parent = 0);
    ~SelectionMask() override;
public Q_SLOTS:

    /*!
     * Returns "selectionmask", this node's type.
     */
    virtual QString type() const override;

    /*!
     * Returns the Selection.
     */
    Selection *selection() const;

    /*!
     * Sets the selection to \a selection.
     */
    void setSelection(Selection *selection);
};

#endif // LIBKIS_SELECTIONMASK_H

