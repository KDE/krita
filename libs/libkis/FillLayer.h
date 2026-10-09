/*
 *  SPDX-FileCopyrightText: 2017 Wolthera van Hövell tot Westerflier <griffinvalley@gmail.com>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */
#ifndef LIBKIS_FILLLAYER_H
#define LIBKIS_FILLLAYER_H

#include <QObject>
#include "Node.h"
#include <InfoObject.h>
#include <Selection.h>

#include <kis_types.h>

#include "kritalibkis_export.h"
#include "libkis.h"
/*!
 * \class FillLayer
 * \inmodule KritaLibKIS
 * \brief The FillLayer class provides a layer Node that fills the canvas.
 *
 * FillLayers use a special type of filters called generators
 * to fill the entire canvas with a color or pattern.
 *
 * For example, a "pattern" configuration should contain the
 * key "pattern" and value of the name of a pattern resource: "pattern" = "Cross01.pat".
 * A "color" configuration should contain the key "color" and the value
 * of a QColor or a string compatible with QColor::fromString()
 * or an XML description of the color, which can be derived from a ManagedColor.
 * \sa Document::createFillLayer
 */
class KRITALIBKIS_EXPORT FillLayer : public Node
{
    Q_OBJECT
    Q_DISABLE_COPY(FillLayer)

public:
    /*!
     * \internal
     * Creates a new FillLayer belonging to \a image with the generator plugin identified by \a name,
     * the configuration \a filterConfig which should be appropriate for the generator,
     * the Selection \a selection, and parent \a parent.
     */
    explicit FillLayer(KisImageSP image, QString name, KisFilterConfigurationSP filterConfig, Selection &selection, QObject *parent = 0);
    explicit FillLayer(KisGeneratorLayerSP layer, QObject *parent = 0);
    ~FillLayer() override;
public Q_SLOTS:

    /*!
     * Returns "filllayer", this node's type.
     */
    virtual QString type() const override;

    /*!
     * Sets this FillLayer's generator to the one identified by \a generatorName.
     * \a filterConfig should be a configuration appropriate for the generator.
     * Returns \c False if the generator could not be created.
     * \sa generatorName
     */
    bool setGenerator(const QString &generatorName, InfoObject *filterConfig);

    /*!
     * Returns the generator filter ID string.
     * \list
     * \li "color": Color
     * \li "gradient": Gradient
     * \li "multigrid": Multigrid
     * \li "pattern": Pattern
     * \li "screentone": Screentone
     * \li "seexpr": SeExpr, only if Krita was built with SeExpr
     * \li "simplex_noise": Simplex Noise
     * \endlist
     */
    QString generatorName();

    /*!
     * Returns the generator filter's configuration.
     */
    InfoObject *filterConfig();
};

#endif // LIBKIS_FILLLAYER_H
