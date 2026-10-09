/*
 *  SPDX-FileCopyrightText: 2016 Boudewijn Rempt <boud@valdyas.org>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */
#ifndef LIBKIS_DOCUMENT_H
#define LIBKIS_DOCUMENT_H

#include <QFileInfo>

#include "kritalibkis_export.h"
#include "libkis.h"

#include "GroupLayer.h"
#include "CloneLayer.h"
#include "FileLayer.h"
#include "FilterLayer.h"
#include "FillLayer.h"
#include "VectorLayer.h"
#include "FilterMask.h"
#include "SelectionMask.h"
#include "TransparencyMask.h"
#include "TransformMask.h"
#include "ColorizeMask.h"

#include "GuidesConfig.h"
#include "GridConfig.h"

class KisDocument;

/*!
 * \class Document
 * \inmodule KritaLibKIS
 * \brief The Document class represents an image document.
 * 
 * A Krita document is an image with a filename. LibKIS does not differentiate
 * between a document and an image, like Krita does internally.
 */
class KRITALIBKIS_EXPORT Document : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY(Document)

public:
    explicit Document(KisDocument *document, bool ownsDocument, QObject *parent = 0);
    ~Document() override;

    bool operator==(const Document &other) const;
    bool operator!=(const Document &other) const;

