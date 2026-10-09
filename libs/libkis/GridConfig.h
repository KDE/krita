/*
 *  SPDX-FileCopyrightText: 2024 Grum999 <grum999@grum.fr>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */
#ifndef LIBKIS_GRIDCONFIG_H
#define LIBKIS_GRIDCONFIG_H

#include <QObject>
#include "kis_grid_config.h"

#include "kritalibkis_export.h"
#include "libkis.h"

/*!
 * \class GridConfig
 * \inmodule KritaLibKIS
 * \brief The GridConfig class provides a Document's grid configuration.
 *
 * Grid configurations are per-document.
 * \sa Document::gridConfig
 */
class KRITALIBKIS_EXPORT GridConfig : public QObject
{
    Q_OBJECT

public:
    GridConfig(KisGridConfig *guidesConfig);

    /*!
     * Creates a new, empty GridConfig with parent \a parent.
     */
    explicit GridConfig(QObject *parent = 0);
    ~GridConfig() override;

    bool operator==(const GridConfig &other) const;
    bool operator!=(const GridConfig &other) const;

public Q_SLOTS:

    /*!
     * Returns whether the grid is visible.
     */
    bool visible() const;

    /*!
     * Sets whether the grid is visible to \a visible.
     */
    void setVisible(bool visible);

    /*!
     * Returns whether snap to grid is active.
     */
    bool snap() const;

    /*!
     * Sets whether snap to grid is active to \a snap.
     */
    void setSnap(bool snap);

    /*!
     * Returns the grid's offset in pixels from the origin of the document.
     */
    QPoint offset() const;

    /*!
     * Sets the grid's offset in pixels from the origin of the document
     * to \a offset, which should have x and y in the range 0 to 500.
     */
    void setOffset(QPoint offset);

    /*!
     * Returns the grid spacing in pixels for a rectangular grid.
     */
    QPoint spacing() const;

    /*!
     * Sets the grid spacing in pixels for a rectangular grid
     * to \a spacing, which should have x and y greater than 0.
     */
    void setSpacing(QPoint spacing);

    /*!
     * Returns whether horizontal grid spacing is active for a rectangular grid.
     */
    bool spacingActiveHorizontal() const;

    /*!
     * Sets whether horizontal grid spacing is active for a rectangular grid to \a active.
     */
    void setSpacingActiveHorizontal(bool active);

    /*!
     * Returns whether vertical grid spacing is active for a rectangular grid.
     */
    bool spacingActiveVertical() const;

    /*!
     * Sets whether vertical grid spacing is active for a rectangular grid to \a active.
     */
    void setSpacingActiveVertical(bool active);

    /*!
     * Returns the number of subdivisions in a rectangular grid.
     */
    int subdivision() const;

    /*!
     * Sets the number of subdivisions in a rectangular grid to
     * \a subdivision, which should be between 1 and 10.
     */
    void setSubdivision(int subdivision);

    /*!
     * Returns the left angle in degrees for an isometric grid.
     */
    qreal angleLeft() const;

    /*!
     * Sets the left angle of an isometric grid to \a angleLeft in degrees,
     * which should be between 0 and 89.
     * \sa angleLeftActive
     */
    void setAngleLeft(qreal angleLeft);

    /*!
     * Returns the right angle in degrees for an isometric grid.
     */
    qreal angleRight() const;

    /*!
     * Sets the right angle of an isometric grid to \a angleRight in degrees,
     * which should be between 0 and 89.
     * \sa angleRightActive
     */
    void setAngleRight(qreal angleRight);

    /*!
     * Returns whether the left angle of an isometric grid is active.
     * \sa angleLeft
     */
    bool angleLeftActive() const;

    /*!
     * Sets whether the left angle of an isometric grid is active to \a active.
     */
    void setAngleLeftActive(bool active);

    /*!
     * Returns whether the right angle of an isometric grid is active.
     * \sa angleRight
     */
    bool angleRightActive() const;

    /*!
     * Sets whether the right angle of an isometric grids is active to \a active.
     */
    void setAngleRightActive(bool active);

    /*!
     * Returns the grid cell spacing in pixels for a legacy isometric grid.
     */
    int cellSpacing() const;

