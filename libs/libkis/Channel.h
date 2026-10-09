/*
 *  SPDX-FileCopyrightText: 2016 Boudewijn Rempt <boud@valdyas.org>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */
#ifndef LIBKIS_CHANNEL_H
#define LIBKIS_CHANNEL_H

#include <QObject>

#include "kritalibkis_export.h"
#include "libkis.h"

#include <KoChannelInfo.h>
#include <kis_node.h>

/*!
 * \class Channel
 * \inmodule KritaLibKIS
 * \brief The Channel class represents a single channel of a Node.
 *
 * A Channel represents one of a Node's color or alpha channels.
 * It can be used to change the visibility or retrieve the contents of
 * each channel in a node separately.
 */
class KRITALIBKIS_EXPORT Channel : public QObject
{
    Q_OBJECT

public:
    explicit Channel(KisNodeSP node, KoChannelInfo *channel, QObject *parent = 0);
    ~Channel() override;

    bool operator==(const Channel &other) const;
    bool operator!=(const Channel &other) const;

    /*!
     * Returns whether this channel is visible.
     */
    bool visible() const;

    /*!
     * Sets whether this channel is visible to \a value.
     */
    void setVisible(bool value);

    /*!
     * Returns the name of this channel.
     */
    QString name() const;

    /*!
     * Returns the position of the first byte of this channel in a pixel.
     */
    int position() const;

    /*!
     * Returns the number of bytes this channel takes.
     */
    int channelSize() const;

    /*!
     * Returns the exact bounds of the contents of this channel.
     * This can be smaller than the bounds of this channel's Node.
     */
    QRect bounds() const;

    /*!
     * Reads the pixels of this channel in the rectangle \a rect from this channel's Node
     * and returns the data as a byte array which may be empty.
     *
     * \note If the Node has 16 bits floating point depth, this returns 32 bits float;
     * the scripting API does not support half.
     *
     * \sa Node::pixelData
     */
    QByteArray pixelData(const QRect &rect) const;

    /*!
     * Writes the bytes \a data, which must have enough data for
     * (\a{rect}'s width * \a{rect}'s height) pixels containing data of \l channelSize,
     * into the channel's Node at \a{rect}'s position, if the Node has writable pixel data.
     *
     * \note If the Node has 16 bits floating point depth, this expects 32 bits float;
     * the scripting API does not support half.
     *
     * \sa Node::setPixelData
     */
    void setPixelData(QByteArray data, const QRect &rect);

private:

    struct Private;
    Private *const d;

};

#endif // LIBKIS_CHANNEL_H
