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

#include "about.h"

#include "settings.h"
#include "soundmixer.h"
#include "version.h"

#include <stdio.h>

#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QFile>
#include <QHBoxLayout>
#include <QIntValidator>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QScrollArea>
#include <QSettings>
#include <QSlider>
#include <QTabWidget>
#include <QTextBrowser>
#include <QVBoxLayout>

#include <SFML/Audio/Sound.hpp>

extern SoundMixer *soundMixer;

About::About(QSettings *iniSettings, Settings &settings) : settings(settings), iniSettings(iniSettings)
{
  setMinimumWidth(1024);
  setWindowIcon(QIcon(":icon.png"));
  setWindowTitle(QApplication::applicationName() + " v" +
                 QString("%1.%2.%3")
                 .arg(PROJECT_VERSION_MAJOR)
                 .arg(PROJECT_VERSION_MINOR)
                 .arg(PROJECT_VERSION_PATCH));

  QString aboutStyle = R"(
/* ==========================================
   MAIN DIALOG AND WIDGETS
   ========================================== */

QDialog {
    background-color: #FFF0D0;
    color: #14581D;
}

QWidget {
    color: #14581D;
    font-family: "sans-serif";
    font-size: 14px;
}

/* ==========================================
   COMBO BOX
   ========================================== */

QComboBox {
    background-color: white;
    color: #14581D;
    border: 3px solid #14581D;
    border-radius: 10px;
    padding: 0px 5px;
    height: 24px;
}

QComboBox::drop-down {
    subcontrol-origin: padding;
    subcontrol-position: top right;
    width: 30px;
    border-left: 3px solid #14581D;
    border-top-right-radius: 5px;
    border-bottom-right-radius: 5px;
    background-color: #4A8710;
}

QComboBox::down-arrow {
    image: url(:downarrow.png);
    width: 16px;
    height: 16px;
}

QComboBox QAbstractItemView {
    background-color: transparent;
    color: #14581D;
    border: 3px solid #14581D;
    border-radius: 0px;
    selection-background-color: #14581D;
    selection-color: white;
    padding: 0px;
}

/* ==========================================
   LABELS
   ========================================== */

QLabel {
    background-color: transparent;
    color: #14581D;
    padding: 0px;
    font-weight: bold;
}

/* ==========================================
   PUSH BUTTONS
   ========================================== */

QPushButton {
    background-color: #D53825;
    color: white;
    border: 3px solid #AA1010;
    border-radius: 12px;
    font-weight: bold;
    height: 26px;
    padding-left: 6px;
    padding-right: 6px;
}

QPushButton:hover {
    background-color: #FFA27F;
    border: 3px solid #D56659;
}

QPushButton:pressed {
    background-color: #AA1010;
}

/* ==========================================
   CHECK BOXES
   ========================================== */

QCheckBox {
    spacing: 9px;
    color: #14581D;
    padding: 0px;
    font-weight: bold;
}

QCheckBox::indicator {
    width: 16px;
    height: 16px;
    border: 3px solid #14581D;
    border-radius: 6px;
    background-color: white;
}

QCheckBox::indicator:checked {
    background-color: #4A8710;
    border: 3px solid #14581D;
    image: url(:checkmark.png);
    width: 16;
    height: 16;
}

QCheckBox::indicator:unchecked {
    background-color: white;
}

/* ==========================================
   LINE EDITS
   ========================================== */

QLineEdit {
    background-color: white;
    color: #14581D;
    border: 3px solid #14581D;
    border-radius: 10px;
    padding: 0px 5px;
    height: 24px;
}

/* ==========================================
   SCROLL AREAS
   ========================================== */

QScrollArea {
    background-color: #FFFDF8;
    border: 3px solid #14581D;
    border-radius: 14px;
}

QScrollArea QWidget {
    background-color: transparent;
}

QScrollBar:vertical {
    background-color: #F0E8D9;
    width: 14px;
    margin: 4px;
    border-radius: 7px;
}

QScrollBar::handle:vertical {
    background-color: #D6915D;
    min-height: 30px;
    border-radius: 6px;
}

QScrollBar::add-line:vertical,
QScrollBar::sub-line:vertical {
    height: 0px;
}

QScrollBar::add-page:vertical,
QScrollBar::sub-page:vertical {
    background: transparent;
}

/* ==========================================
   SLIDERS
   ========================================== */

QSlider {
    height: 24px;
}

QSlider::groove:horizontal {
    height: 8px;
    background-color: #4A8710;
    border-radius: 4px;
}

QSlider::sub-page:horizontal {
    background-color: #4A8710;
    border-radius: 4px;
}

QSlider::add-page:horizontal {
    background-color: #D53825;
    border-radius: 4px;
}

QSlider::handle:horizontal {
    background-color: #D6915D;
    border: 3px solid #B67B4F;
    width: 16px;
    height: 16px;
    margin: -6px 0;
    border-radius: 5px;
}

/* ==========================================
   TAB WIDGET
   ========================================== */

QTabWidget {
    background: transparent;
    border: none;
}

QTabBar::tab {
    background-color: #4A8710;
    color: #14581D;

    border: 3px solid #14581D;
    border-bottom: none;

    border-top-left-radius: 12px;
    border-top-right-radius: 12px;

    padding: 4px 8px;

    margin-top: 4px;

    font-weight: bold;
}

QTabBar::tab:selected {
    background-color: #D6915D;
    color: white;
    border-color: #B67B4F;
    margin-top: 0px;
}

QTabWidget::pane {
    background-color: #FFFDF8;
    border: 3px solid #14581D;

    border-top-left-radius: 0px;
    border-top-right-radius: 0px;
    border-bottom-left-radius: 12px;
    border-bottom-right-radius: 12px;
}

/* ==========================================
   TEXTBROWSER
   ========================================== */

QTextBrowser {
    background-color: white;
    color: #14581D;
    border-radius: 7px;
    padding: 8px 12px;
}

/* ==========================================
   TOOLTIP
   ========================================== */

QToolTip {
    background-color: #FFFDF8;
    color: #14581D;
    border: 2px solid #14581D;
    border-radius: 0px;
    padding: 2px 2px;
}

)";

  setStyleSheet(aboutStyle);

  // About tab
  QTextBrowser *aboutWidget = new QTextBrowser(this);
  aboutWidget->setReadOnly(true);
  aboutWidget->setOpenExternalLinks(true);
  aboutWidget->setFrameShape(QFrame::NoFrame);
  aboutWidget->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
  aboutWidget->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

  aboutWidget->setSearchPaths({ QCoreApplication::applicationDirPath() + "/data/graphics" });
  
  QString aboutText = R"(

