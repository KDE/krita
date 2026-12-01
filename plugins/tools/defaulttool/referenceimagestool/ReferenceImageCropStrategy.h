/*
 * SPDX-FileCopyrightText: 2025 443 eb9 <443eb9@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef REFERENCE_IMAGE_CROP_STRATEGY_H
#define REFERENCE_IMAGE_CROP_STRATEGY_H

#include <KoInteractionStrategy.h>

#include "ReferenceImageCropCommand.h"

class KisReferenceImage;

class ReferenceImageCropStrategy : public KoInteractionStrategy
{
public:
    ReferenceImageCropStrategy(KoToolBase *tool,
                               KisReferenceImage *selection,
                               const QPointF &clicked,
                               KoFlake::SelectionHandle direction);
    ~ReferenceImageCropStrategy();

    void handleMouseMove(const QPointF &mouseLocation, Qt::KeyboardModifiers modifiers) override;
    KUndo2Command *createCommand() override;
    void finishInteraction(Qt::KeyboardModifiers modifiers) override;

private:
    QPointF m_start;
    KisReferenceImage *m_selectedShape;

    QRectF m_initialUnnormalizedCropRect;
    QSizeF m_shapeSize;
    QRectF m_initialCropRect;
    QRectF m_finalCropRect;
    QTransform m_unwindMatrix;
    bool m_top{false};
    bool m_left{false};
    bool m_bottom{false};
    bool m_right{false};
};

#endif
