/*
 * SPDX-FileCopyrightText: 2010 Justin Noel <justin@ics.com>
 * SPDX-FileCopyrightText: 2021 Deif Lou <ginoba@gmail.com>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#ifndef LIBKIS_SLIDERSPINBOX_H
#define LIBKIS_SLIDERSPINBOX_H

#include "kis_slider_spin_box.h"
#include "IntParseSpinBox.h"
#include "DoubleParseSpinBox.h"

#include "kritalibkis_export.h"
#include "libkis.h"

template <typename SpinBoxTypeTP, typename BaseSpinBoxTypeTP>
class KisSliderSpinBoxPrivate;

/*!
 * \class SliderSpinBox
 * \inmodule KritaLibKIS
 * \brief The SliderSpinBox class provides combination of a slider and spin box.
 *
 * This class is a wrapper around KisSliderSpinBox, a spinbox in which 
 * you can click and drag to set the value, with a slider like bar displayed
 * inside. The widget itself is accessed with the widget() function.
 * 
 * The value can be set by click and dragging with the mouse or pen or by
 * typing in with the keyboard. To enter the edit mode, in which the keyboard
 * can be used, one has to right-click inside the spinbox or click and hold
 * the pointer inside or press the enter key. To leave the edit mode, one
 * can press the enter key again, in which case the value is committed, or
 * press the escape key, in which case the value is rejected.
 * 
 * When dragging with the pointer, one can fine tune the value by dragging
 * far away vertically from the spinbox. The farther the pointer is, the
 * slower the value will change. If the pointer is inside the spinbox plus
 * a certain margin, the value will not be scaled.
 * By pressing the shift key the slow down will be even more pronounced and
 * by pressing the control key the value will snap to the increment set by
 * \l setFastSliderStep. The two keys can be used at the same time.
 * 
 * A "soft range" can be set to make the slider display only a sub-range of the
 * spinbox range. This way one can have a large range but display and set with
 * the pointer and with more precision only the most commonly used sub-set
 * of values.
 * A value outside the "soft range" can be set by entering the edit
 * mode and using the keyboard.
 * The "soft range" is considered valid if the "soft maximum" is greater than
 * the "soft minimum".
 *
 * \sa DoubleSliderSpinBox, IntParseSpinBox
 */
class KRITALIBKIS_EXPORT SliderSpinBox : public IntParseSpinBox
{
    Q_OBJECT
    Q_DISABLE_COPY(SliderSpinBox)


public:
    explicit SliderSpinBox();
    ~SliderSpinBox() override;

public Q_SLOTS:

    /*!
     * Returns the internal KisSliderSpinBox as a QWidget so it may be added to a layout.
     */
    QWidget* widget() const;

    /*!
     * \fn int SliderSpinBox::fastSliderStep() const
     * \fn double DoubleSliderSpinBox::fastSliderStep() const
     * Returns the value to the multiples of which the spinbox value snaps when
     * the control key is pressed.
     */
    int fastSliderStep() const;

    /*!
     * \fn int SliderSpinBox::softMinimum() const
     * \fn double DoubleSliderSpinBox::softMinimum() const
     * Returns the minimum value of the soft range.
     * \sa setSoftRange, softMaximum
     */
    int softMinimum() const;

    /*!
     * \fn int SliderSpinBox::softMaximum() const
     * \fn double DoubleSliderSpinBox::softMaximum() const
     * Returns the maximum value of the soft range.
     * \sa setSoftRange, softMinimum
     */
    int softMaximum() const;

    /*!
     * \fn bool SliderSpinBox::isDragging() const
     * \fn bool DoubleSliderSpinBox::isDragging() const
     * Returns whether the user is currently dragging the slider with the pointer.
     */
    bool isDragging() const;

    /*!
     * \fn void SliderSpinBox::setValue(int newValue)
     * \fn void DoubleSliderSpinBox::setValue(double newValue)
     * Sets the value to \a newValue.
     */
    void setValue(int newValue);

    /*!
     * Sets the \a newMinimum and \a newMaximum values of the range,
     * computing a new fast slider step if \a computeNewFastSliderStep is true.
     * The soft range will be adapted to fit inside the new range.
     * \sa setMinimum, setMaximum
     */
    void setRange(int newMinimum, int newMaximum, bool computeNewFastSliderStep = true);

    /*!
     * \fn void SliderSpinBox::setMinimum(int newMinimum, bool computeNewFastSliderStep)
     * \fn void DoubleSliderSpinBox::setMinimum(double newMinimum, bool computeNewFastSliderStep)
     * Sets the minimum value of the range to \a newMinimum,
     * computing a new fast slider step if \a computeNewFastSliderStep is true.
     * The soft range will be adapted to fit inside the new range.
     * \sa setRange, setMaximum
     */
    void setMinimum(int newMinimum, bool computeNewFastSliderStep = true);

    /*!
     * \fn void SliderSpinBox::setMaximum(int newMaximum, bool computeNewFastSliderStep)
     * \fn void DoubleSliderSpinBox::setMaximum(double newMaximum, bool computeNewFastSliderStep)
     * Sets the maximum value of the range to \a newMaximum
     * computing a new fast slider step if \a computeNewFastSliderStep is true.
     * The soft range will be adapted to fit inside the new range.
     * \sa setRange, setMinimum
     */
    void setMaximum(int newMaximum, bool computeNewFastSliderStep = true);

