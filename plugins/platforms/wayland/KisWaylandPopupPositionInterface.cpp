/*
 *  SPDX-FileCopyrightText: 2026 Dmitry Kazakov <dimula73@gmail.com>
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "KisWaylandPopupPositionInterface.h"

#if QT_VERSION >= QT_VERSION_CHECK(6, 11, 0)
#define HAVE_QT_PRIVATE_TOOLTIP_POSITION_API
#endif

#ifdef HAVE_QT_PRIVATE_TOOLTIP_POSITION_API
#include <QWidget>
#include <QtWaylandClient/private/qwaylandwindow_p.h>

namespace {

QNativeInterface::Private::QWaylandWindow::WindowType toWaylandWindowType(
    KisPlatformPopupPositionInterface::PopupType type)
{
    using WaylandWindow = QNativeInterface::Private::QWaylandWindow;

    switch (type) {
    case KisPlatformPopupPositionInterface::Default:
        return WaylandWindow::Default;
    case KisPlatformPopupPositionInterface::ToolTip:
        return WaylandWindow::ToolTip;
    case KisPlatformPopupPositionInterface::ComboBox:
        return WaylandWindow::ComboBox;
    case KisPlatformPopupPositionInterface::Menu:
        return WaylandWindow::Menu;
    case KisPlatformPopupPositionInterface::SubMenu:
        return WaylandWindow::SubMenu;
    }

    return WaylandWindow::Default;
}

}
#endif

KisWaylandPopupPositionInterface::KisWaylandPopupPositionInterface(QObject *parent)
    : KisPlatformPopupPositionInterface(parent)
{
}

bool KisWaylandPopupPositionInterface::supportsPopupPositionApi(QWidget *popup)
{
#ifdef HAVE_QT_PRIVATE_TOOLTIP_POSITION_API
    auto waylandWindow = dynamic_cast<QNativeInterface::Private::QWaylandWindow *>(popup->windowHandle()->handle());
    return bool(waylandWindow);
#else
    return false;
#endif
}

void KisWaylandPopupPositionInterface::positionPopup(QWidget *popup, const QRect &anchorRect, PopupType type)
{
#ifdef HAVE_QT_PRIVATE_TOOLTIP_POSITION_API
    auto waylandWindow = dynamic_cast<QNativeInterface::Private::QWaylandWindow *>(popup->windowHandle()->handle());
    waylandWindow->setParentControlGeometry(anchorRect);
    waylandWindow->setExtendedWindowType(toWaylandWindowType(type));
#else
    Q_UNUSED(popup);
    Q_UNUSED(anchorRect);
    Q_UNUSED(type);
#endif
}