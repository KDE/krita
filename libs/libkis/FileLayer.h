/*
 *  SPDX-FileCopyrightText: 2017 Wolthera van Hövell tot Westerflier <griffinvalley@gmail.com>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */
#ifndef LIBKIS_FILELAYER_H
#define LIBKIS_FILELAYER_H

#include <QObject>
#include "Node.h"

#include <kis_types.h>

#include "kritalibkis_export.h"
#include "libkis.h"

/*!
 * \class FileLayer
 * \inmodule KritaLibKIS
 * \brief The FileLayer class provides a layer Node containing a reference to an external image.
 *
 * If the external image is updated, Krita will try to update the
 * file layer image as well.
 * \sa Document::createFileLayer
 */

class KRITALIBKIS_EXPORT FileLayer : public Node
{
    Q_OBJECT
    Q_DISABLE_COPY(FileLayer)

public:
    explicit FileLayer(KisImageSP image,
                        const QString name = QString(),
                        const QString baseName=QString(),
                        const QString fileName=QString(),
                        const QString scalingMethod=QString(),
                        const QString scalingFilter=QString(),
                        QObject *parent = 0);
    explicit FileLayer(KisFileLayerSP layer, QObject *parent = 0);
    ~FileLayer() override;
public Q_SLOTS:

    /*!
     * Returns "filelayer", this node's type.
     */
    QString type() const override;

    /*!
     * Sets the properties of the file layer.
     * \a fileName is the absolute file name of the referenced image,
     * \a scalingMethod is the \l scalingMethod,
     * \a scalingFilter is the \l {Krita::filterStrategies}{filter strategy}.
     */
    void setProperties(QString fileName, QString scalingMethod = QString("None"), QString scalingFilter = QString("Bicubic"));

    /*!
     * Reloads the referenced image file from disk.
     */
    void resetCache();

    /*!
     * Returns the full path of the referenced image file.
     */
    QString path() const;

    /*!
     * Returns how the referenced image is scaled.
     * \list
     *  \li \c{None} - Not scaled.
     *  \li \c{ToImageSize} - Scaled to the full image size.
     *  \li \c{ToImagePPI} - Scaled by the PPI of the image, keeping the physical dimensions the same.
     * \endlist
     */
    QString scalingMethod() const;

    /*!
     * \fn QString FileLayer::scalingFilter() const
     * \brief Returns the \l {Krita::filterStrategies}{filter strategy} with which the referenced image is scaled.
     */
    QString scalingFilter() const;

private:
    /*!
     * Returns a relative path for \a absolutePath, the absolute location of the file referenced,
     * relative to \a basePath, the location of the document.
     */
    QString getFileNameFromAbsolute(const QString &basePath, QString filePath);

    QString m_baseName;
};

#endif // LIBKIS_FILELAYER_H

