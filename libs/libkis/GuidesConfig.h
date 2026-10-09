/*
 *  SPDX-FileCopyrightText: 2024 Grum999 <grum999@grum.fr>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */
#ifndef LIBKIS_GUIDESCONFIG_H
#define LIBKIS_GUIDESCONFIG_H

#include <QObject>
#include "kis_guides_config.h"

#include "kritalibkis_export.h"
#include "libkis.h"

/*!
 * \class GuidesConfig
 * \inmodule KritaLibKIS
 * \brief The GuidesConfig class provides a Document's guides configuration.
 *
 * Guides configurations are per-document.
 * \sa Document::guidesConfig
 */
class KRITALIBKIS_EXPORT GuidesConfig : public QObject
{
    Q_OBJECT

public:
    GuidesConfig(KisGuidesConfig *guidesConfig);

    /*!
     * Creates a new, empty GuidesConfig with parent \a parent.
     */
    explicit GuidesConfig(QObject *parent = 0);
    ~GuidesConfig() override;

    bool operator==(const GuidesConfig &other) const;
    bool operator!=(const GuidesConfig &other) const;

public Q_SLOTS:

    /*!
     * Returns the color of the guides.
     */
    QColor color() const;

    /*!
     * Sets the color of the guides to \a color.
     */
    void setColor(const QColor &color) const;

    /*!
     * Returns the guides' lines' type:
     * \list
     * \li \c{solid}
     * \li \c{dashed}
     * \li \c{dot}
     * \endlist
     */
    QString lineType() const;

    /*!
     * Sets the guides' lines' type to \a lineType.
     */
    void setLineType(const QString &lineType);

    /*!
     * Returns whether this configuration contains any guides.
     */
    bool hasGuides() const;

    /*!
     * Returns whether this guides configuration's guides' positions match
     * that of \a guideConfig.
     */
    bool hasSamePositionAs(const GuidesConfig &guideConfig) const;

    /*!
     * Returns a list of the positions of the horizontal guides.
     */
    QList<qreal> horizontalGuides() const;

    /*!
     * Sets the positions of the horizontal guides to \a lines.
     */
    void setHorizontalGuides(const QList<qreal> &lines);

    /*!
     * Returns a list of the positions of the vertical guides.
     */
    QList<qreal> verticalGuides() const;

    /*!
     * Sets the positions of the vertical guides to \a lines.
     */
    void setVerticalGuides(const QList<qreal> &lines);

    /*!
     * Loads the guides configuration from \a xmlContent, a string containing an XML document.
     * Returns whether loading was successful.
     * \sa toXml
     */
    bool fromXml(const QString &xmlContent) const;

    /*!
     * Returns the guides configuration as a string containing an XML document.
     * \sa fromXml
     */
    QString toXml() const;

    /*!
     * Removes all guides from this configuration.
     */
    void removeAllGuides();

    /*!
     * Returns whether the guides are visible.
     */
    bool visible() const;

    /*!
     * Sets whether the guides are visible to \a value.
     */
    void setVisible(const bool value);

    /*!
     * Returns whether the guides are locked.
     */
    bool locked() const;

    /*!
     * Sets whether the guides are locked to \a locked.
     */
    void setLocked(const bool locked);

    /*!
     * Returns whether snap to guides is active.
     */
    bool snap() const;

    /*!
     * Sets whether snap to guides is active to \a snap.
     */
    void setSnap(const bool snap);

private:
    friend class Document;

    KisGuidesConfig guidesConfig() const;

private:
    struct Private;
    Private *d;

};

#endif // LIBKIS_GUIDESCONFIG_H
