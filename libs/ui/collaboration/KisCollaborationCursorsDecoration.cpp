/*
 *  SPDX-FileCopyrightText: 2026 Krita Developers
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "KisCollaborationCursorsDecoration.h"

#include <QFontMetricsF>
#include <QPainter>
#include <QPainterPath>

#include "kis_coordinates_converter.h"
#include "KisView.h"

#include "KisCollaborationSession.h"

const QString KisCollaborationCursorsDecoration::Id = "collaborationCursors";

KisCollaborationCursorsDecoration::KisCollaborationCursorsDecoration(QPointer<KisView> view)
    : KisCanvasDecoration(Id, view)
{
    // the cursors are painted above the other decorations
    setPriority(100);
    setVisible(true);
}

KisCollaborationCursorsDecoration::~KisCollaborationCursorsDecoration()
{
}

void KisCollaborationCursorsDecoration::drawDecoration(QPainter &gc, const QRectF &updateArea, const KisCoordinatesConverter *converter, KisCanvas2 *canvas)
{
    Q_UNUSED(updateArea);
    Q_UNUSED(canvas);

    if (!view()) return;

    KisCollaborationSession *session = KisCollaborationSession::sessionForDocument(view()->document());
    if (!session) return;

    const qreal thickness = decorationThickness();

    // an arrow pointing to the top-left corner, like the usual mouse cursor
    QPainterPath arrow;
    arrow.moveTo(0, 0);
    arrow.lineTo(0, 16 * thickness);
    arrow.lineTo(4.5 * thickness, 12 * thickness);
    arrow.lineTo(11 * thickness, 12 * thickness);
    arrow.closeSubpath();

    gc.save();
    gc.resetTransform();
    gc.setRenderHint(QPainter::Antialiasing);

    const QFontMetricsF metrics(gc.font());

    Q_FOREACH (const KisCollaborationSession::Peer &peer, session->peers()) {
        if (!peer.cursorVisible) continue;

        const QPointF position = converter->imageToWidget(peer.cursorPosition);

        gc.setPen(QPen(Qt::white, thickness));
        gc.setBrush(peer.color);
        gc.drawPath(arrow.translated(position));

        const QRectF textRect = metrics.boundingRect(peer.name);
        const QRectF labelRect(position + QPointF(10 * thickness, 14 * thickness),
                               textRect.size() + QSizeF(8 * thickness, 4 * thickness));

        gc.setPen(Qt::NoPen);
        gc.drawRoundedRect(labelRect, 3 * thickness, 3 * thickness);

        gc.setPen(peer.color.lightnessF() > 0.6 ? Qt::black : Qt::white);
        gc.drawText(labelRect, Qt::AlignCenter, peer.name);
    }

    gc.restore();
}
