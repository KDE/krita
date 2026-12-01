/*
 * SPDX-FileCopyrightText: 2025 443 eb9 <443eb9@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <KisReferenceImage.h>
#include <KoCanvasBase.h>
#include <KoSelection.h>
#include <KoSnapGuide.h>
#include <KoToolBase.h>

#include "ReferenceImageCropStrategy.h"

ReferenceImageCropStrategy::ReferenceImageCropStrategy(KoToolBase *tool,
                                                       KisReferenceImage *selection,
                                                       const QPointF &clicked,
                                                       KoFlake::SelectionHandle direction)
    : KoInteractionStrategy(tool)
{
    m_selectedShape = selection;
    m_start = clicked;

    // clang-format off
    switch (direction) {
    case KoFlake::TopMiddleHandle:
        m_start = 0.5 * (selection->absolutePosition(KoFlake::TopLeft) + selection->absolutePosition(KoFlake::TopRight));
        m_top = true; m_bottom = false; m_left = false; m_right = false;
        break;
    case KoFlake::TopRightHandle:
        m_start = selection->absolutePosition(KoFlake::TopRight);
        m_top = true; m_bottom = false; m_left = false; m_right = true;
        break;
    case KoFlake::RightMiddleHandle:
        m_start = 0.5 * (selection->absolutePosition(KoFlake::TopRight) + selection->absolutePosition(KoFlake::BottomRight));
        m_top = false; m_bottom = false; m_left = false; m_right = true;
        break;
    case KoFlake::BottomRightHandle:
        m_start = selection->absolutePosition(KoFlake::BottomRight);
        m_top = false; m_bottom = true; m_left = false; m_right = true;
        break;
    case KoFlake::BottomMiddleHandle:
        m_start = 0.5 * (selection->absolutePosition(KoFlake::BottomRight) + selection->absolutePosition(KoFlake::BottomLeft));
        m_top = false; m_bottom = true; m_left = false; m_right = false;
        break;
    case KoFlake::BottomLeftHandle:
        m_start = selection->absolutePosition(KoFlake::BottomLeft);
        m_top = false; m_bottom = true; m_left = true; m_right = false;
        break;
    case KoFlake::LeftMiddleHandle:
        m_start = 0.5 * (selection->absolutePosition(KoFlake::BottomLeft) + selection->absolutePosition(KoFlake::TopLeft));
        m_top = false; m_bottom = false; m_left = true; m_right = false;
        break;
    case KoFlake::TopLeftHandle:
        m_start = selection->absolutePosition(KoFlake::TopLeft);
        m_top = true; m_bottom = false; m_left = true; m_right = false;
        break;
    default:
        Q_ASSERT(0); // illegal 'corner'
    }
    // clang-format on

    m_unwindMatrix = selection->absoluteTransformation().inverted();
    m_initialCropRect = selection->cropRect();
    m_initialUnnormalizedCropRect = selection->unnormalizedCropRect();
    m_shapeSize = selection->size();

    tool->canvas()->snapGuide()->setIgnoredShapes({selection});
}

ReferenceImageCropStrategy::~ReferenceImageCropStrategy()
{
}

void ReferenceImageCropStrategy::handleMouseMove(const QPointF &mouseLocation, Qt::KeyboardModifiers modifiers)
{
    QPointF newPoint = tool()->canvas()->snapGuide()->snap(mouseLocation, modifiers);
    QPointF distance = m_unwindMatrix.map(newPoint) - m_unwindMatrix.map(m_start);

    QRectF r = m_initialUnnormalizedCropRect; // Shorten name
    qreal newLeft = r.left();
    qreal newTop = r.top();
    qreal newRight = r.right();
    qreal newBottom = r.bottom();

    const qreal minSizeMargin = 5.0; // px

    if (m_left) {
        newLeft = qBound(0.0, r.left() + distance.x(), r.right() - minSizeMargin);
    } else if (m_right) {
        newRight = qBound(r.left() + minSizeMargin, r.right() + distance.x(), m_shapeSize.width());
    }

    if (m_top) {
        newTop = qBound(0.0, r.top() + distance.y(), r.bottom() - minSizeMargin);
    } else if (m_bottom) {
        newBottom = qBound(r.top() + minSizeMargin, r.bottom() + distance.y(), m_shapeSize.height());
    }

    QRectF cropRect = QRectF(newLeft / m_shapeSize.width(),
                             newTop / m_shapeSize.height(),
                             (newRight - newLeft) / m_shapeSize.width(),
                             (newBottom - newTop) / m_shapeSize.height());

    if (cropRect.isValid()) {
        m_finalCropRect = cropRect;
        m_selectedShape->setCropRect(cropRect);
        m_selectedShape->update();
    }
}

void ReferenceImageCropStrategy::finishInteraction(Qt::KeyboardModifiers modifiers)
{
    Q_UNUSED(modifiers);
}

KUndo2Command *ReferenceImageCropStrategy::createCommand()
{
    return m_finalCropRect != m_initialCropRect
        ? new ReferenceImageCropCommand(m_selectedShape, m_initialCropRect, m_finalCropRect)
        : nullptr;
}
