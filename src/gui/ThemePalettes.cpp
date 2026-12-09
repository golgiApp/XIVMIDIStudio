#include "ThemePalettes.h"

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

QString getLogicStyleSheet() {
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
        QComboBox { color:#D4D4D7; selection-background-color:#3D82DE; selection-color:#FFFFFF; }
        QComboBox:!editable { background-color:#3a3a3d; }
        QComboBox:editable { background-color:#1e1e20; }
        QComboBox QAbstractItemView { background-color:#2a2a2c; color:#D4D4D7;
            selection-background-color:#3D82DE; selection-color:#FFFFFF; border:1px solid #121213; }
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

} // namespace ThemePalettes