<h3>Boris bids you welcome!</h3>
<p>He is here to keep you company during all seasons of the year. He is a bit of a prankster, so keep an eye on him!</p>
<h4>Good to know:</h4>
<ul>
<li>You can pick Boris up if he is in your way by holding down the left mouse button while the pointer is on top of him.</li>
<li>Right-clicking any Boris brings up a menu where you can select from a plethora of Boris behaviours from categories that correspond to his current needs.</li>
<li>Using the mouse scroll-wheel on Boris will tickle him if he's not busy.</li>
<li>Right-clicking the Boris system tray icon brings up a menu that gives you access to information and important functions that will help you configure and take care of Boris. This is also where you can unlock items that Boris can interact with.</li>
<li>When Boris is moving around the desktop you can control him using the arrow keys on the keyboard.</li>
</ul>
<h4><img src="health.png">Health stats:</h4>
<ul>
<li>The <img src="energy.png"> icon signifies Boris' energy level.</li>
<li>The <img src="social.png"> icon shows Boris' need for social interaction.</li>
<li>The <img src="fun.png"> icon indicates whether Boris is in a good mood and having fun.</li>
<li>The <img src="hunger.png"> icon shows how hungry Boris currently is.</li>
<li>The <img src="toilet.png"> icon is an indicator of Boris' need to go to the bathroom.</li>
</ul>
<h4><img src="question.png">Other stats:</h4>
<ul>
<li>Boris can get dirty if he eats messy food or goes to the toilet without washing his hands.</li>
<li>He can also get bruised if you thrown him around too much.</li>
</ul>
<h4><img src="coin.png">How to get coins:</h4>
<p>It's just for fun! No real money involved. You can earn Boris coins by right-clicking Boris and choosing a behaviour from a category that corresponds to his current needs. The more needy Boris is for the particular category you select, the more coins you receive.</p>
<p>You can then spend the coins by right-clicking the Boris system tray icon, selecting the 'Items' submenu and choose the item you want to unlock. The item then becomes unlocked and can be selected any time you want.</p>
<h4>Where to get Boris:</h4>
<p>If your friends / colleagues become envious and would like a Boris of their own, simply ask them to visit <a href="https://github.com/muldjord/boris/releases">https://github.com/muldjord/boris/releases</a> and download it. He is completely free and open source. You can also download the full source code (GPLv3) in there if you like.</p>

)";
  aboutWidget->setHtml(aboutText);

  // Author tab
  QTextBrowser *authorWidget = new QTextBrowser(this);
  authorWidget->setReadOnly(true);
  authorWidget->setOpenExternalLinks(true);
  authorWidget->setFrameShape(QFrame::NoFrame);
  authorWidget->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
  authorWidget->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

  QString authorText = R"(

