/*
 *  SPDX-FileCopyrightText: 2026 Dmitry Kazakov <dimula73@gmail.com>
 *
 *  SPDX-License-Identifier: LGPL-2.1-or-later
 */

#include "kis_meta_data_schema_type_info_context.h"

#include <kis_pointer_utils.h>

using namespace KisMetaData;

SchemaTypeInfoContext::SchemaTypeInfoContext() = default;
SchemaTypeInfoContext::SchemaTypeInfoContext(const SchemaTypeInfoContext &rhs) = default;
SchemaTypeInfoContext &SchemaTypeInfoContext::operator=(const SchemaTypeInfoContext &rhs) = default;
SchemaTypeInfoContext::~SchemaTypeInfoContext() = default;

TypeInfoCSP SchemaTypeInfoContext::boolean()
{
    if (!m_boolean) {
        m_boolean.reset(new TypeInfo(TypeInfo::BooleanType));
    }
    return m_boolean;
}

TypeInfoCSP SchemaTypeInfoContext::integer()
{
    if (!m_integer) {
        m_integer.reset(new TypeInfo(TypeInfo::IntegerType));
    }
    return m_integer;
}

TypeInfoCSP SchemaTypeInfoContext::date()
{
    if (!m_date) {
        m_date.reset(new TypeInfo(TypeInfo::DateType));
    }
    return m_date;
}

TypeInfoCSP SchemaTypeInfoContext::text()
{
    if (!m_text) {
        m_text.reset(new TypeInfo(TypeInfo::TextType));
    }
    return m_text;
}

TypeInfoCSP SchemaTypeInfoContext::rational()
{
    if (!m_rational) {
        m_rational.reset(new TypeInfo(TypeInfo::RationalType));
    }
    return m_rational;
}

TypeInfoCSP SchemaTypeInfoContext::gpsCoordinate()
{
    if (!m_gpsCoordinate) {
        m_gpsCoordinate.reset(new TypeInfo(TypeInfo::GPSCoordinateType));
    }
    return m_gpsCoordinate;
}

TypeInfoCSP SchemaTypeInfoContext::orderedArray(TypeInfoCSP typeInfo)
{
    if (!m_orderedArrays.contains(typeInfo)) {
        m_orderedArrays.insert(typeInfo, toQShared(new TypeInfo(TypeInfo::OrderedArrayType, typeInfo)));
    }
    return m_orderedArrays.value(typeInfo);
}

TypeInfoCSP SchemaTypeInfoContext::unorderedArray(TypeInfoCSP typeInfo)
{
    if (!m_unorderedArrays.contains(typeInfo)) {
        m_unorderedArrays.insert(typeInfo, toQShared(new TypeInfo(TypeInfo::UnorderedArrayType, typeInfo)));
    }
    return m_unorderedArrays.value(typeInfo);
}

TypeInfoCSP SchemaTypeInfoContext::alternativeArray(TypeInfoCSP typeInfo)
{
    if (!m_alternativeArrays.contains(typeInfo)) {
        m_alternativeArrays.insert(typeInfo, toQShared(new TypeInfo(TypeInfo::AlternativeArrayType, typeInfo)));
    }
    return m_alternativeArrays.value(typeInfo);
}

TypeInfoCSP SchemaTypeInfoContext::createChoice(TypeInfo::PropertyType propertiesType,
                                                TypeInfoCSP embedded,
                                                const QList<TypeInfo::Choice> &choices)
{
    return toQShared(new TypeInfo(propertiesType, embedded, choices));
}

TypeInfoCSP SchemaTypeInfoContext::createStructure(Schema *structureSchema, const QString &name)
{
    return toQShared(new TypeInfo(structureSchema, name));
}

TypeInfoCSP SchemaTypeInfoContext::langArray()
{
    if (!m_langArray) {
        m_langArray.reset(new TypeInfo(TypeInfo::LangArrayType, text()));
    }
    return m_langArray;
}
