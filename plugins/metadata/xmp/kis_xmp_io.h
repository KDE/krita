/*
 *  SPDX-FileCopyrightText: 2008 Cyrille Berger <cberger@cberger.net>
 *  SPDX-FileCopyrightText: 2021 L. E. Segovia <amy@amyspark.me>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */

#ifndef _KIS_XMP_IO_H_
#define _KIS_XMP_IO_H_

#include <klocalizedstring.h>

#include <kis_meta_data_io_backend.h>

namespace KisMetaData {
    class Entry;
}

class KisXMPIO : public KisMetaData::IOBackend
{
public:
    KisXMPIO();
    ~KisXMPIO() override;
    QString id() const override
    {
        return "xmp";
    }
    QString name() const override
    {
        return i18n("XMP");
    }
    BackendType type() const override
    {
        return Text;
    }
    bool supportSaving() const override
    {
        return true;
    }
    bool saveTo(const KisMetaData::Store *store, QIODevice *ioDevice, HeaderType headerType = NoHeader) const override;

    QList<QString> canSaveStore(const KisMetaData::Store *store) const override;

    bool supportLoading() const override
    {
        return true;
    }
    bool loadFrom(KisMetaData::Store *store, QIODevice *ioDevice) const override;
};

#endif
