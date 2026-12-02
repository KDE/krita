/*
 *  SPDX-FileCopyrightText: 2026 Dmitry Kazakov <dimula73@gmail.com>
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#ifndef KISWAYLANDPOPUPPOSITIONINTERFACE_H
#define KISWAYLANDPOPUPPOSITIONINTERFACE_H

#include <KisPlatformPopupPositionInterface.h>

class QRect;
class QWidget;

class KisWaylandPopupPositionInterface : public KisPlatformPopupPositionInterface
{
public:
    KisWaylandPopupPositionInterface(QObject *parent = nullptr);

    bool supportsPopupPositionApi(QWidget *popup) override;
    void positionPopup(QWidget *popup, const QRect &anchorRect, PopupType type) override;
};

#endif // KISWAYLANDPOPUPPOSITIONINTERFACE_H
