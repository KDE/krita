/*
 *  SPDX-FileCopyrightText: 2026 Dmitry Kazakov <dimula73@gmail.com>
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#ifndef KisPlatformPopupPositionInterface_H
#define KisPlatformPopupPositionInterface_H

#include <QObject>
#include <kritawidgetutils_export.h>

class QRect;
class QWidget;

/**
 * This is a wrapper interface class for the wl_positioner interface, which
 * is available in Qt only as a private API. The actual implementation of the
 * class is fetched from a curently used platform plugin.
 *
 * See the usage example of this class in WAYLAND_HACKING.md
 */
class KRITAWIDGETUTILS_EXPORT KisPlatformPopupPositionInterface : public QObject
{
    Q_OBJECT
public:
    enum PopupType {
        Default,
        ToolTip,
        ComboBox,
        Menu,
        SubMenu,
    };

public:
    explicit KisPlatformPopupPositionInterface(QObject *parent = nullptr);
    ~KisPlatformPopupPositionInterface() override;

    virtual bool supportsPopupPositionApi(QWidget *popup);
    virtual void positionPopup(QWidget *popup, const QRect &anchorRect, PopupType type);

    static KisPlatformPopupPositionInterface* createForCurrentPlatform();
};

#endif // KISPRIVATEPOPPOSITIONINTERFACE_H
