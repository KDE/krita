/*
 *  SPDX-FileCopyrightText: 2026 Krita Developers
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#ifndef KISCOLLABORATIONCURSORSDECORATION_H
#define KISCOLLABORATIONCURSORSDECORATION_H

#include <canvas/kis_canvas_decoration.h>

/**
 * Paints the cursors of the other users of the collaboration
 * session that shares the document of the view.
 */
class KisCollaborationCursorsDecoration : public KisCanvasDecoration
{
    Q_OBJECT
public:
    static const QString Id;

    KisCollaborationCursorsDecoration(QPointer<KisView> view);
    ~KisCollaborationCursorsDecoration() override;

protected:
    void drawDecoration(QPainter &gc, const QRectF &updateArea, const KisCoordinatesConverter *converter, KisCanvas2 *canvas) override;
};

#endif // KISCOLLABORATIONCURSORSDECORATION_H
