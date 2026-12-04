/*
 *  SPDX-FileCopyrightText: 2026 Dmitry Kazakov <dimula73@gmail.com>
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */
#ifndef COLOR_TEST_UTIL_H
#define COLOR_TEST_UTIL_H

#include <KoColor.h>
#include <KoColorModelStandardIds.h>
#include <KoColorProfile.h>
#include <KoColorSpace.h>
#include <KoColorSpaceMaths.h>
#include <KoColorSpaceRegistry.h>

namespace TestUtil {

inline KoColor createColorU16(qreal redF, qreal greenF, qreal blueF, qreal alphaF, const KoColorSpace *colorSpace)
{
    KIS_ASSERT(colorSpace->colorModelId() == RGBAColorModelID);
    KIS_ASSERT(colorSpace->colorDepthId() == Integer16BitsColorDepthID);

    using namespace Arithmetic;

    auto scaleChannel = [](qreal value) -> quint16 {
        return qFuzzyCompare(value, 0.5) ? KoColorSpaceMathsTraits<quint16>::halfValue
                                         : qRound(qBound(0.0, value, 1.0) * unitValue<quint16>());
    };

    /**
     * Some composite ops reply on the halfValue to decide about the
     * processing they do, so we should make sure that float and uint16
     * modes use the same half-point in the test
     */
    const quint16 red = scaleChannel(redF);
    const quint16 green = scaleChannel(greenF);
    const quint16 blue = scaleChannel(blueF);
    const quint16 alpha = qRound(qBound(0.0, alphaF, 1.0) * unitValue<quint16>());

    KoColor c(colorSpace);
    quint16 *ptr = reinterpret_cast<quint16 *>(c.data());
    ptr[0] = blue;
    ptr[1] = green;
    ptr[2] = red;
    ptr[3] = alpha;
    return c;
};

inline KoColor createColorF32(qreal red, qreal green, qreal blue, qreal alpha, const KoColorSpace *colorSpace)
{
    KIS_ASSERT(colorSpace->colorModelId() == RGBAColorModelID);
    KIS_ASSERT(colorSpace->colorDepthId() == Float32BitsColorDepthID);

    KoColor result(colorSpace);

    QVector<float> colors;
    colors.resize(4);
    colors[0] = red;
    colors[1] = green;
    colors[2] = blue;
    colors[3] = alpha;

    colorSpace->fromNormalisedChannelsValue(result.data(), colors);

    return result;
};

inline bool compareColorInF32Space(const KoColor &lhsOrig, const KoColor &rhsOrig, float eps)
{
    KIS_ASSERT(*lhsOrig.colorSpace()->profile() == *rhsOrig.colorSpace()->profile());
    KIS_ASSERT(lhsOrig.colorSpace()->colorModelId() == RGBAColorModelID);
    KIS_ASSERT(rhsOrig.colorSpace()->colorModelId() == RGBAColorModelID);

    const KoColorSpace *referenceColorSpace = KoColorSpaceRegistry::instance()->colorSpace(RGBAColorModelID.id(), Float32BitsColorDepthID.id(), lhsOrig.colorSpace()->profile());

    KoColor lhs = lhsOrig.convertedTo(referenceColorSpace);
    KoColor rhs = rhsOrig.convertedTo(referenceColorSpace);

    const float *lhsPixel = reinterpret_cast<const float*>(lhs.data());
    const float *rhsPixel = reinterpret_cast<const float*>(rhs.data());

    QList<int> failedChannels;

    for (int i = 0; i < 4; i++) {
        if (qAbs(lhsPixel[i] - rhsPixel[i]) > eps) {
            failedChannels << i;
        }
    }

    if (!failedChannels.isEmpty()) {
        qDebug() << "Failed to compare pixels:";
        qDebug() << "    " << lhsOrig;
        qDebug() << "    " << rhsOrig;
        for (int i = 0; i < 4; i++) {
            qDebug() << "    ch:" << i << lhsPixel[i] << rhsPixel[i] << (failedChannels.contains(i) ? "*" : "");
        }
        return false;
    }

    return true;
}

} // TestUtil

#endif /* COLOR_TEST_UTIL_H */