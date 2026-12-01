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

#include "behaviour.h"

#include <QCursor>
#include <QImage>
#include <QList>
#include <QMap>
#include <QPixmap>
#include <QString>
#include <QUrl>

class Boris;
class Item;

constexpr int STATS_ALWAYS = 42;
constexpr int STATS_CRITICAL = 43;
constexpr int STATS_MOUSEOVER = 44;
constexpr int STATS_NEVER = 45;

struct RssLine
{
  QString text;
  QUrl url;
};

class Settings
{
public:  
  Settings();
  QPixmap& getPixmap(const QString &name);
  QCursor getCursor(const QString &name);

  bool showWelcome = true;
  bool statLogging = false;
  qreal desktopWidth = 1920.0;
  qreal desktopHeight = 1080.0;
  bool scriptOutput = false;

  // Asset folders
  QString graphicsPath = "data/graphics";
  QString soundsPath = "data/sounds";
  QString behavioursPath = "data/behaviours";
  QString weathersPath = "data/weathers";
  QString itemsPath = "data/items";
  QString spritesPath = "data/sprites";
  QString cursorsPath = "data/cursors";

  // Boris related
  int clones = 2;
  int baseSize = 32; // This is just the basic size of all Boris sprites
  int size = 64; // This is the on-screen size of Boris
  double sizeFactor = 2.0;
  int independence = 75;
  bool isInvincible = false;
  int stats = STATS_CRITICAL;
  bool sound = true;
  int volume = 50; // 0-100
  bool bubbles = true;
  double mouseVVel = 0.0;
  double mouseHVel = 0.0;

  QString skinColor = "#000000";
  QString topColor = "#000000";
  QString bottomColor = "#000000";
  
  // idkfa option that enables debugging and shows all items and behaviours
  bool idkfa = false;

  // Weather
  bool forceWeatherType = false;
  QString weatherType = "01d";
  bool forceTemperature = false;
  double temperature = -1;
  bool forceWindDirection = false;
  QString windDirection = "N";
  bool forceWindSpeed = false;
  double windSpeed = -1.0;
  QString city = "";
  QString key = "";

  // Chatlines
  QList<RssLine> rssLines;
  QString rssUrl = "http://rss.slashdot.org/Slashdot/slashdotMain";
  bool rssClickable = true;

  // Items
  bool items = true;
  int itemSpawnInterval = 120; // Seconds between random item spawn. 0 for never
  int itemTimeout = 480; // Seconds before items disappear. 0 for never

  // Unlock related
  int coins = 0;
  QList<QString> unlocked;

  // Resources
  QPixmap missingPixmap;

  QList<Boris*> borisList;
  QList<Behaviour> behaviours;

  QList<Item*> itemList;
  QList<Behaviour> itemBehaviours;

  QList<Behaviour> weathers;

  QMap<QString, QList<QImage> > sprites;

  QMap<QString, QImage> pixelFont;

  QMap<QString, QPixmap> graphics;
  QMap<QString, QPixmap> cursors;
};
