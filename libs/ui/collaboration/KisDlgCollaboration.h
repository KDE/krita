/*
 *  SPDX-FileCopyrightText: 2026 Krita Developers
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#ifndef KISDLGCOLLABORATION_H
#define KISDLGCOLLABORATION_H

#include <QScopedPointer>

#include <KoDialog.h>

class Ui_WdgCollaboration;

/**
 * Asks for the connection settings to host or to join a
 * collaboration session. The settings are remembered for
 * the next time.
 */
class KisDlgCollaboration : public KoDialog
{
    Q_OBJECT
public:
    enum Mode {
        Host,
        Join
    };

    KisDlgCollaboration(Mode mode, QWidget *parent = nullptr);
    ~KisDlgCollaboration() override;

    QString userName() const;
    QString address() const;
    quint16 port() const;
    QString password() const;

private Q_SLOTS:
    void slotUpdateOkButton();
    void slotSaveSettings();

private:
    Mode m_mode;
    QScopedPointer<Ui_WdgCollaboration> m_ui;
};

#endif // KISDLGCOLLABORATION_H
