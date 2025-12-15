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

#ifndef FAVORITEITEM_H
#define FAVORITEITEM_H

#include <QMetaType>
#include <QString>
#include <QUrl>

/**
 * Represents a favorite item - either a local file or a remote stream.
 */
class FavoriteItem {
  public:
    enum class Type { LocalFile, RemoteStream };

    // Default constructor (required for Qt meta-type system)
    FavoriteItem() = default;

    // Constructor for local file
    explicit FavoriteItem( const QString& filePath, const QString& alias = QString() );

    // Constructor for remote stream
    FavoriteItem( const QString& alias, const QUrl& url, const QString& username,
                  const QString& encryptedPassword, bool isStreaming,
                  const QString& customHeaders = QString() );

    // Getters
    Type type() const { return type_; }
    QString displayName() const;
    QString filePath() const { return filePath_; }
    QString alias() const { return alias_; }
    QUrl url() const { return url_; }
    QString username() const { return username_; }
    QString encryptedPassword() const { return encryptedPassword_; }
    bool isStreaming() const { return isStreaming_; }
    QString customHeaders() const { return customHeaders_; }

    // For comparison/sorting
    bool operator<( const FavoriteItem& other ) const;
    bool operator==( const FavoriteItem& other ) const;

    // Serialization
    void saveToSettings( class QSettings& settings, int index ) const;
    static FavoriteItem loadFromSettings( class QSettings& settings, int index );

  private:
    Type type_ = Type::LocalFile;

    // For local files
    QString filePath_;
    QString alias_; // Optional display name

    // For remote streams
    QUrl url_;
    QString username_;
    QString encryptedPassword_;
    bool isStreaming_ = false;
    QString customHeaders_;
};

// Declare FavoriteItem as a Qt metatype so it can be stored in QVariant
Q_DECLARE_METATYPE( FavoriteItem )

#endif // FAVORITEITEM_H
