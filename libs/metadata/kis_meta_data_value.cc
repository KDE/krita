/*
 *  SPDX-FileCopyrightText: 2007, 2010 Cyrille Berger <cberger@cberger.net>
 *
 *  SPDX-License-Identifier: LGPL-2.1-or-later
 */

#include "kis_meta_data_value.h"
#include <QPoint>
#include <QRegularExpression>
#include <QTime>
#include <QVariant>

#include <klocalizedstring.h>

#include <kis_debug.h>
#include <krita_container_utils.h>

#include <variant>

using namespace KisMetaData;

struct Q_DECL_HIDDEN Value::Private {
    Private() : type(Invalid) {}
    std::variant<std::monostate, QVariant, QList<Value>, QMap<QString, Value>, KisMetaData::Rational> value;
    ValueType type;
    QMap<QString, Value> propertyQualifiers;
};

Value::Value() : d(new Private)
{
    d->type = Invalid;
}


Value::Value(const QVariant& variant) : d(new Private)
{
    d->type = Value::Variant;
    d->value = variant;
}

Value::Value(const QList<Value>& array, ValueType type) : d(new Private)
{
    Q_ASSERT(type == OrderedArray || type == UnorderedArray || type == AlternativeArray || type == LangArray);
    d->value = array;
    d->type = type; // TODO: I am hesitating about LangArray to keep them as array or convert them to maps
}

Value::Value(const QMap<QString, Value>& structure) : d(new Private)
{
    d->type = Structure;
    d->value = structure;
}

Value::Value(const KisMetaData::Rational& signedRational) : d(new Private)
{
    d->type = Value::Rational;
    d->value = signedRational;
}


Value::Value(const Value& v) : d(new Private)
{
    d->type = Invalid;
    *this = v;
}

Value& Value::operator=(const Value & v)
{
    d->type = v.d->type;
    d->propertyQualifiers = v.d->propertyQualifiers;
    d->value = v.d->value;
    return *this;
}


Value::~Value()
{
    delete d;
}

void Value::addPropertyQualifier(const QString& _name, const Value& _value)
{
    d->propertyQualifiers[_name] = _value;
}

const QMap<QString, Value>& Value::propertyQualifiers() const
{
    return d->propertyQualifiers;
}

Value::ValueType Value::type() const
{
    return d->type;
}

double Value::asDouble() const
{
    switch (type()) {
    case Variant:
        return std::get<QVariant>(d->value).toDouble(0);
    case Rational: {
        const KisMetaData::Rational& rational = std::get<KisMetaData::Rational>(d->value);
        return rational.numerator / (double)rational.denominator;
    }
    default:
        return 0.0;
    }
    return 0.0;
}

int Value::asInteger() const
{
    switch (type()) {
    case Variant:
        return std::get<QVariant>(d->value).toInt(0);
    case Rational: {
        const KisMetaData::Rational& rational = std::get<KisMetaData::Rational>(d->value);
        return rational.numerator / rational.denominator;
    }
    default:
        return 0;
    }
    return 0;
}

QVariant Value::asVariant() const
{
    switch (type()) {
    case Variant:
        return std::get<QVariant>(d->value);
    case Rational: {
        const KisMetaData::Rational& rational = std::get<KisMetaData::Rational>(d->value);
        return QVariant(QString("%1 / %2").arg(rational.numerator).arg(rational.denominator));
    }
    default: break;
    }
    return QVariant();
}

bool Value::setVariant(const QVariant& variant)
{
    switch (type()) {
    case KisMetaData::Value::Invalid:
        *this = KisMetaData::Value(variant);
        return true;
    case Rational: {
        QRegularExpression rx("([^\\/]*)\\/([^\\/]*)");
        // TODO: erm... did someone forgot to write actual code here?

        // for now just safe assert and return a failure
        KIS_SAFE_ASSERT_RECOVER_NOOP(0 && "Rational metadata values are not implemented!");
        return false;
    }
    case KisMetaData::Value::Variant: {
        QVariant& value = std::get<QVariant>(d->value);
        if (value.type() == variant.type()) {
            value = variant;
            return true;
        }
    }
    return true;
    default:
        break;
    }
    return false;
}

