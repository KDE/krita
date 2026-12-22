/*
 *  SPDX-FileCopyrightText: 2008-2009 Cyrille Berger <cberger@cberger.net>
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "kis_meta_data_test.h"

#include <QBuffer>

#include <simpletest.h>
#include "kis_meta_data_entry.h"
#include "kis_meta_data_filter_registry.h"
#include "kis_meta_data_value.h"
#include "kis_meta_data_schema.h"
#include "kis_meta_data_schema_type_info_context.h"
#include "kis_meta_data_schema_registry.h"
#include "kis_meta_data_store.h"
#include "kis_meta_data_io_backend.h"
#include "kis_meta_data_backend_registry.h"
#include "kis_meta_data_type_info.h"
#include "kis_meta_data_type_info_p.h"
#include "kis_meta_data_parser.h"
#include "kis_meta_data_validator.h"

#include <kistest.h>

using namespace KisMetaData;

struct CustomStruct {
    int customValue1 {0};
};

Q_DECLARE_METATYPE(CustomStruct)

KisMetaData::Value createValue(const QString &valueType, int seed = 0, int baseValue = 42)
{
    KisMetaData::Value value;

    if (valueType == "int") {
        value = KisMetaData::Value(baseValue);
    } else if (valueType == "double") {
        value = KisMetaData::Value(qreal(baseValue) / 100.0);
    } else if (valueType == "string") {
        value = KisMetaData::Value(QString("test-string-%1").arg(baseValue));
    } else if (valueType == "olist") {
        QList<KisMetaData::Value> list;
        list << KisMetaData::Value(baseValue);
        list << KisMetaData::Value(baseValue + 1);
        list << KisMetaData::Value(baseValue + 2);
        value = KisMetaData::Value(list, KisMetaData::Value::OrderedArray);
    } else if (valueType == "ulist") {
        QList<KisMetaData::Value> list;
        list << KisMetaData::Value(baseValue + ((seed + 0) % 3));
        list << KisMetaData::Value(baseValue + ((seed + 1) % 3));
        list << KisMetaData::Value(baseValue + ((seed + 2) % 3));
        value = KisMetaData::Value(list, KisMetaData::Value::UnorderedArray);
    } else if (valueType == "struct") {
        QMap<QString, KisMetaData::Value> map;
        map.insert("value1", KisMetaData::Value(baseValue));
        map.insert("value2", KisMetaData::Value(baseValue + 1));
        map.insert("value3", KisMetaData::Value(baseValue + 2));
        value = KisMetaData::Value(map);
    } else if (valueType == "rational") {
        value = KisMetaData::Rational(baseValue, baseValue + 1);
    }

    return value;
}

KisMetaData::Value KisMetaDataTest::createRationalValue()
{
    return KisMetaData::Value(Rational(12, -42));
}

KisMetaData::Value KisMetaDataTest::createIntegerValue(int v)
{
    return KisMetaData::Value(v);
}

KisMetaData::Value KisMetaDataTest::createStringValue()
{
    return KisMetaData::Value("Hello World !");
}

KisMetaData::Value KisMetaDataTest::createListValue()
{
    QList<Value> list;
    list << createRationalValue() << createIntegerValue() << createStringValue();
    return list;
}


#define TEST_SCHEMA(uriStr) \
    { \
        const Schema* schema = SchemaRegistry::instance()->schemaFromUri(KisMetaData::Schema::uriStr); \
        QVERIFY(schema); \
        QCOMPARE(schema->uri(), KisMetaData::Schema::uriStr); \
        QCOMPARE(schema, SchemaRegistry::instance()->schemaFromPrefix(schema->prefix()) ); \
        QVERIFY( !SchemaRegistry::instance()->create("http://tartampion.com", schema->prefix())); \
        QCOMPARE(schema, SchemaRegistry::instance()->create(KisMetaData::Schema::uriStr, "tartampion")); \
        QCOMPARE(QString(schema->prefix() + ":hello"), schema->generateQualifiedName("hello")); \
    }


void KisMetaDataTest::testSchemaBasic()
{
    TEST_SCHEMA(TIFFSchemaUri);
    TEST_SCHEMA(EXIFSchemaUri);
    TEST_SCHEMA(DublinCoreSchemaUri);
    TEST_SCHEMA(XMPSchemaUri);
    TEST_SCHEMA(XMPRightsSchemaUri);
    TEST_SCHEMA(MakerNoteSchemaUri);
    TEST_SCHEMA(IPTCSchemaUri);
    TEST_SCHEMA(PhotoshopSchemaUri);
}



void KisMetaDataTest::testRationals()
{
    {
        KisMetaData::Rational sr(-10, -14);
        QCOMPARE(sr.numerator, -10);
        QCOMPARE(sr.denominator, -14);
        KisMetaData::Rational sr2(14, 10);
        QVERIFY(sr == sr);
        QVERIFY(!(sr == sr2));
        QVERIFY(sr != sr2);
    }
    {
        KisMetaData::Rational sr(10, 14);
        QCOMPARE(sr.numerator, 10);
        QCOMPARE(sr.denominator, 14);
        KisMetaData::Rational sr2(14, 10);
        QVERIFY(sr == sr);
        QVERIFY(!(sr == sr2));
        QVERIFY(sr != sr2);
    }
}

void KisMetaDataTest::testValueCreation()
{
    {
        Value v;
        QCOMPARE(v.type(), Value::Invalid);
    }
    {
        Value v(10);
        QCOMPARE(v.type(), Value::Variant);
        QCOMPARE(v.asVariant().toInt(), 10);
        QCOMPARE(v.asInteger(), 10);
        QCOMPARE(createIntegerValue().type(), Value::Variant);
    }
    {
        Value v("Hello World !");
        QCOMPARE(v.type(), Value::Variant);
        QCOMPARE(v.asVariant().toString(), QString("Hello World !"));
        QCOMPARE(createStringValue().type(), Value::Variant);
    }
    {
        KisMetaData::Rational sr(42, -12);
        Value v(sr);
        QCOMPARE(v.type(), Value::Rational);
        QCOMPARE(v.asRational(), sr);
        QCOMPARE(createRationalValue().type(), Value::Rational);
        QCOMPARE(v.asInteger(), -42 / 12);
        QCOMPARE(v.asDouble(), -42.0 / 12.0);
    }
    {
        KisMetaData::Rational sr(42, 12);
        Value v(sr);
        QCOMPARE(v.type(), Value::Rational);
        QCOMPARE(v.asRational(), sr);
        QCOMPARE(createRationalValue().type(), Value::Rational);
        QCOMPARE(v.asInteger(), 42 / 12);
        QCOMPARE(v.asDouble(), 42.0 / 12.0);
    }
    {
        QList<Value> list;
        list << createRationalValue() << createIntegerValue() << createStringValue();
        Value v(list);
        QCOMPARE(v.type(), Value::OrderedArray);
        QVERIFY(v.isArray());
        QCOMPARE(v.asArray(), list);
        QCOMPARE(createListValue().type(), Value::OrderedArray);
    }
    {
        Value v(QList<Value>(), Value::OrderedArray);
        QCOMPARE(v.type(), Value::OrderedArray);
        QVERIFY(v.isArray());
    }
    {
        Value v(QList<Value>(), Value::UnorderedArray);
        QCOMPARE(v.type(), Value::UnorderedArray);
        QVERIFY(v.isArray());
    }
    {
        Value v(QList<Value>(), Value::AlternativeArray);
        QCOMPARE(v.type(), Value::AlternativeArray);
        QVERIFY(v.isArray());
    }
}

void KisMetaDataTest::testValueEquality_data()
{
    QTest::addColumn<QString>("valueType");
    QTest::addRow("int") << "int";
    QTest::addRow("double") << "double";
    QTest::addRow("string") << "string";
    QTest::addRow("olist") << "olist";
    QTest::addRow("ulist") << "ulist";
    QTest::addRow("struct") << "struct";
    QTest::addRow("rational") << "rational";
}

void KisMetaDataTest::testValueEquality()
{
    QFETCH(QString, valueType);

    Value lhsValue = createValue(valueType, 0);
    Value rhsValue = createValue(valueType, 1);

    QCOMPARE(lhsValue, rhsValue);
}

void KisMetaDataTest::testValueAssign_data()
{
    testValueEquality_data();
}

void KisMetaDataTest::testValueAssign()
{
    QFETCH(QString, valueType);

    Value lhsValue = createValue(valueType, 0, 42);
    Value rhsValue = createValue(valueType, 0, 43);

    QVERIFY(lhsValue != rhsValue);

    lhsValue = rhsValue;

    QVERIFY(lhsValue == rhsValue);
}

void KisMetaDataTest::testValueCopy_data()
{
    testValueEquality_data();
}

void KisMetaDataTest::testValueCopy()
{
    QFETCH(QString, valueType);

    Value rhsValue = createValue(valueType, 0, 42);
    Value lhsValue(rhsValue);

    QVERIFY(lhsValue == rhsValue);
}

void KisMetaDataTest::testEntry()
{
    const Schema* schema = SchemaRegistry::instance()->schemaFromUri(KisMetaData::Schema::TIFFSchemaUri);
    Value v1 = createIntegerValue(42);
    Value v2 = createIntegerValue(12);
    Entry e(schema, "test", v1);
    QVERIFY(schema);
    QCOMPARE(e.name(), QString("test"));
    QCOMPARE(e.schema(), schema);
    QCOMPARE(e.qualifiedName(), schema->generateQualifiedName("test"));
    QCOMPARE(e.value(), v1);
    e.value() = v2;
    QCOMPARE(e.value(), v2);
}

void KisMetaDataTest::testStore()
{
    const Schema* schema = SchemaRegistry::instance()->schemaFromUri(KisMetaData::Schema::TIFFSchemaUri);
    QVERIFY(schema);
    Store s;
    Entry e(schema, "test", createIntegerValue());
    QVERIFY(!s.containsEntry(schema, "test"));
    s.addEntry(e);
    QVERIFY(s.containsEntry(schema, "test"));
    QVERIFY(s.containsEntry(e.qualifiedName()));
    QVERIFY(s.containsEntry(KisMetaData::Schema::TIFFSchemaUri, "test"));
    s.removeEntry(schema, "test");
    QVERIFY(!s.containsEntry(schema, "test"));
    Entry& e2 = s.getEntry(schema, "hello");
    QVERIFY(s.containsEntry(schema, "hello"));
    QVERIFY(e2.name() == "hello");
    QVERIFY(e2.schema() == schema);
}

void KisMetaDataTest::testFilters()
{
    // Test anonymizer
    {
        Store s;
        const KisMetaData::Filter* filter = FilterRegistry::instance()->get("Anonymizer");
        QVERIFY(filter);
        const KisMetaData::Schema* dcSchema = KisMetaData::SchemaRegistry::instance()->schemaFromUri(KisMetaData::Schema::DublinCoreSchemaUri);
        QVERIFY(dcSchema);
        s.addEntry(Entry(dcSchema, "contributor", Value("somevalue")));
        s.addEntry(Entry(dcSchema, "creator", Value("somevalue")));
        s.addEntry(Entry(dcSchema, "publisher", Value("somevalue")));
        s.addEntry(Entry(dcSchema, "rights", Value("somevalue")));
        const KisMetaData::Schema* psSchema = KisMetaData::SchemaRegistry::instance()->schemaFromUri(KisMetaData::Schema::PhotoshopSchemaUri);
        s.addEntry(Entry(psSchema, "AuthorsPosition", Value("somevalue")));
        s.addEntry(Entry(psSchema, "CaptionWriter", Value("somevalue")));
        s.addEntry(Entry(psSchema, "Credit", Value("somevalue")));
        s.addEntry(Entry(psSchema, "City", Value("somevalue")));
        s.addEntry(Entry(psSchema, "Country", Value("somevalue")));
        QList<const KisMetaData::Filter*> filters;
        filters << filter;
        s.applyFilters(filters);
        QVERIFY(!s.containsEntry(dcSchema, "contributor"));
        QVERIFY(!s.containsEntry(dcSchema, "creator"));
        QVERIFY(!s.containsEntry(dcSchema, "publisher"));
        QVERIFY(!s.containsEntry(dcSchema, "rights"));
        QVERIFY(!s.containsEntry(psSchema, "AuthorsPosition"));
        QVERIFY(!s.containsEntry(psSchema, "CaptionWriter"));
        QVERIFY(!s.containsEntry(psSchema, "Credit"));
        QVERIFY(!s.containsEntry(psSchema, "City"));
        QVERIFY(!s.containsEntry(psSchema, "Country"));
    }
}

void KisMetaDataTest::testTypeInfo()
{
    KisMetaData::SchemaTypeInfoContext context;

    QVERIFY(context.boolean()->propertyType() == TypeInfo::BooleanType);
    QVERIFY(context.boolean()->embeddedPropertyType() == 0);
    QVERIFY(context.boolean()->choices().size() == 0);
    QVERIFY(context.boolean()->hasCorrectType(Value(true)));
    QVERIFY(!context.boolean()->hasCorrectType(createIntegerValue()));
    QVERIFY(!context.boolean()->hasCorrectType(createStringValue()));
    QVERIFY(!context.boolean()->hasCorrectType(createListValue()));

    QVERIFY(context.integer()->propertyType() == TypeInfo::IntegerType);
    QVERIFY(context.integer()->embeddedPropertyType() == 0);
    QVERIFY(context.integer()->choices().size() == 0);
    QVERIFY(!context.integer()->hasCorrectType(Value(true)));
    QVERIFY(context.integer()->hasCorrectType(createIntegerValue()));
    QVERIFY(!context.integer()->hasCorrectType(createStringValue()));
    QVERIFY(!context.integer()->hasCorrectType(createListValue()));

    QVERIFY(context.text()->propertyType() == TypeInfo::TextType);
    QVERIFY(context.text()->embeddedPropertyType() == 0);
    QVERIFY(context.text()->choices().size() == 0);
    QVERIFY(!context.text()->hasCorrectType(Value(true)));
    QVERIFY(!context.text()->hasCorrectType(createIntegerValue()));
    QVERIFY(context.text()->hasCorrectType(createStringValue()));
    QVERIFY(!context.text()->hasCorrectType(createListValue()));

    QVERIFY(context.date()->propertyType() == TypeInfo::DateType);
    QVERIFY(context.date()->embeddedPropertyType() == 0);
    QVERIFY(context.date()->choices().size() == 0);
    QVERIFY(context.date()->hasCorrectType(Value(QDateTime())));
    QVERIFY(!context.date()->hasCorrectType(createIntegerValue()));
    QVERIFY(!context.date()->hasCorrectType(createStringValue()));
    QVERIFY(!context.date()->hasCorrectType(createListValue()));

    QVERIFY(context.rational()->propertyType() == TypeInfo::RationalType);
    QVERIFY(context.rational()->embeddedPropertyType() == 0);
    QVERIFY(context.rational()->choices().size() == 0);
    QVERIFY(context.rational()->hasCorrectType(createRationalValue()));
    QVERIFY(!context.rational()->hasCorrectType(createIntegerValue()));
    QVERIFY(!context.rational()->hasCorrectType(createStringValue()));
    QVERIFY(!context.rational()->hasCorrectType(createListValue()));

    QVERIFY(context.gpsCoordinate()->propertyType() == TypeInfo::GPSCoordinateType);
    QVERIFY(context.gpsCoordinate()->embeddedPropertyType() == 0);
    QVERIFY(context.gpsCoordinate()->choices().size() == 0);

    QVERIFY(context.langArray()->propertyType() == TypeInfo::LangArrayType);
    QVERIFY(context.langArray()->embeddedPropertyType() == context.text());
    QVERIFY(context.langArray()->choices().size() == 0);

    // Create List of integer Value
    QList< Value > goodIntegerList;
    goodIntegerList.push_back(createIntegerValue());
    goodIntegerList.push_back(createIntegerValue(12));
    QList< Value > badIntegerList;
    badIntegerList.push_back(createIntegerValue());
    badIntegerList.push_back(createStringValue());
    badIntegerList.push_back(createIntegerValue(12));

    // Test OrderedArray
    TypeInfoCSP arrOA1 = context.orderedArray(context.integer());
    QVERIFY(arrOA1->propertyType() == TypeInfo::OrderedArrayType);
    QVERIFY(arrOA1->embeddedPropertyType() == context.integer());
    QVERIFY(arrOA1->choices().size() == 0);
    QVERIFY(arrOA1 == context.orderedArray(context.integer()));
    TypeInfoCSP arrOA2 = context.orderedArray(context.text());
    QVERIFY(arrOA1 != arrOA2);
    QVERIFY(arrOA2->embeddedPropertyType() == context.text());
    QVERIFY(!arrOA1->hasCorrectType(Value(true)));
    QVERIFY(!arrOA1->hasCorrectType(createIntegerValue()));
    QVERIFY(!arrOA1->hasCorrectType(createStringValue()));
    QVERIFY(!arrOA1->hasCorrectType(createListValue()));
    QVERIFY(arrOA1->hasCorrectType(Value(goodIntegerList, Value::OrderedArray)));
    QVERIFY(!arrOA1->hasCorrectType(Value(badIntegerList, Value::OrderedArray)));

    // Test UnorderedArray
    TypeInfoCSP arrUOA1 = context.unorderedArray(context.integer());
    QVERIFY(arrUOA1->propertyType() == TypeInfo::UnorderedArrayType);
    QVERIFY(arrUOA1->embeddedPropertyType() == context.integer());
    QVERIFY(arrUOA1->choices().size() == 0);
    QVERIFY(arrUOA1 == context.unorderedArray(context.integer()));
    TypeInfoCSP arrUOA2 = context.unorderedArray(context.text());
    QVERIFY(arrUOA1 != arrUOA2);
    QVERIFY(arrUOA2->embeddedPropertyType() == context.text());
    QVERIFY(arrUOA1 != arrOA1);
    QVERIFY(arrUOA2 != arrOA2);
    QVERIFY(!arrUOA1->hasCorrectType(Value(true)));
    QVERIFY(!arrUOA1->hasCorrectType(createIntegerValue()));
    QVERIFY(!arrUOA1->hasCorrectType(createStringValue()));
    QVERIFY(!arrUOA1->hasCorrectType(createListValue()));
    QVERIFY(arrUOA1->hasCorrectType(Value(goodIntegerList, Value::UnorderedArray)));
    QVERIFY(!arrUOA1->hasCorrectType(Value(badIntegerList, Value::UnorderedArray)));

    // Test AlternativeArray
    TypeInfoCSP arrAA1 = context.alternativeArray(context.integer());
    QVERIFY(arrAA1->propertyType() == TypeInfo::AlternativeArrayType);
    QVERIFY(arrAA1->embeddedPropertyType() == context.integer());
    QVERIFY(arrAA1->choices().size() == 0);
    QVERIFY(arrAA1 == context.alternativeArray(context.integer()));
    TypeInfoCSP arrAA2 = context.alternativeArray(context.text());
    QVERIFY(arrAA1 != arrAA2);
    QVERIFY(arrAA2->embeddedPropertyType() == context.text());
    QVERIFY(arrAA1 != arrOA1);
    QVERIFY(arrAA1 != arrUOA1);
    QVERIFY(arrAA2 != arrOA2);
    QVERIFY(arrAA2 != arrUOA2);
    QVERIFY(!arrAA1->hasCorrectType(Value(true)));
    QVERIFY(!arrAA1->hasCorrectType(createIntegerValue()));
    QVERIFY(!arrAA1->hasCorrectType(createStringValue()));
    QVERIFY(!arrAA1->hasCorrectType(createListValue()));
    QVERIFY(arrAA1->hasCorrectType(Value(goodIntegerList, Value::AlternativeArray)));
    QVERIFY(!arrAA1->hasCorrectType(Value(badIntegerList, Value::AlternativeArray)));

    // Test Choice
    QList< TypeInfo::Choice > choices;
    choices.push_back(TypeInfo::Choice(Value(12), "Hello"));
    choices.push_back(TypeInfo::Choice(Value(42), "World"));
    TypeInfoCSP oChoice = context.createChoice(TypeInfo::OpenedChoice, context.integer(), choices);
    QVERIFY(oChoice->propertyType() == TypeInfo::OpenedChoice);
    QVERIFY(oChoice->embeddedPropertyType() == context.integer());
    QVERIFY(oChoice->choices().size() == 2);
    QVERIFY(oChoice->choices()[0].value() == Value(12));
    QVERIFY(oChoice->choices()[0].hint() == "Hello");
    QVERIFY(oChoice->choices()[1].value() == Value(42));
    QVERIFY(oChoice->choices()[1].hint() == "World");
    QVERIFY(!oChoice->hasCorrectType(Value(true)));
    QVERIFY(oChoice->hasCorrectType(createIntegerValue(12)));
    QVERIFY(oChoice->hasCorrectType(createIntegerValue(-12)));
    QVERIFY(oChoice->hasCorrectType(createIntegerValue(42)));
    QVERIFY(!oChoice->hasCorrectType(createStringValue()));
    QVERIFY(!oChoice->hasCorrectType(createListValue()));
    QVERIFY(!oChoice->hasCorrectType(Value(goodIntegerList, Value::AlternativeArray)));
    QVERIFY(!oChoice->hasCorrectType(Value(badIntegerList, Value::AlternativeArray)));

    TypeInfoCSP cChoice = context.createChoice(TypeInfo::ClosedChoice, context.integer(), choices);
    QVERIFY(cChoice->propertyType() == TypeInfo::ClosedChoice);
    QVERIFY(!cChoice->hasCorrectType(Value(true)));
    QVERIFY(cChoice->hasCorrectType(createIntegerValue(12)));
    QVERIFY(cChoice->hasCorrectType(createIntegerValue(-12)));
    QVERIFY(cChoice->hasCorrectType(createIntegerValue(42)));
    QVERIFY(!cChoice->hasCorrectType(createStringValue()));
    QVERIFY(!cChoice->hasCorrectType(createListValue()));
    QVERIFY(!cChoice->hasCorrectType(Value(goodIntegerList, Value::AlternativeArray)));
    QVERIFY(!cChoice->hasCorrectType(Value(badIntegerList, Value::AlternativeArray)));
    QVERIFY(cChoice->hasCorrectValue(createIntegerValue(12)));
    QVERIFY(!cChoice->hasCorrectValue(createIntegerValue(-12)));
    QVERIFY(cChoice->hasCorrectValue(createIntegerValue(42)));

    // Test structure


}

void KisMetaDataTest::testSchemaParse()
{
    const Schema* exifSchema = SchemaRegistry::instance()->schemaFromUri(Schema::EXIFSchemaUri);
    QVERIFY(exifSchema);

    TypeInfoCSP colorSpaceType = exifSchema->propertyType("ColorSpace");
    QVERIFY(colorSpaceType);
    QVERIFY(colorSpaceType->propertyType() == TypeInfo::ClosedChoice);
    QVERIFY(colorSpaceType->choices().size() == 2);
    QVERIFY(colorSpaceType->choices()[0].value() == Value(1));
    QVERIFY(colorSpaceType->choices()[0].hint() == "sRGB");
    QVERIFY(colorSpaceType->choices()[1].value() == Value(65635));
    QVERIFY(colorSpaceType->choices()[1].hint() == "uncalibrated");

    QVERIFY(exifSchema->propertyType("CompressedBitsPerPixel"));
    QVERIFY(exifSchema->propertyType("CompressedBitsPerPixel")->propertyType() == TypeInfo::RationalType);

    QVERIFY(exifSchema->propertyType("PixelXDimension"));
    QVERIFY(exifSchema->propertyType("PixelXDimension")->propertyType() == TypeInfo::IntegerType);

    QVERIFY(exifSchema->propertyType("UserComment"));
    QVERIFY(exifSchema->propertyType("UserComment")->propertyType() == TypeInfo::LangArrayType);

    QVERIFY(exifSchema->propertyType("RelatedSoundFile"));
    QVERIFY(exifSchema->propertyType("RelatedSoundFile")->propertyType() == TypeInfo::TextType);

    QVERIFY(exifSchema->propertyType("DateTimeOriginal"));
    QVERIFY(exifSchema->propertyType("DateTimeOriginal")->propertyType() == TypeInfo::DateType);

    QVERIFY(exifSchema->propertyType("ISOSpeedRatings"));
    QVERIFY(exifSchema->propertyType("ISOSpeedRatings")->propertyType() == TypeInfo::OrderedArrayType);
    QVERIFY(exifSchema->propertyType("ISOSpeedRatings")->embeddedPropertyType()->propertyType() == TypeInfo::IntegerType);

    TypeInfoCSP oecfType = exifSchema->propertyType("OECF");
    QVERIFY(oecfType);
    QVERIFY(oecfType->propertyType() == TypeInfo::StructureType);
    QVERIFY(oecfType == exifSchema->structure("OECFSFR"));
    QVERIFY(oecfType->structureName() == "OECFSFR");
    QVERIFY(oecfType->structureSchema());
    QVERIFY(oecfType->structureSchema()->propertyType("Columns")->propertyType() == TypeInfo::IntegerType);
    QVERIFY(oecfType->structureSchema()->propertyType("Rows")->propertyType() == TypeInfo::IntegerType);
    QVERIFY(oecfType->structureSchema()->propertyType("Names")->propertyType() == TypeInfo::OrderedArrayType);
    QVERIFY(oecfType->structureSchema()->propertyType("Names")->embeddedPropertyType()->propertyType() == TypeInfo::TextType);
    QVERIFY(oecfType->structureSchema()->propertyType("Values")->propertyType() == TypeInfo::OrderedArrayType);
    QVERIFY(oecfType->structureSchema()->propertyType("Values")->embeddedPropertyType()->propertyType() == TypeInfo::RationalType);

}

void KisMetaDataTest::testParser()
{
    KisMetaData::SchemaTypeInfoContext context;

    Value intV = context.integer()->parser()->parse("1242");
    QVERIFY(intV.type() == Value::Variant);
    QVERIFY(intV.asVariant() == 1242);
    QVERIFY(intV.asVariant().type() == QMetaType::Int);

    Value textV = context.text()->parser()->parse("Bouh");
    QVERIFY(textV.type() == Value::Variant);
    QVERIFY(textV.asVariant() == "Bouh");
    QVERIFY(textV.asVariant().type() == QMetaType::QString);

    Value dateV1 = context.date()->parser()->parse("2005-10-31");
    QVERIFY(dateV1.type() == Value::Variant);
    QDateTime d1 = dateV1.asVariant().toDateTime();
    QVERIFY(d1.date().year() == 2005);
    QVERIFY(d1.date().month() == 10);
    QVERIFY(d1.date().day() == 31);

    Value dateV2 = context.date()->parser()->parse("2005");
    QVERIFY(dateV2.type() == Value::Variant);
    QDateTime d2 = dateV2.asVariant().toDateTime();
    QVERIFY(d2.date().year() == 2005);

    Value dateV3 = context.date()->parser()->parse("2005-12");
    QVERIFY(dateV3.type() == Value::Variant);
    QDateTime d3 = dateV3.asVariant().toDateTime();
    QVERIFY(d3.date().year() == 2005);
    QVERIFY(d3.date().month() == 12);

    Value dateV4 = context.date()->parser()->parse("2005-10-31T12:20");
    QVERIFY(dateV4.type() == Value::Variant);
    QDateTime d4 = dateV4.asVariant().toDateTime();
    QVERIFY(d4.date().year() == 2005);
    QVERIFY(d4.date().month() == 10);
    QVERIFY(d4.date().day() == 31);
    QVERIFY(d4.time().hour() == 12);
    QVERIFY(d4.time().minute() == 20);

    Value dateV5 = context.date()->parser()->parse("2005-10-31T12:20:32");
    QVERIFY(dateV5.type() == Value::Variant);
    QDateTime d5 = dateV5.asVariant().toDateTime();
    QVERIFY(d5.date().year() == 2005);
    QVERIFY(d5.date().month() == 10);
    QVERIFY(d5.date().day() == 31);
    QVERIFY(d5.time().hour() == 12);
    QVERIFY(d5.time().minute() == 20);
    QVERIFY(d5.time().second() == 32);

    Value rational1 = context.rational()->parser()->parse("-10/20");
    QVERIFY(rational1.type() == Value::Rational);
    QVERIFY(rational1.asRational().numerator == -10);
    QVERIFY(rational1.asRational().denominator == 20);

    Value rational2 = context.rational()->parser()->parse("10/20");
    QVERIFY(rational2.type() == Value::Rational);
    QVERIFY(rational2.asRational().numerator == 10);
    QVERIFY(rational2.asRational().denominator == 20);
}

void KisMetaDataTest::testValidator()
{
    Store store;
    const Schema* exif = SchemaRegistry::instance()->schemaFromUri(Schema::EXIFSchemaUri);
    QVERIFY(exif);
    store.addEntry(Entry(exif, "PixelXDimension", createIntegerValue()));
    store.addEntry(Entry(exif, "PixelYDimension", createIntegerValue()));
    store.addEntry(Entry(exif, "RelatedSoundFile", createStringValue()));
    store.addEntry(Entry(exif, "ColorSpace", createIntegerValue(1)));
    store.addEntry(Entry(exif, "ExposureTime", createRationalValue()));
    Validator validator(&store);
    QCOMPARE(validator.countInvalidEntries(), 0);
    QCOMPARE(validator.countValidEntries(), 5);
    QCOMPARE(validator.invalidEntries().size(), 0);

    // Unknown entry
    store.addEntry(Entry(exif, "azerty", createIntegerValue()));
    validator.revalidate();
    QCOMPARE(validator.countInvalidEntries(), 1);
    QCOMPARE(validator.countValidEntries(), 5);
    QCOMPARE(validator.invalidEntries()[ exif->generateQualifiedName("azerty")].type(), Validator::Reason::UNKNOWN_ENTRY);
    store.removeEntry(exif, "azerty");

    // Invalid type for rational
    store.addEntry(Entry(exif, "FNumber", createIntegerValue()));
    validator.revalidate();
    QCOMPARE(validator.countInvalidEntries(), 1);
    QCOMPARE(validator.countValidEntries(), 5);
    QCOMPARE(validator.invalidEntries()[ exif->generateQualifiedName("FNumber")].type(), Validator::Reason::INVALID_TYPE);
    store.removeEntry(exif, "FNumber");

    // Invalid type for integer
    store.addEntry(Entry(exif, "SubjectLocation", createStringValue()));
    validator.revalidate();
    QCOMPARE(validator.countInvalidEntries(), 1);
    QCOMPARE(validator.countValidEntries(), 5);
    QCOMPARE(validator.invalidEntries()[ exif->generateQualifiedName("SubjectLocation")].type(), Validator::Reason::INVALID_TYPE);
    store.removeEntry(exif, "SubjectLocation");

    // Invalid type for choice
    store.addEntry(Entry(exif, "SensingMethod", createStringValue()));
    validator.revalidate();
    QCOMPARE(validator.countInvalidEntries(), 1);
    QCOMPARE(validator.countValidEntries(), 5);
    QCOMPARE(validator.invalidEntries()[ exif->generateQualifiedName("SensingMethod")].type(), Validator::Reason::INVALID_TYPE);
    store.removeEntry(exif, "SensingMethod");

    // Invalid value for choice
    store.addEntry(Entry(exif, "SensingMethod", createIntegerValue(1242)));
    validator.revalidate();
    QCOMPARE(validator.countInvalidEntries(), 1);
    QCOMPARE(validator.countValidEntries(), 5);
    QCOMPARE(validator.invalidEntries()[ exif->generateQualifiedName("SensingMethod")].type(), Validator::Reason::INVALID_VALUE);
    store.removeEntry(exif, "SensingMethod");

}

void KisMetaDataTest::testXmpSerialization_data()
{
    testValueEquality_data();
}

void KisMetaDataTest::testXmpSerialization()
{
    QFETCH(QString, valueType);

    const KisMetaData::Schema *schema =
        KisMetaData::SchemaRegistry::instance()
            ->schemaFromUri(
                KisMetaData::Schema::XMPSchemaUri
                );

    QVERIFY(schema);

    KisMetaData::Value value = createValue(valueType, 0);
    KisMetaData::Entry entry(
        schema,
        "myvalue",
        value);

    KisMetaData::Store store;
    store.addEntry(entry);

    KisMetaData::IOBackend *backend =
        KisMetadataBackendRegistry::instance()->value("xmp");
    KIS_ASSERT(backend);
    KIS_ASSERT(backend->supportSaving());

    QBuffer buffer;

    {
        QVERIFY(buffer.open(QIODevice::WriteOnly));
        QVERIFY(backend->saveTo(&store, &buffer));
        buffer.close();
    }

    {
        KisMetaData::Store loadedStore;
        QVERIFY(buffer.open(QIODevice::ReadOnly));
        QVERIFY(backend->loadFrom(&loadedStore, &buffer));

        QVERIFY(loadedStore.containsEntry(KisMetaData::Schema::XMPSchemaUri, "myvalue"));
        KisMetaData::Entry loadedEntry = loadedStore.getEntry(KisMetaData::Schema::XMPSchemaUri, "myvalue");
        QVERIFY(loadedEntry.isValid());

        KisMetaData::Value loadedValue = loadedEntry.value();

        QEXPECT_FAIL("rational", "Rational values lose their type when saved into XMP", Abort);
        QCOMPARE(loadedValue.type(), value.type());

        // ref value uses a different seed to randomize the unordered lists
        KisMetaData::Value refValue = createValue(valueType, 1);
        QCOMPARE(value, refValue);
        buffer.close();
    }
}

void KisMetaDataTest::testXmpRejectedSerialization_data()
{
    QTest::addColumn<QString>("valueType");
    QTest::addColumn<bool>("canSave");

    QTest::addRow("qcolor") << "qcolor" << true;
    QTest::addRow("map-of-ints") << "map-of-ints" << false;
    QTest::addRow("list-of-ints") << "list-of-ints" << false;
    QTest::addRow("custom-struct") << "custom-struct" << false;
}

void KisMetaDataTest::testXmpRejectedSerialization()
{
    QFETCH(QString, valueType);
    QFETCH(bool, canSave);

    const KisMetaData::Schema *schema =
        KisMetaData::SchemaRegistry::instance()
            ->schemaFromUri(
                KisMetaData::Schema::XMPSchemaUri
                );

    KIS_ASSERT(schema);

    KisMetaData::Value value;

    if (valueType == "qcolor") {
        value = KisMetaData::Value(QVariant::fromValue(QColor(Qt::yellow)));
    } else if (valueType == "map-of-ints") {
        QMap<QString, int> map;
        map.insert("value1", 1);
        map.insert("value2", 2);
        map.insert("value3", 3);
        value = KisMetaData::Value(QVariant::fromValue(map));
    } else if (valueType == "list-of-ints") {
        QList<int> list = {1, 2, 3};
        value = KisMetaData::Value(QVariant::fromValue(list));
    } else if (valueType == "custom-struct") {
        value = KisMetaData::Value(QVariant::fromValue(CustomStruct()));
    }

    KisMetaData::Entry entry(
        schema,
        "myvalue",
        value);

    KisMetaData::Store store;
    store.addEntry(entry);

    KisMetaData::IOBackend *backend =
        KisMetadataBackendRegistry::instance()->value("xmp");
    KIS_ASSERT(backend);
    KIS_ASSERT(backend->supportSaving());


    const auto failedEntries = backend->canSaveStore(&store);

    if (canSave) {
        QVERIFY(failedEntries.isEmpty());
    } else {
        QCOMPARE(failedEntries, {entry.qualifiedName()});
    }

    {
        QBuffer buffer;

        buffer.open(QIODevice::WriteOnly);
        KIS_ASSERT(buffer.isOpen());

        const bool saveResult = backend->saveTo(&store, &buffer);

        // for historical reasons we still return true as a result of the
        // save operation... the error can be caught only with canSaveStore()
        QCOMPARE(saveResult, true);

        buffer.close();
    }
}

KISTEST_MAIN(KisMetaDataTest)
