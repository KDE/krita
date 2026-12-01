/*
 * SPDX-FileCopyrightText: 2025 443 eb9 <443eb9@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <KisReferenceImage.h>

#include "ReferenceImageCropCommand.h"
#include <kis_command_ids.h>

class ReferenceImageCropCommand::Private
{
public:
    Private(KisReferenceImage *image, const QRectF &oldCropRect, const QRectF &newCropRect)
        : image(image)
        , oldCropRect(oldCropRect)
        , newCropRect(newCropRect)
    {
    }

    KisReferenceImage *image;
    QRectF oldCropRect;
    QRectF newCropRect;
};

ReferenceImageCropCommand::ReferenceImageCropCommand(KisReferenceImage *image,
                                                     const QRectF &oldCropRect,
                                                     const QRectF &newCropRect,
                                                     KUndo2Command *parent)
    : KUndo2Command(kundo2_i18n("Crop Reference Image"), parent)
    , d(new Private(image, oldCropRect, newCropRect))
{
}

ReferenceImageCropCommand::~ReferenceImageCropCommand()
{
    delete d;
}

void ReferenceImageCropCommand::redo()
{
    d->image->setCropRect(d->newCropRect);
    d->image->update();
}

void ReferenceImageCropCommand::undo()
{
    d->image->setCropRect(d->oldCropRect);
    d->image->update();
}

int ReferenceImageCropCommand::id() const
{
    return KisCommandUtils::ReferenceImageCropCommandId;
}

bool ReferenceImageCropCommand::mergeWith(const KUndo2Command *other)
{
    const ReferenceImageCropCommand *otherCrop = dynamic_cast<const ReferenceImageCropCommand*>(other);

    if (!otherCrop || otherCrop->d->image != d->image) {
        return false;
    }

    d->newCropRect = otherCrop->d->newCropRect;
    return true;
}



