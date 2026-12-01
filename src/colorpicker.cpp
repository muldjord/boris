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

#include "colorpicker.h"

#include <QColorDialog>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>

ColorPicker::ColorPicker(const QString &labelText, const QString &hexColor, QWidget *parent)
  : QWidget(parent)
{
  QLabel *label = new QLabel(labelText);

  colorButton = new QPushButton;
  colorButton->setMinimumWidth(128);
  connect(colorButton, &QPushButton::clicked, this, &ColorPicker::chooseColor);
  colorButton->setText(chooseString);

  QPushButton *resetButton = new QPushButton("Reset to default");
  connect(resetButton, &QPushButton::clicked, this, &ColorPicker::resetColor);
  
  if(!hexColor.isEmpty()) {
    setColor(hexColor);
  }
  
  QHBoxLayout *layout = new QHBoxLayout;
  layout->setContentsMargins(0, 0, 0, 0);
  layout->addWidget(label);
  layout->addStretch(1);
  layout->addWidget(colorButton);
  layout->addWidget(resetButton);

  setLayout(layout);
}

void ColorPicker::setColor(const QString &hexColor)
{
  if(hexColor.isEmpty()) {
    return;
  }
  colorButton->setText("");
  color = QColor::fromString(hexColor);
  QPixmap colorPixmap(256, 256);
  colorPixmap.fill(color);
  colorButton->setStyleSheet("background-color: " + hexColor);
}

QString ColorPicker::getColor()
{
  if(color.isValid()) {
    return color.name(QColor::HexRgb);
  }
  return "";
}

void ColorPicker::chooseColor()
{
  color = QColorDialog::getColor(color, this, "Choose color");
  setColor(color.name(QColor::HexRgb));
}

void ColorPicker::resetColor()
{
  color = QColor();
  colorButton->setStyleSheet("");
  colorButton->setText(chooseString);
}
