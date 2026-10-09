
/*
 *  SPDX-FileCopyrightText: 2017 Wolthera van Hövell tot Westerflier <griffinvalley@gmail.com>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */

#ifndef LIBKIS_PRESET_H
#define LIBKIS_PRESET_H

#include "kritalibkis_export.h"
#include "libkis.h"
#include "Resource.h"
#include <kis_types.h>
#include <kis_paintop_preset.h>

/*!
 * \class Preset
 * \inmodule KritaLibKIS
 * \brief The Preset class is a Resource that stores a brush preset.
 *
 * An example for printing the current brush preset and all its settings:
 *
 * \code [Python]
 * view = Krita.instance().activeWindow().activeView()
 * preset = Preset(view.currentBrushPreset())
 *
 * print(preset.toXML())
 * \endcode
 */
class KRITALIBKIS_EXPORT Preset : public QObject
{
public:
    /*
     * Creates a new Preset from \a resource.
     */
    Preset(Resource *resource);
    ~Preset() override;

    /*!
     * Returns the preset settings as a preset formatted XML.
     */
    QString toXML() const;

    /*!
     * Loads the preset settings from a preset formatted XML string \a xml.
     */
    void fromXML(const QString &xml);

private:
    struct Private;
    Private *const d;

    /*!
     * Returns a KisPaintOpPreset object back.
     */
    KisPaintOpPresetSP paintOpPreset();

};

#endif // LIBKIS_PRESET_H
