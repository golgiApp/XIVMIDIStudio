#include "AppearanceSettingsWidget.h"

#define ROW_HEIGHT 40

#include <QGridLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QListWidget>
#include <QListWidgetItem>
#include <QLabel>
#include <QColorDialog>
#include <QToolButton>
#include <QPushButton>
#include <QList>
#include <QSlider>
#include <QComboBox>
#include <QCheckBox>
#include <QGroupBox>
#include <QSettings>
#include <QApplication>
#include <QAbstractItemView>

#include "Appearance.h"

AppearanceSettingsWidget::AppearanceSettingsWidget(QWidget *parent)
    : SettingsWidget(tr("Appearance"), parent) {
    QGridLayout *layout = new QGridLayout(this);
    setLayout(layout);

    // Set minimum size and spacing to prevent overlapping elements
    setMinimumSize(450, 640);
    layout->setSpacing(4);
    layout->setContentsMargins(12, 8, 12, 4);

    _channelItems = new QList<NamedColorWidgetItem *>();
    _trackItems = new QList<NamedColorWidgetItem *>();
    
    QLabel *channelLabel = new QLabel(tr("Channel Colors"));
    channelLabel->setStyleSheet("margin-top: 2px; margin-bottom: 2px;");
    layout->addWidget(channelLabel, 2, 0, 1, 2);
    channelLabel->setMinimumHeight(20);
    QListWidget *channelList = new QListWidget(this);
    channelList->setSelectionMode(QAbstractItemView::NoSelection);
    channelList->setStyleSheet("QListWidget { background-color: palette(base); } QListWidget::item { border-bottom: 1px solid lightGray; }");
    layout->addWidget(channelList, 3, 0, 1, 2);
    for (int i = 0; i < 17; i++) {
        QString name = tr("Channel %1").arg(i);
        if (i == 9) {
            name = tr("Channel 9 (Percussion)");
        } else if (i == 16) {
            name = tr("General Events (affecting all channels)");
        }
        QColor *channelColor = Appearance::channelColor(i);
        QColor safeColor = channelColor ? *channelColor : QColor(100, 100, 100);
        NamedColorWidgetItem *channelItem = new NamedColorWidgetItem(i, name,
                                                                     safeColor, this);
        QListWidgetItem *item = new QListWidgetItem();
        item->setSizeHint(QSize(0, ROW_HEIGHT));
        channelList->addItem(item);
        channelList->setItemWidget(item, channelItem);
        _channelItems->append(channelItem);
        connect(channelItem, SIGNAL(colorChanged(int,QColor)), this, SLOT(channelColorChanged(int,QColor)));
    }
    channelList->setFixedHeight(ROW_HEIGHT * 5);
    channelList->setMinimumHeight(ROW_HEIGHT * 5); // Prevent shrinking below this size

    QLabel *trackColorsLabel = new QLabel(tr("Track Colors"));
    trackColorsLabel->setStyleSheet("margin-bottom: 2px;");
    trackColorsLabel->setMinimumHeight(20);
    layout->addWidget(trackColorsLabel, 0, 0, 1, 2);
    QListWidget *trackList = new QListWidget(this);
    trackList->setSelectionMode(QAbstractItemView::NoSelection);
    trackList->setStyleSheet("QListWidget { background-color: palette(base); } QListWidget::item { border-bottom: 1px solid lightGray; }");
    layout->addWidget(trackList, 1, 0, 1, 2);
    for (int i = 0; i < 17; i++) {
        QColor *trackColor = Appearance::trackColor(i);
        QColor safeColor = trackColor ? *trackColor : QColor(100, 100, 100);
        NamedColorWidgetItem *trackItem = new NamedColorWidgetItem(i, tr("Track %1").arg(i),
                                                                   safeColor, this);
        QListWidgetItem *item = new QListWidgetItem();
        item->setSizeHint(QSize(0, ROW_HEIGHT));
        trackList->addItem(item);
        trackList->setItemWidget(item, trackItem);
        _trackItems->append(trackItem);
        connect(trackItem, SIGNAL(colorChanged(int,QColor)), this, SLOT(trackColorChanged(int,QColor)));
    }
    trackList->setFixedHeight(ROW_HEIGHT * 5);
    trackList->setMinimumHeight(ROW_HEIGHT * 5); // Prevent shrinking below this size
    // Row 4: Reset — wrapped in a widget with minimum height
    QWidget *topRowWidget = new QWidget(this);
    topRowWidget->setMinimumHeight(24);
    QHBoxLayout *topRow = new QHBoxLayout(topRowWidget);
    topRow->setContentsMargins(0, 0, 0, 0);
    topRow->addStretch(1);

    QPushButton *resetButton = new QPushButton(tr("Reset Colors"), this);
    connect(resetButton, SIGNAL(clicked()), this, SLOT(resetColors()));
    topRow->addWidget(resetButton, 0, Qt::AlignRight);
    
    // Add row constraint to prevent collapse
    layout->setRowMinimumHeight(4, 32);
    layout->addWidget(topRowWidget, 4, 0, 1, 2);

    // Row 5: Two columns
    QGridLayout *bottomGrid = new QGridLayout();
    bottomGrid->setContentsMargins(0, 2, 0, 0);
    layout->addLayout(bottomGrid, 5, 0, 1, 2);

    // Left Column: Visual Styles
    QGroupBox *styleGroup = new QGroupBox(tr("Visual Styles"), this);
    QGridLayout *styleLayout = new QGridLayout(styleGroup);
    styleLayout->setSpacing(6);
    styleLayout->setVerticalSpacing(10);
    styleLayout->setContentsMargins(8, 12, 8, 12);
    
    // Skin selector: "Logic" (default), the original "Classic" UI, and skins built on Logic.
    styleLayout->addWidget(new QLabel(tr("Skin")), 0, 0);
    _themeCombo = new QComboBox(this);
    _themeCombo->addItem(tr("Logic"), int(Appearance::ThemeLogic));
    _themeCombo->addItem(tr("Classic"), int(Appearance::ThemeMaterialDark));
    _themeCombo->addItem(tr("Soundtrap"), int(Appearance::ThemeSoundtrap));
    _themeCombo->addItem(tr("FL Studio"), int(Appearance::ThemeFLStudio));
    _themeCombo->addItem(tr("Old School"), int(Appearance::ThemeOldSchool));
    _themeCombo->addItem(tr("Ableton"), int(Appearance::ThemeAbleton));
    _themeCombo->addItem(tr("FF Classic"), int(Appearance::ThemeFFClassic));
    _themeCombo->addItem(tr("FF Modern"), int(Appearance::ThemeFFModern));
    _themeCombo->addItem(tr("FF XIV Dark"), int(Appearance::ThemeFFXivDark));
    int skinIndex = _themeCombo->findData(int(Appearance::applicationTheme()));
    _themeCombo->setCurrentIndex(skinIndex >= 0 ? skinIndex : 0);
    connect(_themeCombo, SIGNAL(currentIndexChanged(int)), this, SLOT(themeChanged(int)));
    // FF Classic: FF7-style window colours, one per corner, shown beside the skin list.
    QWidget *skinRow = new QWidget(this);
    QHBoxLayout *skinRowLayout = new QHBoxLayout(skinRow);
    skinRowLayout->setContentsMargins(0, 0, 0, 0);
    skinRowLayout->setSpacing(4);
    skinRowLayout->addWidget(_themeCombo, 1);
    QWidget *cornerBox = new QWidget(skinRow);
    QHBoxLayout *cornerLayout = new QHBoxLayout(cornerBox);
    cornerLayout->setContentsMargins(0, 0, 0, 0);
    cornerLayout->setSpacing(2);
    const QStringList cornerNames = {tr("Top-left window colour"), tr("Top-right window colour"),
                                     tr("Bottom-left window colour"), tr("Bottom-right window colour")};
    QList<QToolButton *> cornerButtons;
    auto paintCorners = [cornerButtons = &cornerButtons]() {
        const QList<QColor> colors = Appearance::ff7WindowColors();
        for (int i = 0; i < cornerButtons->size() && i < colors.size(); ++i)
            cornerButtons->at(i)->setStyleSheet(QStringLiteral(
                "QToolButton { background:%1; border:1px solid #C8C8D4; border-radius:3px; }").arg(colors.at(i).name()));
    };
    for (int i = 0; i < 4; ++i) {
        QToolButton *b = new QToolButton(cornerBox);
        b->setFixedSize(20, 20);
        b->setToolTip(cornerNames.at(i));
        cornerButtons.append(b);
        cornerLayout->addWidget(b);
    }
    QToolButton *resetCorners = new QToolButton(cornerBox);
    resetCorners->setText(QStringLiteral("\u21BA"));
    resetCorners->setToolTip(tr("Reset window colours"));
    cornerLayout->addWidget(resetCorners);
    skinRowLayout->addWidget(cornerBox);
    for (int i = 0; i < 4; ++i) {
        QToolButton *b = cornerButtons.at(i);
        connect(b, &QToolButton::clicked, this, [this, i, b]() {
            QList<QColor> colors = Appearance::ff7WindowColors();
            const QColor c = QColorDialog::getColor(colors.value(i), this, b->toolTip());
            if (!c.isValid()) return;
            colors[i] = c;
            Appearance::setFf7WindowColors(colors);
            Appearance::save();
            Appearance::applyStyle();
            Appearance::forceColorRefresh();
            b->setStyleSheet(QStringLiteral(
                "QToolButton { background:%1; border:1px solid #C8C8D4; border-radius:3px; }").arg(c.name()));
            emit appearanceChanged();
        });
    }
    connect(resetCorners, &QToolButton::clicked, this, [this, cornerButtons]() {
        Appearance::setFf7WindowColors(Appearance::defaultFf7WindowColors());
        Appearance::save();
        Appearance::applyStyle();
        Appearance::forceColorRefresh();
        const QList<QColor> colors = Appearance::ff7WindowColors();
        for (int i = 0; i < 4; ++i)
            cornerButtons.at(i)->setStyleSheet(QStringLiteral(
                "QToolButton { background:%1; border:1px solid #C8C8D4; border-radius:3px; }").arg(colors.at(i).name()));
        emit appearanceChanged();
    });
    paintCorners();
    cornerBox->setVisible(Appearance::applicationTheme() == Appearance::ThemeFFClassic);
    connect(_themeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), cornerBox, [this, cornerBox](int index) {
        cornerBox->setVisible(_themeCombo->itemData(index).toInt() == int(Appearance::ThemeFFClassic));
    });
    styleLayout->addWidget(skinRow, 0, 1);

    styleLayout->addWidget(new QLabel(tr("Color Preset")), 1, 0);
    QComboBox *presetCombo = new QComboBox(this);
    presetCombo->addItems({tr("Default"), tr("Pastel"), tr("Vibrant"), tr("Accessible"),
                           tr("FL Studio Classic"), tr("Ableton Live Muted"), tr("Logic Pro Distinct")});
    presetCombo->setCurrentIndex(static_cast<int>(Appearance::colorPreset()));
    connect(presetCombo, SIGNAL(currentIndexChanged(int)), this, SLOT(colorPresetChanged(int)));
    styleLayout->addWidget(presetCombo, 1, 1);

    styleLayout->addWidget(new QLabel(tr("Strip Style")), 2, 0);
    QComboBox *strip = new QComboBox(this);
    strip->addItems({tr("Highlight by Octaves"), tr("Highlight by Scale"), tr("Highlight by Alternating"), tr("Rainbow Octaves"), tr("Rainbow Octaves Scale"), tr("Rainbow Octaves Alternating")});
    strip->setCurrentIndex(Appearance::strip());
    connect(strip, SIGNAL(currentIndexChanged(int)), this, SLOT(stripStyleChanged(int)));
    styleLayout->addWidget(strip, 2, 1);

    styleLayout->addWidget(new QLabel(tr("Smooth Playback Scrolling")), 3, 0);
    QHBoxLayout *scrollRowLayout = new QHBoxLayout();
    scrollRowLayout->setContentsMargins(0, 0, 0, 0);
    scrollRowLayout->setSpacing(6);
    
    _smoothScrollCheckBox = new QCheckBox(this);
    _smoothScrollCheckBox->setChecked(Appearance::smoothPlaybackScrolling());
    connect(_smoothScrollCheckBox, SIGNAL(toggled(bool)), this, SLOT(smoothPlaybackScrollingChanged(bool)));
    scrollRowLayout->addWidget(_smoothScrollCheckBox);
    
    scrollRowLayout->setSpacing(20); // Add some spacing between the two items instead of a stretch
    
    QLabel *accentLabel = new QLabel(tr("Accent Key Highlight"), this);
    accentLabel->setContentsMargins(15, 0, 0, 0); // Add some padding before the text
    scrollRowLayout->addWidget(accentLabel);
    
    _accentKeyHighlightCheckBox = new QCheckBox(this);
    _accentKeyHighlightCheckBox->setChecked(Appearance::accentKeyHighlight());
    connect(_accentKeyHighlightCheckBox, SIGNAL(toggled(bool)), this, SLOT(accentKeyHighlightChanged(bool)));
    scrollRowLayout->addWidget(_accentKeyHighlightCheckBox);
    
    styleLayout->addLayout(scrollRowLayout, 3, 1);

    styleLayout->addWidget(new QLabel(tr("App Icon")), 4, 0);
    QComboBox *appIconCombo = new QComboBox(this);
    appIconCombo->setIconSize(QSize(20, 20));
    for (const QString &id : Appearance::appIconIds()) {
        appIconCombo->addItem(QIcon(QStringLiteral(":/run_environment/graphics/appicons/%1.png").arg(id)),
                              Appearance::appIconName(id), id);
    }
    appIconCombo->setCurrentIndex((std::max)(0, appIconCombo->findData(Appearance::appIconId())));
    connect(appIconCombo, &QComboBox::currentIndexChanged, this, [appIconCombo](int index) {
        Appearance::setAppIconId(appIconCombo->itemData(index).toString());
    });
    styleLayout->addWidget(appIconCombo, 4, 1);
    
    bottomGrid->addWidget(styleGroup, 0, 0);

    // Right Column: Matrix & Marker Settings
    QGroupBox *markerGroup = new QGroupBox(tr("Matrix / Markers"), this);
    QGridLayout *markerLayout = new QGridLayout(markerGroup);
    markerLayout->setSpacing(6);
    markerLayout->setVerticalSpacing(10);
    markerLayout->setContentsMargins(8, 12, 8, 12);
    
    markerLayout->addWidget(new QLabel(tr("Show C3/C6 Range Lines")), 0, 0);
    QCheckBox *rangeLines = new QCheckBox(this);
    rangeLines->setChecked(Appearance::showRangeLines());
    connect(rangeLines, SIGNAL(toggled(bool)), this, SLOT(rangeLinesChanged(bool)));
    markerLayout->addWidget(rangeLines, 0, 1);

    markerLayout->addWidget(new QLabel(tr("Show Marker Guide Lines")), 1, 0);
    QCheckBox *markerLines = new QCheckBox(this);
    markerLines->setChecked(Appearance::showMarkerGuideLines());
    connect(markerLines, SIGNAL(toggled(bool)), this, SLOT(markerGuideLinesChanged(bool)));
    markerLayout->addWidget(markerLines, 1, 1);

    markerLayout->addWidget(new QLabel(tr("Markers: Program Changes")), 2, 0);
    QCheckBox *pcMarkers = new QCheckBox(this);
    pcMarkers->setChecked(Appearance::showProgramChangeMarkers());
    connect(pcMarkers, SIGNAL(toggled(bool)), this, SLOT(programChangeMarkersChanged(bool)));
    markerLayout->addWidget(pcMarkers, 2, 1);

    markerLayout->addWidget(new QLabel(tr("Markers: Control Changes")), 3, 0);
    QCheckBox *ccMarkers = new QCheckBox(this);
    ccMarkers->setChecked(Appearance::showControlChangeMarkers());
    connect(ccMarkers, SIGNAL(toggled(bool)), this, SLOT(controlChangeMarkersChanged(bool)));
    markerLayout->addWidget(ccMarkers, 3, 1);

    markerLayout->addWidget(new QLabel(tr("Markers: Text Events")), 4, 0);
    QCheckBox *txtMarkers = new QCheckBox(this);
    txtMarkers->setChecked(Appearance::showTextEventMarkers());
    connect(txtMarkers, SIGNAL(toggled(bool)), this, SLOT(textEventMarkersChanged(bool)));
    markerLayout->addWidget(txtMarkers, 4, 1);
    
    bottomGrid->addWidget(markerGroup, 0, 1);
    
    // Distribute space evenly between the two groups
    bottomGrid->setColumnStretch(0, 1);
    bottomGrid->setColumnStretch(1, 1);

    
    // Push everything structurally up
    layout->setRowStretch(6, 1);
}

