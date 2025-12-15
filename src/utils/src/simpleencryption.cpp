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

#include "simpleencryption.h"

#include <QCryptographicHash>
#include <QRandomGenerator>
#include <QSysInfo>

#include "log.h"

QString SimpleEncryption::encrypt( const QString& plaintext )
{
    if ( plaintext.isEmpty() ) {
        return QString();
    }

    try {
        // Generate machine-specific key
        QByteArray key = generateMachineKey();

        // Convert plaintext to bytes
        QByteArray data = plaintext.toUtf8();

        // Generate random salt
        QByteArray salt = generateRandomSalt( SALT_SIZE );

        // XOR encryption with key and salt
        for ( int i = 0; i < data.size(); ++i ) {
            data[ i ] = data[ i ] ^ key[ i % key.size() ] ^ salt[ i % salt.size() ];
        }

        // Combine salt + encrypted data and encode as base64
        QByteArray combined = salt + data;
        return combined.toBase64();
    }
    catch ( ... ) {
        LOG_ERROR << "Failed to encrypt data";
        return QString();
    }
}

QString SimpleEncryption::decrypt( const QString& encrypted )
{
    if ( encrypted.isEmpty() ) {
        return QString();
    }

    try {
        // Decode from base64
        QByteArray combined = QByteArray::fromBase64( encrypted.toUtf8() );

        // Validate minimum size (salt + at least 1 byte of data)
        if ( combined.size() < SALT_SIZE + 1 ) {
            LOG_ERROR << "Invalid encrypted data: too short";
            return QString();
        }

        // Extract salt and encrypted data
        QByteArray salt = combined.left( SALT_SIZE );
        QByteArray data = combined.mid( SALT_SIZE );

        // Generate same machine-specific key
        QByteArray key = generateMachineKey();

        // XOR decryption with key and salt (same operation as encryption)
        for ( int i = 0; i < data.size(); ++i ) {
            data[ i ] = data[ i ] ^ key[ i % key.size() ] ^ salt[ i % salt.size() ];
        }

        // Convert back to string
        return QString::fromUtf8( data );
    }
    catch ( ... ) {
        LOG_ERROR << "Failed to decrypt data";
        return QString();
    }
}

bool SimpleEncryption::isEncrypted( const QString& data )
{
    if ( data.isEmpty() ) {
        return false;
    }

    // Check if it's valid base64 and has minimum length
    QByteArray decoded = QByteArray::fromBase64( data.toUtf8() );

    // Valid encrypted data should be at least SALT_SIZE + 1 byte
    // and base64 encoding should be reversible
    return decoded.size() >= SALT_SIZE + 1 && decoded.toBase64() == data.toUtf8();
}

QByteArray SimpleEncryption::generateMachineKey()
{
    // Get machine-specific identifier
    QString machineId = QSysInfo::machineUniqueId();

    // Fallback if machineUniqueId is not available (shouldn't happen in Qt 5.11+)
    if ( machineId.isEmpty() ) {
        machineId = QSysInfo::machineHostName() + QSysInfo::productType();
        LOG_WARNING << "Machine unique ID not available, using fallback";
    }

    // Combine with application identifier
    QString keyMaterial = machineId + APP_ID;

    // Generate SHA-256 hash as key
    QCryptographicHash hash( QCryptographicHash::Sha256 );
    hash.addData( keyMaterial.toUtf8() );

    return hash.result();
}

QByteArray SimpleEncryption::generateRandomSalt( int size )
{
    QByteArray salt( size, 0 );

    // Fill with random bytes
    for ( int i = 0; i < size; ++i ) {
        salt[ i ] = static_cast<char>( QRandomGenerator::global()->generate() & 0xFF );
    }

    return salt;
}
