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

#include "imagetools.h"
#include "settings.h"

#include <QColor>
#include <QDate>
#include <QImage>

void ImageTools::setColors(const Settings &settings, QImage &image)
{
  if(image.format() != QImage::Format_Indexed8) {
    return;
  }

  QColor skinColor = QColor::fromString("#F7A68A");
  if(!settings.skinColor.isEmpty()) {
    skinColor = QColor::fromString(settings.skinColor);
  }
  image.setColor(12, skinColor.darker(240).rgb());
  image.setColor(13, skinColor.darker(205).rgb());
  image.setColor(14, skinColor.darker(170).rgb());
  image.setColor(15, skinColor.darker(135).rgb());
  image.setColor(16, skinColor.rgb());
  image.setColor(17, skinColor.lighter(125).rgb());
  
  QColor topColor = QColor::fromString("#D70000");
  if(!settings.topColor.isEmpty()) {
    topColor = QColor::fromString(settings.topColor);
  }
  //image.setColor(6, topColor.darker(250).rgb());
  //image.setColor(7, topColor.darker(200).rgb());
  image.setColor(8, topColor.darker(125).rgb());
  image.setColor(9, topColor.rgb());
  image.setColor(10, topColor.lighter(120).rgb());
  //image.setColor(11, topColor.lighter(200).rgb());

  /*
  else {
    if(QDate::currentDate().month() == 1 || QDate::currentDate().month() == 2) { // Winter outfit
      image.setColor(8, QColor(109, 123, 130).rgb());
      image.setColor(9, QColor(133, 151, 161).rgb());
      image.setColor(10, QColor(160, 179, 189).rgb());
    } else if(QDate::currentDate().month() == 3 || QDate::currentDate().month() == 4 || QDate::currentDate().month() == 5) { // Spring outfit
      image.setColor(8, QColor(13, 121, 0).rgb());
      image.setColor(9, QColor(13, 166, 0).rgb());
      image.setColor(10, QColor(13, 200, 0).rgb());
    } else if(QDate::currentDate().month() == 6 || QDate::currentDate().month() == 7 || QDate::currentDate().month() == 8) { // Summer outfit
      image.setColor(8, QColor(0, 90, 190).rgb());
      image.setColor(9, QColor(0, 121, 221).rgb());
      image.setColor(10, QColor(0, 155, 255).rgb());
    } else if(QDate::currentDate().month() == 9 || QDate::currentDate().month() == 10 || QDate::currentDate().month() == 11) { // Autumn outfit
      image.setColor(8, QColor(105, 47, 0).rgb());
      image.setColor(9, QColor(148, 67, 0).rgb());
      image.setColor(10, QColor(203, 91, 0).rgb());
    }
  }
  */

  /*
  if(!settings.bottomColor.isEmpty()) {
    QColor bottomColor = QColor::fromString(settings.bottomColor);
    image.setColor(2, bottomColor.darker(150).rgb());
    image.setColor(3, bottomColor.rgb());
    image.setColor(4, bottomColor.lighter(150).rgb());
  }
  */
}