void AppearanceSettingsWidget::channelColorChanged(int channel, QColor c) {
    Appearance::setChannelColor(channel, c);
    Appearance::save();
    emit appearanceChanged();
}

void AppearanceSettingsWidget::trackColorChanged(int track, QColor c) {
    Appearance::setTrackColor(track, c);
    Appearance::save();
    emit appearanceChanged();
}

void AppearanceSettingsWidget::resetColors() {
    Appearance::reset();
    Appearance::save();
    refreshColors();
    emit appearanceChanged();
}

void AppearanceSettingsWidget::refreshColors() {
    // Refresh all color widgets to show current colors
    foreach(NamedColorWidgetItem* item, *_trackItems) {
        QColor *trackColor = Appearance::trackColor(item->number());
        if (trackColor) {
            item->colorChanged(*trackColor);
        }
    }
    foreach(NamedColorWidgetItem* item, *_channelItems) {
        QColor *channelColor = Appearance::channelColor(item->number());
        if (channelColor) {
            item->colorChanged(*channelColor);
        }
    }
    update();
}

void AppearanceSettingsWidget::colorPresetChanged(int index) {
    Appearance::setColorPreset(static_cast<Appearance::ColorPreset>(index));
    Appearance::save();
    resetColors();
}


void AppearanceSettingsWidget::stripStyleChanged(int strip) {
    Appearance::setStrip(static_cast<Appearance::stripStyle>(strip));
    Appearance::save();
    emit appearanceChanged();
    update();
}

