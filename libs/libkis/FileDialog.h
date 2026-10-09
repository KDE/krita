/*
 *  SPDX-FileCopyrightText: 2013-2014 Yue Liu <yue.liu@mail.com>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
*/

#ifndef LIBKIS_FILEDIALOG_H
#define LIBKIS_FILEDIALOG_H

#include "kritalibkis_export.h"

#include <QDialog>

/*!
 * \class FileDialog
 * \inmodule KritaLibKIS
 * \brief The FileDialog class provides a Krita file dialog.
 *
 * FileDialog respects Krita's "Don't use native file dialogs" setting.
 * It is a wrapper around KoFileDialog, which is a wrapper around QFileDialog.
 */
class KRITALIBKIS_EXPORT FileDialog : public QDialog
{
    Q_OBJECT
    Q_DISABLE_COPY(FileDialog)

public:
    /*!
     * \enum FileDialog::DialogType
     * \value OpenFile
     *        Open a single file
     * \value OpenFiles
     *        Open multiple files
     * \value OpenDirectory
     *        Open a directory
     * \value ImportFile
     *        Open a single existing file
     * \value ImportFiles
     *        Open multiple existing files
     * \value ImportDirectory
     *        Open an existing directory
     * \value SaveFile
     *        Save a single file
     */
    enum DialogType
    {
        OpenFile,
        OpenFiles,
        OpenDirectory,
        ImportFile,
        ImportFiles,
        ImportDirectory,
        SaveFile
    };

    /*!
     * Creates a new FileDialog with parent \a parent and DialogType \a type.
     * The file dialog's name \a dialogName will be used to open
     * the file dialog in the last open location, instead of the specified directory.
     */
    FileDialog(QWidget *parent = nullptr,
               const FileDialog::DialogType type = DialogType::OpenFile,
               const QString &dialogName = "");

    ~FileDialog() override;

    /*!
     * Sets the text in the dialog's title bar to \a caption.
     * Not all native dialogs show this.
     */
    void setCaption(const QString &caption);

    /*!
     * Sets the default directory to the path \a defaultDir
     * if the default directory has not been already set or if \a force is true.
     */
    void setDefaultDir(const QString &defaultDir, bool force = false);

    /*!
     * Sets the default URI to \a defaultUri, a file from some ContentProvider.
     */
    void setDirectoryUrl(const QUrl &defaultUri);

    /*!
     * Sets the name filters for the file dialog to all image formats QImageReader supports.
     */
    void setImageFilters();

    /*!
     * Sets the list of file filters based on the list of mime types \a mimeTypeList
     * and sets the default filter based on \a defaultMimeType.
     */
    void setMimeTypeFilters(const QStringList &mimeTypeList,
                            QString defaultMimeType = QString());

    /*!
     * Sets the file type filter string to \a filter.
     */
    void setNameFilter(const QString &filter);

    /*! 
     * Sets the selected file type filter string to \a filter.
     */
    void selectNameFilter(const QString &filter);

    /*!
     * Shows the file dialog and returns multiple file names the user selected.
     */
    QStringList filenames();

    /*
     * Shows the file dialog and returns the file name the user selected.
     */
    QString filename();

    /*!
     * Creates and shows a file dialog with \a parent, \a caption, starting directory \a directory,
     * name filters \a filter, selected name filter \a selectedFilter, and internal name \a dialogName,
     * and returns the name of an existing file selected by the user.
     */
    static QString getOpenFileName(QWidget *parent = nullptr, const QString &caption = QString(), const QString &directory = QString(), const QString &filter = QString(), const QString &selectedFilter = QString(), const QString &dialogName = QString());

    /*!
     * Creates and shows a file dialog with \a parent, \a caption, starting directory \a directory,
     * name filters \a filter, selected name filter \a selectedFilter, and internal name \a dialogName,
     * and returns the name of multiple existing files selected by the user.
     */
    static QStringList getOpenFileNames(QWidget *parent = nullptr, const QString &caption = QString(), const QString &directory = QString(), const QString &filter = QString(), const QString &selectedFilter = QString(), const QString &dialogName = QString());

    /*!
     * Creates and shows a file dialog with \a parent, \a caption, starting directory \a directory,
     * and internal name \a dialogName,
     * and returns the name of an existing directory selected by the user.
     */
    static QString getExistingDirectory(QWidget *parent = nullptr, const QString &caption = QString(), const QString &directory = QString(), const QString &dialogName = QString());

    /*!
     * Creates and shows a file dialog with \a parent, \a caption, starting directory \a directory,
     * name filters \a filter, selected name filter \a selectedFilter, and internal name \a dialogName,
     * and returns the name of a file to save to selected by the user.
     */
    static QString getSaveFileName(QWidget *parent = nullptr, const QString &caption = QString(), const QString &directory = QString(), const QString &filter = QString(), const QString &selectedFilter = QString(), const QString &dialogName = QString());

    /*!
     * Returns the name filter the user selected.
     * \sa QFileDialog::selectedNameFilter
     */
    QString selectedNameFilter() const;

    /*!
     * Returns the selected mime type.
     */
    QString selectedMimeType() const;

public Q_SLOTS:
    /*!
     * Sets the default file extension to the one for the filter string \a filter.
     */
    void onFilterSelected(const QString &filter);

private:
    //static KoFileDialog* createDialog(QWidget *parent, QString caption, QString defaultDir, QString filter, QString selectedFilter, QString dialogName, KoFileDialog::DialogType type);

    struct Private;
    QScopedPointer<Private> const d;
};

#endif /* LIBKIS_FILEDIALOG_H */
