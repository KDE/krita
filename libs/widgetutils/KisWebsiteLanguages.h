// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef __KISWEBSITELANGUAGES_H_
#define __KISWEBSITELANGUAGES_H_
#include <QString>
#include <QVector>
#include <kritawidgetutils_export.h>

namespace KisWebsiteLanguages
{

struct KRITAWIDGETUTILS_EXPORT Lang {
    const QString siteCode;
    const QString name;
};

KRITAWIDGETUTILS_EXPORT QVector<Lang> getKritaOrgLanguages();

KRITAWIDGETUTILS_EXPORT QString getAutoKritaOrgLang();

KRITAWIDGETUTILS_EXPORT QString getAutoNewsLang();

} // namespace KisWebsiteLanguages

#endif
