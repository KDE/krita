/*
 *  SPDX-FileCopyrightText: 2026 Krita Developers
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "KisDlgCollaboration.h"

#include <kconfiggroup.h>
#include <klocalizedstring.h>
#include <ksharedconfig.h>

#include "KisCollaborationProtocol.h"
#include "ui_WdgCollaboration.h"

namespace {

QString systemUserName()
{
    QString name = qEnvironmentVariable("USER");
    if (name.isEmpty()) {
        name = qEnvironmentVariable("USERNAME");
    }
    return name;
}

}

KisDlgCollaboration::KisDlgCollaboration(Mode mode, QWidget *parent)
    : KoDialog(parent)
    , m_mode(mode)
    , m_ui(new Ui_WdgCollaboration)
{
    setButtons(Ok | Cancel);
    setDefaultButton(Ok);

    QWidget *page = new QWidget(this);
    m_ui->setupUi(page);
    setMainWidget(page);

    KConfigGroup config = KSharedConfig::openConfig()->group("Collaboration");
    m_ui->txtUserName->setText(config.readEntry("userName", systemUserName()));
    m_ui->txtAddress->setText(config.readEntry("address", QString()));
    m_ui->intPort->setValue(config.readEntry("port", int(KisCollaborationProtocol::DefaultPort)));

    if (m_mode == Host) {
        setCaption(i18n("Host Collaboration Session"));
        setButtonText(Ok, i18n("Start Hosting"));

        m_ui->lblAddress->setVisible(false);
        m_ui->txtAddress->setVisible(false);
        m_ui->lblHint->setText(i18n("Other users can join the session from the same local network. "
                                    "To let users join over the internet, this computer needs a "
                                    "public IP address or the port should be forwarded to it."));
    } else {
        setCaption(i18n("Join Collaboration Session"));
        setButtonText(Ok, i18n("Join"));

        m_ui->lblHint->setText(i18n("The shared image opens in a new window tab "
                                    "as soon as the host accepts the connection."));
    }

    connect(m_ui->txtUserName, SIGNAL(textChanged(QString)), SLOT(slotUpdateOkButton()));
    connect(m_ui->txtAddress, SIGNAL(textChanged(QString)), SLOT(slotUpdateOkButton()));
    connect(this, SIGNAL(accepted()), SLOT(slotSaveSettings()));

    slotUpdateOkButton();
}

KisDlgCollaboration::~KisDlgCollaboration()
{
}

QString KisDlgCollaboration::userName() const
{
    return m_ui->txtUserName->text().trimmed();
}

QString KisDlgCollaboration::address() const
{
    return m_ui->txtAddress->text().trimmed();
}

quint16 KisDlgCollaboration::port() const
{
    return quint16(m_ui->intPort->value());
}

QString KisDlgCollaboration::password() const
{
    return m_ui->txtPassword->text();
}

void KisDlgCollaboration::slotUpdateOkButton()
{
    const bool isValid = !userName().isEmpty() &&
        (m_mode == Host || !address().isEmpty());

    enableButtonOk(isValid);
}

void KisDlgCollaboration::slotSaveSettings()
{
    KConfigGroup config = KSharedConfig::openConfig()->group("Collaboration");
    config.writeEntry("userName", userName());
    config.writeEntry("port", int(port()));

    if (m_mode == Join) {
        config.writeEntry("address", address());
    }
}
