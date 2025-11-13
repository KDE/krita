#include <KisReferenceImage.h>

#include "ReferenceImageCropCommand.h"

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
    : KUndo2Command(parent)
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
