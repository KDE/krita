/*
 *  SPDX-FileCopyrightText: 2026 Dmitry Kazakov <dimula73@gmail.com>
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "KisPlatformPopupPositionInterface.h"

#include <KoPluginLoader.h>
#include <kpluginfactory.h>
#include <QApplication>

KisPlatformPopupPositionInterface::KisPlatformPopupPositionInterface(QObject *parent)
    : QObject(parent)
{
}

KisPlatformPopupPositionInterface::~KisPlatformPopupPositionInterface()
{
}

bool KisPlatformPopupPositionInterface::supportsPopupPositionApi(QWidget *popup)
{
    Q_UNUSED(popup);
    return false;
}

void KisPlatformPopupPositionInterface::positionPopup(QWidget *popup, const QRect &anchorRect, PopupType type)
{
    Q_UNUSED(popup);
    Q_UNUSED(anchorRect);
    Q_UNUSED(type);
}

KisPlatformPopupPositionInterface* KisPlatformPopupPositionInterface::createForCurrentPlatform()
{
    KisPlatformPopupPositionInterface *result = nullptr;

    KPluginFactory *factory = KoPluginLoader::instance()->loadSinglePlugin(
        std::make_pair("X-Krita-PlatformId", QApplication::platformName()),
        "Krita/PlatformPlugin");

    if (factory) {
        result = factory->create<KisPlatformPopupPositionInterface>();
    }

    if (!result) {
        result = new KisPlatformPopupPositionInterface();
    }

    return result;
}
