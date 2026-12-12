// SPDX-License-Identifier: GPL-3.0-or-later
#include "KisWebsiteLanguages.h"
#include <KLocalizedString>

namespace KisWebsiteLanguages
{

QVector<Lang> getKritaOrgLanguages()
{
    // Hard-coded krita.org language data. These the languages available on the
    // website as of December 12 2026. The language display names should not be
    // translated, same as on the website.
    return {
        {QStringLiteral("en"), QStringLiteral("English")},
        {QStringLiteral("ca"), QStringLiteral("Català")},
        {QStringLiteral("ca-va"), QStringLiteral("Català (Valencià)")},
        {QStringLiteral("cs"), QStringLiteral("Český")},
        {QStringLiteral("de"), QStringLiteral("Deutsch")},
        {QStringLiteral("es"), QStringLiteral("Español")},
        {QStringLiteral("eo"), QStringLiteral("Esperanto")},
        {QStringLiteral("eu"), QStringLiteral("Euskara")},
        {QStringLiteral("fr"), QStringLiteral("Français")},
        {QStringLiteral("ga"), QStringLiteral("Gaeilge")},
        {QStringLiteral("it"), QStringLiteral("Italiano")},
        {QStringLiteral("lt"), QStringLiteral("Lietuvių")},
        {QStringLiteral("nl"), QStringLiteral("Nederlands")},
        {QStringLiteral("pt-pt"), QStringLiteral("Português")},
        {QStringLiteral("pt-br"), QStringLiteral("Português brasileiro")},
        {QStringLiteral("sk"), QStringLiteral("Slovenčina")},
        {QStringLiteral("sl"), QStringLiteral("Slovenščina")},
        {QStringLiteral("sv"), QStringLiteral("Svenska")},
        {QStringLiteral("tr"), QStringLiteral("Türkçe")},
        {QStringLiteral("ru"), QStringLiteral("Русский")},
        {QStringLiteral("uk"), QStringLiteral("Українська")},
        {QStringLiteral("he"), QStringLiteral("עברית")},
        {QStringLiteral("ar"), QStringLiteral("العربيّة")},
        {QStringLiteral("ko"), QStringLiteral("한국어")},
        {QStringLiteral("ja"), QStringLiteral("日本語")},
        {QStringLiteral("zh-tw"), QStringLiteral("正體中文")},
        {QStringLiteral("zh-cn"), QStringLiteral("简体中文")},
        {QStringLiteral("zh-hk"), QStringLiteral("繁體中文")},
    };
}

QString getAutoKritaOrgLang()
{
    QVector<Lang> langs = getKritaOrgLanguages();
    QString guess = getAutoNewsLang();
    for (const Lang &lang : langs) {
        if (lang.siteCode == guess) {
            return lang.siteCode;
        }
    }
    return QStringLiteral("en");
}

QString getAutoNewsLang()
{
    QStringList uiLangs = KLocalizedString::languages();
    QString primaryUiLang;
    if (!uiLangs.isEmpty()) {
        primaryUiLang = uiLangs.constFirst();
    }

    if (primaryUiLang.isEmpty() || primaryUiLang == QStringLiteral("en") || primaryUiLang == QStringLiteral("en_US")
        || primaryUiLang == QStringLiteral("en_GB")) {
        return QStringLiteral("en");
    } else if (primaryUiLang == QStringLiteral("jp")) {
        return QStringLiteral("ja");
    } else if (primaryUiLang == QStringLiteral("zh_CN")) {
        return QStringLiteral("zh-cn");
    } else if (primaryUiLang == QStringLiteral("zh_TW")) {
        return QStringLiteral("zh-tw");
    } else if (primaryUiLang == QStringLiteral("zh_HK")) {
        return QStringLiteral("zh-hk");
    } else {
        return primaryUiLang;
    }
}

} // namespace KisWebsiteLanguages