void AppearanceSettingsWidget::loadSettings() {
    if (_smoothScrollCheckBox) {
        _smoothScrollCheckBox->blockSignals(true);
        _smoothScrollCheckBox->setChecked(Appearance::smoothPlaybackScrolling());
        _smoothScrollCheckBox->blockSignals(false);
    }
    if (_accentKeyHighlightCheckBox) {
        _accentKeyHighlightCheckBox->blockSignals(true);
        _accentKeyHighlightCheckBox->setChecked(Appearance::accentKeyHighlight());
        _accentKeyHighlightCheckBox->blockSignals(false);
    }
}

void AppearanceSettingsWidget::rangeLinesChanged(bool enabled) {
    Appearance::setShowRangeLines(enabled);
    Appearance::save();
    emit appearanceChanged();
    update();
}

void AppearanceSettingsWidget::programChangeMarkersChanged(bool enabled) {
    Appearance::setShowProgramChangeMarkers(enabled);
    Appearance::save();
    emit appearanceChanged();
    update();
}

void AppearanceSettingsWidget::controlChangeMarkersChanged(bool enabled) {
    Appearance::setShowControlChangeMarkers(enabled);
    Appearance::save();
    emit appearanceChanged();
    update();
}

void AppearanceSettingsWidget::textEventMarkersChanged(bool enabled) {
    Appearance::setShowTextEventMarkers(enabled);
    Appearance::save();
    emit appearanceChanged();
    update();
}