bool Value::setStructureVariant(const QString& fieldNAme, const QVariant& variant)
{
    if (type() == Structure) {
        return std::get<QMap<QString, Value>>(d->value)[fieldNAme].setVariant(variant);
    }
    return false;
}

bool Value::setArrayVariant(int index, const QVariant& variant)
{
    if (isArray()) {
        QList<Value>& array = std::get<QList<Value>>(d->value);
        for (int i = array.size(); i <= index; ++i) {
            array.append(Value());
        }
        array[index].setVariant(variant);
    }
    return false;
}

KisMetaData::Rational Value::asRational() const
{
    if (d->type == Rational) {
        return std::get<KisMetaData::Rational>(d->value);
    }
    return KisMetaData::Rational();
}

QList<Value> Value::asArray() const
{
    if (isArray()) {
        return std::get<QList<Value>>(d->value);
    }
    return QList<Value>();
}


bool Value::isArray() const
{
    return type() == OrderedArray || type() == UnorderedArray || type() == AlternativeArray;
}

QMap<QString, KisMetaData::Value> Value::asStructure() const
{
    if (type() == Structure) {
        return std::get<QMap<QString, Value>>(d->value);
    }
    return QMap<QString, KisMetaData::Value>();
}

QDebug operator<<(QDebug debug, const Value &v)
{
    switch (v.type()) {
    case Value::Invalid:
        debug.nospace() << "invalid value";
        break;
    case Value::Variant:
        debug.nospace() << "Variant: " << v.asVariant();
        break;
    case Value::OrderedArray:
    case Value::UnorderedArray:
    case Value::AlternativeArray:
    case Value::LangArray:
        debug.nospace() << "Array: " << v.asArray();
        break;
    case Value::Structure:
        debug.nospace() << "Structure: " << v.asStructure();
        break;
    case Value::Rational:
        debug.nospace() << "Rational: " << v.asRational().numerator << " / " << v.asRational().denominator;
        break;
    }
    return debug.space();
}

bool Value::operator!=(const Value& rhs) const
{
    return !(*this == rhs);
}

bool Value::operator==(const Value& rhs) const
{
    if (d->type != rhs.d->type) return false;
    switch (d->type) {
    case Value::Invalid:
        return true;
    case Value::Variant:
        return asVariant() == rhs.asVariant();
    case Value::OrderedArray:
    case Value::AlternativeArray:
        return asArray() == rhs.asArray();
    case Value::UnorderedArray:
    case Value::LangArray:
        return KritaUtils::compareListsUnordered(asArray(), rhs.asArray());
    case Value::Structure:
        return asStructure() == rhs.asStructure();
    case Value::Rational:
        return asRational() == rhs.asRational();
    }
    return false;
}

