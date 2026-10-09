/*
 *  SPDX-FileCopyrightText: 2020 Deif Lou <ginoba@gmail.com>
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */
#ifndef LIBKIS_ANGLESELECTOR_H
#define LIBKIS_ANGLESELECTOR_H

#include "KisAngleSelector.h"

#include "kritalibkis_export.h"
#include "libkis.h"

/*!
 * \class AngleSelector
 * \inmodule KritaLibKIS
 * \brief The AngleSelector class provides a widget for selecting an angle.
 *
 * This class provides a widget that is a combination of an angle gauge and a QDoubleSpinBox,
 * used for selecting an angle in degrees.
 * The widget itself is accessed with the widget() function.
 */
class KRITALIBKIS_EXPORT AngleSelector : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY(AngleSelector)

public:
    explicit AngleSelector();
    ~AngleSelector() override;

public Q_SLOTS:

    /*!
     * Returns the internal KisAngleSelector as a QWidget, so it may be added to a layout.
     */
    QWidget* widget() const;

    /*!
     * Sets the current angle to \a newAngle.
     */
    void setAngle(qreal newAngle);

    /*!
     * Sets the current angle to the reset angle.
     * \sa resetAngle
     */
    void reset();

    /*!
     * Returns the current angle.
     */
    qreal angle() const;

    /*!
     * Returns the angle that the selected angle will snap to multiples of.
     * The default is 15 degrees.
     * \sa setSnapAngle
     */
    qreal snapAngle() const;

    /*!
     * Returns the angle that is used to reset the current angle.
     * The angle is reset when the user double-clicks on the widget, or when calling reset.
     */
    qreal resetAngle() const;

    /*!
     * Returns the amount of precision used by the angle.
     * The default is 2 decimal places.
     */
    int	decimals() const;

    /*!
     * Returns the maximum value for the angle.
     * The default is 360 degrees.
     * \sa setRange()
     */
    qreal maximum() const;

    /*!
     * Returns the minimum value for the angle.
     * The default is 0 degrees.
     * \sa setRange()
     */
    qreal minimum() const;

    /*!
     * Returns the spin box prefix text.
     * \sa QSpinBox::prefix
     */
    QString prefix() const;

    /*!
     * Returns whether the angle should wrap past the minimum and maximum angles.
     * \sa QAbstractSpinBox::wrapping
     */
    bool wrapping() const;

    /*!
     * Returns the mode describing how the flip options are shown.
     * The default is \c Buttons.
     */
    QString flipOptionsMode() const;

    /*!
     * Returns the shared height of the angle selector's internal widgets,
     * or 0 if each widget has its own default height.
     */
    int widgetsHeight() const;

    /*!
     * Returns the direction in which the angle increases in the angle gauge.
     */
    QString increasingDirection() const;

    /*!
     * Returns whether the spin box is flat (no border or background).
     * \sa useFlatSpinBox()
     */
    bool isUsingFlatSpinBox() const;

    /*!
     * Sets the angle that the selected angle will snap to multiples of to \a newSnapAngle.
     */
    void setSnapAngle(qreal newSnapAngle);

    /*!
     * Sets the angle used when resetting the angle to \a newResetAngle.
     * \sa reset()
     */
    void setResetAngle(qreal newResetAngle);

    /*!
     * Sets the amount of precision used by the angle to \a newNumberOfDecimals.
     * Setting this to 0 decimal places will effectively allow only integer degree angles.
     */
    void setDecimals(int newNumberOfDecimals);

    /*!
     * Sets the maximum value for the angle to \a newMaximum.
     * \sa setRange()
     */
    void setMaximum(qreal newMaximum);

    /*!
     * Sets the minimum value for the angle to \a newMinimum.
     * \sa setRange()
     */
    void setMinimum(qreal newMinimum);

    /*!
     * Sets the \a newMinimum and \a newMaximum values for the angle.
     * \sa setMinimum, setMaximum
     */
    void setRange(qreal newMinimum, qreal newMaximum);

    /*!
     * Sets the spin box prefix text \a newPrefix.
     * \sa QDoubleSpinBox::setPrefix
     */
    void setPrefix(const QString &newPrefix);

    /*!
     * Sets whether the angle should wrap past the minimum and maximum angles to \a newWrapping.
     * \sa QAbstractSpinBox::setWrapping
     */
    void setWrapping(bool newWrapping);

    /*!
     * Sets the mode in which the flip options should be shown to \a newMode.
     * Valid arguments:
     * \list
     * \li \c{NoFlipOptions} - There are no flip options available
     * \li \c{MenuButton} - The flip options are shown as a menu accessible via a options button
     * \li \c{Buttons} - The flip options are shown as individual buttons
     * \li \c{ContextMenu} - The flip options are shown only as a context menu when right-clicking the gauge widget
     * \endlist
     */
    void setFlipOptionsMode(QString newMode);

    /*!
     * Sets the shared height of this angle selector's internal widgets to \a newHeight.
     * A height of 0 will reset the widgets to their default heights.
     */
    void setWidgetsHeight(int newHeight);

    /*!
     * Sets the increasing direction in the angle gauge to \a newIncreasingDirection,
     * either \c CounterClockwise or \c Clockwise.
     */
    void setIncreasingDirection(QString newIncreasingDirection);

    /*!
     * Sets whether the spin box should be flat to \a newUseFlatSpinBox.
     * \sa isUsingFlatSpinBox
     */
    void useFlatSpinBox(bool newUseFlatSpinBox);

    /*!
     * \overload primary
     * Returns the closest coterminal angle to \a angle within the range
     * \a minimum, \a maximum, the closest value in the range if no coterminal angle exists,
     * or \a angle if it is already within the range.
     * \a ok is set to \c True if a coterminal angle exists in the range.
     *
     * A coterminal angle to the provided angle is one that differs
     * in size by an integer multiple of a turn (360 degrees).
     */
    static qreal closestCoterminalAngleInRange(qreal angle, qreal minimum, qreal maximum, bool *ok = nullptr);

    /*!
     * \overload
     * Returns the closest coterminal angle to \a angle within the range \l minimum, \l maximum.
     * \a ok is set to \c True if a coterminal angle exists in the range.
     */
    qreal closestCoterminalAngleInRange(qreal angle, bool *ok = nullptr) const;

    /*!
     * \overload
     * Returns \a angle flipped according to \a orientations.
     */
    static qreal flipAngle(qreal angle, Qt::Orientations orientations);

    /*!
     * \overload primary
     * Returns \a angle flipped according to \a orientations within the range \a minimum, \a maximum,
     * or the closest angle in range.
     * \a ok is set to \c True if the flipped angle was in range.
     */
    static qreal flipAngle(qreal angle, qreal minimum, qreal maximum, Qt::Orientations orientations, bool *ok = nullptr);

    /*!
     * Flips \l angle according to \a orientations, if the flipped angle is
     * within the range \l minimum, \l maximum.
     */
    void flip(Qt::Orientations orientations);

Q_SIGNALS:
    /*!
     * Emitted when the \a angle changes.
     */
    void angleChanged(qreal angle);

private:
    struct Private;
    Private *const d;

};

#endif // LIBKIS_ANGLESELECTOR_H