void AppearanceSettingsWidget::markerGuideLinesChanged(bool enabled) {
    Appearance::setShowMarkerGuideLines(enabled);
    Appearance::save();
    emit appearanceChanged();
    update();
}

void AppearanceSettingsWidget::smoothPlaybackScrollingChanged(bool enabled) {
    Appearance::setSmoothPlaybackScrolling(enabled);
    Appearance::save();
    emit smoothScrollChanged(enabled);
    emit appearanceChanged();
    update();
}

void AppearanceSettingsWidget::accentKeyHighlightChanged(bool enabled) {
    Appearance::setAccentKeyHighlight(enabled);
    Appearance::save();
    emit appearanceChanged();
    update();
}

void AppearanceSettingsWidget::themeChanged(int index) {
    if (!_themeCombo) return;
    Appearance::setApplicationTheme(static_cast<Appearance::ApplicationTheme>(_themeCombo->itemData(index).toInt()));
    Appearance::save();
    
    // Apply style sets palette and resets theme override
    Appearance::applyStyle();
    
    // Force immediate color refresh for all widgets
    // forceColorRefresh() calls refreshColors() internally
    Appearance::forceColorRefresh();
    refreshColors(); // Refresh this widget's color swatches immediately
    
    emit appearanceChanged();
    update();
}