Value& Value::operator+=(const Value & v)
{
    switch (d->type) {
    case Value::Invalid:
        Q_ASSERT(v.type() == Value::Invalid);
        break;
    case Value::Variant:
        Q_ASSERT(v.type() == Value::Variant);
        {
            QVariant& value = std::get<QVariant>(d->value);
            QVariant v1 = value;
            QVariant v2 = std::get<QVariant>(v.d->value);
            Q_ASSERT(v2.canConvert(v1.type()));
            switch (v1.type()) {
            default:
                warnMetaData << "KisMetaData: Merging metadata of type" << v1.type() << "is unsupported!";
                break;
            case QMetaType::QDate:
                value = qMax(v1.toDate(), v2.toDate());
                break;
            case QMetaType::QDateTime:
                value = qMax(v1.toDate(), v2.toDate());
                break;
            case QMetaType::Double:
                value = v1.toDouble() + v2.toDouble();
                break;
            case QMetaType::Int:
                value = v1.toInt() + v2.toInt();
                break;
            case QMetaType::QVariantList:
                value = v1.toList() + v2.toList();
                break;
            case QMetaType::LongLong:
                value = v1.toLongLong() + v2.toLongLong();
                break;
            case QMetaType::QPoint:
                value = v1.toPoint() + v2.toPoint();
                break;
            case QMetaType::QPointF:
                value = v1.toPointF() + v2.toPointF();
                break;
            case QMetaType::QString:
                value = QVariant(v1.toString() + v2.toString());
                break;
            case QMetaType::QStringList:
                value = v1.toStringList() + v2.toStringList();
                break;
            case QMetaType::QTime: {
                QTime t1 = v1.toTime();
                QTime t2 = v2.toTime();
                int h = t1.hour() + t2.hour();
                int m = t1.minute() + t2.minute();
                int s = t1.second() + t2.second();
                int ms = t1.msec() + t2.msec();
                if (ms > 999) {
                    ms -= 999; s++;
                }
                if (s > 60) {
                    s -= 60; m++;
                }
                if (m > 60) {
                    m -= 60; h++;
                }
                if (h > 24) {
                    h -= 24;
                }
                value = QTime(h, m, s, ms);
            }
            break;
            case QMetaType::UInt:
                value = v1.toUInt() + v2.toUInt();
                break;
            case QMetaType::ULongLong:
                value = v1.toULongLong() + v2.toULongLong();
                break;
            }

        }
        break;
    case Value::OrderedArray:
    case Value::UnorderedArray:
    case Value::AlternativeArray: {
        QList<Value>& array = std::get<QList<Value>>(d->value);
        if (v.isArray()) {
            array += std::get<QList<Value>>(v.d->value);
        } else {
            array.append(v);
        }
    }
    break;
    case Value::LangArray: {
        Q_ASSERT(v.type() == Value::LangArray);
    }
    break;
    case Value::Structure: {
        Q_ASSERT(v.type() == Value::Structure);
        break;
    }
    case Value::Rational: {
        Q_ASSERT(v.type() == Value::Rational);
        KisMetaData::Rational& value = std::get<KisMetaData::Rational>(d->value);
        const KisMetaData::Rational& other = std::get<KisMetaData::Rational>(v.d->value);
        value.numerator =
            (value.numerator * other.denominator)
            + (other.numerator * value.denominator);
        value.denominator *= other.denominator;
        break;
    }
    }
    return *this;
}

QMap<QString, KisMetaData::Value> Value::asLangArray() const
{
    Q_ASSERT(d->type == LangArray);
    QMap<QString, KisMetaData::Value> langArray;
    Q_FOREACH (const KisMetaData::Value& val, std::get<QList<Value>>(d->value)) {
        Q_ASSERT(val.d->propertyQualifiers.contains("xml:lang"));  // TODO probably worth to have an assert for this in the constructor as well
        KisMetaData::Value valKeyVal = val.d->propertyQualifiers.value("xml:lang");
        Q_ASSERT(valKeyVal.type() == Variant);
        QVariant valKeyVar = valKeyVal.asVariant();
        Q_ASSERT(valKeyVar.type() == QMetaType::QString);
        langArray[valKeyVar.toString()] = val;
    }
    return langArray;
}

QString Value::toString() const
{
    switch (type()) {
    case Value::Invalid:
        return i18n("Invalid value.");
    case Value::Variant:
        return std::get<QVariant>(d->value).toString();
        break;
    case Value::OrderedArray:
    case Value::UnorderedArray:
    case Value::AlternativeArray:
    case Value::LangArray: {
        const QList<Value>& array = std::get<QList<Value>>(d->value);
        QString r = QString("[%1]{ ").arg(array.size());
        for (int i = 0; i < array.size(); ++i) {
            const Value& val = array.at(i);
            r += val.toString();
            if (i != array.size() - 1) {
                r += ',';
            }
            r += ' ';
        }
        r += '}';
        return r;
    }
    case Value::Structure: {
        QString r = "{ ";
        const QMap<QString, Value>& structure = std::get<QMap<QString, Value>>(d->value);
        QList<QString> fields = structure.keys();
        for (int i = 0; i < fields.count(); ++i) {
            const QString& field = fields[i];
            const Value& val = structure.value(field);
            r += field + " => " + val.toString();
            if (i != fields.count() - 1) {
                r += ',';
            }
            r += ' ';
        }
        r += '}';
        return r;
    }
    break;
    case Value::Rational:
    {
        const KisMetaData::Rational& rational = std::get<KisMetaData::Rational>(d->value);
        return QString("%1 / %2").arg(rational.numerator).arg(rational.denominator);
    }
    }
    return i18n("Invalid value.");
}
