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
#include "loader.h"
#include "settings.h"

#include <QApplication>
#include <QByteArray>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QImage>
#include <QList>
#include <QMap>
#include <QRegularExpression>
#include <QSplashScreen>

qint64 Loader::getAssetsSize(const QDir &dir)
{
  qint64 assetsSize = 0;
  for(const auto &asset: dir.entryInfoList()) {
    assetsSize += asset.size();
  }
  return assetsSize;
}

bool Loader::loadSoundFxs(const QString &soundsPath,
                          std::map<std::string, sf::SoundBuffer> &soundFxs,
                          QSplashScreen &splash)
{
  QDir d(soundsPath,
         "*.wav",
         QDir::Name,
         QDir::Files | QDir::NoDotAndDotDot | QDir::Readable);
  QList<QFileInfo> infoList = d.entryInfoList();
  bool noErrors = true;
  for(const auto &info: infoList) {
    sf::SoundBuffer soundFx;
    if(soundFx.loadFromFile(info.absoluteFilePath().toStdString())) {
      soundFxs[info.fileName().toStdString()] = soundFx;
      qInfo("  Added sound: %s\n", qPrintable(info.fileName()));
      splash.showMessage("Loaded sound: " + info.fileName(), Qt::AlignBottom, QColor(78, 92, 106));
      qApp->processEvents();
    } else {
      noErrors = false;
      qWarning("  Error when loading sound: %s\n", qPrintable(info.fileName()));
    }
  }
  return noErrors;
}

