/*
 *  SPDX-FileCopyrightText: 2009 Cyrille Berger <cberger@cberger.net>
 *
 *  SPDX-License-Identifier: LGPL-2.1-or-later
 */

#include "kis_meta_data_type_info.h"

#include <QVariant>

#include "kis_meta_data_parser_p.h"
#include "kis_meta_data_type_info_p.h"
#include "kis_meta_data_value.h"
#include "kis_meta_data_schema.h"

using namespace KisMetaData;

TypeInfo::TypeInfo(TypeInfo::PropertyType _propertyType) : d(new Private)
{
    d->propertyType = _propertyType;
    switch (d->propertyType) {
    case IntegerType:
        d->parser.reset(new IntegerParser);
        break;
    case TextType:
        d->parser.reset(new TextParser);
        break;
    case DateType:
        d->parser.reset(new DateParser);
        break;
    case RationalType:
        d->parser.reset(new RationalParser);
        break;
    case BooleanType:
        // TODO: no common parser is implemented for boolean type
        break;
    case GPSCoordinateType:
        // TODO: no common parser is implemented for boolean type
        break;
    default:
        KIS_SAFE_ASSERT_RECOVER(0 && "wrong constructor is used for type info with embedded type") {
            d->propertyType = IntegerType;
            d->parser.reset(new IntegerParser);
        }
    }
}

struct Q_DECL_HIDDEN TypeInfo::Choice::Private {
    Value value;
    QString hint;
};

TypeInfo::Choice::Choice(const Value& value, const QString& hint) : d(new Private)
{
    d->value = value;
    d->hint = hint;
}

TypeInfo::Choice::Choice(const Choice& _rhs) : d(new Private(*_rhs.d))
{
}

TypeInfo::Choice& TypeInfo::Choice::operator=(const Choice & _rhs)
{
    *d = *_rhs.d;
    return *this;
}

TypeInfo::Choice::~Choice()
{
    delete d;
}
const Value& TypeInfo::Choice::value() const
{
    return d->value;
}

const QString& TypeInfo::Choice::hint() const
{
    return d->hint;
}

TypeInfo::TypeInfo(PropertyType _propertyType, TypeInfoCSP _embedded) : d(new Private)
{
    Q_ASSERT(_propertyType == OrderedArrayType || _propertyType == UnorderedArrayType || _propertyType == AlternativeArrayType || _propertyType == LangArrayType);
    d->propertyType = _propertyType;
    d->embeddedTypeInfo = _embedded;
}

TypeInfo::TypeInfo(PropertyType _propertyType, TypeInfoCSP _embedded, const QList< Choice >& _choices) : d(new Private)
{
    Q_ASSERT(_propertyType == ClosedChoice || _propertyType == OpenedChoice);
    d->propertyType = _propertyType;
    d->embeddedTypeInfo = _embedded;
    d->choices = _choices;
}

TypeInfo::TypeInfo(Schema* _structureSchema, const QString& name) : d(new Private)
{
    d->propertyType = TypeInfo::StructureType;
    d->structureSchema.reset(_structureSchema);
    d->structureName = name;
}

TypeInfo::~TypeInfo()
{
    delete d;
}

TypeInfo::PropertyType TypeInfo::propertyType() const
{
    return d->propertyType;
}

TypeInfoCSP TypeInfo::embeddedPropertyType() const
{
    return d->embeddedTypeInfo.toStrongRef();
}

const QList< TypeInfo::Choice >& TypeInfo::choices() const
{
    return d->choices;
}

Schema* TypeInfo::structureSchema() const
{
    return d->structureSchema.get();
}

const QString& TypeInfo::structureName() const
{
    return d->structureName;
}

const Parser* TypeInfo::parser() const
{
    return embeddedPropertyType() ? embeddedPropertyType()->parser() : d->parser.get();
}

bool checkArray(const Value& value, TypeInfoCSP typeInfo)
{
    QList< Value > values = value.asArray();
    Q_FOREACH (const Value& val, values) {
        if (!typeInfo->hasCorrectType(val)) {
            return false;
        }
    }
    return true;
}

bool TypeInfo::hasCorrectType(const Value& value) const
{
    switch (d->propertyType) {
    case BooleanType:
        return value.type() == Value::Variant && value.asVariant().type() == QMetaType::Bool;
    case IntegerType:
        return value.type() == Value::Variant && value.asVariant().type() == QMetaType::Int;
    case DateType:
        return value.type() == Value::Variant && value.asVariant().type() == QMetaType::QDateTime;
    case GPSCoordinateType:
    case TextType:
        return value.type() == Value::Variant && value.asVariant().type() == QMetaType::QString;
    case OrderedArrayType:
        if (value.type() == Value::OrderedArray) {
            return checkArray(value, embeddedPropertyType());
        } else {
            return false;
        }
    case UnorderedArrayType:
        if (value.type() == Value::UnorderedArray) {
            return checkArray(value, embeddedPropertyType());
        } else {
            return false;
        }
    case AlternativeArrayType:
        if (value.type() == Value::AlternativeArray) {
            return checkArray(value, embeddedPropertyType());
        } else {
            return false;
        }
    case LangArrayType:
        if (value.type() == Value::LangArray) {
            auto embeddedTextType = embeddedPropertyType();
            KIS_SAFE_ASSERT_RECOVER_RETURN_VALUE(embeddedTextType, false);
            QList< Value > values = value.asArray();
            Q_FOREACH (const Value& vallang, values) {
                if (!embeddedTextType->hasCorrectType(vallang) ||
                        !embeddedTextType->hasCorrectType(vallang.propertyQualifiers()["xml:lang"])) {
                    return false;
                }
            }
            return true;
        } else {
            return false;
        }
    case StructureType:
        if (value.type() == Value::Structure) {
            QMap<QString, KisMetaData::Value> structure = value.asStructure();
            for (QMap<QString, KisMetaData::Value>::iterator it = structure.begin();
                    it != structure.end(); ++it) {
                TypeInfoCSP typeInfo = d->structureSchema->propertyType(it.key());
                if (!typeInfo || !typeInfo->hasCorrectType(it.value())) {
                    return false;
                }
            }
            return true;
        } else {
            return false;
        }
    case RationalType:
        return value.type() == Value::Rational;
    case OpenedChoice:
    case ClosedChoice:
        return embeddedPropertyType()->hasCorrectType(value);
    }
    return false;
}

bool TypeInfo::hasCorrectValue(const Value& value) const
{
    if (d->propertyType == ClosedChoice) {
        Q_FOREACH (const Choice& choice, d->choices) {
            if (choice.value() == value) {
                return true;
            }
        }
        return false;
    } else {
        return true;
    }
}
