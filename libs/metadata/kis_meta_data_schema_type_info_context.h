/*
 *  SPDX-FileCopyrightText: 2026 Dmitry Kazakov <dimula73@gmail.com>
 *
 *  SPDX-License-Identifier: LGPL-2.1-or-later
 */

#ifndef _KIS_META_DATA_SCHEMA_TYPE_INFO_CONTEXT_H_
#define _KIS_META_DATA_SCHEMA_TYPE_INFO_CONTEXT_H_

#include <kritametadata_export.h>

#include <QHash>

#include <kis_meta_data_type_info.h>

class QString;

namespace KisMetaData
{

class SchemaRegistry;
class TypeInfo;

/**
 * TODO:
 * 1) The actual pointers are stored in a hash table in the schema, the context is used for loading only
 * 2) Add explanation to the Schema class
 */
class KRITAMETADATA_EXPORT SchemaTypeInfoContext
{
public:
    SchemaTypeInfoContext();
    SchemaTypeInfoContext(const SchemaTypeInfoContext &rhs);
    SchemaTypeInfoContext &operator=(const SchemaTypeInfoContext &rhs);
    ~SchemaTypeInfoContext();

    TypeInfoCSP boolean();
    TypeInfoCSP integer();
    TypeInfoCSP date();
    TypeInfoCSP text();
    TypeInfoCSP rational();
    TypeInfoCSP gpsCoordinate();
    TypeInfoCSP orderedArray(TypeInfoCSP);
    TypeInfoCSP unorderedArray(TypeInfoCSP);
    TypeInfoCSP alternativeArray(TypeInfoCSP);
    TypeInfoCSP createChoice(TypeInfo::PropertyType _propertiesType, TypeInfoCSP _embedded, const QList<TypeInfo::Choice>&);
    TypeInfoCSP createStructure(Schema* _structureSchema, const QString& name);
    TypeInfoCSP langArray();

private:
    QHash<TypeInfoCSP, TypeInfoCSP> m_orderedArrays;
    QHash<TypeInfoCSP, TypeInfoCSP> m_unorderedArrays;
    QHash<TypeInfoCSP, TypeInfoCSP> m_alternativeArrays;

    TypeInfoCSP m_boolean;
    TypeInfoCSP m_integer;
    TypeInfoCSP m_date;
    TypeInfoCSP m_text;
    TypeInfoCSP m_rational;
    TypeInfoCSP m_gpsCoordinate;
    TypeInfoCSP m_langArray;
};

}

#endif /* _KIS_META_DATA_SCHEMA_TYPE_INFO_CONTEXT_H_ */
