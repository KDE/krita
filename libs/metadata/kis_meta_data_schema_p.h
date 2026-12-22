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
    QString uri;
    QString prefix;

    // owns the pointers to the types used in this schema
    SchemaTypeInfoContext localTypesContext;

    struct EntryInfo {
        TypeInfoCSP propertyType;
        // TODO: not implemented
        // QHash<QString, TypeInfoCSP> qualifiers;
    };
    QHash<QString, EntryInfo> types;
    QHash<QString, TypeInfoCSP> structures;
    bool load(const QString&);
private:
    void parseStructures(QDomElement&, SchemaTypeInfoContext &context);
    void parseStructure(QDomElement&, SchemaTypeInfoContext &context);
    void parseProperties(QDomElement&, SchemaTypeInfoContext &context);
    bool parseEltType(QDomElement&, EntryInfo& entryInfo, QString& name, bool ignoreStructure, bool ignoreName, SchemaTypeInfoContext &context);
    TypeInfoCSP parseAttType(QDomElement&, bool ignoreStructure, SchemaTypeInfoContext &context);
    TypeInfoCSP parseEmbType(QDomElement&, bool ignoreStructure, SchemaTypeInfoContext &context);
    TypeInfoCSP parseChoice(QDomElement&, SchemaTypeInfoContext &context);
};
}