bool Loader::loadBehaviours(const Settings &settings,
                            const QString &behavioursPath,
                            QList<Behaviour> &behaviours,
                            std::map<std::string, sf::SoundBuffer> &soundFxs,
                            QSplashScreen &splash)
{
  QDir d(behavioursPath,
         "*.png",
         QDir::Name,
         QDir::Files | QDir::NoDotAndDotDot | QDir::Readable);
  QList<QFileInfo> infoList = d.entryInfoList();
  for(const auto &info: infoList) {
    QFile brs(info.absoluteFilePath().left(info.absoluteFilePath().length() - 4) + ".brs");
    if(brs.open(QIODevice::ReadOnly)) {
      // Load all sprites from png
      QList<QImage> sprites;

      QImage spriteSheet(info.absoluteFilePath());
      /* This checks the lower half of the sprite sheet for certain color indexes relating to the skinColor to see if the colors have been used for
	 something other than the skin (eg. the spoon in 'rice_pudding') which breaks the skin color change process.
      const uchar *constBits = spriteSheet.constBits();
      for(int xy = (spriteSheet.width() * spriteSheet.height()) / 2; xy < spriteSheet.width() * spriteSheet.height(); ++xy) {
	if(constBits[xy] == 12 ||
	   constBits[xy] == 13 ||
	   constBits[xy] == 14 ||
	   constBits[xy] == 15 ||
	   constBits[xy] == 16 ||
	   constBits[xy] == 17) {
	  printf("HAS SKIN COLOR: '%s'\n", qPrintable(info.baseName()));
	  break;
	}
      }
      */
      if(spriteSheet.width() % 32 != 0) {
        qWarning("  Sprite does not adhere to 32 pixel width per sprite, can't load...\n");
        return false;
      } else {
        for (int i = 0; i < spriteSheet.width() / 32; ++i) {
          sprites.append(spriteSheet.copy(32 * i, 0, 32, 32));
        }
      }

      // Create behaviour container
      Behaviour behaviour;
      behaviour.absoluteFilePath = info.absoluteFilePath();
      behaviour.file = info.completeBaseName();
      behaviour.title = info.completeBaseName();

      while(!brs.atEnd()) {
        QByteArray line = brs.readLine().simplified();
        if(line.isEmpty()) {
          continue;
        }
        if(line.left(7) == "#Frames") {
          break;
        }
        if(line.left(6) == "define" && line.contains(":")) {
          QString script = QString(line);
          while(script.right(1) == ",") {
            script.append(QString(brs.readLine().simplified()));
          }
          script = script.simplified();
          behaviour.defines[script.split(":").first().split(" ").at(1)] = parseScript(script.split(":").at(1));
          continue;
        }
        if(line == "oneShot") {
          behaviour.oneShot = true;
          continue;
        }
        if(line == "doNotDisturb") {
          behaviour.doNotDisturb = true;
          continue;
        }
        if(line == "allowFlip") {
          behaviour.allowFlip = true;
          continue;
        }
        if(line == "pitchLock") {
          behaviour.pitchLock = true;
          continue;
        }
        if(line == "hidden") {
          behaviour.hidden = true;
          continue;
        }
        if(line == "noShadow") {
          behaviour.noShadow = true;
          continue;
        }
        if(line.left(5) == "title") {
          behaviour.title = line.mid(6,line.length());
          continue;
        }
        if(line.left(8) == "category") {
          behaviour.category = line.mid(9,line.length());
	  // Make sure "hunger" becomes "Hunger" and so on
	  behaviour.category = behaviour.category.left(1).toUpper() + behaviour.category.mid(1);
          continue;
        }
        if(line.left(8) == "reaction") {
          QList<QByteArray> reactions = line.mid(9,line.length()).split(';');
          for(const auto &reactionString: reactions) {
            QList<QByteArray> reactionSnippets = reactionString.split(',');
            if(reactionSnippets.count() == 1) {
              Reaction reaction(reactionSnippets.at(0));
              behaviour.reactions.append(reaction);
            } else if(reactionSnippets.count() == 2) {
              Reaction reaction(reactionSnippets.at(0),
                                reactionSnippets.at(1));
              behaviour.reactions.append(reaction);
            } else if(reactionSnippets.count() == 4) {
              Reaction reaction(reactionSnippets.at(0),
                                reactionSnippets.at(1),
				true,
                                reactionSnippets.at(2).toInt(),
                                reactionSnippets.at(3).toInt());
              behaviour.reactions.append(reaction);
            }
          }
          continue;
        }
        if(line.left(5) == "coins") {
          behaviour.coins = line.mid(6,line.length()).toInt();
          continue;
        }
        if(line.left(6) == "weight") {
          behaviour.weight = line.mid(7,line.length()).toInt();
	  behaviour.weight = std::clamp(behaviour.weight, 0, 10);
          continue;
        }
        if(line.left(5) == "range") {
          behaviour.range = line.mid(6,line.length()).toInt();
	  behaviour.range = std::clamp(behaviour.range, 1, 512);
          continue;
        }
        if(line.left(3) == "ttl") {
          behaviour.ttl = line.mid(4,line.length()).toInt();
	  behaviour.ttl = std::clamp(behaviour.ttl, 1, 3600);
          continue;
        }
        if(line.left(6) == "bounce") {
          behaviour.bounce = line.mid(7,line.length()).toInt();
	  behaviour.bounce = std::clamp(behaviour.bounce, 0, 10);
          continue;
        }
        if(line.left(5) == "hyper") {
          behaviour.hyper = line.mid(6,line.length()).toInt();
          continue;
        }
        if(line.left(6) == "health") {
          behaviour.health = line.mid(7,line.length()).toInt();
          continue;
        }
        if(line.left(6) == "energy") {
          behaviour.energy = line.mid(7,line.length()).toInt();
          continue;
        }
        if(line.left(6) == "hunger") {
          behaviour.hunger = line.mid(7,line.length()).toInt();
          continue;
        }
        if(line.left(6) == "toilet") {
          behaviour.toilet = line.mid(7,line.length()).toInt();
          continue;
        }
        if(line.left(6) == "social") {
          behaviour.social = line.mid(7,line.length()).toInt();
          continue;
        }
        if(line.left(3) == "fun") {
          behaviour.fun = line.mid(4,line.length()).toInt();
          continue;
        }
        if(line.left(7) == "hygiene") {
          behaviour.hygiene = line.mid(8,line.length()).toInt();
          continue;
        }
        if(line.left(7) == "anxiety") {
          behaviour.anxiety = line.mid(8,line.length()).toInt();
          continue;
        }
      }
      int frames = 0;
      while(!brs.atEnd()) {
        QString line = QString(brs.readLine().simplified());
        if(line.isEmpty() || line.left(1) == "#") {
          continue;
        }
        Frame frame;

        QList<QString> snippets = line.split(";", Qt::KeepEmptyParts);

        frame.image = sprites.at(snippets.at(0).toInt()); // Used to change colors later on which are then converted to frame.sprite again
        frame.sprite = QPixmap::fromImage(frame.image);

        frame.time = snippets.at(1).toInt();
        if(snippets.at(2) == "rand") {
          frame.dx = 666; // This is an ugly way of setting it to random since it's an int
        } else {
          frame.dx = snippets.at(2).toInt();
        }
        if(snippets.at(3) == "rand") {
          frame.dy = 666; // This is an ugly way of setting it to random since it's an int
        } else {
          frame.dy = snippets.at(3).toInt();
        }
        if(!snippets.at(4).isEmpty()) {
          if(soundFxs.find(snippets.at(4).toStdString()) != soundFxs.end()) {
            frame.soundBuffer = &soundFxs[snippets.at(4).toStdString()];
          }
        }
        if(!snippets.at(5).isEmpty()) {
          QString script = snippets.at(5).simplified();
          while(script.right(1) == ",") {
            script.append(QString(brs.readLine().simplified()));
          }
          script = script.simplified();
          frame.script = parseScript(script);
          const QList<QString> instructions = script.split(",");
          for(const auto &instruction: instructions) {
            if(instruction.split(" ").count() == 2 &&
               instruction.split(" ").first() == "label") {
              // Point this label to current frame
              behaviour.labels[instruction.split(" ").at(1)] = frames;
            }
          }
        }
        behaviour.frames.append(frame);
        frames++;
      }
      brs.close();
      qInfo("  Added behaviour: %s\n", qPrintable(behaviour.title));
      splash.showMessage("Loaded behaviour: " + behaviour.title, Qt::AlignBottom, QColor(78, 92, 106));
      qApp->processEvents();
      behaviours.append(behaviour);
    } else {
      qWarning("  Error in behaviour: %s\n", qPrintable(info.fileName()));
      return false;
    }
  }
  return true;
}

