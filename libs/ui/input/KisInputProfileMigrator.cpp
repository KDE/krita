/*
 * SPDX-FileCopyrightText: 2022 Sharaf Zaman <shzam@sdf.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#include "KisInputProfileMigrator.h"

#include <QDebug>
#include <QSet>

#include <KisMpl.h>

#include <KConfig>
#include <KConfigGroup>
#include <KoResourcePaths.h>

#include <kis_assert.h>

#include "input/kis_temporary_straight_ruler_action.h"
#include "input/kis_tool_invocation_action.h"
#include "kis_abstract_input_action.h"
#include "kis_input_profile_manager.h"
#include "kis_shortcut_configuration.h"
#include "kis_pan_action.h"
#include "kis_zoom_and_rotate_action.h"

#include <algorithm>

KisInputProfileMigrator::~KisInputProfileMigrator()
{
}

KisInputProfileMigratorFrom5::KisInputProfileMigratorFrom5(KisInputProfileManager *manager)
    : m_manager(manager)
{
    // FIXME(sh_zam): Should we declare this as "the default profile" somewhere?
    const QStringList profiles =
        KoResourcePaths::findAllAssets("data", "input/*.profile", KoResourcePaths::Recursive)
            .filter("kritadefault.profile");

    if (!profiles.empty()) {
        // This will be from the install location, so *has* to be the default, see KoResourcePaths for the
        // order in which it returns locations.
        m_defaultProfile = profiles.last();
    } else {
        qWarning() << "Default profile does not exist anywhere!";
    }
}

KisInputProfileMigratorFrom5::~KisInputProfileMigratorFrom5()
{
}

QList<KisShortcutConfiguration> KisInputProfileMigratorFrom5::defaultTouchShortcuts()
{
    QList<KisShortcutConfiguration> shortcuts = getShortcutsFromProfile(m_defaultProfile, m_manager);
    filterShortcuts(shortcuts, [](KisShortcutConfiguration shortcut) {
        return shortcut.type() == KisShortcutConfiguration::TouchGestureType ||
            shortcut.type() == KisShortcutConfiguration::NativeGestureType;
    });

    return shortcuts;
}

template <typename Func>
void KisInputProfileMigratorFrom5::filterShortcuts(QList<KisShortcutConfiguration> &shortcuts, Func pred)
{
    auto it = shortcuts.begin();
    while (it != shortcuts.end()) {
        KisShortcutConfiguration shortcut = *it;
        if (pred(shortcut)) {
            ++it;
        } else {
            it = shortcuts.erase(it);
        }
    }
}

QList<KisShortcutConfiguration> KisInputProfileMigrator::getShortcutsFromProfile(QString profile, KisInputProfileManager *manager)
{
    QList<KisShortcutConfiguration> shortcuts;

    KConfig config(profile, KConfig::SimpleConfig);

    const QList<KisAbstractInputAction *> actions = manager->actions();
    for (const auto action : actions) {
        if (!config.hasGroup(action->id())) {
            continue;
        }

        KConfigGroup group = config.group(action->id());
        for (const auto &groupEntry : group.entryMap()) {
            KisShortcutConfiguration shortcut;

            shortcut.setAction(action);
            if (shortcut.unserialize(groupEntry)) {
                shortcuts.append(shortcut);
            }
        }
    }
    return shortcuts;
}

QList<KisShortcutConfiguration> KisInputProfileMigratorFrom5::migrate(const ProfileEntry &profile)
{
    QList<KisShortcutConfiguration> shortcuts = getShortcutsFromProfile(profile.fullpath, m_manager);

    // we ignore the touch shortcuts, because they're from an older version
    filterShortcuts(shortcuts, [](KisShortcutConfiguration shortcut) {
        return shortcut.type() != KisShortcutConfiguration::TouchGestureType
            && shortcut.type() != KisShortcutConfiguration::NativeGestureType;
    });

    // now we add the default new shortcuts -- this should complete the migration.
    shortcuts.append(defaultTouchShortcuts());

    return shortcuts;
}


KisInputProfileMigratorFrom6::KisInputProfileMigratorFrom6(KisInputProfileManager *manager)
    : m_manager(manager)
{

}

KisInputProfileMigratorFrom6::~KisInputProfileMigratorFrom6()
{

}

QList<KisShortcutConfiguration> KisInputProfileMigratorFrom6::migrate(const ProfileEntry &profile)
{
    /**
     * Firstly, remove all native gesture shortcuts, since they change
     * semantics in Version 7
     */

    auto shortcuts = getShortcutsFromProfile(profile.fullpath, m_manager);
    for (auto it = shortcuts.begin(); it != shortcuts.end();) {
        if (it->type() == KisShortcutConfiguration::NativeGestureType) {
            it = shortcuts.erase(it);
        } else {
            ++it;
        }
    }

    for (auto it = shortcuts.begin(); it != shortcuts.end();) {
        if (it->type() == KisShortcutConfiguration::MouseWheelType
            && it->wheel() == KisShortcutConfiguration::WheelReserved_0) {
            it = shortcuts.erase(it);
        } else {
            ++it;
        }
    }

    auto actions = m_manager->actions();

    {
       /**
        * Now add the default connection between native gestures and
        * "Zoom and Rotate Canvas" action
        */

        auto it = std::find_if(actions.begin(), actions.end(), kismpl::mem_equal_to(&KisAbstractInputAction::id, "Zoom and Rotate Canvas"));
        KIS_SAFE_ASSERT_RECOVER_RETURN_VALUE(it != actions.end(), shortcuts);

        KisShortcutConfiguration newNativeGestureShortcut;
        newNativeGestureShortcut.setAction(*it);
        newNativeGestureShortcut.setType(KisShortcutConfiguration::NativeGestureType);
        newNativeGestureShortcut.setNativeGesture(KisShortcutConfiguration::PinchGesture);
        newNativeGestureShortcut.setMode(KisZoomAndRotateAction::PanAndZoomAndRotateMode);
        shortcuts.append(newNativeGestureShortcut);
    }

    {
       /**
        * Now add the default connection between native scroll and
        * "Pan Canvas" action
        */

        auto it = std::find_if(actions.begin(), actions.end(), kismpl::mem_equal_to(&KisAbstractInputAction::id, "Pan Canvas"));
        KIS_SAFE_ASSERT_RECOVER_RETURN_VALUE(it != actions.end(), shortcuts);

        KisShortcutConfiguration newNativeGestureShortcut;
        newNativeGestureShortcut.setAction(*it);
        newNativeGestureShortcut.setType(KisShortcutConfiguration::NativeGestureType);
        newNativeGestureShortcut.setNativeGesture(KisShortcutConfiguration::TouchpadScroll);
        newNativeGestureShortcut.setMode(KisPanAction::PanModeShortcut);
        shortcuts.append(newNativeGestureShortcut);
    }

    return shortcuts;
}

