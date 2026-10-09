/*
 *  SPDX-FileCopyrightText: 2016 Boudewijn Rempt <boud@valdyas.org>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */
#ifndef LIBKIS_KRITA_H
#define LIBKIS_KRITA_H

#include <QObject>
#include <QAction>

#include "kritalibkis_export.h"
#include "libkis.h"

#include "Extension.h"
#include "Document.h"
#include "Window.h"
#include "View.h"
#include "Notifier.h"


/*!
 * \class Krita
 * \inmodule KritaLibKIS
 * \brief The Krita class is the root of the Krita object hierarchy.
 *
 * A singleton class that offers the root access to the Krita object hierarchy.
 *
 * The Krita.instance() is aliased as two builtins: Scripter and Application.
 */
class KRITALIBKIS_EXPORT Krita : public QObject
{
    Q_OBJECT

public:
    explicit Krita(QObject *parent = 0);
    ~Krita() override;

public Q_SLOTS:


    /*!
     * Returns the currently active document, or \c None if there isn't one.
     */
    Document* activeDocument() const;

    /*!
     * Activates the first view that shows the document \a value.
     * \sa documents
     */
    void setActiveDocument(Document* value);

    /*!
     * Determines whether the script is run in batch mode. If batchmode
     * is true, scripts should not show message boxes or dialog boxes.
     *
     * Note that this is separate from \l {Document::setBatchmode()}{Document.setBatchmode()},
     * which determines whether export/save option dialogs are shown.
     *
     * Returns \c True if the script is run in batchmode.
     */
    bool batchmode() const;

    /*!
     * Sets the batchmode to \a value; if true, scripts should not show dialogs or message boxes.
     */
    void setBatchmode(bool value);

    /*!
     * Returns a list of all actions for the currently active main window.
     * \sa action
     */
    QList<QAction*> actions() const;

    /*!
     * Returns the action that has been registered under \a name, or \c None if no such action exists.
     * \sa actions
     */
    QAction *action(const QString &name) const;

    /*!
     * Returns a list of all open Documents.
     * \sa activeDocument
     */
    QList<Document*> documents() const;

    /*!
     * Returns a list of all the dockers.
     */
    QList<QDockWidget*> dockers() const;

    /*!
     * Returns a list of all registered filters, identified by internal name.
     * \sa filter
     */
    QStringList filters() const;

    /*!
     * Returns a new Filter with a default configuration for the filter identified by \a name,
     * or \c None if there is no such filter.
     * \note Use Krita.instance().filters() to get a list of all available filters.
     * \sa filters
     */
    Filter *filter(const QString &name) const;

    /*!
     * Returns a list of IDs of all registered color models.
     * Color models describe a list of color channels.
     * \list
     * \li \c{A}: Alpha
     * \li \c{RGBA}: Red, Green, Blue, Alpha
     *  \list
     *   \li With integer depths the channel order is BGRA!
     *  \endlist
     * \li \c{XYZA}: X, Y, Z, Alpha
     * \li \c{LABA}: L*, a*, b*, Alpha
     * \li \c{CMYKA}: Cyan, Magenta, Yellow, Key, Alpha
     * \li \c{GRAYA}: Gray, Alpha
     * \li \c{GRAY}: Gray
     * \li \c{YCbCrA}: Y, Cb, Cr, Alpha
     * \endlist
     * \sa colorDepths
     */
    QStringList colorModels() const;

    /*!
     * Returns a list of the IDs of all color depths
     * compatible with the color model identified by \a colorModel.
     * Color depths describe what size the color channels are.
     * \list
     * \li \c{U8}: unsigned 8 bits integer, the most common type
     * \li \c{U16}: unsigned 16 bits integer
     * \li \c{F16}: half, 16 bits floating point.
     *  \list
     *   \li Half is only available if Krita was built with OpenEXR
     *  \endlist
     * \li \c{F32}: 32 bits floating point
     * \li \c{F64}: 64 bits floating point
     * \endlist
     * \sa colorModels
     */
    QStringList colorDepths(const QString &colorModel) const;

    /*!
     * Returns the IDs of all installed filter strategies.
     * A filter strategy is used when transforming (scaling, shearing, rotating) an image to
     * calculate the value of the new pixels.
     *
     * \list
     *  \li \c{Hermite} -
     *  \li \c{Bicubic} - Adds pixels using the color of surrounding pixels. Produces smoother tonal gradations than Bilinear.
     *  \li \c{Box} - Replicate pixels in the image. Preserves all the original detail, but can produce jagged effects.
     *  \li \c{Bilinear} - Adds pixels averaging the color values of surrounding pixels. Produces medium quality results when the image is scaled from half to two times the original size.
     *  \li \c{Bell} -
     *  \li \c{BSpline} -
     *  \li \c{Lanczos3} - Offers similar results to Bicubic, but maybe a little bit sharper. Can produce light and dark halos along strong edges.
     *  \li \c{Mitchell} -
     * \endlist
     */
    QStringList filterStrategies() const;

    /*!
     * Returns a list with the names of all ICC profiles compatible
     * with \a colorModel and \a colorDepth in Krita's registry.
     * \sa colorModels, colorDepths, addProfile
     */
    QStringList profiles(const QString &colorModel, const QString &colorDepth) const;

