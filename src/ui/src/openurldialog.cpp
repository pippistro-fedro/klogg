/*
 * Copyright (C) 2024 Anton Filimonov and other contributors
 *
 * This file is part of klogg.
 *
 * klogg is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * klogg is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with klogg.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "openurldialog.h"

#include <QCheckBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QGroupBox>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QUrl>
#include <QVBoxLayout>

OpenUrlDialog::OpenUrlDialog( QWidget* parent )
    : QDialog( parent )
{
    setupUi();
    setWindowTitle( tr( "Open URL as log file" ) );
    resize( 500, 300 );
}

void OpenUrlDialog::setupUi()
{
    auto* mainLayout = new QVBoxLayout( this );

    // URL section
    auto* urlLabel = new QLabel( tr( "URL to download:" ), this );
    urlLineEdit_ = new QLineEdit( this );
    urlLineEdit_->setPlaceholderText( tr( "https://example.com/logfile.log" ) );
    connect( urlLineEdit_, &QLineEdit::textChanged, this, &OpenUrlDialog::onUrlChanged );

    mainLayout->addWidget( urlLabel );
    mainLayout->addWidget( urlLineEdit_ );

    // Authentication section
    auto* authGroupBox = new QGroupBox( tr( "Authentication (Optional)" ), this );
    auto* authLayout = new QFormLayout( authGroupBox );

    authCheckBox_ = new QCheckBox( tr( "Use Basic Authentication" ), this );
    connect( authCheckBox_, &QCheckBox::stateChanged, this,
             &OpenUrlDialog::onAuthCheckChanged );

    usernameLineEdit_ = new QLineEdit( this );
    usernameLineEdit_->setPlaceholderText( tr( "Username" ) );
    usernameLineEdit_->setEnabled( false );

    passwordLineEdit_ = new QLineEdit( this );
    passwordLineEdit_->setPlaceholderText( tr( "Password" ) );
    passwordLineEdit_->setEchoMode( QLineEdit::Password );
    passwordLineEdit_->setEnabled( false );

    authLayout->addRow( authCheckBox_ );
    authLayout->addRow( tr( "Username:" ), usernameLineEdit_ );
    authLayout->addRow( tr( "Password:" ), passwordLineEdit_ );

    mainLayout->addWidget( authGroupBox );

    // Streaming section
    auto* streamingGroupBox = new QGroupBox( tr( "Streaming Mode" ), this );
    auto* streamingLayout = new QVBoxLayout( streamingGroupBox );

    streamingCheckBox_ = new QCheckBox( tr( "Keep connection open (live streaming)" ), this );
    connect( streamingCheckBox_, &QCheckBox::stateChanged, this,
             &OpenUrlDialog::onStreamingCheckChanged );

    streamingInfoLabel_ = new QLabel(
        tr( "Enable this for continuous log streams (e.g., Azure Kudu logstream).\n"
            "The connection will remain open and new log entries will appear in real-time." ),
        this );
    streamingInfoLabel_->setWordWrap( true );
    streamingInfoLabel_->setStyleSheet( "QLabel { color: gray; font-size: 9pt; }" );
    streamingInfoLabel_->setVisible( false );

    streamingLayout->addWidget( streamingCheckBox_ );
    streamingLayout->addWidget( streamingInfoLabel_ );

    mainLayout->addWidget( streamingGroupBox );

    // Spacer
    mainLayout->addStretch();

    // Buttons
    auto* buttonBox = new QDialogButtonBox( QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this );
    okButton_ = buttonBox->button( QDialogButtonBox::Ok );
    cancelButton_ = buttonBox->button( QDialogButtonBox::Cancel );

    okButton_->setEnabled( false );

    connect( buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept );
    connect( buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject );

    mainLayout->addWidget( buttonBox );
}

QUrl OpenUrlDialog::url() const
{
    return QUrl::fromUserInput( urlLineEdit_->text() );
}

QString OpenUrlDialog::username() const
{
    if ( authCheckBox_->isChecked() ) {
        return usernameLineEdit_->text();
    }
    return QString();
}

QString OpenUrlDialog::password() const
{
    if ( authCheckBox_->isChecked() ) {
        return passwordLineEdit_->text();
    }
    return QString();
}

bool OpenUrlDialog::isLiveStreaming() const
{
    return streamingCheckBox_->isChecked();
}

void OpenUrlDialog::setUrl( const QString& url )
{
    urlLineEdit_->setText( url );
}

void OpenUrlDialog::onUrlChanged( const QString& text )
{
    Q_UNUSED( text );
    updateOkButton();
}

void OpenUrlDialog::onAuthCheckChanged( int state )
{
    bool enabled = ( state == Qt::Checked );
    usernameLineEdit_->setEnabled( enabled );
    passwordLineEdit_->setEnabled( enabled );
    updateOkButton();
}

void OpenUrlDialog::onStreamingCheckChanged( int state )
{
    bool checked = ( state == Qt::Checked );
    streamingInfoLabel_->setVisible( checked );
}

void OpenUrlDialog::updateOkButton()
{
    bool valid = !urlLineEdit_->text().isEmpty();

    // If auth is enabled, require username
    if ( authCheckBox_->isChecked() ) {
        valid = valid && !usernameLineEdit_->text().isEmpty();
    }

    okButton_->setEnabled( valid );
}