<h3>Programming</h3>
<p>Lars Muldjord</p>

<h3>Graphics</h3>
<p>All graphics by Lars Muldjord with the following exceptions:</p>
<p>Lemming originally created by Mike Dailly (not affiliated with this project)</p>
<p>Bub and Bob characters originally created by Fukio "MTJ" Mitsuji (not affiliated with this project)</p>

<h3>Sound</h3>
<p>All sound by Lars Muldjord with the following exceptions:</p>
<p>Lemmings sound effects originally created by Brian Johnston (not affiliated with this project)</p>

<h4>Other notes</h4>
<p>Boris was programmed using the Qt framework (<a href="http://www.qt.io">http://www.qt.io</a>), SFML framework (<a href="https://www.sfml-dev.org">https://www.sfml-dev.org</a>) and C++.</p>
<p>Bug reports, suggestions and / or comments can be emailed to me at: muldjordlars@gmail.com.</p>
<p>If your friends / colleagues would like to get their own Boris, tell them to visit <a href="https://github.com/muldjord/boris/releases">https://github.com/muldjord/boris/releases</a>.</p>
<p>Copyright 2026 Lars Muldjord. This software is distributed under the terms of the GNU General Public License. Be sure to read the license in the 'License' tab or check out <a href="http://www.gnu.org/licenses/gpl-3.0.html">http://www.gnu.org/licenses/gpl-3.0.html</a>.</p>

)";

  authorWidget->setHtml(authorText);			   

  // License tab
  QTextBrowser *licenseWidget = new QTextBrowser(this);
  licenseWidget->setReadOnly(true);
  licenseWidget->setOpenExternalLinks(true);
  licenseWidget->setFrameShape(QFrame::NoFrame);
  licenseWidget->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
  licenseWidget->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

  // Read LICENSE data from file
  QFile file("LICENSE");
  QByteArray licenseText;
  if(file.open(QIODevice::ReadOnly)) {
    licenseText = file.readAll();
    file.close();
  } else {
    qWarning("ERROR: Couldn't find LICENSE file at the designated location.\n");
    licenseText = "ERROR: File not found... This means that someone has been fiddling with the files of this software, and someone might be violating the terms of the GPL. Go to the following location to read the license: http://www.gnu.org/licenses/gpl-3.0.html";
  }
  licenseWidget->setHtml(licenseText);

  QTabWidget *infoTabs = new QTabWidget;
  infoTabs->addTab(aboutWidget, "About");
  infoTabs->addTab(authorWidget, "Author");
  infoTabs->addTab(licenseWidget, "License");

  QPushButton *okButton = new QPushButton("Close and save");
  okButton->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
  okButton->setMinimumWidth(500);
  connect(okButton, &QPushButton::clicked, this, &About::saveAll);

  QLabel *sizeLabel = new QLabel("Boris size in pixels (32, 64, 128, 256 or 512):");
  sizeSlider = new StepSlider({32, 64, 128, 256, 512}, this);
  sizeSlider->setValue(settings.size);

  QLabel *clonesLabel = new QLabel("Boris clones (1-100 or 0 for random):");
  clonesSlider = new StepSlider({0, 100}, this);
  clonesSlider->setValue(settings.clones);

  enableItemsCheckBox = new QCheckBox("Allow items and thingamabobs");
  enableItemsCheckBox->setToolTip("Boris will sometimes place various items around the desktop. Items will also be randomly spawned or created using the tray icon menu.");
  if(settings.items) {
    enableItemsCheckBox->setCheckState(Qt::Checked);
  }

  idkfaCheckBox = new QCheckBox("Enable 'idkfa' behaviour menu (requires restart)");
  idkfaCheckBox->setToolTip("This adds all behaviours that are usually hidden to a special 'idkfa' menu.");
  if(settings.idkfa) {
    idkfaCheckBox->setCheckState(Qt::Checked);
  }

  scriptOutputCheckBox = new QCheckBox("Enable BorisScript terminal debug output");
  scriptOutputCheckBox->setToolTip("When enabled all BoriScript command parsing will be output to the terminal for easier debugging.");
  if(settings.scriptOutput) {
    scriptOutputCheckBox->setCheckState(Qt::Checked);
  }

  QLabel *itemSpawnIntervalLabel = new QLabel("Seconds between random item spawn (10-600):");
  itemSpawnIntervalSlider = new StepSlider({10, 600}, this, 10);
  itemSpawnIntervalSlider->setValue(settings.itemSpawnInterval);
  itemSpawnIntervalSlider->setToolTip("If items are enabled random items will be spawned around the desktop at this interval.");

  QLabel *itemTimeoutLabel = new QLabel("Item timeout in seconds (60-1800):");
  itemTimeoutSlider = new StepSlider({60, 1800}, this, 10);
  itemTimeoutSlider->setValue(settings.itemTimeout);
  itemTimeoutSlider->setToolTip("Items will disappear after this amount of time.");

  QLabel *weatherLabel = new QLabel("Show weather for city (mouse over for help):");
  weatherLineEdit = new QLineEdit();
  weatherLineEdit->setToolTip("Type in a nearby city name or the OpenWeatherMap city id. Using a city id is the most stable method. To find the id for your city go to openweathermap.org and do a city lookup. The city id will be the last part of the website address.");
  weatherLineEdit->setText(settings.city);

  QLabel *weatherKeyLabel = new QLabel("OpenWeatherMap key (mouse over for help):");
  weatherKeyLineEdit = new QLineEdit();
  weatherKeyLineEdit->setToolTip("The weather functionality needs an API key to function. Get one for free at openweathermap.org/appid.");
  weatherKeyLineEdit->setText(settings.key);

  QLabel *rssUrlLabel = new QLabel("RSS feed url (mouse over for help):");
  rssUrlLineEdit = new QLineEdit();
  rssUrlLineEdit->setToolTip("Type in any RSS feed url. Boris will sometimes update you on a title from this feed.");
  rssUrlLineEdit->setText(settings.rssUrl);

  rssClickableCheckBox = new QCheckBox("Make RSS headlines clickable");
  rssClickableCheckBox->setToolTip("Enable this to make RSS headlines open in the default browser when clicked.");
  if(settings.rssClickable) {
    rssClickableCheckBox->setCheckState(Qt::Checked);
  }
  
  QLabel *statsLabel = new QLabel("Vitality stats:");
  statsComboBox = new QComboBox();
  statsComboBox->addItem("Always show", STATS_ALWAYS);
  statsComboBox->addItem("Show on critical levels and mouse over", STATS_CRITICAL);
  statsComboBox->addItem("Show only on mouse over", STATS_MOUSEOVER);
  statsComboBox->addItem("Never show", STATS_NEVER);
  statsComboBox->setCurrentIndex(statsComboBox->findData(settings.stats));

  QLabel *independenceLabel = new QLabel("Independence:");
  independenceSlider = new StepSlider({1, 100}, this);
  independenceSlider->setValue(settings.independence);

  makeInvincibleCheckBox = new QCheckBox("Make Boris invincible");
  if(settings.isInvincible) {
    makeInvincibleCheckBox->setCheckState(Qt::Checked);
  }

  enableSoundCheckBox = new QCheckBox("Enable sound");
  if(settings.sound) {
    enableSoundCheckBox->setCheckState(Qt::Checked);
  }
  connect(enableSoundCheckBox, &QCheckBox::clicked, this, &About::enableSound);

  enableBubblesCheckBox = new QCheckBox("Allow Boris speech bubbles");
  enableBubblesCheckBox->setToolTip("When Boris has something to say or think he will do so using speech or think bubbles.");
  if(settings.bubbles) {
    enableBubblesCheckBox->setCheckState(Qt::Checked);
  }

  QLabel *volumeLabel = new QLabel("Sound volume:");
  volumeSlider = new StepSlider({0, 100}, this);
  volumeSlider->setValue(settings.volume);
  connect(volumeSlider, &StepSlider::valueChanged, this, &About::volumeChanged);

  showWelcomeCheckBox = new QCheckBox("Always show this dialog on startup");
  if(settings.showWelcome) {
    showWelcomeCheckBox->setCheckState(Qt::Checked);
  }

  skinColor = new ColorPicker("Boris skin color:", settings.skinColor, this);
  topColor = new ColorPicker("Boris hat and jacket color:", settings.topColor, this);
  bottomColor = new ColorPicker("Boris pants color:", settings.bottomColor, this);

  QVBoxLayout *generalLayout = new QVBoxLayout();
  generalLayout->addWidget(sizeLabel);
  generalLayout->addWidget(sizeSlider);
  generalLayout->addWidget(clonesLabel);
  generalLayout->addWidget(clonesSlider);
  generalLayout->addWidget(enableBubblesCheckBox);
  generalLayout->addWidget(enableItemsCheckBox);
  generalLayout->addWidget(itemSpawnIntervalLabel);
  generalLayout->addWidget(itemSpawnIntervalSlider);
  generalLayout->addWidget(itemTimeoutLabel);
  generalLayout->addWidget(itemTimeoutSlider);
  generalLayout->addWidget(statsLabel);
  generalLayout->addWidget(statsComboBox);
  generalLayout->addWidget(independenceLabel);
  generalLayout->addWidget(independenceSlider);
  generalLayout->addWidget(enableSoundCheckBox);
  generalLayout->addWidget(volumeLabel);
  generalLayout->addWidget(volumeSlider);
  generalLayout->addStretch(1);

  QWidget *generalWidget = new QWidget;
  generalWidget->setLayout(generalLayout);

  QVBoxLayout *advancedLayout = new QVBoxLayout();
  advancedLayout->addWidget(makeInvincibleCheckBox);
  advancedLayout->addWidget(weatherLabel);
  advancedLayout->addWidget(weatherLineEdit);
  advancedLayout->addWidget(weatherKeyLabel);
  advancedLayout->addWidget(weatherKeyLineEdit);
  advancedLayout->addWidget(rssUrlLabel);
  advancedLayout->addWidget(rssUrlLineEdit);
  advancedLayout->addWidget(rssClickableCheckBox);
  advancedLayout->addWidget(idkfaCheckBox);
  advancedLayout->addWidget(scriptOutputCheckBox);
  advancedLayout->addStretch(1);

  QWidget *advancedWidget = new QWidget;
  advancedWidget->setLayout(advancedLayout);

  QVBoxLayout *colorsLayout = new QVBoxLayout();
  colorsLayout->addWidget(skinColor);
  colorsLayout->addWidget(topColor);
  colorsLayout->addWidget(bottomColor);
  colorsLayout->addStretch(1);

  QWidget *colorsWidget = new QWidget;
  colorsWidget->setLayout(colorsLayout);
  
  QTabWidget *configTabs = new QTabWidget;
  configTabs->addTab(generalWidget, "General");
  configTabs->addTab(advancedWidget, "Advanced");
  configTabs->addTab(colorsWidget, "Colors");

  QHBoxLayout *horizLayout = new QHBoxLayout;
  horizLayout->addWidget(configTabs);
  horizLayout->addWidget(infoTabs);

  QHBoxLayout *bottomLayout = new QHBoxLayout;
  bottomLayout->addStretch(2);
  bottomLayout->addWidget(showWelcomeCheckBox, 0);
  bottomLayout->addWidget(okButton, 0);
  bottomLayout->addStretch(2);

  QVBoxLayout *vLayout = new QVBoxLayout;
  vLayout->addLayout(horizLayout);
  vLayout->addLayout(bottomLayout);

  setLayout(vLayout);
}