NamedColorWidgetItem::NamedColorWidgetItem(int number, QString name, QColor color, QWidget *parent) : QWidget(parent) {
    this->_number = number;
    this->color = color;

    setContentsMargins(0, 0, 0, 0);
    QGridLayout *layout = new QGridLayout(this);
    setLayout(layout);
    layout->setVerticalSpacing(1);

    colored = new ColoredWidget(color, this);
    colored->setFixedSize(ROW_HEIGHT - 15, ROW_HEIGHT - 15);
    layout->addWidget(colored, 0, 0, 1, 1);

    QLabel *text = new QLabel(name, this);
    text->setFixedHeight(18);
    layout->addWidget(text, 0, 1, 1, 1);
    setContentsMargins(5, 1, 5, 0);
    setFixedHeight(ROW_HEIGHT);
}

void NamedColorWidgetItem::mousePressEvent(QMouseEvent *event) {
    QColor newColor = QColorDialog::getColor(color, this);
    // Only apply the color if user didn't cancel (valid color returned)
    if (newColor.isValid()) {
        // Emit signal with raw color (Appearance::setChannelColor will apply opacity)
        emit colorChanged(_number, newColor);

        // But display the color with current opacity applied
        QColor displayColor = newColor;
        displayColor.setAlpha(Appearance::opacity() * 255 / 100);
        colored->setColor(displayColor);
        colored->update();
    }
    // If user canceled, do nothing - keep the original color
}

void NamedColorWidgetItem::colorChanged(QColor color) {
    // This slot is called when refreshing colors from the appearance system
    // The color already has opacity applied, so display it as-is
    colored->setColor(color);
    update();
    // Don't emit signal here - this is for display updates only
}

int NamedColorWidgetItem::number() {
    return _number;
}
