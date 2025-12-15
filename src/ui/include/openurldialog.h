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

#ifndef OPENURLDIALOG_H
#define OPENURLDIALOG_H

#include <QDialog>
#include <QString>
#include <QUrl>

class QLineEdit;
class QCheckBox;
class QPushButton;
class QLabel;

class OpenUrlDialog : public QDialog {
    Q_OBJECT

  public:
    explicit OpenUrlDialog( QWidget* parent = nullptr );

    // Get the entered URL
    QUrl url() const;

    // Get authentication credentials
    QString username() const;
    QString password() const;

    // Check if live streaming mode is enabled
    bool isLiveStreaming() const;

    // Check if should save to favorites
    bool saveToFavorites() const;

    // Get favorite name (only valid if saveToFavorites() is true)
    QString favoriteName() const;

    // Set initial URL (e.g., from clipboard)
    void setUrl( const QString& url );

  private Q_SLOTS:
    void onUrlChanged( const QString& text );
    void onAuthCheckChanged( int state );
    void onStreamingCheckChanged( int state );
    void onSaveToFavoritesChanged( int state );
    void updateOkButton();

  private:
    void setupUi();

    QLineEdit* urlLineEdit_;
    QCheckBox* authCheckBox_;
    QLineEdit* usernameLineEdit_;
    QLineEdit* passwordLineEdit_;
    QCheckBox* streamingCheckBox_;
    QLabel* streamingInfoLabel_;
    QCheckBox* saveToFavoritesCheckBox_;
    QLineEdit* favoriteNameLineEdit_;
    QPushButton* okButton_;
    QPushButton* cancelButton_;
};

#endif // OPENURLDIALOG_H