Script Loader::parseScript(const QString &script)
{
  Script returnScript;
  int blockLevel = 0;
  int blockId = 0;
  bool inBlock = false;
  QString commands = script;
  QString childScript = "";

  for(const auto ch: script) {
    if(ch == '{') {
      blockLevel++;
    }
    if(ch == '}') {
      blockLevel--;
    }
    if(blockLevel >= 1) {
      if(!inBlock) {
        inBlock = true;
        blockId++;
      }
      childScript.append(ch);
    } else {
      if(inBlock && !childScript.isEmpty()) {
        inBlock = false;
        childScript.append(ch); // Add the last '}' as well
        QString cleaned = childScript.mid(1, childScript.length() - 2).simplified();
        QString blockIdStr = "##" + QString::number(blockId) + "##";
        commands.replace(childScript, blockIdStr);
        returnScript.blocks[blockIdStr] = parseScript(cleaned);
        childScript.clear();
      }
    } 
  }

  if(commands.contains("\"")) {
    bool inQuotes = false;
    QString command = "";
    for(const auto &curChar: commands.split("")) {
      // if this = 1 then say "This, that" else if this = 2 say "Something" else goto 10,
      if(curChar == "\"") {
        if(inQuotes) {
          inQuotes = false;
        } else {
          inQuotes = true;
        }
      }
      if(curChar == "," && !inQuotes) {
        returnScript.commands.append(command);
        command.clear();
      } else {
        command.append(curChar);
      }
    }
    returnScript.commands.append(command);
  } else {
    returnScript.commands = commands.split(",");
  }
  return returnScript;
}

