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

#include "favoriteitem.h"

#include <QFileInfo>
#include <QSettings>

// Constructor for local file
FavoriteItem::FavoriteItem( const QString& filePath, const QString& alias )
    : type_( Type::LocalFile )
    , filePath_( filePath )
    , alias_( alias )
    , isStreaming_( false )
{
}

// Constructor for remote stream
FavoriteItem::FavoriteItem( const QString& alias, const QUrl& url, const QString& username,
                            const QString& encryptedPassword, bool isStreaming,
                            const QString& customHeaders )
    : type_( Type::RemoteStream )
    , alias_( alias )
    , url_( url )
    , username_( username )
    , encryptedPassword_( encryptedPassword )
    , isStreaming_( isStreaming )
    , customHeaders_( customHeaders )
{
}

QString FavoriteItem::displayName() const
{
    if ( type_ == Type::LocalFile ) {
        // For local files: use alias if provided, otherwise full path
        if ( !alias_.isEmpty() ) {
            return alias_ + " (" + QFileInfo( filePath_ ).fileName() + ")";
        }
        return filePath_;
    }
    else {
        // For streams: always use alias (it's required for streams)
        return alias_;
    }
}

bool FavoriteItem::operator<( const FavoriteItem& other ) const
{
    // Sort by type first (files before streams), then by display name
    if ( type_ != other.type_ ) {
        return type_ < other.type_;
    }
    return displayName() < other.displayName();
}

bool FavoriteItem::operator==( const FavoriteItem& other ) const
{
    if ( type_ != other.type_ ) {
        return false;
    }

    if ( type_ == Type::LocalFile ) {
        return filePath_ == other.filePath_;
    }
    else {
        return url_ == other.url_ && username_ == other.username_;
    }
}

void FavoriteItem::saveToSettings( QSettings& settings, int index ) const
{
    settings.setArrayIndex( index );

    if ( type_ == Type::LocalFile ) {
        settings.setValue( "type", "file" );
        settings.setValue( "path", filePath_ );
        settings.setValue( "alias", alias_ );
    }
    else {
        settings.setValue( "type", "stream" );
        settings.setValue( "alias", alias_ );
        settings.setValue( "url", url_.toString() );
        settings.setValue( "username", username_ );
        settings.setValue( "password", encryptedPassword_ );
        settings.setValue( "streaming", isStreaming_ );
        settings.setValue( "headers", customHeaders_ );
    }
}

FavoriteItem FavoriteItem::loadFromSettings( QSettings& settings, int index )
{
    settings.setArrayIndex( index );

    QString typeStr = settings.value( "type", "file" ).toString();

    if ( typeStr == "file" ) {
        QString path = settings.value( "path" ).toString();
        QString alias = settings.value( "alias" ).toString();
        return FavoriteItem( path, alias );
    }
    else {
        QString alias = settings.value( "alias" ).toString();
        QUrl url = QUrl( settings.value( "url" ).toString() );
        QString username = settings.value( "username" ).toString();
        QString password = settings.value( "password" ).toString();
        bool streaming = settings.value( "streaming", false ).toBool();
        QString headers = settings.value( "headers" ).toString();

        return FavoriteItem( alias, url, username, password, streaming, headers );
    }
}