About::~About()
{
}

void About::volumeChanged(int value)
{
  soundMixer->setGlobalVolume(value);
}

void About::enableSound(bool value)
{
  settings.sound = value;
}

void About::saveAll()
{
  if(showWelcomeCheckBox->isChecked()) {
    settings.showWelcome = true;
  } else {
    settings.showWelcome = false;
  }
  settings.size = sizeSlider->value();
  settings.sizeFactor = settings.size / 32.0;

  settings.clones = clonesSlider->value();

  settings.skinColor = skinColor->getColor();
  settings.topColor = topColor->getColor();
  settings.bottomColor = bottomColor->getColor();

  settings.itemSpawnInterval = itemSpawnIntervalSlider->value();

  settings.itemTimeout = itemTimeoutSlider->value();

  settings.city = weatherLineEdit->text();
  settings.key = weatherKeyLineEdit->text();
  settings.rssUrl = rssUrlLineEdit->text();
  settings.stats = statsComboBox->currentData().toInt();
  settings.independence = independenceSlider->value();
  if(makeInvincibleCheckBox->isChecked()) {
    settings.isInvincible = true;
  } else {
    settings.isInvincible = false;
  }
  if(idkfaCheckBox->isChecked()) {
    settings.idkfa = true;
  } else {
    settings.idkfa = false;
  }
  if(scriptOutputCheckBox->isChecked()) {
    settings.scriptOutput = true;
  } else {
    settings.scriptOutput = false;
  }
  if(rssClickableCheckBox->isChecked()) {
    settings.rssClickable = true;
  } else {
    settings.rssClickable = false;
  }
  if(enableSoundCheckBox->isChecked()) {
    settings.sound = true;
  } else {
    settings.sound = false;
  }
  settings.volume = volumeSlider->value();

  if(enableBubblesCheckBox->isChecked()) {
    settings.bubbles = true;
  } else {
    settings.bubbles = false;
  }
  if(enableItemsCheckBox->isChecked()) {
    settings.items = true;
  } else {
    settings.items = false;
  }

  iniSettings->setValue("show_welcome", settings.showWelcome);
  iniSettings->setValue("clones", settings.clones);
  iniSettings->setValue("skin_color", settings.skinColor);
  iniSettings->setValue("top_color", settings.topColor);
  iniSettings->setValue("bottom_color", settings.bottomColor);
  iniSettings->setValue("size", settings.size);
  iniSettings->setValue("items", settings.items);
  iniSettings->setValue("item_timeout", settings.itemTimeout);
  iniSettings->setValue("item_spawn_timer", settings.itemSpawnInterval);
  iniSettings->setValue("independence", settings.independence);
  iniSettings->setValue("make_invincible", settings.isInvincible);
  iniSettings->setValue("idkfa", settings.idkfa);
  iniSettings->setValue("script_output", settings.scriptOutput);
  iniSettings->setValue("bubbles", settings.bubbles);
  iniSettings->setValue("sound", settings.sound);
  iniSettings->setValue("volume", settings.volume);
  iniSettings->setValue("rss_url", settings.rssUrl);
  iniSettings->setValue("rss_clickable", settings.rssClickable);
  iniSettings->setValue("weather_city", settings.city);
  iniSettings->setValue("weather_key", settings.key);
  if(settings.stats == STATS_ALWAYS) {
    iniSettings->setValue("stats", "always");
  } else if(settings.stats == STATS_CRITICAL) {
    iniSettings->setValue("stats", "critical");
  } else if(settings.stats == STATS_MOUSEOVER) {
    iniSettings->setValue("stats", "mouseover");
  } else if(settings.stats == STATS_NEVER) {
    iniSettings->setValue("stats", "never");
  }

  accept();
}