KisInputProfileMigratorFrom7::KisInputProfileMigratorFrom7(KisInputProfileManager *manager)
    : m_manager(manager)
{
}

KisInputProfileMigratorFrom7::~KisInputProfileMigratorFrom7()
{
}

QList<KisShortcutConfiguration> KisInputProfileMigratorFrom7::migrate(const ProfileEntry &profile)
{
    return migrateShortcuts(getShortcutsFromProfile(profile.fullpath, m_manager));
}

QList<KisShortcutConfiguration> KisInputProfileMigratorFrom7::migrateShortcuts(QList<KisShortcutConfiguration> shortcuts)
{
    auto actions = m_manager->actions();
    auto actionIt = std::find_if(actions.begin(), actions.end(), kismpl::mem_equal_to(&KisAbstractInputAction::id, "Temporary Straight Ruler"));
    KIS_SAFE_ASSERT_RECOVER_RETURN_VALUE(actionIt != actions.end(), shortcuts);

    KisAbstractInputAction *rulerAction = *actionIt;
    bool removedLineTool = false;

    for (auto it = shortcuts.begin(); it != shortcuts.end();) {
        if (it->action()->id() == "Tool Invocation" &&
            it->mode() == KisToolInvocationAction::LineToolShortcut &&
            it->type() == KisShortcutConfiguration::MouseButtonType &&
            it->keys() == QList<Qt::Key>{Qt::Key_V} &&
            it->buttons() == Qt::LeftButton) {

            it = shortcuts.erase(it);
            removedLineTool = true;
        } else {
            ++it;
        }
    }

    if (!removedLineTool) {
        return shortcuts;
    }

    KisShortcutConfiguration rulerShortcut;
    rulerShortcut.setAction(rulerAction);
    rulerShortcut.setMode(KisTemporaryStraightRulerAction::NormalShortcut);
    rulerShortcut.setType(KisShortcutConfiguration::MouseButtonType);
    rulerShortcut.setKeys({Qt::Key_V});
    rulerShortcut.setButtons(Qt::LeftButton);
    shortcuts.append(rulerShortcut);

    const QSet<Qt::Key> shiftV = {Qt::Key_Shift, Qt::Key_V};

    const bool shiftVTaken = std::any_of(shortcuts.begin(), shortcuts.end(),
        [&](const KisShortcutConfiguration &s) {
            const QList<Qt::Key> keys = s.keys();
            return s.type() == KisShortcutConfiguration::MouseButtonType &&
                   s.buttons() == Qt::LeftButton &&
                   QSet<Qt::Key>(keys.begin(), keys.end()) == shiftV;
        });

    if (!shiftVTaken) {
        KisShortcutConfiguration angleRulerShortcut;
        angleRulerShortcut.setAction(rulerAction);
        angleRulerShortcut.setMode(KisTemporaryStraightRulerAction::SnapToAngleShortcut);
        angleRulerShortcut.setType(KisShortcutConfiguration::MouseButtonType);
        angleRulerShortcut.setKeys({Qt::Key_Shift, Qt::Key_V});
        angleRulerShortcut.setButtons(Qt::LeftButton);
        shortcuts.append(angleRulerShortcut);
    }

    return shortcuts;
}