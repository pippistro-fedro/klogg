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

#ifndef SIMPLEENCRYPTION_H
#define SIMPLEENCRYPTION_H

#include <QString>

/**
 * Simple encryption/decryption for passwords stored in favorites.
 *
 * Uses XOR encryption with machine-specific key + random salt.
 * Not military-grade security, but adequate for local config files.
 *
 * Security features:
 * - Machine-specific key (passwords don't work on different machines)
 * - Random salt per password (prevents rainbow table attacks)
 * - Base64 encoding for storage
 *
 * Limitations:
 * - XOR encryption (not as strong as AES)
 * - Key derivation is simple (not PBKDF2)
 * - Suitable for convenience, not high-security scenarios
 */
class SimpleEncryption {
  public:
    /**
     * Encrypt a plaintext password for storage.
     *
     * @param plaintext The password to encrypt
     * @return Base64-encoded encrypted data (salt + ciphertext)
     */
    static QString encrypt( const QString& plaintext );

    /**
     * Decrypt a previously encrypted password.
     *
     * @param encrypted Base64-encoded encrypted data
     * @return Decrypted plaintext password, or empty string on error
     */
    static QString decrypt( const QString& encrypted );

    /**
     * Check if a string appears to be encrypted by this class.
     *
     * @param data String to check
     * @return true if data looks like encrypted output
     */
    static bool isEncrypted( const QString& data );

  private:
    /**
     * Generate machine-specific encryption key.
     * Key is derived from machine ID and application identifier.
     *
     * @return SHA-256 hash as encryption key
     */
    static QByteArray generateMachineKey();

    /**
     * Generate random salt for encryption.
     *
     * @param size Size of salt in bytes (default: 16)
     * @return Random byte array
     */
    static QByteArray generateRandomSalt( int size = 16 );

    static constexpr int SALT_SIZE = 16;
    static constexpr const char* APP_ID = "klogg-favorites-v1";
};

#endif // SIMPLEENCRYPTION_H
