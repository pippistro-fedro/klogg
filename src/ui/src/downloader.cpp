/*
 * Copyright (C) 2016 -- 2019 Anton Filimonov and other contributors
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

#include <QNetworkReply>

#include "configuration.h"
#include "log.h"

#include "downloader.h"

Downloader::Downloader( QObject* parent )
    : QObject( parent )
{
    manager_.setRedirectPolicy( QNetworkRequest::NoLessSafeRedirectPolicy );
}

QString Downloader::lastError() const
{
    return lastError_;
}

bool Downloader::isStreaming() const
{
    return isLiveStreaming_;
}

void Downloader::download( const QUrl& url, QFile* outputFile, const QString& username,
                           const QString& password, bool liveStreaming )
{
    output_ = outputFile;
    isLiveStreaming_ = liveStreaming;

    QNetworkRequest request( url );

    // Add Basic Authentication if credentials provided
    if ( !username.isEmpty() ) {
        QString concatenated = username + ":" + password;
        QByteArray data = concatenated.toUtf8().toBase64();
        QString headerData = "Basic " + data;
        request.setRawHeader( "Authorization", headerData.toUtf8() );
        LOG_INFO << "Using Basic Authentication for user: " << username;
    }

    if ( !Configuration::get().verifySslPeers() ) {
        auto sslConfiguration = QSslConfiguration::defaultConfiguration();
        sslConfiguration.setPeerVerifyMode( QSslSocket::VerifyNone );
        request.setSslConfiguration( sslConfiguration );
    }

    currentDownload_ = manager_.get( request );

    connect( currentDownload_, &QNetworkReply::downloadProgress, this,
             &Downloader::downloadProgress );

    // Only connect finished signal for non-streaming downloads
    if ( !isLiveStreaming_ ) {
        connect( currentDownload_, &QNetworkReply::finished, this, &Downloader::downloadFinished );
    }
    else {
        // For streaming, we still want to know if connection closes unexpectedly
        connect( currentDownload_, &QNetworkReply::finished, this, [this]() {
            if ( currentDownload_->error() ) {
                LOG_ERROR << "Streaming connection closed with error: "
                          << currentDownload_->errorString();
                lastError_ = currentDownload_->errorString();
                Q_EMIT finished( false );
            }
            else {
                LOG_INFO << "Streaming connection closed normally";
                Q_EMIT finished( true );
            }
            output_->flush();
            currentDownload_->deleteLater();
            currentDownload_ = nullptr;
        } );
    }

    connect( currentDownload_, &QNetworkReply::readyRead, this, &Downloader::downloadReadyRead );

    if ( liveStreaming ) {
        LOG_INFO << "Starting live streaming from " << url.toEncoded();
    }
    else {
        LOG_INFO << "Downloading " << url.toEncoded();
    }
}

void Downloader::stop()
{
    if ( currentDownload_ ) {
        LOG_INFO << "Stopping download/streaming";

        // Disconnect all signals to prevent callbacks during/after abort
        disconnect( currentDownload_, nullptr, this, nullptr );

        currentDownload_->abort();
        currentDownload_->deleteLater();
        currentDownload_ = nullptr;

        if ( output_ ) {
            output_->flush();
        }
    }
}

void Downloader::downloadFinished()
{
    output_->close();
    currentDownload_->deleteLater();

    if ( currentDownload_->error() ) {
        // download failed
        LOG_ERROR << "Download failed: " << currentDownload_->errorString();
        lastError_ = currentDownload_->errorString();
        output_->remove();
        Q_EMIT finished( false );
    }
    else {
        LOG_INFO << "Download done";
        output_->close();
        Q_EMIT finished( true );
    }
}

void Downloader::downloadReadyRead()
{
    auto data = currentDownload_->readAll();
    auto bytesWritten = output_->write( data );
    output_->flush();

    if ( isLiveStreaming_ && bytesWritten > 0 ) {
        Q_EMIT dataAppended( bytesWritten );
    }
}