/*
 *  SPDX-FileCopyrightText: 2007, 2009 Cyrille Berger <cberger@cberger.net>
 *
 *  SPDX-License-Identifier: LGPL-2.1-or-later
 */

#include "kis_meta_data_schema.h"

#include <QHash>
#include <kis_meta_data_schema_type_info_context.h>

class QDomElement;

namespace KisMetaData
{
struct Q_DECL_HIDDEN Schema::Private {
    Private(QSharedPointer<SchemaTypeInfoContext> parentTypesContext);

    QString uri;
    QString prefix;

    // owns the pointers to the types used in this schema; if the
    // context is shared with the parent schema, then this object
    // is null, but only the "effective" weak pointer is initialized
    // (this avoids circular dependency links)
    //
    // WARNING: do **not** use this pointer directly, use
    //          effectiveTypesContext instead!
    QSharedPointer<SchemaTypeInfoContext> ownTypesContext;

    // the actual types context used in this schema; may be
    // shared with the parent schema
    QWeakPointer<SchemaTypeInfoContext> effectiveTypesContext;

    struct EntryInfo {
        TypeInfoCSP propertyType;
        // TODO: not implemented
        // QHash<QString, TypeInfoCSP> qualifiers;
    };
    QHash<QString, EntryInfo> types;
    QHash<QString, TypeInfoCSP> structures;
    bool load(const QString&);
private:
    void parseStructures(QDomElement&);
    void parseStructure(QDomElement&);
    void parseProperties(QDomElement&);
    bool parseEltType(QDomElement&, EntryInfo& entryInfo, QString& name, bool ignoreStructure, bool ignoreName);
    TypeInfoCSP parseAttType(QDomElement&, bool ignoreStructure);
    TypeInfoCSP parseEmbType(QDomElement&, bool ignoreStructure);
    TypeInfoCSP parseChoice(QDomElement&);
};
}
