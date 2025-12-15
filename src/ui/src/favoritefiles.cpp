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

#include <QSettings>

#include "favoritefiles.h"
#include "favoriteitem.h"
#include "log.h"

namespace {
constexpr const int FavoriteFilesVersion = 2; // Incremented for new format
constexpr const int LegacyVersion = 1;
}

// Legacy API - wraps new API
void FavoriteFiles::add( const QString& path )
{
    addItem( FavoriteItem( path ) );
}

void FavoriteFiles::remove( const QString& path )
{
    FavoriteItem toRemove( path );
    removeItem( toRemove );
}

std::vector<DisplayFilePath> FavoriteFiles::favorites() const
{
    // Convert items to legacy format for backward compatibility
    std::vector<DisplayFilePath> result;
    for ( const auto& item : items_ ) {
        if ( item.type() == FavoriteItem::Type::LocalFile ) {
            result.emplace_back( item.filePath() );
        }
    }
    return result;
}

// New API
void FavoriteFiles::addItem( const FavoriteItem& item )
{
    // Check if already exists
    auto existing = std::find( items_.begin(), items_.end(), item );
    if ( existing != items_.end() ) {
        return;
    }

    // Insert sorted
    auto lowerBound
        = std::lower_bound( items_.begin(), items_.end(), item,
                            []( const FavoriteItem& lhs, const FavoriteItem& rhs ) { return lhs < rhs; } );

    items_.insert( lowerBound, item );
}

void FavoriteFiles::removeItem( const FavoriteItem& item )
{
    auto it = std::find( items_.begin(), items_.end(), item );
    if ( it != items_.end() ) {
        items_.erase( it );
    }
}

void FavoriteFiles::updateItem( int index, const FavoriteItem& item )
{
    if ( index >= 0 && index < static_cast<int>( items_.size() ) ) {
        items_[ static_cast<size_t>( index ) ] = item;
    }
}

void FavoriteFiles::migrateFromLegacy()
{
    LOG_INFO << "Migrating legacy favorites to new format";

    for ( const auto& file : files_ ) {
        items_.emplace_back( file.fullPath() );
    }

    files_.clear();
}

void FavoriteFiles::saveToStorage( QSettings& settings ) const
{
    LOG_DEBUG << "FavoriteFiles::saveToStorage";

    settings.beginGroup( "FavoriteFiles" );
    settings.setValue( "version", FavoriteFilesVersion );
    settings.remove( "favorites" );
    settings.beginWriteArray( "favorites" );

    for ( auto i = 0u; i < items_.size(); ++i ) {
        items_.at( i ).saveToSettings( settings, static_cast<int>( i ) );
    }

    settings.endArray();
    settings.endGroup();
}

void FavoriteFiles::retrieveFromStorage( QSettings& settings )
{
    LOG_DEBUG << "FavoriteFiles::retrieveFromStorage";

    files_.clear();
    items_.clear();

    if ( settings.contains( "FavoriteFiles/version" ) ) {
        settings.beginGroup( "FavoriteFiles" );
        int version = settings.value( "version" ).toInt();

        if ( version == FavoriteFilesVersion ) {
            // New format - load FavoriteItems
            int size = settings.beginReadArray( "favorites" );
            for ( int i = 0; i < size; ++i ) {
                FavoriteItem item = FavoriteItem::loadFromSettings( settings, i );
                items_.push_back( item );
            }
            settings.endArray();
        }
        else if ( version == LegacyVersion ) {
            // Legacy format - load as files and migrate
            LOG_INFO << "Loading legacy favorites format";
            int size = settings.beginReadArray( "favorites" );
            for ( int i = 0; i < size; ++i ) {
                settings.setArrayIndex( i );
                QString path = settings.value( "name" ).toString();
                files_.emplace_back( path );
            }
            settings.endArray();

            // Migrate to new format
            migrateFromLegacy();
        }
        else {
            LOG_ERROR << "Unknown version of favorite files: " << version;
        }

        settings.endGroup();
    }
}
