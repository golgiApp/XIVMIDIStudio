#include "ThemePalettes.h"

#include <QDir>
#include <QFile>
#include <QFontDatabase>
#include <QPainter>
#include <QPainterPath>
#include <QRegularExpression>

#include <algorithm>
#include <cmath>

namespace ThemePalettes {

QPalette getSakuraPalette() {
    QPalette palette;
    palette.setColor(QPalette::Window, QColor(255, 240, 245)); // LavenderBlush
    palette.setColor(QPalette::WindowText, QColor(90, 40, 60));
    palette.setColor(QPalette::Base, QColor(255, 250, 250)); // Snow
    palette.setColor(QPalette::AlternateBase, QColor(255, 230, 240));
    palette.setColor(QPalette::ToolTipBase, QColor(255, 240, 245));
    palette.setColor(QPalette::ToolTipText, QColor(90, 40, 60));
    palette.setColor(QPalette::Text, QColor(60, 20, 40));
    palette.setColor(QPalette::Button, QColor(255, 220, 230));
    palette.setColor(QPalette::ButtonText, QColor(60, 20, 40));
    palette.setColor(QPalette::BrightText, QColor(150, 0, 50));
    palette.setColor(QPalette::Link, QColor(255, 105, 180)); // HotPink
    palette.setColor(QPalette::Highlight, QColor(255, 160, 180)); // Pink
    palette.setColor(QPalette::HighlightedText, QColor(60, 20, 40));
    palette.setColor(QPalette::PlaceholderText, QColor(120, 80, 100));
    palette.setColor(QPalette::Accent, QColor(255, 192, 203)); // Soft Pink for Windows 11 sliders/buttons
    return palette;
}

QString getSakuraStyleSheet() {
    return "QToolBar::separator { background-color: rgba(255, 182, 193, 150); width: 1px; height: 1px; margin: 2px; }";
}

QPalette getAmoledPalette() {
    QPalette palette;
    palette.setColor(QPalette::Window, QColor(0, 0, 0));
    palette.setColor(QPalette::WindowText, QColor(169, 183, 198)); // #a9b7c6
    palette.setColor(QPalette::Base, QColor(0, 0, 0));
    palette.setColor(QPalette::AlternateBase, QColor(20, 20, 20));
    palette.setColor(QPalette::ToolTipBase, QColor(0, 0, 0));
    palette.setColor(QPalette::ToolTipText, QColor(230, 126, 34)); // #e67e22
    palette.setColor(QPalette::Text, QColor(169, 183, 198));
    palette.setColor(QPalette::Button, QColor(15, 15, 15));
    palette.setColor(QPalette::ButtonText, QColor(169, 183, 198));
    palette.setColor(QPalette::BrightText, Qt::red);
    palette.setColor(QPalette::Link, QColor(230, 126, 34)); // #e67e22
    palette.setColor(QPalette::Highlight, QColor(230, 126, 34)); // #e67e22
    palette.setColor(QPalette::HighlightedText, Qt::white);
    palette.setColor(QPalette::Accent, QColor(230, 126, 34)); 
    return palette;
}

QString getAmoledStyleSheet() {
    return "QToolBar::separator { background-color: rgba(230, 126, 34, 150); width: 1px; height: 1px; margin: 2px; }";
}

QPalette getMaterialDarkPalette() {
    QPalette palette;
    palette.setColor(QPalette::Window, QColor(30, 29, 35)); // #1e1d23
    palette.setColor(QPalette::WindowText, QColor(235, 241, 249)); // #a9b7c6
    palette.setColor(QPalette::Base, QColor(38, 46, 57));
    palette.setColor(QPalette::AlternateBase, QColor(46, 55, 67));
    palette.setColor(QPalette::ToolTipBase, QColor(50, 50, 50));
    palette.setColor(QPalette::ToolTipText, QColor(230, 230, 230));
    palette.setColor(QPalette::Text, QColor(235, 241, 249));
    palette.setColor(QPalette::Button, QColor(38, 46, 57));
    palette.setColor(QPalette::ButtonText, QColor(235, 241, 249));
    palette.setColor(QPalette::BrightText, Qt::red);
    palette.setColor(QPalette::Link, QColor(4, 185, 127)); // #04b97f
    palette.setColor(QPalette::Highlight, QColor(4, 185, 127));
    palette.setColor(QPalette::HighlightedText, Qt::white);
    palette.setColor(QPalette::Accent, QColor(4, 185, 127));
    palette.setColor(QPalette::Disabled, QPalette::WindowText, QColor(124, 137, 154));
    palette.setColor(QPalette::Disabled, QPalette::Text, QColor(124, 137, 154));
    palette.setColor(QPalette::Disabled, QPalette::ButtonText, QColor(124, 137, 154));
    return palette;
}

QString getMaterialDarkStyleSheet() {
    // Consistent Qt widget colors on Windows: a dark palette alone can result
    // in native light popup menus with nearly white (apparently disabled) text.
    // Keep the actual :disabled style distinct from normal enabled actions.
    return QStringLiteral(R"QSS(
        QMenuBar { background-color:#202630; color:#EDF2FA; border-bottom:1px solid #3B4654; }
        QMenuBar::item { background:transparent; color:#EDF2FA; padding:5px 10px; }
        QMenuBar::item:selected, QMenuBar::item:pressed {
            background-color:#39485A; color:#FFFFFF; border-radius:4px;
        }
        QMenu { background-color:#232B36; color:#E8EEF8; border:1px solid #536175;
                padding:5px; }
        QMenu::item { color:#E8EEF8; background:transparent; min-height:22px;
                      padding:4px 30px 4px 25px; margin:1px 3px; }
        QMenu::item:selected { color:#FFFFFF; background:#34659B; border-radius:4px; }
        QMenu::item:disabled { color:#7B8799; }
        QMenu::item:disabled:selected { color:#8995A7; background:#2D3745; }
        QMenu::separator { height:1px; background:#475568; margin:5px 9px; }
        QMenu::icon { padding-left:5px; }
        /* Match the message-box background and text contrast. */
        QMessageBox { background-color:#232B36; color:#EDF2FA; }
        QMessageBox QLabel { color:#EDF2FA; background-color:transparent; }
        QMessageBox QPushButton { color:#FFFFFF; }
        QToolBar { background-color:#242B35; color:#E8EEF8;
                   border:0; spacing:4px; }
        QToolBar::separator { background-color:#475567; width:1px;
                              margin:4px 5px; }
        QToolButton { color:#EDF2FA; }
        QToolButton:hover { background-color:#3E5066; }
        QToolButton:checked { color:#FFFFFF; background-color:#275D93; }
        QToolButton:disabled { color:#7F8A99; }
        QPushButton { color:#EDF2FA; background-color:#354353;
                      border:1px solid #65768A; border-radius:5px;
                      padding:4px 9px; min-height:22px; }
        QPushButton:hover { background-color:#46617C; border-color:#8BA6C5; }
        QPushButton:pressed { background-color:#285C8E; }
        QPushButton:disabled { color:#8290A2; background-color:#2B3440;
                               border-color:#465465; }
        QComboBox { color:#EDF2FA; background-color:#334151;
                    border:1px solid #60728A; border-radius:4px;
                    padding:4px 8px; }
        QComboBox:disabled { color:#8490A0; background-color:#29333F; }
        QToolTip { color:#F5F7FB; background-color:#303D4E;
                   border:1px solid #68798E; padding:5px; }
    )QSS");
}

QPalette getNordPalette() {
    QPalette palette;
    palette.setColor(QPalette::Window, QColor(46, 52, 64)); // nord0
    palette.setColor(QPalette::WindowText, QColor(216, 222, 233)); // nord4
    palette.setColor(QPalette::Base, QColor(59, 66, 82)); // nord1
    palette.setColor(QPalette::AlternateBase, QColor(67, 76, 94)); // nord2
    palette.setColor(QPalette::ToolTipBase, QColor(76, 86, 106)); // nord3
    palette.setColor(QPalette::ToolTipText, QColor(229, 233, 240)); // nord5
    palette.setColor(QPalette::Text, QColor(216, 222, 233)); // nord4
    palette.setColor(QPalette::Button, QColor(67, 76, 94)); // nord2
    palette.setColor(QPalette::ButtonText, QColor(216, 222, 233)); // nord4
    palette.setColor(QPalette::BrightText, QColor(191, 97, 106)); // nord11 (red)
    palette.setColor(QPalette::Link, QColor(136, 192, 208)); // nord8
    palette.setColor(QPalette::Highlight, QColor(129, 161, 193)); // nord9
    palette.setColor(QPalette::HighlightedText, QColor(46, 52, 64)); // nord0
    palette.setColor(QPalette::Accent, QColor(129, 161, 193));
    return palette;
}

QString getNordStyleSheet() {
    return "QToolBar::separator { background-color: rgba(76, 86, 106, 150); width: 1px; height: 1px; margin: 2px; }";
}

QPalette getAiryPalette() {
    QPalette palette;
    palette.setColor(QPalette::Window, QColor(250, 252, 255)); // Very light, slightly cool white
    palette.setColor(QPalette::WindowText, QColor(60, 70, 80)); // Soft dark blue-gray text
    palette.setColor(QPalette::Base, QColor(255, 255, 255)); // Pure white
    palette.setColor(QPalette::AlternateBase, QColor(245, 248, 252)); // Airy light blue-gray
    palette.setColor(QPalette::ToolTipBase, QColor(255, 255, 255));
    palette.setColor(QPalette::ToolTipText, QColor(60, 70, 80));
    palette.setColor(QPalette::Text, QColor(40, 50, 60));
    palette.setColor(QPalette::Button, QColor(240, 246, 252)); // Airy light blue button
    palette.setColor(QPalette::ButtonText, QColor(50, 60, 70));
    palette.setColor(QPalette::BrightText, QColor(255, 100, 100));
    palette.setColor(QPalette::Link, QColor(100, 160, 255));
    palette.setColor(QPalette::Highlight, QColor(210, 230, 255)); // Airy blue highlight
    palette.setColor(QPalette::HighlightedText, QColor(30, 40, 50));
    palette.setColor(QPalette::Accent, QColor(150, 200, 255));
    return palette;
}

QString getAiryStyleSheet() {
    return "QToolBar::separator { background-color: rgba(200, 210, 220, 150); width: 1px; height: 1px; margin: 2px; }";
}

QPalette getLogicPalette() {
    // Colours sampled from Logic Pro X's graphite UI: charcoal chrome, lighter
    // track-header panels, near-black timeline, and the signature blue accent.
    QPalette palette;
    palette.setColor(QPalette::Window, QColor(46, 46, 48));
    palette.setColor(QPalette::WindowText, QColor(214, 214, 216));
    palette.setColor(QPalette::Base, QColor(30, 30, 32));
    palette.setColor(QPalette::AlternateBase, QColor(38, 38, 40));
    palette.setColor(QPalette::ToolTipBase, QColor(28, 28, 30));
    palette.setColor(QPalette::ToolTipText, QColor(212, 212, 215));
    palette.setColor(QPalette::Text, QColor(212, 212, 215));
    palette.setColor(QPalette::Button, QColor(74, 74, 77));
    palette.setColor(QPalette::ButtonText, QColor(212, 212, 215));
    palette.setColor(QPalette::BrightText, QColor(255, 92, 82));
    palette.setColor(QPalette::Link, QColor(92, 156, 238));
    palette.setColor(QPalette::Highlight, QColor(61, 130, 222));
    palette.setColor(QPalette::HighlightedText, Qt::white);
    palette.setColor(QPalette::PlaceholderText, QColor(128, 128, 132));
    palette.setColor(QPalette::Accent, QColor(61, 130, 222));
    palette.setColor(QPalette::Disabled, QPalette::WindowText, QColor(140, 140, 145));
    palette.setColor(QPalette::Disabled, QPalette::Text, QColor(140, 140, 145));
    palette.setColor(QPalette::Disabled, QPalette::ButtonText, QColor(140, 140, 145));
    return palette;
}

// Windows 11 style drop-down chevron in the given colour (cached as a temp PNG).
static QString chevronPath(const QColor &color) {
    const QString path = QDir::tempPath() + QStringLiteral("/xms-chevron-%1.png").arg(color.name().mid(1));
    if (!QFile::exists(path)) {
        QImage img(20, 12, QImage::Format_ARGB32_Premultiplied);
        img.fill(Qt::transparent);
        QPainter p(&img);
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(QPen(color, 2.2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.drawPolyline(QPolygonF{QPointF(3, 3), QPointF(10, 9), QPointF(17, 3)});
        p.end();
        img.save(path);
    }
    return QDir::fromNativeSeparators(path);
}

static QString logicStyleSheetTemplate();

QString getLogicStyleSheet() {
    return logicStyleSheetTemplate().replace(QLatin1String("XMS_CHEVRON"), chevronPath(QColor(212, 212, 215)));
}

static QString logicStyleSheetTemplate() {
    return QStringLiteral(R"QSS(
        QMainWindow, QDialog { background-color:#2e2e30; }
        QMenuBar { background-color:#2a2a2c; color:#CFCFD2; border-bottom:1px solid #161617; }
        QMenuBar::item { background:transparent; color:#CFCFD2; padding:5px 10px; }
        QMenuBar::item:selected, QMenuBar::item:pressed {
            background-color:#3D82DE; color:#FFFFFF; border-radius:3px;
        }
        QMenu { background-color:#2a2a2c; color:#D4D4D7; border:1px solid #121213; padding:4px; }
        QMenu::item { color:#D4D4D7; background:transparent; min-height:20px;
                      padding:3px 28px 3px 24px; margin:1px 2px; }
        QMenu::item:selected { color:#FFFFFF; background:#3D82DE; border-radius:3px; }
        QMenu::item:disabled { color:#8C8C91; }
        QMenu::item:disabled:selected { color:#9A9A9F; background:#38383b; }
        QMenu::separator { height:1px; background:#404043; margin:4px 8px; }
        QMenu::icon { padding-left:5px; }
        QMessageBox { background-color:#2e2e30; color:#D4D4D7; }
        QMessageBox QLabel { color:#D4D4D7; background-color:transparent; }
        QToolBar { background-color:#3a3a3d; color:#CFCFD2; border:0;
                   border-bottom:1px solid #161617; spacing:3px; padding:2px; }
        QToolBar::separator { background-color:#1c1c1e; width:1px; margin:4px 5px; }
        QToolButton { color:#D4D4D7; border:1px solid transparent; border-radius:4px; padding:2px; }
        QToolButton:hover { background-color:#525255; border-color:#68686c; }
        QToolButton:pressed { background-color:#2a2a2c; }
        QToolButton:checked { color:#FFFFFF; background-color:#3D82DE; border-color:#2a64b4; }
        QToolButton:disabled { color:#8C8C91; }
        QPushButton { color:#D4D4D7; border:1px solid #1a1a1c; border-radius:4px;
                      padding:3px 10px; min-height:20px;
                      background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #666669,stop:1 #4a4a4d); }
        QPushButton:hover { background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #747478,stop:1 #56565a); }
        QPushButton:pressed, QPushButton:checked {
            background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #2f6fc8,stop:1 #3D82DE); color:#FFFFFF; }
        QPushButton:default { border-color:#3D82DE; }
        QPushButton:disabled { color:#8C8C91; background-color:#3a3a3d; border-color:#2a2a2c; }
        QLineEdit {
            color:#D4D4D7; background-color:#1e1e20; border:1px solid #121213;
            border-radius:3px; padding:2px 6px; selection-background-color:#3D82DE; selection-color:#FFFFFF; }
        QAbstractSpinBox {
            color:#D4D4D7; background-color:#1e1e20;
            selection-background-color:#3D82DE; selection-color:#FFFFFF; }
        QComboBox { color:#D4D4D7; selection-background-color:#3D82DE; selection-color:#FFFFFF;
            border:1px solid #4a4a4e; border-bottom-color:#5e5e62; border-radius:4px;
            padding:1px 18px 1px 7px; min-height:20px; }
        QComboBox:hover { border-color:#5a5a5e; }
        QComboBox:on, QComboBox:focus { border-bottom:1px solid #3D82DE; }
        QComboBox:!editable { background-color:#3a3a3d; }
        QComboBox:!editable:hover { background-color:#424245; }
        QComboBox:editable { background-color:#1e1e20; }
        QComboBox::drop-down { subcontrol-origin:padding; subcontrol-position:center right;
            width:18px; border:0; background:transparent; }
        QComboBox::down-arrow { image:url(XMS_CHEVRON); width:10px; height:6px; }
        QComboBox::down-arrow:on { top:1px; }
        QComboBox QAbstractItemView { background-color:#2a2a2c; color:#D4D4D7; outline:0; padding:4px;
            selection-background-color:#3D82DE; selection-color:#FFFFFF; border:1px solid #121213; border-radius:6px; }
        QComboBox QAbstractItemView::item { min-height:24px; padding:0 6px; border-radius:4px; }
        QComboBox:disabled, QAbstractSpinBox:disabled, QLineEdit:disabled {
            color:#8C8C91; background-color:#343437; }
        QGroupBox { border:1px solid #444447; border-radius:4px; margin-top:10px; }
        QGroupBox::title { subcontrol-origin:margin; left:8px; padding:0 4px; color:#B4B4B8; }
        QTabWidget::pane { border:1px solid #444447; }
        QTabBar::tab { background:#3a3a3d; color:#C4C4C8; padding:4px 12px; border:1px solid #1c1c1e; }
        QTabBar::tab:selected { background:#4e4e52; color:#FFFFFF; }
        QHeaderView::section { background:#3a3a3d; color:#C4C4C8; border:0; border-right:1px solid #1c1c1e; padding:3px 6px; }
        QScrollBar:vertical { background:#262628; width:12px; margin:0; }
        QScrollBar:horizontal { background:#262628; height:12px; margin:0; }
        QScrollBar::handle { background:#5a5a5e; border-radius:5px; min-height:24px; min-width:24px; }
        QScrollBar::handle:hover { background:#707074; }
        QScrollBar::add-line, QScrollBar::sub-line { width:0; height:0; }
        QToolTip { color:#D4D4D7; background-color:#1c1c1e; border:1px solid #505054; padding:4px; }
        QStatusBar { background-color:#2a2a2c; color:#B4B4B8; }
    )QSS");
}

QString getLogicWidgetStyleSheet(const QString &objectName) {
    // Shared Logic button look: graphite gradient, dark hairline, Logic-blue when on.
    static const QString buttons = QStringLiteral(
        "QToolButton { color:#E8E8EA; border:1px solid #1E1E20; border-radius:5px;"
        " background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #626266,stop:1 #4C4C50); }"
        "QToolButton:hover:enabled { background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #707075,stop:1 #58585D); }"
        "QToolButton:pressed { background:#303033; }"
        "QToolButton:checked { color:#FFFFFF; border-color:#24579E;"
        " background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #5498F6,stop:1 #3B7DDD); }"
        "QToolButton:disabled { color:#808084; background:#3E3E41; border-color:#2A2A2C; }");
    if (objectName == QLatin1String("xivControlBar")) {
        return QStringLiteral(
            "QWidget#xivControlBar { border-bottom:1px solid #121213;"
            " background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #4A4A4D,stop:1 #39393C); }")
            + QString(buttons).replace(QLatin1String("QToolButton"), QLatin1String("QWidget#xivControlBar QToolButton"))
            + QStringLiteral(
            "QWidget#xivControlBar QToolButton[xivTransport=\"true\"] { border-radius:6px; }"
            "QWidget#xivControlBar QToolButton#xivPlay[playing=\"true\"] { border-color:#1C6B32;"
            " background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #4CC56A,stop:1 #2E9E4C); }"
            "QWidget#xivControlBar QToolButton#xivRecord[recording=\"true\"] { border-color:#8A221E;"
            " background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #EE5A52,stop:1 #C9372F); }"
            "QWidget#xivLcd { border:1px solid #0E0E0F; border-radius:7px;"
            " background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #1A1C20,stop:1 #25282D); }"
            "QWidget#xivControlBar QToolButton[xivLcdButton=\"true\"] { background:transparent; border:0; }"
            "QWidget#xivControlBar QToolButton[xivLcdButton=\"true\"]:hover:enabled { background:#30343B; }"
            "QWidget#xivControlBar QLabel[xivReadout=\"true\"] { color:#F4F6F9; font-size:17px; font-weight:600; }"
            "QWidget#xivControlBar QLabel[xivCaption=\"true\"] { color:#8D9198; }"
            "QWidget#xivControlBar QFrame[xivDivider=\"true\"] { background:#3A3D43; }"
            // Master volume: Logic's green-filled level strip with a graphite fader cap.
            "QSlider#xivMasterVolume { min-height:22px; }"
            "QSlider#xivMasterVolume::groove:horizontal { height:8px; border-radius:4px;"
            " background:#1B1B1D; border:1px solid #101011; }"
            "QSlider#xivMasterVolume::sub-page:horizontal { border-radius:4px; border:1px solid #1D5E2A;"
            " background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #7BE07F,stop:1 #34A84A); }"
            "QSlider#xivMasterVolume::add-page:horizontal { border-radius:4px; background:#1B1B1D; }"
            "QSlider#xivMasterVolume::handle:horizontal { width:10px; margin:-6px 0; border-radius:3px;"
            " border:1px solid #1E1E20;"
            " background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #E4E4E6,stop:1 #A8A8AC); }"
            // Zoom sliders: the same strip, filled in Logic blue instead of level green.
            "QSlider#xivVerticalZoom, QSlider#xivHorizontalZoom { min-height:22px; }"
            "QSlider#xivVerticalZoom::groove:horizontal, QSlider#xivHorizontalZoom::groove:horizontal {"
            " height:6px; border-radius:3px; background:#1B1B1D; border:1px solid #101011; }"
            "QSlider#xivVerticalZoom::sub-page:horizontal, QSlider#xivHorizontalZoom::sub-page:horizontal {"
            " border-radius:3px; background:#3D82DE; border:1px solid #24579E; }"
            "QSlider#xivVerticalZoom::add-page:horizontal, QSlider#xivHorizontalZoom::add-page:horizontal {"
            " border-radius:3px; background:#1B1B1D; }"
            "QSlider#xivVerticalZoom::handle:horizontal, QSlider#xivHorizontalZoom::handle:horizontal {"
            " width:10px; margin:-6px 0; border-radius:3px; border:1px solid #1E1E20;"
            " background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #E4E4E6,stop:1 #A8A8AC); }");
    }
    if (objectName == QLatin1String("ffxivPianoHeader")) {
        return QStringLiteral(
            "QWidget#ffxivPianoHeader { background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #444447,stop:1 #39393C);"
            " border-top:1px solid #121213; border-bottom:1px solid #121213; }")
            + QString(buttons).replace(QLatin1String("QToolButton"), QLatin1String("QWidget#ffxivPianoHeader QToolButton"));
    }
    if (objectName == QLatin1String("xivInspector")) {
        return QStringLiteral(
            "QWidget#xivInspector { background:#323235; }"
            "QWidget#xivInspector QGroupBox { color:#D0D0D3; border:1px solid #47474A;"
            " border-radius:5px; background:#3A3A3D; }"
            "QWidget#xivInspector QGroupBox::title { color:#D0D0D3; }")
            + QString(buttons).replace(QLatin1String("QToolButton"), QLatin1String("QWidget#xivInspector QToolButton"));
    }
    if (objectName == QLatin1String("ffxivVelocityArea")) {
        return QStringLiteral("QWidget#ffxivVelocityArea { background:#2F2F32; border-top:1px solid #121213; }")
            + QString(buttons);
    }
    return QString();
}

// === Skins built on the Logic skin ===

QString mapStyleSheetColors(const QString &styleSheet,
                            const std::function<QColor(const QColor &)> &map) {
    if (styleSheet.isEmpty()) return styleSheet;
    static const QRegularExpression colorRe(
        QStringLiteral("#([0-9A-Fa-f]{6})(?![0-9A-Za-z_])|rgba?\\(\\s*(\\d+)\\s*,\\s*(\\d+)\\s*,\\s*(\\d+)\\s*(?:,\\s*([0-9.]+)\\s*)?\\)"));
    QString out;
    out.reserve(styleSheet.size());
    qsizetype last = 0;
    auto it = colorRe.globalMatch(styleSheet);
    while (it.hasNext()) {
        const QRegularExpressionMatch m = it.next();
        out += QStringView(styleSheet).mid(last, m.capturedStart() - last);
        if (m.capturedLength(1) > 0) {
            out += map(QColor(QLatin1Char('#') + m.captured(1))).name(QColor::HexRgb).toUpper();
        } else {
            const QColor mapped = map(QColor(m.captured(2).toInt(), m.captured(3).toInt(), m.captured(4).toInt()));
            if (m.capturedLength(5) > 0) {
                out += QStringLiteral("rgba(%1, %2, %3, %4)").arg(mapped.red()).arg(mapped.green())
                           .arg(mapped.blue()).arg(m.captured(5));
            } else {
                out += QStringLiteral("rgb(%1, %2, %3)").arg(mapped.red()).arg(mapped.green()).arg(mapped.blue());
            }
        }
        last = m.capturedEnd();
    }
    out += QStringView(styleSheet).mid(last);
    return out;
}

static float curveAt(const std::vector<std::pair<float, float>> &curve, float l) {
    if (curve.empty()) return l;
    if (l <= curve.front().first) return curve.front().second;
    for (size_t i = 1; i < curve.size(); ++i) {
        if (l <= curve[i].first) {
            const auto &a = curve[i - 1];
            const auto &b = curve[i];
            const float t = (l - a.first) / (std::max)(1e-6f, b.first - a.first);
            return a.second + t * (b.second - a.second);
        }
    }
    return curve.back().second;
}

static QColor recolorBase(const QColor &color, const SkinSpec &spec);

QColor recolor(const QColor &color, const SkinSpec &spec) {
    const QColor out = recolorBase(color, spec);
    return spec.post && out.isValid() ? spec.post(out) : out;
}

static QColor recolorBase(const QColor &color, const SkinSpec &spec) {
    if (!color.isValid()) return color;
    float h, s, l, a;
    color.getHslF(&h, &s, &l, &a);
    const float hueDeg = h < 0 ? -1.0f : h * 360.0f;
    if (s < 0.30f || l > 0.85f || l < 0.08f || hueDeg < 0) {
        const float out = (std::clamp)(curveAt(spec.curve, l), 0.0f, 1.0f);
        float sat = spec.greySat;
        if (spec.greySatFade) sat *= (std::clamp)((0.80f - out) / 0.45f, 0.0f, 1.0f);
        return QColor::fromHslF(spec.greyHue / 360.0f, sat, out, a);
    }
    if (spec.accentHue >= 0 && hueDeg >= 190.0f && hueDeg <= 232.0f) {
        return QColor::fromHslF(spec.accentHue / 360.0f, (std::clamp)(s * spec.accentSatScale, 0.0f, 1.0f),
                                (std::clamp)(l * spec.accentLightScale, 0.0f, 1.0f), a);
    }
    return color;
}

QPalette getSkinPalette(const SkinSpec &spec) {
    QPalette palette = getLogicPalette();
    for (int g = 0; g < QPalette::NColorGroups; ++g) {
        const auto group = static_cast<QPalette::ColorGroup>(g);
        for (int r = 0; r < QPalette::NColorRoles; ++r) {
            const auto role = static_cast<QPalette::ColorRole>(r);
            if (role == QPalette::HighlightedText) continue;
            palette.setColor(group, role, recolor(palette.color(group, role), spec));
        }
    }
    return palette;
}

QString getSkinStyleSheet(const SkinSpec &spec) {
    return mapStyleSheetColors(logicStyleSheetTemplate(),
                               [&spec](const QColor &c) { return recolor(c, spec); })
               .replace(QLatin1String("XMS_CHEVRON"), chevronPath(recolor(QColor(212, 212, 215), spec)))
           + spec.extraStyleSheet;
}

QString getSkinWidgetStyleSheet(const QString &objectName, const SkinSpec &spec) {
    return mapStyleSheetColors(getLogicWidgetStyleSheet(objectName),
                               [&spec](const QColor &c) { return recolor(c, spec); })
           + spec.extraWidgetStyleSheet.value(objectName);
}

// Logic: the original skin. Its own colours stay exactly as they were.
static SkinSpec makeLogic() {
    SkinSpec s;
    s.header = QColor(58, 58, 61);
    s.headerSelected = QColor(84, 84, 90);
    s.lane = QColor(38, 38, 40);
    s.laneSelected = QColor(46, 46, 49);
    s.headerDivider = QColor(24, 24, 26);
    s.caption = QColor(46, 46, 48);
    s.iconTint = QColor(180, 180, 180);
    return s;
}

// Soundtrap: bright white workspace, light grey hairlines, deep purple accents,
// saturated magenta/purple regions with white notes, pill-shaped buttons.
static SkinSpec makeSoundtrap() {
    SkinSpec s;
    s.light = true;
    s.curve = {{0.00f, 0.80f}, {0.08f, 0.87f}, {0.14f, 0.975f}, {0.20f, 1.00f}, {0.27f, 0.955f},
               {0.36f, 0.91f}, {0.45f, 0.82f}, {0.55f, 0.66f}, {0.70f, 0.40f}, {0.85f, 0.22f},
               {1.00f, 0.14f}};
    s.greyHue = 260.0f; s.greySat = 0.06f;
    s.accentHue = 282.0f; s.accentSatScale = 0.95f; s.accentLightScale = 0.70f;

    s.stripWhite = QColor(255, 255, 255);
    s.stripBlack = QColor(245, 244, 248);
    s.keyWhite = QColor(255, 255, 255);
    s.keyBlack = QColor(58, 56, 66);
    s.keyWhiteHover = QColor(238, 234, 244);
    s.keyBlackHover = QColor(90, 86, 100);
    s.keyWhiteSelected = QColor(228, 214, 240);
    s.keyBlackSelected = QColor(96, 60, 128);
    s.keyWhiteActive = QColor(150, 70, 190);
    s.keyBlackActive = QColor(104, 40, 140);
    s.rulerBackground = QColor(252, 252, 253);
    s.velocityBackground = QColor(250, 249, 252);
    s.velocityGrid = QColor(232, 230, 238);
    s.measureText = QColor(70, 66, 80);
    s.measureBar = QColor(240, 238, 244);
    s.measureLine = QColor(200, 196, 208);
    s.timelineGrid = QColor(226, 224, 232);
    s.keyLineHighlight = QColor(110, 40, 150, 40);

    s.header = QColor(255, 255, 255);
    s.headerSelected = QColor(244, 238, 250);
    s.lane = QColor(255, 255, 255);
    s.laneSelected = QColor(249, 247, 252);
    s.headerDivider = QColor(222, 220, 228);
    s.headerName = QColor(40, 36, 48);
    s.headerDetail = QColor(120, 116, 130);

    s.regionAlpha = 238; s.regionAlphaSelected = 255;
    s.regionSatMin = 170; s.regionSatMax = 240; s.regionLightMin = 80; s.regionLightMax = 112;
    s.nameBar = RegionNameBar::None;
    s.regionOutlineDarker = 125;
    s.regionSelectedFrame = QColor(50, 16, 78);

    s.noteSatMin = 160; s.noteSatMax = 235; s.noteLightMin = 88; s.noteLightMax = 118;
    s.noteTopHighlight = false;
    s.noteOutlineDarker = 135;
    s.noteSelectedOutline = QColor(50, 16, 78);

    s.muteOn = QColor(120, 60, 170); s.muteOnBottom = QColor(92, 40, 140);
    s.soloOn = QColor(255, 196, 70); s.soloOnBottom = QColor(238, 168, 30);

    s.iconTint = QColor(72, 66, 84);
    s.caption = QColor(255, 255, 255);
    s.extraStyleSheet = QStringLiteral(
        "QToolButton { border-radius:12px; }"
        "QToolButton:checked { color:#FFFFFF; background-color:#5B2A86; border-color:#4A1F70; }"
        "QPushButton { border-radius:13px; padding:3px 14px; }"
        "QPushButton:pressed, QPushButton:checked, QPushButton:default {"
        " color:#FFFFFF; background:#5B2A86; border-color:#4A1F70; }"
        "QMenuBar::item:selected, QMenuBar::item:pressed, QMenu::item:selected {"
        " color:#FFFFFF; background:#5B2A86; }"
        "QTabBar::tab { border-radius:0; } QTabBar::tab:selected { color:#5B2A86; background:#FFFFFF;"
        " border-bottom:2px solid #5B2A86; }");
    const QString pill = QStringLiteral(
        " QToolButton { border-radius:13px; border:1px solid #D6D3DD; color:#2E2A36; background:#FFFFFF; }"
        " QToolButton:hover:enabled { background:#F3EFF8; }"
        " QToolButton:checked { color:#FFFFFF; border-color:#4A1F70; background:#5B2A86; }");
    s.extraWidgetStyleSheet.insert(QStringLiteral("xivControlBar"),
        QStringLiteral("QWidget#xivControlBar { background:#FFFFFF; border-bottom:1px solid #E2E0E8; }"
                       "QWidget#xivLcd { border:1px solid #E2E0E8; border-radius:15px; background:#F7F5FA; }"
                       "QWidget#xivControlBar QLabel[xivReadout=\"true\"] { color:#3A1D55; }"
                       "QWidget#xivControlBar QLabel[xivCaption=\"true\"] { color:#8A8494; }"
                       "QSlider#xivVerticalZoom::sub-page:horizontal, QSlider#xivHorizontalZoom::sub-page:horizontal {"
                       " background:#5B2A86; border-color:#4A1F70; }")
        + QString(pill).replace(QLatin1String(" QToolButton"), QLatin1String(" QWidget#xivControlBar QToolButton")));
    s.extraWidgetStyleSheet.insert(QStringLiteral("ffxivPianoHeader"),
        QStringLiteral("QWidget#ffxivPianoHeader { background:#FFFFFF; border-top:1px solid #E2E0E8;"
                       " border-bottom:1px solid #E2E0E8; }")
        + QString(pill).replace(QLatin1String(" QToolButton"), QLatin1String(" QWidget#ffxivPianoHeader QToolButton")));
    s.extraWidgetStyleSheet.insert(QStringLiteral("xivInspector"),
        QStringLiteral("QWidget#xivInspector { background:#FAF9FC; }"
                       "QWidget#xivInspector QGroupBox { background:#FFFFFF; border-color:#E2E0E8; color:#2E2A36; }"
                       "QWidget#xivInspector QGroupBox::title { color:#2E2A36; }")
        + QString(pill).replace(QLatin1String(" QToolButton"), QLatin1String(" QWidget#xivInspector QToolButton")));
    return s;
}

// FL Studio: blue-grey slate chrome, dark playlist lanes, patterns with a solid
// coloured title strip over a dim body, light notes, orange highlights.
static SkinSpec makeFLStudio() {
    SkinSpec s;
    s.curve = {{0.00f, 0.09f}, {0.07f, 0.13f}, {0.12f, 0.19f}, {0.20f, 0.27f}, {0.35f, 0.39f},
               {0.60f, 0.62f}, {0.85f, 0.82f}, {1.00f, 0.92f}};
    s.greyHue = 202.0f; s.greySat = 0.13f;
    s.accentHue = 28.0f; s.accentSatScale = 1.0f; s.accentLightScale = 1.02f;

    s.stripWhite = QColor(56, 68, 75);
    s.stripBlack = QColor(46, 57, 63);
    s.keyWhite = QColor(206, 212, 214);
    s.keyBlack = QColor(30, 34, 38);
    s.keyWhiteHover = QColor(230, 234, 236);
    s.keyBlackHover = QColor(62, 70, 76);
    s.keyWhiteSelected = QColor(246, 186, 120);
    s.keyBlackSelected = QColor(196, 120, 56);
    s.keyWhiteActive = QColor(248, 158, 74);
    s.keyBlackActive = QColor(214, 124, 46);
    s.rulerBackground = QColor(48, 58, 64);
    s.velocityBackground = QColor(40, 49, 55);
    s.velocityGrid = QColor(60, 72, 79);
    s.measureText = QColor(190, 200, 205);
    s.measureBar = QColor(62, 74, 81);
    s.measureLine = QColor(92, 106, 114);
    s.timelineGrid = QColor(70, 84, 92);
    s.keyLineHighlight = QColor(250, 160, 80, 45);

    s.header = QColor(78, 92, 101);
    s.headerSelected = QColor(98, 114, 124);
    s.lane = QColor(40, 49, 55);
    s.laneSelected = QColor(47, 58, 65);
    s.headerDivider = QColor(25, 31, 35);
    s.headerName = QColor(226, 232, 235);
    s.headerDetail = QColor(160, 174, 182);

    s.regionAlpha = 110; s.regionAlphaSelected = 150;
    s.regionSatMin = 95; s.regionSatMax = 175; s.regionLightMin = 92; s.regionLightMax = 122;
    s.nameBar = RegionNameBar::Darker;
    s.regionBodyLighter = 100;
    s.regionOutlineDarker = 210;
    s.regionNote = QColor();
    s.regionNoteLighter = 175;
    s.regionSelectedFrame = QColor(255, 178, 92);

    s.noteSatMin = 90; s.noteSatMax = 170; s.noteLightMin = 112; s.noteLightMax = 145;
    s.noteTopHighlight = true;
    s.noteOutlineDarker = 210;
    s.noteSelectedOutline = QColor(255, 120, 110);

    s.muteOn = QColor(250, 160, 76); s.muteOnBottom = QColor(222, 124, 44);
    s.soloOn = QColor(150, 222, 90); s.soloOnBottom = QColor(104, 186, 52);
    s.soloOnText = QColor(18, 34, 8);

    s.iconTint = QColor(198, 208, 212);
    s.caption = QColor(50, 60, 66);
    s.extraStyleSheet = QStringLiteral(
        "QMenuBar { font-weight:600; }"
        "QToolButton:checked { color:#1A1208; }"
        "QPushButton:pressed, QPushButton:checked { color:#1A1208; }");
    s.extraWidgetStyleSheet.insert(QStringLiteral("xivControlBar"),
        QStringLiteral("QWidget#xivLcd { border:1px solid #11171A; border-radius:3px; background:#1B2226; }"
                       "QWidget#xivControlBar QLabel[xivReadout=\"true\"] { color:#9FE870; }"
                       "QWidget#xivControlBar QLabel[xivCaption=\"true\"] { color:#7F9098; }"
                       "QWidget#xivControlBar QToolButton { border-radius:2px; }"
                       "QWidget#xivControlBar QToolButton:checked { color:#1A1208; }"));
    return s;
}

// Old School: the classic MidiEditor look. Plain light-grey Qt chrome, white
// panels, pale-blue piano roll rows, flat notes with black outlines, navy selection.
static SkinSpec makeOldSchool() {
    SkinSpec s;
    s.light = true;
    s.curve = {{0.00f, 0.50f}, {0.07f, 0.63f}, {0.12f, 1.00f}, {0.16f, 0.95f}, {0.21f, 0.935f},
               {0.30f, 0.90f}, {0.40f, 0.82f}, {0.55f, 0.60f}, {0.70f, 0.34f}, {0.85f, 0.10f},
               {1.00f, 0.00f}};
    s.greyHue = 30.0f; s.greySat = 0.02f;
    s.accentHue = 204.0f; s.accentSatScale = 0.85f; s.accentLightScale = 0.85f;

    s.stripWhite = QColor(234, 246, 255);
    s.stripBlack = QColor(194, 230, 255);
    s.keyWhite = QColor(255, 255, 255);
    s.keyBlack = QColor(0, 0, 0);
    s.keyWhiteHover = QColor(200, 200, 200);
    s.keyBlackHover = QColor(110, 110, 110);
    s.keyWhiteSelected = QColor(211, 211, 211);
    s.keyBlackSelected = QColor(80, 80, 80);
    s.keyWhiteActive = QColor(120, 180, 235);
    s.keyBlackActive = QColor(60, 120, 200);
    s.rulerBackground = QColor(239, 239, 239);
    s.velocityBackground = QColor(234, 246, 255);
    s.velocityGrid = QColor(194, 230, 255);
    s.measureText = QColor(255, 255, 255);
    s.measureBar = QColor(160, 160, 160);
    s.measureLine = QColor(128, 128, 128);
    s.timelineGrid = QColor(192, 192, 192);
    s.keyLineHighlight = QColor(0, 0, 100, 40);

    s.header = QColor(239, 239, 239);
    s.headerSelected = QColor(205, 222, 240);
    s.lane = QColor(255, 255, 255);
    s.laneSelected = QColor(234, 246, 255);
    s.headerDivider = QColor(160, 160, 160);
    s.headerName = QColor(0, 0, 0);
    s.headerDetail = QColor(90, 90, 90);

    s.regionAlpha = 210; s.regionAlphaSelected = 255;
    s.regionSatMin = 80; s.regionSatMax = 200; s.regionLightMin = 120; s.regionLightMax = 170;
    s.nameBar = RegionNameBar::None;
    s.regionOutlineDarker = 0;
    s.regionOutline = QColor(0, 0, 0);
    s.regionText = QColor(0, 0, 0);
    s.regionNote = QColor(0, 0, 0);
    s.regionSelectedFrame = QColor(0, 0, 139);

    s.noteSatMin = 70; s.noteSatMax = 200; s.noteLightMin = 120; s.noteLightMax = 175;
    s.noteTopHighlight = false;
    s.noteOutlineDarker = 0;
    s.noteOutline = QColor(0, 0, 0);
    s.noteSelectedOutline = QColor(0, 0, 0);
    s.noteSelectedFill = QColor(0, 0, 139);

    s.muteOn = QColor(80, 150, 220); s.muteOnBottom = QColor(48, 112, 190);

    s.caption = QColor(239, 239, 239);
    s.extraStyleSheet = QStringLiteral(
        "QToolButton { border-radius:2px; }"
        "QToolButton:checked { color:#000000; background-color:#C8DDF2; border-color:#7FA7CF; }"
        "QPushButton { border-radius:2px; color:#000000; border-color:#9A9A9A;"
        " background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #FAFAFA,stop:1 #E2E2E2); }"
        "QPushButton:pressed, QPushButton:checked { color:#000000; background:#CFCFCF; }"
        "QMenuBar::item:selected, QMenuBar::item:pressed, QMenu::item:selected {"
        " color:#FFFFFF; background:#308CC6; border-radius:0; }"
        "QTabBar::tab:selected { color:#000000; background:#FFFFFF; }"
        "QScrollBar::handle { border-radius:0; background:#C8C8C8; border:1px solid #A0A0A0; }");
    const QString square = QStringLiteral(
        " QToolButton { border-radius:2px; border:1px solid #A8A8A8; color:#000000;"
        " background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #FDFDFD,stop:1 #E4E4E4); }"
        " QToolButton:hover:enabled { background:#F4F8FC; border-color:#7FA7CF; }"
        " QToolButton:checked { color:#000000; border-color:#7FA7CF; background:#C8DDF2; }");
    s.extraWidgetStyleSheet.insert(QStringLiteral("xivControlBar"),
        QStringLiteral("QWidget#xivControlBar { background:#EFEFEF; border-bottom:1px solid #A0A0A0; }"
                       "QWidget#xivLcd { border:1px solid #A0A0A0; border-radius:0; background:#FFFFFF; }"
                       "QWidget#xivControlBar QLabel[xivReadout=\"true\"] { color:#000000; font-weight:400; }"
                       "QWidget#xivControlBar QLabel[xivCaption=\"true\"] { color:#555555; }")
        + QString(square).replace(QLatin1String(" QToolButton"), QLatin1String(" QWidget#xivControlBar QToolButton")));
    s.extraWidgetStyleSheet.insert(QStringLiteral("ffxivPianoHeader"),
        QStringLiteral("QWidget#ffxivPianoHeader { background:#EFEFEF; border-top:1px solid #A0A0A0;"
                       " border-bottom:1px solid #A0A0A0; }")
        + QString(square).replace(QLatin1String(" QToolButton"), QLatin1String(" QWidget#ffxivPianoHeader QToolButton")));
    s.extraWidgetStyleSheet.insert(QStringLiteral("xivInspector"),
        QStringLiteral("QWidget#xivInspector { background:#EFEFEF; }"
                       "QWidget#xivInspector QGroupBox { background:#EFEFEF; border-color:#B4B4B4;"
                       " border-radius:0; color:#000000; }"
                       "QWidget#xivInspector QGroupBox::title { color:#000000; }")
        + QString(square).replace(QLatin1String(" QToolButton"), QLatin1String(" QWidget#xivInspector QToolButton")));
    return s;
}

// Ableton: flat mid-grey panels, near-black hairlines and text, orange/yellow
// "on" states, clips with a solid colour strip over a pale body and dark notes,
// note names inside piano roll notes.
static SkinSpec makeAbleton() {
    SkinSpec s;
    s.light = true;
    s.curve = {{0.00f, 0.28f}, {0.07f, 0.40f}, {0.10f, 0.60f}, {0.20f, 0.66f}, {0.30f, 0.76f},
               {0.40f, 0.80f}, {0.55f, 0.46f}, {0.70f, 0.26f}, {1.00f, 0.04f}};
    s.greyHue = 0.0f; s.greySat = 0.0f;
    s.accentHue = 40.0f; s.accentSatScale = 1.0f; s.accentLightScale = 1.08f;

    s.stripWhite = QColor(200, 200, 200);
    s.stripBlack = QColor(184, 184, 184);
    s.keyWhite = QColor(236, 236, 236);
    s.keyBlack = QColor(24, 24, 24);
    s.keyWhiteHover = QColor(250, 250, 250);
    s.keyBlackHover = QColor(70, 70, 70);
    s.keyWhiteSelected = QColor(255, 208, 130);
    s.keyBlackSelected = QColor(190, 130, 40);
    s.keyWhiteActive = QColor(255, 182, 50);
    s.keyBlackActive = QColor(222, 148, 26);
    s.rulerBackground = QColor(172, 172, 172);
    s.velocityBackground = QColor(166, 166, 166);
    s.velocityGrid = QColor(146, 146, 146);
    s.measureText = QColor(20, 20, 20);
    s.measureBar = QColor(150, 150, 150);
    s.measureLine = QColor(110, 110, 110);
    s.timelineGrid = QColor(160, 160, 160);
    s.keyLineHighlight = QColor(255, 170, 0, 50);

    s.header = QColor(196, 196, 196);
    s.headerSelected = QColor(218, 218, 218);
    s.lane = QColor(160, 160, 160);
    s.laneSelected = QColor(172, 172, 172);
    s.headerDivider = QColor(98, 98, 98);
    s.headerName = QColor(14, 14, 14);
    s.headerDetail = QColor(64, 64, 64);

    s.regionAlpha = 235; s.regionAlphaSelected = 255;
    s.regionSatMin = 70; s.regionSatMax = 120; s.regionLightMin = 112; s.regionLightMax = 128;
    s.nameBar = RegionNameBar::Solid;
    s.regionBodyLighter = 120;
    s.regionOutlineDarker = 0;
    s.regionOutline = QColor(60, 60, 60);
    s.regionText = QColor(14, 14, 14);
    s.regionNote = QColor(28, 28, 28);
    s.regionSelectedFrame = QColor(14, 14, 14);

    s.noteSatMin = 100; s.noteSatMax = 185; s.noteLightMin = 130; s.noteLightMax = 165;
    s.noteTopHighlight = false;
    s.noteOutlineDarker = 0;
    s.noteOutline = QColor(64, 64, 64);
    s.noteSelectedOutline = QColor(14, 14, 14);
    s.noteLabels = true;
    s.noteLabelColor = QColor(24, 24, 24);

    s.muteOn = QColor(255, 196, 60); s.muteOnBottom = QColor(240, 170, 30);
    s.soloOn = QColor(120, 190, 230); s.soloOnBottom = QColor(84, 160, 210);
    s.soloOnText = QColor(10, 24, 34);

    s.iconTint = QColor(28, 28, 28);
    s.caption = QColor(160, 160, 160);
    s.extraStyleSheet = QStringLiteral(
        "QToolButton { border-radius:0; }"
        "QToolButton:checked { color:#111111; background-color:#FFB532; border-color:#5A5A5A; }"
        "QPushButton { border-radius:0; color:#111111; border-color:#5A5A5A; background:#D2D2D2; }"
        "QPushButton:hover { background:#DEDEDE; }"
        "QPushButton:pressed, QPushButton:checked { color:#111111; background:#FFB532; }"
        "QMenuBar::item:selected, QMenuBar::item:pressed, QMenu::item:selected {"
        " color:#111111; background:#FFB532; border-radius:0; }"
        "QTabBar::tab { border-radius:0; } QTabBar::tab:selected { color:#111111; background:#D2D2D2; }"
        "QScrollBar::handle { border-radius:0; background:#6E6E6E; }");
    const QString flat = QStringLiteral(
        " QToolButton { border-radius:0; border:1px solid #5A5A5A; color:#111111; background:#CFCFCF; }"
        " QToolButton:hover:enabled { background:#E2E2E2; }"
        " QToolButton:checked { color:#111111; border-color:#5A5A5A; background:#FFB532; }");
    s.extraWidgetStyleSheet.insert(QStringLiteral("xivControlBar"),
        QStringLiteral("QWidget#xivControlBar { background:#A6A6A6; border-bottom:1px solid #5A5A5A; }"
                       "QWidget#xivLcd { border:1px solid #5A5A5A; border-radius:0; background:#C8C8C8; }"
                       "QWidget#xivControlBar QLabel[xivReadout=\"true\"] { color:#111111; }"
                       "QWidget#xivControlBar QLabel[xivCaption=\"true\"] { color:#3A3A3A; }"
                       "QWidget#xivControlBar QToolButton#xivPlay[playing=\"true\"] { background:#4CC56A; }"
                       "QSlider#xivVerticalZoom::sub-page:horizontal, QSlider#xivHorizontalZoom::sub-page:horizontal {"
                       " background:#FFB532; border-color:#5A5A5A; }")
        + QString(flat).replace(QLatin1String(" QToolButton"), QLatin1String(" QWidget#xivControlBar QToolButton")));
    s.extraWidgetStyleSheet.insert(QStringLiteral("ffxivPianoHeader"),
        QStringLiteral("QWidget#ffxivPianoHeader { background:#B4B4B4; border-top:1px solid #5A5A5A;"
                       " border-bottom:1px solid #5A5A5A; }")
        + QString(flat).replace(QLatin1String(" QToolButton"), QLatin1String(" QWidget#ffxivPianoHeader QToolButton")));
    s.extraWidgetStyleSheet.insert(QStringLiteral("xivInspector"),
        QStringLiteral("QWidget#xivInspector { background:#A6A6A6; }"
                       "QWidget#xivInspector QGroupBox { background:#B9B9B9; border-color:#5A5A5A;"
                       " border-radius:0; color:#111111; }"
                       "QWidget#xivInspector QGroupBox::title { color:#111111; }")
        + QString(flat).replace(QLatin1String(" QToolButton"), QLatin1String(" QWidget#xivInspector QToolButton")));
    return s;
}

// FF Classic (FF7): deep blue windows that blend four corner colours (the user
// picks them, as in FF7's Config menu), bevelled silver frames, white pixel-style
// text with cyan captions.
static SkinSpec makeFFClassic() {
    SkinSpec s;
    s.curve = {{0.00f, 0.05f}, {0.07f, 0.12f}, {0.12f, 0.20f}, {0.20f, 0.27f}, {0.35f, 0.40f},
               {0.60f, 0.70f}, {0.85f, 0.94f}, {1.00f, 1.00f}};
    s.greyHue = 228.0f; s.greySat = 0.80f; s.greySatFade = true;
    s.accentHue = 188.0f; s.accentSatScale = 0.9f; s.accentLightScale = 1.0f;

    s.stripWhite = QColor(16, 36, 112);
    s.stripBlack = QColor(10, 26, 88);
    s.keyWhite = QColor(232, 234, 244);
    s.keyBlack = QColor(14, 18, 52);
    s.keyWhiteHover = QColor(200, 220, 255);
    s.keyBlackHover = QColor(40, 60, 130);
    s.keyWhiteSelected = QColor(150, 220, 240);
    s.keyBlackSelected = QColor(40, 120, 160);
    s.keyWhiteActive = QColor(110, 214, 236);
    s.keyBlackActive = QColor(50, 160, 200);
    s.rulerBackground = QColor(20, 44, 130);
    s.velocityBackground = QColor(10, 24, 84);
    s.velocityGrid = QColor(30, 52, 130);
    s.measureText = QColor(255, 255, 255);
    s.measureBar = QColor(40, 70, 170);
    s.measureLine = QColor(110, 140, 220);
    s.timelineGrid = QColor(44, 72, 160);
    s.keyLineHighlight = QColor(110, 214, 236, 50);

    s.header = QColor(20, 50, 150);
    s.headerSelected = QColor(34, 76, 190);
    s.lane = QColor(8, 20, 76);
    s.laneSelected = QColor(14, 30, 96);
    s.headerDivider = QColor(200, 200, 212);
    s.headerName = QColor(255, 255, 255);
    s.headerDetail = QColor(104, 214, 236);

    s.regionAlpha = 150; s.regionAlphaSelected = 190;
    s.regionSatMin = 110; s.regionSatMax = 200; s.regionLightMin = 105; s.regionLightMax = 140;
    s.nameBar = RegionNameBar::Lighter;
    s.regionOutlineDarker = 0;
    s.regionOutline = QColor(190, 190, 204);
    s.regionSelectedFrame = QColor(255, 255, 255);

    s.noteSatMin = 110; s.noteSatMax = 210; s.noteLightMin = 120; s.noteLightMax = 150;
    s.noteOutlineDarker = 0;
    s.noteOutline = QColor(220, 220, 232);
    s.noteSelectedOutline = QColor(255, 255, 255);
    s.noteSelectedFill = QColor(110, 214, 236);

    s.muteOn = QColor(110, 214, 236); s.muteOnBottom = QColor(60, 170, 210);
    s.soloOn = QColor(250, 220, 90); s.soloOnBottom = QColor(230, 186, 40);
    s.instrumentFill = QColor(24, 56, 160); s.instrumentBorder = QColor(206, 206, 218);

    s.fontFamily = QStringLiteral("Pixelify Sans");
    s.headingFamily = QStringLiteral("Pixelify Sans");
    s.ff7Window = true;
    s.iconTint = QColor(240, 240, 248);
    s.caption = QColor(16, 40, 130);
    s.extraStyleSheet = QStringLiteral(
        "QWidget { font-family:'Pixelify Sans'; }"
        "QMenuBar { background:#0C2478; color:#FFFFFF; border-bottom:2px solid #C8C8D4; }"
        "QMenuBar::item:selected, QMenuBar::item:pressed, QMenu::item:selected {"
        " color:#FFFFFF; background:rgba(255,255,255,40); border-radius:2px; }"
        "QMenu::item { color:#FFFFFF; }"
        "QLabel { color:#FFFFFF; }"
        "QGroupBox { border:2px solid #C8C8D4; border-radius:6px; }"
        "QGroupBox::title { color:#6CD6EC; }"
        "QToolButton:checked, QPushButton:pressed, QPushButton:checked {"
        " color:#FFFFFF; background:#2A66D8; border:2px solid #DCDCE6; }"
        "QPushButton { border:2px solid #C8C8D4; border-radius:5px; color:#FFFFFF;"
        " background:qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 #2050C0,stop:1 #0A1E70); }"
        "QLineEdit, QAbstractSpinBox, QComboBox { border:1px solid #9AA0C0; }");
    const QString window = QStringLiteral(
        " QToolButton { color:#FFFFFF; border:2px solid #C8C8D4; border-radius:5px;"
        " background:qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 #2050C0,stop:1 #0A1E70); }"
        " QToolButton:hover:enabled { border-color:#FFFFFF; }"
        " QToolButton:checked { color:#FFFFFF; border-color:#FFFFFF; background:#2A66D8; }");
    s.extraWidgetStyleSheet.insert(QStringLiteral("xivControlBar"),
        QStringLiteral("QWidget#xivLcd { border:2px solid #C8C8D4; border-radius:6px;"
                       " background:qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 #1A48B8,stop:1 #061458); }"
                       "QWidget#xivControlBar QLabel[xivReadout=\"true\"] { color:#FFFFFF; font-family:'Pixelify Sans'; }"
                       "QWidget#xivControlBar QLabel[xivCaption=\"true\"] { color:#6CD6EC; }")
        + QString(window).replace(QLatin1String(" QToolButton"), QLatin1String(" QWidget#xivControlBar QToolButton")));
    s.extraWidgetStyleSheet.insert(QStringLiteral("ffxivPianoHeader"),
        QString(window).replace(QLatin1String(" QToolButton"), QLatin1String(" QWidget#ffxivPianoHeader QToolButton")));
    s.extraWidgetStyleSheet.insert(QStringLiteral("xivInspector"),
        QStringLiteral("QWidget#xivInspector QGroupBox { background:transparent; border:2px solid #C8C8D4;"
                       " border-radius:6px; color:#FFFFFF; }"
                       "QWidget#xivInspector QGroupBox::title { color:#6CD6EC; }")
        + QString(window).replace(QLatin1String(" QToolButton"), QLatin1String(" QWidget#xivInspector QToolButton")));
    return s;
}

// FF Modern (FF7 Remake): near-black navy glass, thin glowing blue rules, menu
// rows that light up in a left-to-right blue gradient, clean techno type.
static SkinSpec makeFFModern() {
    SkinSpec s;
    s.curve = {{0.00f, 0.06f}, {0.07f, 0.11f}, {0.12f, 0.16f}, {0.20f, 0.22f}, {0.35f, 0.33f},
               {0.60f, 0.62f}, {0.85f, 0.92f}, {1.00f, 0.98f}};
    s.greyHue = 214.0f; s.greySat = 0.85f; s.greySatFade = true;
    s.accentHue = 206.0f; s.accentSatScale = 1.0f; s.accentLightScale = 1.15f;

    s.stripWhite = QColor(20, 48, 104);
    s.stripBlack = QColor(14, 36, 84);
    s.keyWhite = QColor(214, 228, 246);
    s.keyBlack = QColor(8, 14, 30);
    s.keyWhiteHover = QColor(180, 214, 255);
    s.keyBlackHover = QColor(30, 60, 110);
    s.keyWhiteSelected = QColor(120, 190, 255);
    s.keyBlackSelected = QColor(30, 100, 190);
    s.keyWhiteActive = QColor(80, 170, 255);
    s.keyBlackActive = QColor(30, 120, 230);
    s.rulerBackground = QColor(18, 44, 100);
    s.velocityBackground = QColor(12, 30, 72);
    s.velocityGrid = QColor(34, 76, 150);
    s.measureText = QColor(190, 220, 255);
    s.measureBar = QColor(28, 72, 150);
    s.measureLine = QColor(70, 150, 255);
    s.timelineGrid = QColor(40, 90, 170);
    s.keyLineHighlight = QColor(80, 170, 255, 45);

    s.header = QColor(18, 52, 120);
    s.headerSelected = QColor(34, 92, 190);
    s.lane = QColor(12, 30, 72);
    s.laneSelected = QColor(18, 42, 98);
    s.headerDivider = QColor(80, 165, 255);
    s.headerName = QColor(236, 244, 255);
    s.headerDetail = QColor(110, 180, 255);

    s.regionAlpha = 120; s.regionAlphaSelected = 165;
    s.regionSatMin = 120; s.regionSatMax = 210; s.regionLightMin = 100; s.regionLightMax = 135;
    s.nameBar = RegionNameBar::Lighter;
    s.regionOutlineDarker = 0;
    s.regionOutline = QColor(70, 150, 240);
    s.regionSelectedFrame = QColor(200, 236, 255);

    s.noteSatMin = 120; s.noteSatMax = 220; s.noteLightMin = 115; s.noteLightMax = 150;
    s.noteOutlineDarker = 0;
    s.noteOutline = QColor(150, 210, 255);
    s.noteSelectedOutline = QColor(255, 255, 255);

    s.muteOn = QColor(70, 160, 255); s.muteOnBottom = QColor(30, 110, 220);
    s.soloOn = QColor(240, 210, 110); s.soloOnBottom = QColor(214, 176, 60);
    s.instrumentFill = QColor(20, 60, 140); s.instrumentBorder = QColor(90, 175, 255);

    s.fontFamily = QStringLiteral("Rajdhani");
    s.headingFamily = QStringLiteral("Rajdhani");
    s.iconTint = QColor(200, 226, 255);
    s.caption = QColor(12, 30, 72);
    s.extraStyleSheet = QStringLiteral(
        "QWidget { font-family:'Rajdhani'; font-weight:600; }"
        "QMenuBar { background:#0B1F4A; color:#DCEBFF; border-bottom:1px solid #3D92FF; }"
        "QMenuBar::item:selected, QMenuBar::item:pressed, QMenu::item:selected { color:#FFFFFF; border-radius:0;"
        " background:qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #3D92FF,stop:1 rgba(47,120,214,0)); }"
        "QMenu { background:rgba(12,32,78,240); border:1px solid #3D92FF; }"
        "QToolButton { border-radius:0; }"
        "QToolButton:checked, QPushButton:pressed, QPushButton:checked { color:#FFFFFF; border:1px solid #63A8FF;"
        " background:qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #3D92FF,stop:1 #16449A); }"
        "QPushButton { border-radius:0; border:1px solid #3470C8; color:#DCEBFF; background:#12306A; }"
        "QPushButton:hover { border-color:#63A8FF; }"
        "QGroupBox { border:1px solid #3D92FF; border-radius:0; }"
        "QGroupBox::title { color:#8CC4FF; }"
        "QTabBar::tab { border-radius:0; } QTabBar::tab:selected { color:#FFFFFF; border-bottom:2px solid #63A8FF; }");
    const QString glass = QStringLiteral(
        " QToolButton { color:#DCEBFF; border:1px solid #3470C8; border-radius:0; background:rgba(20,56,124,220); }"
        " QToolButton:hover:enabled { border-color:#63A8FF; }"
        " QToolButton:checked { color:#FFFFFF; border-color:#63A8FF;"
        " background:qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #3D92FF,stop:1 #16449A); }");
    s.extraWidgetStyleSheet.insert(QStringLiteral("xivControlBar"),
        QStringLiteral("QWidget#xivControlBar { border-bottom:1px solid #3D92FF;"
                       " background:qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #1A4A9C,stop:0.6 #0E2C68,stop:1 #0B1F4A); }"
                       "QWidget#xivLcd { border:1px solid #3D92FF; border-radius:0; background:rgba(8,26,66,230); }"
                       "QWidget#xivControlBar QLabel[xivReadout=\"true\"] { color:#EAF4FF; font-family:'Rajdhani'; }"
                       "QWidget#xivControlBar QLabel[xivCaption=\"true\"] { color:#63A8FF; }")
        + QString(glass).replace(QLatin1String(" QToolButton"), QLatin1String(" QWidget#xivControlBar QToolButton")));
    s.extraWidgetStyleSheet.insert(QStringLiteral("ffxivPianoHeader"),
        QStringLiteral("QWidget#ffxivPianoHeader { border-top:1px solid #3D92FF; border-bottom:1px solid #3D92FF;"
                       " background:qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #1A4A9C,stop:1 #0B1F4A); }")
        + QString(glass).replace(QLatin1String(" QToolButton"), QLatin1String(" QWidget#ffxivPianoHeader QToolButton")));
    s.extraWidgetStyleSheet.insert(QStringLiteral("xivInspector"),
        QStringLiteral("QWidget#xivInspector { background:qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #1A4A9C,stop:1 #0B1F4A); }"
                       "QWidget#xivInspector QGroupBox { background:rgba(14,36,86,210); border:1px solid #3D92FF;"
                       " border-radius:0; color:#DCEBFF; }"
                       "QWidget#xivInspector QGroupBox::title { color:#8CC4FF; }")
        + QString(glass).replace(QLatin1String(" QToolButton"), QLatin1String(" QWidget#xivInspector QToolButton")));
    return s;
}

// FF XIV Dark: charcoal panels with a gold frame, red icon buttons framed in gold,
// dark pill buttons, warm light text, condensed title type.
static SkinSpec makeFFXivDark() {
    SkinSpec s;
    s.curve = {{0.00f, 0.09f}, {0.07f, 0.13f}, {0.12f, 0.17f}, {0.20f, 0.21f}, {0.35f, 0.32f},
               {0.60f, 0.62f}, {0.85f, 0.88f}, {1.00f, 0.95f}};
    s.greyHue = 32.0f; s.greySat = 0.04f;
    s.accentHue = 42.0f; s.accentSatScale = 0.62f; s.accentLightScale = 0.95f;

    s.stripWhite = QColor(52, 51, 49);
    s.stripBlack = QColor(43, 42, 40);
    s.keyWhite = QColor(226, 220, 204);
    s.keyBlack = QColor(28, 26, 24);
    s.keyWhiteHover = QColor(240, 232, 210);
    s.keyBlackHover = QColor(66, 60, 52);
    s.keyWhiteSelected = QColor(230, 200, 130);
    s.keyBlackSelected = QColor(150, 116, 52);
    s.keyWhiteActive = QColor(214, 176, 92);
    s.keyBlackActive = QColor(170, 132, 60);
    s.rulerBackground = QColor(46, 45, 43);
    s.velocityBackground = QColor(38, 37, 36);
    s.velocityGrid = QColor(60, 58, 55);
    s.measureText = QColor(232, 220, 190);
    s.measureBar = QColor(64, 60, 54);
    s.measureLine = QColor(120, 102, 66);
    s.timelineGrid = QColor(70, 67, 62);
    s.keyLineHighlight = QColor(214, 176, 92, 45);

    s.header = QColor(60, 58, 56);
    s.headerSelected = QColor(84, 74, 58);
    s.lane = QColor(40, 39, 38);
    s.laneSelected = QColor(47, 46, 44);
    s.headerDivider = QColor(196, 160, 86);
    s.headerName = QColor(244, 238, 224);
    s.headerDetail = QColor(206, 180, 120);

    s.regionAlpha = 135; s.regionAlphaSelected = 170;
    s.regionSatMin = 110; s.regionSatMax = 190; s.regionLightMin = 100; s.regionLightMax = 132;
    s.nameBar = RegionNameBar::Lighter;
    s.regionOutlineDarker = 175;
    s.regionSelectedFrame = QColor(232, 200, 120);

    s.noteSatMin = 110; s.noteSatMax = 200; s.noteLightMin = 110; s.noteLightMax = 140;
    s.noteSelectedOutline = QColor(240, 210, 130);

    s.muteOn = QColor(196, 58, 50); s.muteOnBottom = QColor(140, 30, 28);
    s.soloOn = QColor(232, 200, 110); s.soloOnBottom = QColor(196, 156, 64);
    s.instrumentFill = QColor(150, 34, 32); s.instrumentBorder = QColor(214, 178, 96);

    s.fontFamily = QStringLiteral("Fira Sans");
    s.headingFamily = QStringLiteral("Oswald");
    s.iconTint = QColor(222, 186, 104);
    s.glyph = QColor(222, 186, 104);
    s.caption = QColor(44, 43, 41);
    s.extraStyleSheet = QStringLiteral(
        "QWidget { font-family:'Fira Sans'; }"
        "QMenuBar { font-family:'Oswald'; font-size:14px; background:#2A2927; color:#F0E8D6;"
        " border-bottom:1px solid #C4A056; }"
        "QMenuBar::item:selected, QMenuBar::item:pressed, QMenu::item:selected {"
        " color:#FFFFFF; background:#5A4628; border:1px solid #C4A056; border-radius:3px; }"
        "QMenu { border:1px solid #C4A056; border-radius:4px; }"
        "QGroupBox { border:1px solid #C4A056; border-radius:6px; }"
        "QGroupBox::title { font-family:'Oswald'; color:#E8D3A0; }"
        "QPushButton { border-radius:10px; border:1px solid #1A1918; color:#F0E8D6; padding:3px 14px;"
        " background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #5E5B57,stop:0.5 #46443F,stop:1 #34322F); }"
        "QPushButton:hover { border-color:#C4A056; }"
        "QPushButton:default { border-color:#C4A056; }"
        "QPushButton:pressed, QPushButton:checked { color:#FFF6E0; border:1px solid #D6B260;"
        " background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #B83A32,stop:1 #7A1C1A); }"
        "QToolButton:checked { color:#FFF6E0; border:1px solid #D6B260;"
        " background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #B83A32,stop:1 #7A1C1A); }"
        "QTabBar::tab:selected { color:#FFF6E0; border-bottom:2px solid #C4A056; }");
    // Icon buttons: red with a gold frame, like XIV's menu icons; text buttons: dark pills.
    const QString xiv = QStringLiteral(
        " QToolButton { color:#F0E8D6; border:1px solid #1A1918; border-radius:10px;"
        " background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #5E5B57,stop:0.5 #46443F,stop:1 #34322F); }"
        " QToolButton:hover:enabled { border-color:#C4A056; }"
        " QToolButton:checked { color:#FFF6E0; border:1px solid #D6B260;"
        " background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #B83A32,stop:1 #7A1C1A); }"
        " QToolButton[xivTransport=\"true\"] { border-radius:5px; border:2px solid #C4A056;"
        " background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #B83A32,stop:1 #7A1C1A); }");
    s.extraWidgetStyleSheet.insert(QStringLiteral("xivControlBar"),
        QStringLiteral("QWidget#xivControlBar { border-bottom:1px solid #C4A056;"
                       " background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #403E3B,stop:1 #2F2E2C); }"
                       "QWidget#xivLcd { border:1px solid #C4A056; border-radius:7px;"
                       " background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #24231F,stop:1 #34322E); }"
                       "QWidget#xivControlBar QLabel[xivReadout=\"true\"] { color:#F4EAD0; font-family:'Oswald'; }"
                       "QWidget#xivControlBar QLabel[xivCaption=\"true\"] { color:#C4A056; }"
                       "QSlider#xivMasterVolume::sub-page:horizontal { border:1px solid #5A1412;"
                       " background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #E0544A,stop:1 #9C2420); }"
                       "QSlider#xivVerticalZoom::sub-page:horizontal, QSlider#xivHorizontalZoom::sub-page:horizontal {"
                       " background:#C4A056; border-color:#7A6230; }")
        + QString(xiv).replace(QLatin1String(" QToolButton"), QLatin1String(" QWidget#xivControlBar QToolButton")));
    s.extraWidgetStyleSheet.insert(QStringLiteral("ffxivPianoHeader"),
        QStringLiteral("QWidget#ffxivPianoHeader { border-top:1px solid #C4A056; border-bottom:1px solid #C4A056;"
                       " background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #403E3B,stop:1 #2F2E2C); }")
        + QString(xiv).replace(QLatin1String(" QToolButton"), QLatin1String(" QWidget#ffxivPianoHeader QToolButton")));
    s.extraWidgetStyleSheet.insert(QStringLiteral("xivInspector"),
        QStringLiteral("QWidget#xivInspector { background:#302F2D; }"
                       "QWidget#xivInspector QGroupBox { background:#3A3936; border:1px solid #C4A056;"
                       " border-radius:6px; color:#F0E8D6; }"
                       "QWidget#xivInspector QGroupBox::title { color:#E8D3A0; font-family:'Oswald'; }")
        + QString(xiv).replace(QLatin1String(" QToolButton"), QLatin1String(" QWidget#xivInspector QToolButton")));
    return s;
}

// FF Classic follows the user's window colours: every window blue in the skin is
// re-hued, re-saturated and darkened or lightened to match the corners' average.
// Silver frames, white text and track colours are left alone.
static QColor s_ff7Base = QColor(0, 50, 134); // average of FF7's default corners

static QColor ff7TintWithBase(const QColor &color, const QColor &base) {
    if (!color.isValid()) return color;
    float h, s, l, a;
    color.getHslF(&h, &s, &l, &a);
    const float hue = h * 360.0f;
    if (h < 0 || s < 0.08f || hue < 180.0f || hue > 255.0f) return color;
    float bh, bs, bl, ba;
    base.getHslF(&bh, &bs, &bl, &ba);
    constexpr float defaultHue = 218.0f, defaultLight = 0.26f;
    const float newHue = bh < 0 ? hue : std::fmod(bh * 360.0f + (hue - defaultHue) + 720.0f, 360.0f);
    const float k = (std::clamp)(bl / defaultLight, 0.35f, 2.4f);
    const float newLight = l < 0.62f ? (std::min)(0.92f, l * k) : l;
    return QColor::fromHslF(newHue / 360.0f, (std::clamp)(s * bs, 0.0f, 1.0f), newLight, a);
}

static QColor ff7Average(const QColor corners[4]) {
    int r = 0, g = 0, b = 0;
    for (int i = 0; i < 4; ++i) {
        r += corners[i].red();
        g += corners[i].green();
        b += corners[i].blue();
    }
    return QColor(r / 4, g / 4, b / 4);
}

static QColor ff7Tint(const QColor &color) { return ff7TintWithBase(color, s_ff7Base); }

QColor ff7TintFor(const QColor &color, const QColor corners[4]) {
    return ff7TintWithBase(color, ff7Average(corners));
}

static SkinSpec makeFFClassic();

static const SkinSpec &ffClassicTinted() {
    static SkinSpec spec;
    static QColor builtFor;
    if (!builtFor.isValid() || builtFor != s_ff7Base) {
        spec = makeFFClassic();
        for (QColor *c : {&spec.stripWhite, &spec.stripBlack, &spec.keyWhite, &spec.keyBlack, &spec.keyWhiteHover,
                          &spec.keyBlackHover, &spec.keyWhiteSelected, &spec.keyBlackSelected, &spec.keyWhiteActive,
                          &spec.keyBlackActive, &spec.rulerBackground, &spec.velocityBackground, &spec.velocityGrid,
                          &spec.measureText, &spec.measureBar, &spec.measureLine, &spec.timelineGrid,
                          &spec.keyLineHighlight, &spec.header, &spec.headerSelected, &spec.lane, &spec.laneSelected,
                          &spec.headerDivider, &spec.headerName, &spec.headerDetail, &spec.regionOutline,
                          &spec.regionText, &spec.regionNote, &spec.regionSelectedFrame, &spec.noteOutline,
                          &spec.noteSelectedOutline, &spec.noteSelectedFill, &spec.noteLabelColor, &spec.muteOn,
                          &spec.muteOnBottom, &spec.soloOn, &spec.soloOnBottom, &spec.soloOnText,
                          &spec.instrumentFill, &spec.instrumentBorder, &spec.iconTint, &spec.glyph, &spec.caption})
            *c = ff7Tint(*c);
        const auto tint = [](const QColor &c) { return ff7Tint(c); };
        spec.extraStyleSheet = mapStyleSheetColors(spec.extraStyleSheet, tint);
        for (auto it = spec.extraWidgetStyleSheet.begin(); it != spec.extraWidgetStyleSheet.end(); ++it)
            it.value() = mapStyleSheetColors(it.value(), tint);
        spec.post = tint;
        builtFor = s_ff7Base;
    }
    return spec;
}

void setFf7Corners(const QColor corners[4]) { s_ff7Base = ff7Average(corners); }

// === Final Fantasy skins ===
// Fonts are freely licensed (SIL OFL) look-alikes, bundled in run_environment/fonts:
// Pixelify Sans (Classic), Rajdhani (Modern), Fira Sans + Oswald (XIV Dark).

void loadSkinFonts() {
    static bool loaded = false;
    if (loaded) return;
    loaded = true;
    for (const char *f : {"pixelifysans/PixelifySans.ttf", "rajdhani/Rajdhani-Medium.ttf",
                          "rajdhani/Rajdhani-SemiBold.ttf", "oswald/Oswald.ttf",
                          "firasans/FiraSans-Regular.ttf"})
        QFontDatabase::addApplicationFont(QStringLiteral(":/run_environment/fonts/") + QLatin1String(f));
}

QImage ff7WindowImage(const QColor corners[4], int width, int height, bool frame) {
    QImage img(width, height, QImage::Format_ARGB32_Premultiplied);
    img.fill(Qt::transparent);
    QImage blend(width, height, QImage::Format_ARGB32);
    for (int y = 0; y < height; ++y) {
        const float v = height > 1 ? float(y) / float(height - 1) : 0.0f;
        QRgb *line = reinterpret_cast<QRgb *>(blend.scanLine(y));
        for (int x = 0; x < width; ++x) {
            const float u = width > 1 ? float(x) / float(width - 1) : 0.0f;
            auto mix = [&](auto get) {
                const float top = get(corners[0]) * (1 - u) + get(corners[1]) * u;
                const float bottom = get(corners[2]) * (1 - u) + get(corners[3]) * u;
                return int(top * (1 - v) + bottom * v + 0.5f);
            };
            line[x] = qRgb(mix([](const QColor &c) { return float(c.red()); }),
                           mix([](const QColor &c) { return float(c.green()); }),
                           mix([](const QColor &c) { return float(c.blue()); }));
        }
    }
    QPainter p(&img);
    p.setRenderHint(QPainter::Antialiasing);
    const QRectF r = QRectF(0, 0, width, height).adjusted(1.5, 1.5, -1.5, -1.5);
    QPainterPath path;
    path.addRoundedRect(r, frame ? 6 : 0, frame ? 6 : 0);
    p.setClipPath(path);
    p.drawImage(0, 0, blend);
    p.setClipping(false);
    if (frame) {
        // FF7's bevelled silver frame: light outer edge, darker inner edge.
        p.setPen(QPen(QColor(222, 222, 230), 2.0));
        p.drawPath(path);
        QPainterPath inner;
        inner.addRoundedRect(r.adjusted(2, 2, -2, -2), 4, 4);
        p.setPen(QPen(QColor(120, 120, 136), 1.0));
        p.drawPath(inner);
    }
    return img;
}

QString ff7WindowStyleSheet() {
    // Each window (main window, dialogs, menus) is painted as one smooth blend of
    // the four corners by Appearance; panels on top are see-through so it shows.
    return QStringLiteral(
        "QMainWindow, QDialog, QMessageBox, QMenu { background:transparent; }"
        "QMenu { border:2px solid #D2D2DC; border-radius:0; padding:3px; }"
        "QMenuBar, QToolBar, QStatusBar { background:transparent; }"
        "QWidget#xivControlBar, QWidget#ffxivPianoHeader, QWidget#xivInspector {"
        " background:transparent; border-image:none; }");
}

const SkinSpec &skinSpec(int applicationTheme) {
    // Values match Appearance::ApplicationTheme (ThemeLogic = 8, then the new skins).
    static const SkinSpec logic = makeLogic();
    static const SkinSpec soundtrap = makeSoundtrap();
    static const SkinSpec flStudio = makeFLStudio();
    static const SkinSpec oldSchool = makeOldSchool();
    static const SkinSpec ableton = makeAbleton();
    const SkinSpec &ffClassic = ffClassicTinted();
    static const SkinSpec ffModern = makeFFModern();
    static const SkinSpec ffXivDark = makeFFXivDark();
    switch (applicationTheme) {
    case 13: return ffClassic;
    case 14: return ffModern;
    case 15: return ffXivDark;
    case 9: return soundtrap;
    case 10: return flStudio;
    case 11: return oldSchool;
    case 12: return ableton;
    default: return logic;
    }
}

} // namespace ThemePalettes
