/*
 * SPDX-FileCopyrightText: 2016 Laurent Valentin Jospin <laurent.valentin@famillejospin.ch>
 * SPDX-FileCopyrightText: 2021 Deif Lou <ginoba@gmail.com>
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#ifndef LIBKIS_INTPARSESPINBOX_H
#define LIBKIS_INTPARSESPINBOX_H

#include "kis_int_parse_spin_box.h"

#include "kritalibkis_export.h"
#include "libkis.h"

/*!
 * \class IntParseSpinBox
 * \inmodule KritaLibKIS
 * \brief The IntParseSpinBox class provides a spin box that can parse arithmetic expressions.
 *
 * IntParseSpinBox provides a spin box that can parse arthimetic expressions.
 * The widget itself is accessed with the widget() function.
 * \sa DoubleParseSpinBox, SliderSpinBox
 */
class KRITALIBKIS_EXPORT IntParseSpinBox : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY(IntParseSpinBox)

public:
    explicit IntParseSpinBox();
    ~IntParseSpinBox() override;

public Q_SLOTS:

    /*!
     * Returns the internal KisIntParseSpinBox as a QSpinBox so it may be added to a layout.
     */
    QSpinBox* widget() const;

    /*!
     * Calls setValue with the value (\a steps * QSpinBox::singleStep).
     */
    void stepBy(int steps);

    /*!
     * \fn void IntParseSpinBox::setValue(int value, bool overwriteExpression)
     * \fn void DoubleParseSpinBox::setValue(double value, bool overwriteExpression)
     * Sets the value of the spinbox to \a value.
     * 
     * This function clears the current expression and warning message
     * whenever the new value is different from the current one and the
     * line edit is not focused or is read-only.
     *
     * If \a overwriteExpression is true, the expression and warning message
     * will be cleared anyway. It is false by default so that a user editing
     * the expression won't be disrupted by any default call to this function.
     */
    void setValue(int value, bool overwriteExpression = false);

    /*!
     * \fn bool IntParseSpinBox::isLastValid() const
     * \fn bool DoubleParseSpinBox::isLastValid() const
     * Returns whether the last expression entered is a valid one.
     */
    bool isLastValid() const;

    /*!
     * \fn QString IntParseSpinBox::veryCleanText() const
     * \fn QString DoubleParseSpinBox::veryCleanText() const
     * Returns the result of QSpinBox::cleanText,
     * but child classes may reimplement it to further process ("clean up") the expression.
     */
    virtual QString veryCleanText() const;

Q_SIGNALS:
    /*!
     * \fn void IntParseSpinBox::errorWhileParsing(const QString &expr) const
     * \fn void DoubleParseSpinBox::errorWhileParsing(const QString &expr) const
     * Emitted when the last parsed expression \a expr is not valid.
     */
    void errorWhileParsing(const QString &expr) const;
    /*!
     * \fn void IntParseSpinBox::noMoreParsingError() const
     * \fn void DoubleParseSpinBox::noMoreParsingError() const
     * Emitted when the last parsed expression is valid and
     * the expression before was not valid.
     */
    void noMoreParsingError() const;

private:
    struct Private;
    Private *const d;

};

#endif // LIBKIS_INTPARSESPINBOX_H
