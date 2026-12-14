/*
 *  SPDX-FileCopyrightText: 2026 Krita Developers
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#ifndef KISCOLLABORATIONTEST_H
#define KISCOLLABORATIONTEST_H

#include <simpletest.h>

class KisCollaborationTest : public QObject
{
    Q_OBJECT
private Q_SLOTS:
    void initTestCase();
    void testUpdateSerialization();
    void testJoin();
    void testWrongPassword();
    void testPainting();
    void testLayerStructure();
    void testNodeProperties();
    void testUndo();
    void testConcurrentPainting();
    void testThreeUsers();
    void testImageSizeAndColorSpace();
    void testGuides();
    void testMasks();
    void testVectorLayer();
    void testAnimationFrames();
    void testCursors();
    void testLeave();
};

#endif // KISCOLLABORATIONTEST_H
