/*
 *  SPDX-FileCopyrightText: 2017 Boudewijn Rempt <boud@valdyas.org>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */
#ifndef PRESETCHOOSER_H
#define PRESETCHOOSER_H

#include <QObject>
#include <QWidget>

#include <kis_preset_chooser.h>

#include "kritalibkis_export.h"
#include "libkis.h"

class Resource;

/*!
 * \class PresetChooser
 * \inmodule KritaLibKIS
 * \brief The PresetChooser class provides a widget for selecting brush Presets.
 *
 * The widget provides for selecting brush presets. It has a tagging
 * bar and a filter field. It is not automatically synchronized with 
 * the currently selected preset in the current Windows.
 * Wraps the KisPresetChooser widget.
 */
class KRITALIBKIS_EXPORT PresetChooser : public KisPresetChooser
{
    Q_OBJECT
public:
    /*!
     * Creates a PresetChooser with parent \a parent.
     */
    PresetChooser(QWidget *parent = 0);
    ~PresetChooser() override {}

public Q_SLOTS:

    /*!
     * Selects the preset \a resource.
     */
    void setCurrentPreset(Resource *resource);

    /*!
     * Returns the currently selected preset as a Resource.
     */
    Resource *currentPreset() const;

Q_SIGNALS:

    /*!
     * Emitted when the preset \a resource is selected.
     */
    void presetSelected(Resource resource);

    /*!
     * Emitted when the already selected preset \a resource is clicked on.
     */
    void presetClicked(Resource resource);

private Q_SLOTS:

    void slotResourceSelected(KoResourceSP resource);
    void slotResourceClicked(KoResourceSP resource);
};

#endif // PRESETCHOOSER_H
