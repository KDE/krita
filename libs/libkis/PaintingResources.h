/*
 *  SPDX-FileCopyrightText: 2020 Scott Petrovic <scottpetrovic@gmail.com>
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */
#ifndef LIBKIS_PAINTINGRESOURCES_H
#define LIBKIS_PAINTINGRESOURCES_H

#include "kis_figure_painting_tool_helper.h"

/*!
 * \namespace PaintingResources
 * \inmodule KritaLibKIS
 * \brief The PaintingResources class sets up information for painting strokes.
 *
 * \sa Node::paintLine()
 */
namespace PaintingResources
{

    /*!
     * \brief The appearance of the stroke.
     *
     * \list
     * \li \c{None}: No stroke.
     * \li \c{ForegroundColor}: Stroke painted with the foreground color.
     * \li \c{BackgroundColor}: Stroke painted with the background color.
     * \endlist
     */
    const QStringList StrokeStyle = {
        "None",             // 0 = KisToolShapeUtils::StrokeStyle::StrokeStyleNone
        "ForegroundColor",  //     KisToolShapeUtils::StrokeStyle::StrokeStyleForeground
        "BackgroundColor"   //     KisToolShapeUtils::StrokeStyle::StrokeStyleBackground
    };

    /*!
     * \brief The appearance of the fill.
     *
     * \list
     * \li \c{None}: No fill.
     * \li \c{ForegroundColor}: Fill painted with the foreground color.
     * \li \c{BackgroundColor}: Fill painted with the background color.
     * \li \c{Pattern}: Fill painted with the pattern.
     * \endlist
     * \sa defaultStrokeStyle, defaultFillStyle
     */
    const QStringList FillStyle = {
        "None",             // 0 = KisToolShapeUtils::FillStyle::FillStyleNone
        "ForegroundColor",  //     KisToolShapeUtils::FillStyle::FillStyleForegroundColor
        "BackgroundColor",  //     KisToolShapeUtils::FillStyle::FillStyleBackgroundColor
        "Pattern"           //     KisToolShapeUtils::FillStyle::FillStylePattern
    };

    // These are set in Node.sip
    /*!
     * \brief The default stroke style, \c{ForegroundColor}.
     */
    const QString defaultStrokeStyle = "ForegroundColor";
    /*!
     * \brief The default fill style, \c{None}.
     */
    const QString defaultFillStyle = "None";

    KisFigurePaintingToolHelper createHelper(KisImageWSP image,
                                             KisNodeSP node,
                                             const QString strokeStyle = defaultStrokeStyle,
                                             const QString fillStyle = defaultFillStyle);

};

#endif // LIBKIS_PAINTINGRESOURCES_H
