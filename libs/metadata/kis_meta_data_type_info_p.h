/*
 *  SPDX-FileCopyrightText: 2009 Cyrille Berger <cberger@cberger.net>
 *
 *  SPDX-License-Identifier: LGPL-2.1-or-later
 */

#include "kis_meta_data_type_info.h"

#include <QHash>
#include <QWeakPointer>

struct KRITAMETADATA_EXPORT KisMetaData::TypeInfo::Private {
    PropertyType propertyType { KisMetaData::TypeInfo::BooleanType };
    QWeakPointer<const TypeInfo> embeddedTypeInfo;
    QList< Choice> choices;
    std::unique_ptr<Schema> structureSchema;
    QString structureName;
    std::unique_ptr<const Parser> parser;
};
