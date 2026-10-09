/*
 *  SPDX-FileCopyrightText: 2026 Riki
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */
#ifndef LIBKIS_STROKE_POINT_H
#define LIBKIS_STROKE_POINT_H

#include <QPointF>

#include "kritalibkis_export.h"

/*!
 * \class StrokePoint
 * \inmodule KritaLibKIS
 * \brief The StrokePoint class is an artifical input event sample for painting.
 * 
 * This class can be used in conjunction with \l {Node::paintPolylineStroke}{Node.paintPolylineStroke}
 * to paint brushstrokes taking advantage of brush sensor input.
 */
class KRITALIBKIS_EXPORT StrokePoint
{
public:
    /*!
     * Creates a StrokePoint with \a position,
     * \a pressure, \a xTilt, \a yTilt, \a rotation, \a tangentialPressure, \a time, \a speed.
     * \sa position, xTilt, yTilt, rotation, tangentialPressure, time, speed
     */
    StrokePoint(const QPointF &position = QPointF(),
                qreal pressure = 1.0,
                qreal xTilt = 0.0,
                qreal yTilt = 0.0,
                qreal rotation = 0.0,
                qreal tangentialPressure = 0.0,
                qreal time = 0.0,
                qreal speed = 0.0)
        : m_position(position)
        , m_pressure(pressure)
        , m_xTilt(xTilt)
        , m_yTilt(yTilt)
        , m_rotation(rotation)
        , m_tangentialPressure(tangentialPressure)
        , m_time(time)
        , m_speed(speed)
    {
    }

    /*!
     * Returns the position of the paint event in subpixel accuracy.
     */
    const QPointF &position() const { return m_position; }
    /*!
     * Returns the pen pressure, which should be a value between 0 and 1.
     */
    qreal pressure() const { return m_pressure; }
    /*!
     * Returns the horizontal tilt of the pen, which should be a value between 0 and 1.
     */
    qreal xTilt() const { return m_xTilt; }
    /*!
     * Returns the vertical tilt of the pen, which should be a value between 0 and 1.
     */
    qreal yTilt() const { return m_yTilt; }
    /*!
     * Returns the rotation in degrees.
     */
    qreal rotation() const { return m_rotation; }
    /*!
     * Returns the tangential pressure, that is, rate for an airbrush device.
     */
    qreal tangentialPressure() const { return m_tangentialPressure; }
    /*!
     * Returns the time since the beginning of the stroke in milliseconds.
     */
    qreal time() const { return m_time; }
    /*!
     * Returns the speed, which should be a value between 0 and 1.
     */
    qreal speed() const { return m_speed; }

    /*!
     * Sets the position of the paint event in subpixel accuracy to \a value.
     */
    void setPosition(const QPointF &value) { m_position = value; }
    /*!
     * Sets the pen pressure to \a value, which should be a value between 0 and 1.
     */
    void setPressure(qreal value) { m_pressure = value; }
    /*!
     * Sets the horizontal tilt of the pen to \a value, which should be a value between 0 and 1.
     */
    void setXTilt(qreal value) { m_xTilt = value; }
    /*!
     * Sets the vertical tilt of the pen to \a value, which should be a value between 0 and 1.
     */
    void setYTilt(qreal value) { m_yTilt = value; }
    /*!
     * Sets the rotation to \a value in degrees.
     */
    void setRotation(qreal value) { m_rotation = value; }
    /*!
     * Sets the tangential pressure that is, rate for an airbrush device, to \a value.
     */
    void setTangentialPressure(qreal value) { m_tangentialPressure = value; }
    /*!
     * Sets the time since the beginning of the stroke to \a value in milliseconds.
     */
    void setTime(qreal value) { m_time = value; }
    /*!
     * Sets the speed to \a value, which should be a value between 0 and 1.
     */
    void setSpeed(qreal value) { m_speed = value; }

private:
    QPointF m_position;
    qreal m_pressure;
    qreal m_xTilt;
    qreal m_yTilt;
    qreal m_rotation;
    qreal m_tangentialPressure;
    qreal m_time;
    qreal m_speed;
};

#endif