    /*!
     * \fn void SliderSpinBox::setExponentRatio(double newExponentRatio)
     * \fn void DoubleSliderSpinBox::setExponentRatio(double newExponentRatio)
     * Sets the exponent used by a power function to modify the values
     * as a function of the horizontal position.
     * 
     * This allows having more values concentrated in one side of the
     * slider than the other.
     * \a newExponentRatio the new exponent to be used by the power function
     */
    void setExponentRatio(qreal newExponentRatio);

    /*!
     * \fn void SliderSpinBox::setBlockUpdateSignalOnDrag(bool newBlockUpdateSignalOnDrag)
     * \fn void DoubleSliderSpinBox::setBlockUpdateSignalOnDrag(bool newBlockUpdateSignalOnDrag)
     * Sets whether the spinbox should not emit signals when dragging the
     * slider to \a newBlockUpdateSignalOnDrag.
     * 
     * This is useful to prevent multiple updates when changing the value if
     * the update operation is costly.
     * A valueChanged signal will be emitted when the pointer is released from
     * the slider.
     */
    void setBlockUpdateSignalOnDrag(bool newBlockUpdateSignalOnDrag);

    /*!
     * \fn void SliderSpinBox::setFastSliderStep(int newFastSliderStep)
     * \fn void DoubleSliderSpinBox::setFastSliderStep(double newFastSliderStep)
     * Sets the value the multiples of which the spinbox value snaps when
     * the control key is pressed to \a newFastSliderStep.
     */
    void setFastSliderStep(int newFastSliderStep);

    /*!
     * \fn void SliderSpinBox::setSoftRange(int newSoftMinimum, int newSoftMaximum)
     * \fn void DoubleSliderSpinBox::setSoftRange(double newSoftMinimum, double newSoftMaximum)
     * Sets the \a newSoftMinimum and the \a newSoftMaximum values of the soft range.
     * \sa setSoftMinimum, setSoftMaximum
     */
    void setSoftRange(int newSoftMinimum, int newSoftMaximum);

    /*!
     * \fn void SliderSpinBox::setSoftMinimum(int newSoftMinimum)
     * \fn void DoubleSliderSpinBox::setSoftMinimum(double newSoftMinimum)
     * Sets the minimum value of the soft range to \a newSoftMinimum.
     * \sa setSoftRange, setSoftMaximum
     */
    void setSoftMinimum(int newSoftMinimum);

    /*!
     * \fn void SliderSpinBox::setSoftMaximum(int newSoftMaximum)
     * \fn void DoubleSliderSpinBox::setSoftMaximum(double newSoftMaximum)
     * Sets the maximum value of the soft range to \a newSoftMaximum.
     * \sa setSoftRange, setSoftMinimum
     */
    void setSoftMaximum(int newSoftMaximum);

Q_SIGNALS:
    /*!
     * \fn void SliderSpinBox::draggingFinished()
     * \fn void DoubleSliderSpinBox::draggingFinished()
     * Emitted when dragging is finished.
     */
    void draggingFinished();

private:
    struct Private;
    Private *const d;
};

/*!
 * \class DoubleSliderSpinBox
 * \inmodule KritaLibKIS
 * \brief The DoubleSliderSpinBox provide a combination of a slider and double spin box.
 *
 * This class is a wrapper around KisDoubleSliderSpinBox, a spinbox in
 * which you can click and drag to set the value, with a slider like bar
 * displayed inside. The widget itself is accessed with the widget() function.
 * 
 * \sa SliderSpinBox, DoubleParseSpinBox
 */
class KRITALIBKIS_EXPORT DoubleSliderSpinBox : public DoubleParseSpinBox
{
    Q_OBJECT
    Q_DISABLE_COPY(DoubleSliderSpinBox)

public:
    explicit DoubleSliderSpinBox();
    ~DoubleSliderSpinBox() override;

// Most functions are documented in SliderSpinBox.

public Q_SLOTS:

    /*!
     * Returns the internal KisDoubleSliderSpinBox as a QWidget, so it may be added to a layout.
     */
    QWidget* widget() const;

    qreal fastSliderStep() const;
    qreal softMinimum() const;
    qreal softMaximum() const;
    bool isDragging() const;

    void setValue(double newValue);

    /*!
     * Sets the \a newMinimum and the \a newMaximum values of the range,
     * computing a new fast slider step if \a computeNewFastSliderStep is true.
     * Sets the number of decimals shown to \a newNumberOfDecimals.
     * The soft range will be adapted to fit inside the new range.
     * \sa setMinimum, setMaximum
     */
    void setRange(double newMinimum, double newMaximum, int newNumberOfDecimals = 0, bool computeNewFastSliderStep = true);

    void setMinimum(double newMinimum, bool computeNewFastSliderStep = true);
    void setMaximum(double newMaximum, bool computeNewFastSliderStep = true);
    void setExponentRatio(double newExponentRatio);
    void setBlockUpdateSignalOnDrag(bool newBlockUpdateSignalOnDrag);
    void setFastSliderStep(double newFastSliderStep);
    void setSoftRange(double newSoftMinimum, double newSoftMaximum);
    void setSoftMinimum(double newSoftMinimum);
    void setSoftMaximum(double newSoftMaximum);

Q_SIGNALS:
    void draggingFinished();

private:
    struct Private;
    Private *const d;
};

#endif // LIBKIS_SLIDERSPINBOX_H