    /*!
     * Loads the profile at the path \a profilePath into the profile registry.
     * Returns \c True if adding the profile succeeded.
     * \sa profiles
     */
    bool addProfile(const QString &profilePath);

    /*!
     * Returns the Notifier singleton.
     */
    Notifier *notifier() const;

    /*!
     * Returns the version number of Krita as a string, including the git hash if present.
     */
    QString version() const;

    /*!
     * Returns a list of all views. A Document can be shown in more than one view.
     * \sa Window::activeView
     */
    QList<View*> views() const;

    /*!
     * Returns the currently active window, or \c None if there is no window.
     * \sa windows
     */
    Window *activeWindow() const;

    /*!
     * Returns a list of all windows.
     * \sa activeWindow, openWindow
     */
    QList<Window *> windows() const;

    /*!
     * Returns a list of Resources of \a type.
     * \sa Resource::type
     */
    QMap<QString, Resource*> resources(QString &type) const;


    /*!
     * Returns all recent documents registered in the RecentFiles group of the kritarc.
     */
    QStringList recentDocuments() const;


    /*!
     * Creates a new document and image, registers it with Krita, and returns the Document.
     * The image is created with with \a width and \a height in pixels,
     * \a name as the document name, \a colorModel, \a colorDepth, color profile \a profile,
     * and \a resolution in points per inch.
     *
     * If \a profile is empty, the default profile is used.
     *
     * Unless you explicitly call \l {Document::close()}{Document.close()} the document will remain
     * known to the Krita document registry. The document and its image will
     * only be deleted when Krita exits.
     *
     * The document will have one transparent layer.
     *
     * To create a new document and show it, do something like:
     * \code [Python]
     * def add_document_to_window():
     *     doc = Application.createDocument(100, 100, "Test", "RGBA", "U8", "", 120.0)
     *     Application.activeWindow().addView(doc)
     * 
     * add_document_to_window()
     * \endcode
     * \sa colorModels, colorDepths, profiles, openDocument
     */
    Document *createDocument(int width, int height, const QString &name, const QString &colorModel, const QString &colorDepth, const QString &profile, double resolution);

    /*!
     * Creates a new document, registers it with Krita,
     * loads the the image at \a filename, and returns the Document.
     * \sa createDocument
     */
    Document *openDocument(const QString &filename);

    /*!
     * Creates and returns a new main window. The window is not shown by default.
     * \sa windows
     */
    Window *openWindow();

    /*!
     * Adds the \a extension plugin to Krita.
     * There will be a single instance of each Extension in the Krita process.
     * \sa extensions
     */
    void addExtension(Extension* extension);

    /*!
     * Returns a list of all registered Extensions.
     * \sa addExtension
     */
    QList<Extension*> extensions();

    /*!
     * Adds the docker factory \a factory to the application. For scripts
     * loaded on startup, this means that every window will have
     * one of the dockers created by the factory.
     */
    void addDockWidgetFactory(DockWidgetFactoryBase* factory );

    /*!
     * Writes the setting \a value under \a name to the kritarc file in
     * the settings group \a group.
     * If \a group is empty, the setting is written in the root group.
     * \note Script settings are always written as strings.
     * \sa readSetting
     */
    void writeSetting(const QString &group, const QString &name, const QString &value);

    /*!
     * Returns the value of the setting named \a name in the group \a group
     * from the kritarc file, or \a defaultValue is the setting is not present.
     * If \a group is empty, the setting is read from the root group.
     * \sa writeSetting
     */
    QString readSetting(const QString &group, const QString &name, const QString &defaultValue);

    /*!
     * Returns the icon called \a iconName from Krita's internal icons.
     */
    QIcon icon(QString &iconName) const;

    /*!
     * Returns the singleton instance of the Application object.
     * Non-static functions of this class should be called on the instance.
     */
    static Krita* instance();

    /*!
     * \internal
     * For use with mikro.py.
     * Returns the QWidget or QObject stored in the QVariant \a v cast to a QObject.
     *
     * This is a helper method for PyQt because PyQt cannot cast a variant to a QObject or QWidget.
     */
    static QObject *fromVariant(const QVariant& v);

    /*!
     * Returns the localized version of \a text from Krita's existing translations
     * for the current language if it exists, otherwise returns \a text.
     * \note This only works if the string already exists in Krita.
     */
    static QString krita_i18n(const QString &text);
    /*!
     * Returns the localized version of \a text with the context \a context
     * from Krita's existing translations for the current language if it exists,
     * otherwise returns \a text.
     * \note This only works if the string already exists in Krita.
     */
    static QString krita_i18nc(const QString &context, const QString &text);

    /*!
     * Returns the configured resource folder, which by default is QStandardPaths::AppDataLocation.
     */
    static QString getAppDataLocation();

private Q_SLOTS:

    /// This is called from the constructor of the window, before the xmlgui file is loaded
    void mainWindowIsBeingCreated(KisMainWindow *window);


private:
    struct Private;
    Private *const d;
    static Krita* s_instance;

};

Q_DECLARE_METATYPE(Notifier*);

#endif // LIBKIS_KRITA_H
