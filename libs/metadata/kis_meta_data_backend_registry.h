/*
 *  SPDX-FileCopyrightText: 2007 Cyrille Berger <cberger@cberger.net>
 *  SPDX-FileCopyrightText: 2021 L. E. Segovia <amy@amyspark.me>
 *
 *  SPDX-License-Identifier: LGPL-2.1-or-later
 */

#ifndef KIS_META_DATA_BACKEND_REGISTRY_H
#define KIS_META_DATA_BACKEND_REGISTRY_H

#include <KoGenericRegistry.h>
#include <kis_meta_data_io_backend.h>

#include "kritametadata_export.h"

class KRITAMETADATA_EXPORT KisMetadataBackendRegistry : public KoGenericRegistry<KisMetaData::IOBackend *>
{
public:
    KisMetadataBackendRegistry();
    ~KisMetadataBackendRegistry() override;
    void init();
    static KisMetadataBackendRegistry *instance();
};

#endif /* KIS_META_DATA_BACKEND_REGISTRY_H */