    /*!
     * Sets the grid cell spacing for a legacy isometric grid to \a cellSpacing in pixels,
     * which should be between 10 and 1000.
     */
    void setCellSpacing(int cellSpacing);

    /*!
     * Returns the grid cell border size in pixels for an isometric grid.
     */
    int cellSize() const;

    /*!
     * Sets the grid cell border size for an isometric grid to \a cellSize in pixels,
     * which should be between 10 and 1000.
     */
    void setCellSize(int cellSize);

    /*!
     * Returns the current grid type of the document:
     * \list
     * \li \c{rectangular}
     * \li \c{isometric}
     * \li \c{isometric_legacy}
     * \endlist
     */
    QString type() const;

    /*!
     * Sets current grid type of the document to \a gridType.
     */
    void setType(const QString &gridType);

    /*!
     * Returns whether the aspect ratio of the offset values is locked.
     */
    bool offsetAspectLocked() const;

    /*!
     * Sets whether the aspect ratio of the offset values is locked to \a offsetAspectLocked.
     */
    void setOffsetAspectLocked(bool offsetAspectLocked);

    /*!
     * Returns whether the aspect ratio of the spacing values
     * of a rectangular grid is locked.
     */
    bool spacingAspectLocked() const;

    /*!
     * Sets whether the aspect ratio of the spacing values
     * of a rectangular grid is locked to \a spacingAspectLocked.
     */
    void setSpacingAspectLocked(bool spacingAspectLocked);

    /*!
     * Returns whether the aspect ratio of the angle values
     * of an isometric or legacy isometric grid is locked.
     */
    bool angleAspectLocked() const;

    /*!
     * Sets whether the aspect ratio of the angle values
     * of an isometric or legacy isometric grid is locked to \a angleAspectLocked.
     */
    void setAngleAspectLocked(bool angleAspectLocked);

    /*!
     * Returns the grid's main line's type:
     * \list
     * \li \c{solid}
     * \li \c{dashed}
     * \li \c{dotted}
     * \endlist
     */
    QString lineTypeMain() const;

    /*!
     * Sets the grid's main line's type to \a lineType.
     */
    void setLineTypeMain(const QString &lineType);

    /*!
     * Returns the grid's subdivision line's type for rectangular grids.
     * \sa lineTypeMain
     */
    QString lineTypeSubdivision() const;

    /*!
     * Sets the grid's subdivision line's type for rectangular grids to \a lineType.
     * \sa lineTypeMain
     */
    void setLineTypeSubdivision(const QString &lineType);

    /*!
     * Returns the grid's vertical line's type for isometric grids:
     * \list
     * \li \c{solid}
     * \li \c{dashed}
     * \li \c{dotted}
     * \li \c{none}
     * \endlist
     */
    QString lineTypeVertical() const;

    /*!
     * Sets the grid's vertical line's type for isometric grids to \a lineType.
     */
    void setLineTypeVertical(const QString &lineType);

    /*!
     * Returns the grid's main line's color.
     */
    QColor colorMain() const;

    /*!
     * Sets the grid's main line's color to \a colorMain.
     */
    void setColorMain(QColor colorMain);

    /*!
     * Returns the grid's subdivision line's color for a rectangular grid.
     */
    QColor colorSubdivision() const;

    /*!
     * Sets the grid's subdivision line's color for a rectangular grid to \a colorSubdivision.
     */
    void setColorSubdivision(QColor colorSubdivision);

    /*!
     * Returns the grid's vertical line's color for an isometric grid.
     */
    QColor colorVertical() const;

    /*!
     * Sets the grid's vertical line's color for an isometric grid to \a colorVertical.
     */
    void setColorVertical(QColor colorVertical);

    /*!
     * Loads the grid configuration from \a xmlContent, a string containing an XML document.
     * Returns whether loading was successful.
     * \sa toXml
     */
    bool fromXml(const QString &xmlContent) const;

    /*!
     * Returns the grid configuration as a string containing an XML document.
     * \sa fromXml
     */
    QString toXml() const;


private:
    friend class Document;

    KisGridConfig gridConfig() const;

private:
    struct Private;
    Private *d;

};

#endif // LIBKIS_GRIDCONFIG_H
