/*
 *  SPDX-FileCopyrightText: 2009 Cyrille Berger <cberger@cberger.net>
 *
 *  SPDX-License-Identifier: LGPL-2.1-or-later
 */

#ifndef _KIS_META_DATA_TYPE_INFO_H_
#define _KIS_META_DATA_TYPE_INFO_H_

#include <QList>
#include <QString>
#include <QSharedPointer>
#include <kritametadata_export.h>

namespace KisMetaData
{
class Parser;
class Schema;
class Value;
class SchemaTypeInfoContext;

class TypeInfo;

using TypeInfoCSP = QSharedPointer<const TypeInfo>;
using TypeInfoCWSP = QWeakPointer<const TypeInfo>;

class KRITAMETADATA_EXPORT TypeInfo
{
public:
    enum PropertyType {
        BooleanType,
        IntegerType,
        DateType,
        TextType,
        OrderedArrayType,
        UnorderedArrayType,
        AlternativeArrayType,
        LangArrayType,
        StructureType,
        RationalType,
        GPSCoordinateType,
        OpenedChoice,
        ClosedChoice
    };
    class KRITAMETADATA_EXPORT Choice
    {
    public:
        Choice(const Value&, const QString& hint);
        Choice(const Choice&);
        Choice& operator=(const Choice&);
        ~Choice();
    public:
        const Value& value() const;
        const QString& hint() const;
    private:
        struct Private;
        Private* const d;
    };
    ~TypeInfo();

private:
    TypeInfo(PropertyType _propertiesType);
    /**
     * Create a \ref TypeInfo for a complex type.
     *
     * @param _propertiesType is one of OrderedArrayType, UnorderedArrayType,
     * AlternativeArrayType, LangArrayType.
     * @param _embedded is **not** owned by the TypeInfo object, it becomes
     * just a weak pointer. The upper-level schema should own the strong shared
     * poitner for it.
     */
    TypeInfo(PropertyType _propertiesType, TypeInfoCSP _embedded);

    /**
     * Create a \ref TypeInfo for a choice (either open or closed).
     *
     * @param _propertiesType either OpenedChoice or ClosedChoice
     * @param _embedded is **not** owned by the TypeInfo object, it becomes
     * just a weak pointer. The upper-level schema should own the strong shared
     * poitner for it.
     */
    TypeInfo(PropertyType _propertiesType, TypeInfoCSP _embedded, const QList< Choice >&);

    /**
     * Create a \ref TypeInfo for a structure.
     * WARNING: @param _structureSchema becomes owned by this type info object!
     */
    TypeInfo(Schema* _structureSchema, const QString& name);
public:
    PropertyType propertyType() const;
    TypeInfoCSP embeddedPropertyType() const;
    const QList< Choice >& choices() const;
    Schema* structureSchema() const;
    const QString& structureName() const;
    const Parser* parser() const;
    /**
     * @return true if @p value has a type that is correct for this \ref TypeInfo
     */
    bool hasCorrectType(const Value& value) const;
    /**
     * @return true if @p value has a value acceptable for this \ref TypeInfo
     */
    bool hasCorrectValue(const Value& value) const;
public:
    struct Private;
private:
    friend class KisMetaData::SchemaTypeInfoContext;
    Private* const d;
};
}

#endif
