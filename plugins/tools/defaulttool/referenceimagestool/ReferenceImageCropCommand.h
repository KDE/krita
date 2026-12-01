/*
 * SPDX-FileCopyrightText: 2025 443 eb9 <443eb9@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef REFERENCE_IMAGE_CROP_COMMAND_H
#define REFERENCE_IMAGE_CROP_COMMAND_H

#include <kundo2command.h>

class KisReferenceImage;

class ReferenceImageCropCommand : public KUndo2Command
{
public:
    ReferenceImageCropCommand(KisReferenceImage *image, const QRectF &oldCropRect, const QRectF &newCropRect, KUndo2Command *parent = nullptr);
    ~ReferenceImageCropCommand();
    void undo() override;
    void redo() override;

    int id() const override;
    bool mergeWith(const KUndo2Command *other) override;

private:
    class Private;
    Private *d;
};

#endif
