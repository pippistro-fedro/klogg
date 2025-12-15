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

#ifndef KLOGG_FAVORITEFILES_H
#define KLOGG_FAVORITEFILES_H

#include <QString>
#include <vector>

#include "displayfilepath.h"
#include "favoriteitem.h"
#include "persistable.h"

// Manage the list of favorite files and streams
class FavoriteFiles final : public Persistable<FavoriteFiles, session_settings> {
  public:
    // Legacy API for backward compatibility (local files only)
    void add( const QString& path );
    void remove( const QString& path );
    std::vector<DisplayFilePath> favorites() const;

    // New API for favorite items (files + streams)
    void addItem( const FavoriteItem& item );
    void removeItem( const FavoriteItem& item );
    void updateItem( int index, const FavoriteItem& item );
    std::vector<FavoriteItem> items() const { return items_; }

    // Reads/writes the current config in the QSettings object passed
    void saveToStorage( QSettings& settings ) const;
    void retrieveFromStorage( QSettings& settings );

    static const char* persistableName() { return "FavoriteFiles"; }

  private:
    // Migration: convert old files_ to new items_ format
    void migrateFromLegacy();

    std::vector<DisplayFilePath> files_; // Legacy storage (kept for migration)
    std::vector<FavoriteItem> items_;    // New storage (files + streams)
};

#endif // KLOGG_FAVORITEFILES_H
