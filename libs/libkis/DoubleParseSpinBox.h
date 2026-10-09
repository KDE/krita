/*
 * SPDX-FileCopyrightText: 2016 Laurent Valentin Jospin <laurent.valentin@famillejospin.ch>
 * SPDX-FileCopyrightText: 2021 Deif Lou <ginoba@gmail.com>
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#ifndef LIBKIS_DOUBLEPARSESPINBOX_H
#define LIBKIS_DOUBLEPARSESPINBOX_H

#include "kis_double_parse_spin_box.h"

#include "kritalibkis_export.h"
#include "libkis.h"

/*!
 * \class DoubleParseSpinBox
 * \inmodule KritaLibKIS
 * \brief The DoubleParseSpinBox class provides a double spin box that can parse arithmetic expressions.
 *
 * DoubleParseSpinBox provides a double spin box that can parse arthimetic expressions.
 * The widget itself is accessed with the widget() function.
 * \sa IntParseSpinBox, DoubleSliderSpinBox
 */
class KRITALIBKIS_EXPORT DoubleParseSpinBox : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY(DoubleParseSpinBox)

public:
    explicit DoubleParseSpinBox();
    ~DoubleParseSpinBox() override;

// Most functions are documented in IntParseSpinBox.

public Q_SLOTS:
    /*!
     * Returns the internal KisDoubleParseSpinBox as a QDoubleSpinBox so it may be added to a layout.
     */
    QDoubleSpinBox* widget() const;

    /*!
     * Calls \l setValue with the value (\a steps * QDoubleSpinBox::singleStep).
     */
    void stepBy(int steps);

    void setValue(double value, bool overwriteExpression = false);

    bool isLastValid() const;

    virtual QString veryCleanText() const;

Q_SIGNALS:
    void errorWhileParsing(const QString &expr) const;
    void noMoreParsingError() const;

private:
    struct Private;
    Private *const d;

};

#endif // LIBKIS_DOUBLEPARSESPINBOX_H