public Q_SLOTS:
    /*!
     * \deprecated - use guidesConfig() instead
     * Returns a list of horizontal guides.
     */
    Q_DECL_DEPRECATED QList<qreal> horizontalGuides() const;
    /*!
     * \deprecated - use guidesConfig() instead
     * Returns a list of vertical guides.
     */
    Q_DECL_DEPRECATED QList<qreal> verticalGuides() const;

    /*!
     * \deprecated - use guidesConfig() instead
     * Returns whether the guides are visible.
     */
    Q_DECL_DEPRECATED bool guidesVisible() const;
    /*!
     * \deprecated - use guidesConfig() instead
     * Returns whether the guides are locked.
     */
    Q_DECL_DEPRECATED bool guidesLocked() const;

    /*!
     * Returns a new Document, a shallow clone that should be identical to this one in every respect.
     */
    Document *clone() const;

    /*!
     * Returns \c True if the document is in batchmode,
     * meaning that no actions on the document should show dialogs or popups.
     */
    bool batchmode() const;

    /*!
     * Set batchmode to \a value. If batchmode is true, then there should be no popups
     * or dialogs shown to the user.
     */
    void setBatchmode(bool value);

    /*!
     * Returns the node that is currently active in the currently active window.
     * If there is no active window, the first child node is returned.
     */
    Node* activeNode() const;

    /*!
     * Makes the node \a value active in the currently active view and window.
     */
    void setActiveNode(Node* value);

    /*!
     * Returns a list with all top level nodes in the image graph.
     */
    QList<Node*> topLevelNodes() const;

    /*!
     * Searches the node tree for a node with the name \a name and returns it,
     * or \c None if no node is found.
     */
    Node *nodeByName(const QString &name) const;

    /*!
     * Searches the node tree for a node with the id \a id and returns it,
     * or \c None if no node is found.
     */
    Node *nodeByUniqueID(const QUuid &id) const;

    /*!
     * Returns a string describing the color depth of the image,
     * which is the size of each channel.
     * \sa Krita::colorDepths
     */
    QString colorDepth() const;

    /*!
     * Returns a string describing the current color model of this document,
     * which is the list of color channels.
     * \sa Krita::colorModels
     */
    QString colorModel() const;

    /*!
     * Returns the name of the image's color profile.
     */
    QString colorProfile() const;

    /*!
     * Sets the color profile of the image to \a colorProfile,
     * which must be registered with Krita and compatible with
     * this node's color model and depth; the image data is e{not} converted.
     * Returns whether the color profile was assigned successfully.
     * \sa Krita::profiles, colorModel, colorDepth, setColorSpace
     */
    bool setColorProfile(const QString &colorProfile);

    /*!
     * Converts the node to the colorspace given by \a colorModel, \a colorDepth, and \a colorProfile.
     * The conversion is done with Perceptual as intent, High Quality and No LCMS Optimizations as flags
     * and no blackpoint compensation.
     * Returns \c False if setting the colorspace failed.
     * \sa colorModel, colorDepth, colorProfile
     */
    bool setColorSpace(const QString &colorModel, const QString &colorDepth, const QString &colorProfile);

    /*!
     * Returns the current background color of the document. The color will
     * also include the opacity.
     */
    QColor backgroundColor();

    /*!
     * Sets the background color of the document to \a color, which will be converted from sRGB.
     * It will trigger a projection update.
     *
     * Returns \c False on failure.
     */
    bool setBackgroundColor(const QColor &color);

    /*!
     * Returns a string containing an XML document representing document and author information.
     * The DTD can be found here:
     *
     * https://invent.kde.org/graphics/krita/-/tree/master/krita/dtd
     *
     * \code [XML]
     * <?xml version="1.0" encoding="UTF-8"?>
     * <!DOCTYPE document-info PUBLIC '-//KDE//DTD document-info 1.1//EN' 'http://www.calligra.org/DTD/document-info-1.1.dtd'>
     * <document-info xmlns="http://www.calligra.org/DTD/document-info">
     * <about>
     *  <title>My Document</title>
     *   <description></description>
     *   <subject></subject>
     *   <abstract><![CDATA[]]></abstract>
     *   <keyword></keyword>
     *   <initial-creator>Unknown</initial-creator>
     *   <editing-cycles>1</editing-cycles>
     *   <editing-time>35</editing-time>
     *   <date>2017-02-27T20:15:09</date>
     *   <creation-date>2017-02-27T20:14:33</creation-date>
     *   <language></language>
     *  </about>
     *  <author>
     *   <full-name>Boudewijn Rempt</full-name>
     *   <initial></initial>
     *   <author-title></author-title>
     *   <email></email>
     *   <telephone></telephone>
     *   <telephone-work></telephone-work>
     *   <fax></fax>
     *   <country></country>
     *   <postal-code></postal-code>
     *   <city></city>
     *   <street></street>
     *   <position></position>
     *   <company></company>
     *  </author>
     * </document-info>
     * \endcode
     */
    QString documentInfo() const;

    /*!
     * Sets the document information to the information contained in \a document,
     * which should be a string containing a valid XML document 
     * conforming to the document-info DTD found here:
     *
     * https://invent.kde.org/graphics/krita/-/tree/master/krita/dtd
     */
    void setDocumentInfo(const QString &document);

    /*!
     * Returns the full path to the document, if it has been set.
     */
    QString fileName() const;

    /*!
     * Sets the full path of the document to \a value.
     */
    void setFileName(QString value);

    /*!
     * Returns the height of the image in pixels.
     */
    int height() const;

    /*!
     * Resizes the document to \a height in pixels. This is a canvas resize, not a scale.
     */
    void setHeight(int height);

    /*!
     * Returns the name of the document. This is the title field in the \l documentInfo.
     */
    QString name() const;

    /*!
     * Sets the name of the document to \a value. This is the title field in the \l documentInfo.
     */
    void setName(QString value);

    /*!
     * Returns the resolution in pixels per inch.
     * \sa xRes(), yRes()
     */
    int resolution() const;

    /*!
     * Sets the resolution of the image to \a value in pixels per inch.
     * This does not scale the image.
     * \sa setXRes(), setYRes()
     */
    void setResolution(int value);

    /*!
     * Returns the root node of the image,
     * the invisible group layer that contains the entire node hierarchy.
     */
    Node* rootNode() const;

    /*!
     * Returns a Selection representing the global selection,
     * or \c None if there is no global selection.
     */
    Selection* selection() const;

    /*!
     * Sets the global selection to \a value.
     */
    void setSelection(Selection* value);

    /*!
     * Returns the width of the image in pixels.
     */
    int width() const;

    /*!
     * Resizes the document to \a width in pixels. This is a canvas resize, not a scale.
     */
    void setWidth(int width);

    /*!
     * Returns the left edge of the canvas in pixels.
     */
    int xOffset() const;

    /*!
     * Sets the left edge of the canvas to \a x in pixels.
     */
    void setXOffset(int x);

    /*!
     * Returns the top edge of the canvas in pixels.
     */
    int yOffset() const;

    /*!
     * Sets the top edge of the canvas to \a y in pixels.
     */
    void setYOffset(int y);

    /*!
     * Returns the horizontal resolution of the image in pixels per inch.
     */
    double xRes() const;

    /*!
     * Sets the horizontal resolution of the image in pixels per inch to \a xRes.
     */
    void setXRes(double xRes) const;

    /*!
     * Returns the vertical resolution of the image in pixels per inch.
     */
    double yRes() const;

    /*!
     * Sets the vertical resolution of the image in pixels per inch to \a yRes.
     */
    void setYRes(double yRes) const;

    /*!
     * Reads the rectangle given by position \a x, \a y and width \a w, height \a h
     * from the image projection and returns the pixel data as a byte array which may be empty.
     * The pixel data starts top-left, and is ordered row-first.
     *
     * The byte array should be interpreted according to the image's colorModel and colorDepth.
     */
    QByteArray pixelData(int x, int y, int w, int h) const;

    /*!
     * Closes the document, removing it from Krita's internal list of documents,
     * closing all views on it, and rendering the Document invalid.
     * Returns \c True if the document was closed.
     *
     * \note If the document is modified, you should save it first. There will be no prompt for saving.
     */
    bool close();

    /*!
     * Crops the image to the rectangle described by \a x, \a y and width \a w and height \a h.
     */
    void crop(int x, int y, int w, int h);

    /*!
     * Exports the image to the path \a filename, whose extension determines the file type.
     * \a exportConfiguration should be an InfoObject with an appropriate configuration
     * for the file type.
     *
     * The easiest way to get the properties for a specific configuration is to
     * export a file with that configuration and check Krita's log.
     *
     * For example, to export to PNG:
     *
     * \code [Python]
     * config = InfoObject()
     * params = {
     *     "alpha": True,
     *     "compression": 6,
     *     "forceSRGB": False,
     *     "indexed": False,
     *     "interlaced": False,
     *     "saveSRGBProfile": False,
     *     "transparencyFillcolor": QColor("black"),
     *     "xmp": False,
     *     # ... and so on
     * }
     * config.setProperties(params)
     * 
     * doc = Krita.instance().activeDocument()
     * doc.setBatchmode(True)
     * doc.exportImage("test.png", config)
     * # Remember to turn off batch mode when you're done with it.
     * doc.setBatchmode(False)
     * \endcode
     *
     * Returns \c True if the export succeeded, \c False if it failed.
     */
    bool exportImage(const QString &filename, const InfoObject &exportConfiguration);

    /*!
     * Merges all visible layers of the image and discards hidden ones.
     */
    void flatten();

    /*!
     * Resizes the canvas to the given left edge \a x, top edge \a y, width \a w and height \a h,
     * without scaling.
     * \sa scaleImage()
     */
    void resizeImage(int x, int y, int w, int h);

    /*!
    * Scales the image to \a w width, \a h height, \a xres and \a yres
    * using the \l {Krita::filterStrategies}{filter strategy} \a strategy.
    * \sa resizeImage()
    */
   void scaleImage(int w, int h, int xres, int yres, QString strategy);

   /*!
    * Rotates the image by \a radians.
    */
   void rotateImage(double radians);

   /*!
    * Shears the whole image by \a angleX and \a angleY degrees.
    */
   void shearImage(double angleX, double angleY);

    /*!
     * Saves the image to its currently set path, setting its modified flag to false.
     * Returns \c True if saving succeeded, \c False otherwise.
     */
    bool save();

    /*!
     * Saves the document under \a filename. The document's filename will be reset to \a filename.
     * \a filename the new filename (full path) for the document
     * Returns \c True if saving succeeded, \c False otherwise.
     */
    bool saveAs(const QString &filename);

    /*!
     * Returns a new Node named \a name of the type \a nodeType.
     * Valid node types are listed in Node::type.
     *
     * The node is not added to the node hierarchy; you must manually add it to a parent node.
     *
     * \code [Python]
     * doc = Application.createDocument(1000, 1000, "Test", "RGBA", "U8", "", 120.0)
     * root = doc.rootNode()
     * print(root.childNodes())
     * layer2 = doc.createNode("layer2", "paintLayer")
     * print(layer2)
     * root.addChildNode(layer2, None)
     * print(root.childNodes())
     * \endcode
     *
     * \sa Node::addChildNode
     */
    Node* createNode(const QString &name, const QString &nodeType);

    /*!
     * Returns a new GroupLayer named \a name.
     */
    GroupLayer* createGroupLayer(const QString &name);

    /*!
     * Returns a new FileLayer named \a name.
     * \a fileName is the absolute filename of the file referenced. Symlinks will be resolved.
     * \a scalingMethod is how the dimensions of the file are interpreted,
     * either "None", "ImageToSize" or "ImageToPPI".
     * \a scalingFilter is \l {Krita::filterStrategies}{filter strategy} used to scale the file,
     */
    FileLayer* createFileLayer(const QString &name, const QString fileName, const QString scalingMethod, const QString scalingFilter = "Bicubic");

    /*!
     * Returns a new FilterLayer named \a name, with the filter \a filter and selection \a selection.
     */
    FilterLayer* createFilterLayer(const QString &name, Filter &filter, Selection &selection);

    /*!
     * Returns a new FillLayer named \a name, with the generation filter \a generatorName,
     * configuration \a configuration, and selection \a selection.
     *
     * \code [Python]
     * doc = Krita.instance().activeDocument()
     * info = InfoObject();
     * info.setProperty("pattern", "Cross01.pat")
     * selection = Selection();
     * selection.select(0, 0, doc.width(), doc.height(), 255)
     * node = doc.createFillLayer("test", "pattern", info, selection)
     * root = doc.rootNode();
     * child = root.childNodes();
     * root.addChildNode(node, child[0])
     * doc.refreshProjection()
     * \endcode
     */
    FillLayer* createFillLayer(const QString &name, const QString generatorName, InfoObject &configuration, Selection &selection);

    /*!
     * Returns a new CloneLayer named \a name, with source node \a source.
     */
    CloneLayer* createCloneLayer(const QString &name, const Node* source);

    /*!
     * Returns a new VectorLayer named \a name.
     */
    VectorLayer* createVectorLayer(const QString &name);

    /*!
     * Returns a new FilterMask named \a name, with filter \a filter and selection \a selection.
     */
    FilterMask* createFilterMask(const QString &name, Filter &filter, Selection &selection);

    /*!
     * Returns a new FilterMask named \a name, with filter \a filter
     * and \a selectionSource as a node to use as source of the selection.
     */
    FilterMask* createFilterMask(const QString &name, Filter &filter, const Node* selectionSource);

    /*!
     * Returns a new SelectionMask named \a name.
     */
    SelectionMask* createSelectionMask(const QString &name);

    /*!
     * Returns a new TransparencyMask named \a name.
     */
    TransparencyMask* createTransparencyMask(const QString &name);

    /*!
     * Returns a new TransformMask named \a name.
     */
    TransformMask* createTransformMask(const QString &name);

    /*!
     * Returns a new ColorizeMask named \a name.
     */
    ColorizeMask* createColorizeMask(const QString &name);

    /*!
     * Returns a QImage created from the rendered image or
     * a cutout rectangle of position \a x, \a y and width \a w, height \a h.
     */
    QImage projection(int x = 0, int y = 0, int w = 0, int h = 0) const;

    /*!
     * Returns a thumbnail of width \a w and height \a h
     * representing this document's contents.
     * Returns a null QImage if the requested size is too big.
     */
    QImage thumbnail(int w, int h) const;


    /*!
     * [low-level] Locks the image without waiting until all the internal job queues are processed.
     *
     * \warning Don't use it unless you really know what you are doing! Use tryBarrierLock() instead!
     *
     * Waits for all the \e{currently running} internal jobs to complete and locks the image
     * for writing. Please note that this function does \e not wait for all the internal
     * queues to process, so there might be some non-finished actions pending. It means that
     * you just postpone these actions until you unlock() the image back. Until then, then image
     * might easily be frozen in some inconsistent state.
     *
     * The only sane usage for this function is to lock the image for \e emergency
     * processing, when some internal action or scheduler got hung up, and you just want
     * to fetch some data from the image without races.
     *
     * In all other cases, please use tryBarrierLock() instead!
     *
     * \sa tryBarrierLock
     */
    void lock();

    /*!
     * Unlocks the image and starts/resumes all the pending internal jobs. If the image
     * has been locked for a non-readOnly access, then all the internal caches of the image
     * (e.g. lod-planes) are reset and regeneration jobs are scheduled.
     * \sa tryBarrierLock
     */
    void unlock();

    /*!
     * Waits for all the internal image jobs to complete and returns without locking
     * the image. This function is handy for tests or other synchronous actions,
     * when it's necessary to wait for the result of actions.
     * \sa tryBarrierLock
     */
    void waitForDone();

    /*!
     * Tries to lock the image without waiting for the queued jobs to finish.
     *
     * KisImage has a local scheduler that executes long-running image
     * rendering/modifying jobs (we call them "strokes") in the background. Basically,
     * one should either access the image from the scope of such jobs (strokes) or
     * just lock the image before using.
     *
     * This doesn't block execution of the calling thread
     * until all the background jobs are finished. Instead, in case of presence of
     * unfinished jobs in the queue, it just returns false.
     *
     * This locks the image for non-readOnly access.
     *
     * Returns whether the lock has been acquired.
     * \sa unlock, waitForDone
     */
    bool tryBarrierLock();

    /*!
     * Starts a synchronous recomposition of the projection: everything will
     * wait until the image is fully recomputed.
     */
    void refreshProjection();

    /*!
     * \deprecated - use guidesConfig() instead
     * Replaces all existing horizontal guides with the entries in \a lines.
     */
    Q_DECL_DEPRECATED void setHorizontalGuides(const QList<qreal> &lines);
    /*!
     * \deprecated - use guidesConfig() instead
     * Replaces all existing horizontal guides with the entries in \a lines.
     */
    Q_DECL_DEPRECATED void setVerticalGuides(const QList<qreal> &lines);

    /*!
     * \deprecated - use guidesConfig() instead
     * Sets this document's guides' visiblity to \a visible.
     */
    Q_DECL_DEPRECATED void setGuidesVisible(bool visible);

    /*!
     * \deprecated - use guidesConfig() instead
     * Sets this document's guides' locked state to \a locked.
     */
    Q_DECL_DEPRECATED void setGuidesLocked(bool locked);

    /*!
     * Returns \c True if the document has unsaved modifications.
     */
    bool modified() const;

    /*!
     * Sets this document's modified status to \a modified.
     * If true, closing the document will ask to save it first.
     */
    void setModified(bool modified);

    /*!
     * Returns the image's bounds.
     */
    QRect bounds() const;

    /****
     * Animation Related API
     *****/

    /*!
     * Imports an image sequence of \a files from a directory. This will grab all
     * images from the directory and import them with a potential offset (\a firstFrame)
     * and \a step (images on 2s, 3s, etc)
     * Returns whether the animation import was successful.
     */
    bool importAnimation(const QList<QString> &files, int firstFrame, int step);

    /*!
     * Returns the frames per second of the document.
     */
    int framesPerSecond();

    /*!
     * Sets the frames per second of the document to \a fps.
     */
    void setFramesPerSecond(int fps);

    /*!
     * Sets the start time of the animation to \a startTime.
     */
    void setFullClipRangeStartTime(int startTime);

    /*!
     * Returns the full clip range start time.
     */
    int fullClipRangeStartTime();

    /*!
     * Sets the full clip range end time to \a endTime.
     */
    void setFullClipRangeEndTime(int endTime);

    /*!
     * Returns the full clip range end time.
     */
    int fullClipRangeEndTime();

    /*!
     * Returns the total frame range for the animation.
     */
    int animationLength();

    /*!
     * Sets the temporary animation playback range of document
     * to \a start, \a stop.
     */
    void setPlayBackRange(int start, int stop);

    /*!
     * Returns the start time of the current animation playback.
     */
    int playBackStartTime();

    /*!
     * Returns the end time of the current animation playback.
     */
    int playBackEndTime();

    /*!
     * Returns the current animation frame.
     */
    int currentTime();

    /*!
     * Sets the current \a time of the document's animation.
     */
    void setCurrentTime(int time);

    /*!
     * Returns the list of annotations present in the document.
     * Each annotation type is unique.
     */
    QStringList annotationTypes() const;

    /*!
     * Returns the pretty description that can be presented to the user
     * for the annotation of \a type.
     */
    QString annotationDescription(const QString &type) const;

    /*!
     * Returns the actual data for the annotation of \a type.
     * The contents depend on the type of annotation, and may be empty
     * if this type of annotation doesn't exist.
     */
    QByteArray annotation(const QString &type);

    /*!
     * Adds the \a annotation of \a type to the document
     * with the user-visible \a description of the annotation.
     */
    void setAnnotation(const QString &type, const QString &description, const QByteArray &annotation);

    /*!
     * Removes the specified annotation \a type from the image.
     */
    void removeAnnotation(const QString &type);

    /*!
     * Sets whether autosave is enabled for this document to \a active.
     * \note Even if autosave is enabled, the document will not be automatically saved if
     * autosave is globally deactivated or the document is read-only.
     *
     * You may wish to disable autosave on a Document created for a script's internal use.
     */
    void setAutosave(bool active);

    /*!
     * Returns whether autosave is enabled for this document.
     * \note Even if autosave is enabled, the document will not be automatically saved if
     * autosave is globally deactivated or the document is read-only.
     */
    bool autosave();

    /*!
     * Returns this document's guides configuration.
     */
    GuidesConfig *guidesConfig();

    /*!
     * Sets this document's guides configuration to \a guidesConfig.
     *
     * To modify/set guides property on a document
     * \code [Python]
     * # get document (create one or get active one for example)
     * newDoc = Krita.instance().createDocument(500, 500, "Test", "RGBA", "U8", "", 300)
     * 
     * # retrieve document guides configuration
     * newDocGuides = newDoc.guidesConfig()
     * 
     * # update properties
     * newDocGuides.setColor(QColor('#ff00ff'))
     * newDocGuides.setLineType('dotted')
     * newDocGuides.setVisible(True)
     * newDocGuides.setLocked(True)
     * newDocGuides.setSnap(True)
     * newDocGuides.setHorizontalGuides([100,200])
     * 
     * # set guides configuration to document
     * newDoc.setGuidesConfig(newDocGuides)
     * \endcode
     */
    void setGuidesConfig(GuidesConfig *guidesConfig);

    /*!
     * Returns this document's grid configuration.
     */
    GridConfig *gridConfig();

    /*!
     * Sets the grid configuration for the current document to \a gridConfig.
     *
     * To modify/set grid property on a document
     * \code [Python]
     * # get document (create one or get active one for example)
     * newDoc = Krita.instance().createDocument(500, 500, "Test", "RGBA", "U8", "", 300)
     * 
     * # retrieve document grid configuration
     * newDocGrid = newDoc.gridConfig()
     * 
     * # update properties
     * newDocGrid.setColorMain(QColor('#ff00ff'))
     * newDocGrid.setLineTypeMain('dashed')
     * newDocGrid.setVisible(True)
     * newDocGrid.setAngleLeft(30)
     * newDocGrid.setAngleRight(15)
     * newDocGrid.setType('isometric')
     * 
     * # set grid configuration to document
     * newDoc.setGridConfig(newDocGrid)
     * \endcode
     */
    void setGridConfig(GridConfig *gridConfig);

    /*!
     * Returns this document's current audio level, a value between 0.0 and 1.0 (1.0 = 100%).
     */
    qreal audioLevel() const;

    /*!
     * Set this document's current audio \a level.
     */
    void setAudioLevel(const qreal level);

    /*!
     * Returns a list of absolute path/file names of this document's audio tracks.
     */
    QList<QString> audioTracks() const;

    /*!
     * Sets this document's list of audio tracks absolute path/file names to \a files.
     * \note Importing an audio file from Krita's UI replaces the list with the single file.
     *
     * Returns \c True if all files from list were successfully added
     * or \c False if a file was not found.
     */
    bool setAudioTracks(const QList<QString> files) const;

private:

    friend class Krita;
    friend class Window;
    friend class Filter;
    friend class View;
    friend class VectorLayer;
    friend class Shape;
    QPointer<KisDocument> document() const;
    void setOwnsDocument(bool ownsDocument);

private:
    struct Private;
    Private *const d;

};

#endif // LIBKIS_DOCUMENT_H
