/*
Boris
Copyright (C) 2026 Lars Muldjord

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#pragma once

#include "stepslider.h"
#include "colorpicker.h"

#include <QDialog>

class Settings;
class QLineEdit;
class QComboBox;
class QCheckBox;
class QSlider;
class QSettings;

class About : public QDialog
{
  Q_OBJECT;
public:
  About(QSettings *iniSettings, Settings &settings);
  ~About();

private slots:
  void volumeChanged(int value);
  void enableSound(bool value);
  void saveAll();

private:
  Settings &settings;
  QSettings *iniSettings = nullptr;

  StepSlider *clonesSlider = nullptr;
  StepSlider *sizeSlider = nullptr;
  StepSlider *itemSpawnIntervalSlider = nullptr;
  StepSlider *itemTimeoutSlider = nullptr;
  QLineEdit *weatherLineEdit = nullptr;
  QLineEdit *weatherKeyLineEdit = nullptr;
  QLineEdit *rssUrlLineEdit = nullptr;
  QCheckBox *rssClickableCheckBox = nullptr;
  QComboBox *statsComboBox = nullptr;
  QCheckBox *makeInvincibleCheckBox = nullptr;
  QCheckBox *idkfaCheckBox = nullptr;
  QCheckBox *scriptOutputCheckBox = nullptr;
  QCheckBox *enableSoundCheckBox = nullptr;
  QCheckBox *enableItemsCheckBox = nullptr;
  QCheckBox *enableBubblesCheckBox = nullptr;
  QCheckBox *showWelcomeCheckBox = nullptr;
  StepSlider *independenceSlider = nullptr;
  StepSlider *volumeSlider = nullptr;
  ColorPicker *skinColor = nullptr;
  ColorPicker *topColor = nullptr;
  ColorPicker *bottomColor = nullptr;
};