bool Loader::loadFont(Settings &settings)
{
  QImage fontSheet(settings.graphicsPath + "/pfont.png");
  if(!fontSheet.isNull()) {
    QList<QString> fontChars({"0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M", "N", "O", "P", "Q", "R", "S", "T", "U", "V", "W", "X", "Y", "Z", "Æ", "Ø", "Å", "a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m", "n", "o", "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z", "æ", "ø", "å", " ", ".", ",", ":", ";", "!", "?", "\"", "\'", "_", "+", "-", "*", "/", "<", ">", "="});
    int w = fontSheet.width();
    int h = fontSheet.height();
    int x1 = 0;
    int x2 = 0;
    // Load all characters from png sprite sheet
    for(const auto &fontChar: fontChars) {
      // Look for first purple non-char pixel
      while(x2 < w && fontSheet.pixelIndex(x2, 0) != 2) {
        x2++;
      }
      settings.pixelFont[fontChar] = fontSheet.copy(x1, 0, x2 - x1, h);
      // Move past purple non-char area to where next char begins
      while(x2 < w && fontSheet.pixelIndex(x2, 0) == 2) {
        x2++;
      }
      x1 = x2;
    }
  } else {
    return false;
  }
  return true;
}

bool Loader::loadSprites(Settings &settings)
{
  bool allGood = true;
  QDir d(settings.spritesPath,
         "*.png",
         QDir::Name,
         QDir::Files | QDir::NoDotAndDotDot | QDir::Readable);
  QList<QFileInfo> infoList = d.entryInfoList();
  for(const auto &info: infoList) {
    if(!QRegularExpression("^[0-9a-z_]{0,42}$").match(info.baseName()).hasMatch()) {
      qWarning("  Sprite file '%s' contains illegal characters, skipping...\n", qPrintable(info.baseName()));
      allGood = false;
      continue;
    }
    QList<QImage> sprites;
    QImage spriteSheet(info.absoluteFilePath());
    int x1 = 0;
    int x2 = 0;
    bool inSprite = true;
    for(;x2 <= spriteSheet.width(); ++x2) {
      if(inSprite) {
        if(x2 < spriteSheet.width() &&
           spriteSheet.pixelColor(x2, 0) != QColor(255, 0, 255)) {
          continue;
        }
        if(x2 > x1) {
	  QImage sprite = spriteSheet.copy(x1, 0, x2 - x1, spriteSheet.height());
          sprites.append(sprite);
        }
        inSprite = false;
      } else {
        if(x2 < spriteSheet.width() && spriteSheet.pixelColor(x2, 0) == QColor(255, 0, 255)) {
          continue;
        }
        inSprite = true;
      }
      x1 = x2;
    }
    qInfo("  Added sprite: %s (%llu frames)\n", qPrintable(info.baseName()), sprites.count());
    settings.sprites[info.baseName()] = sprites;
  }
  return allGood;
}

bool Loader::loadImages(const QString &path, QMap<QString, QPixmap> &images)
{
  bool allGood = true;
  QDir d(path,
         "*.png",
         QDir::Name,
         QDir::Files | QDir::NoDotAndDotDot | QDir::Readable);
  QList<QFileInfo> infoList = d.entryInfoList();
  for(const auto &info: infoList) {
    if(!QRegularExpression("^[0-9a-z_]{0,42}$").match(info.baseName()).hasMatch()) {
      qWarning("  Image file '%s' contains illegal characters, skipping...\n",
               qPrintable(info.baseName()));
      allGood = false;
      continue;
    }
    images[info.fileName()] =
      QPixmap(info.absoluteFilePath());
    qInfo("  Added image: %s\n", qPrintable(info.fileName()));
  }
  return allGood;
}
