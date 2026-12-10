#ifndef THEMEPALETTES_H_
#define THEMEPALETTES_H_

#include <QColor>
#include <QHash>
#include <QImage>
#include <QPalette>
#include <QString>

#include <functional>
#include <utility>
#include <vector>

namespace ThemePalettes {

    /**
     * \brief Returns the palette for the Sakura theme
     */
    QPalette getSakuraPalette();

    /**
     * \brief Returns any specific stylesheet tweaks for Sakura
     */
    QString getSakuraStyleSheet();

    /**
     * \brief Returns the palette for the AMOLED theme (inspired by GTRONICK)
     */
    QPalette getAmoledPalette();

    /**
     * \brief Returns any specific stylesheet tweaks for AMOLED
     */
    QString getAmoledStyleSheet();

    /**
     * \brief Returns the palette for the Material Dark theme (inspired by GTRONICK)
     */
    QPalette getMaterialDarkPalette();

    /**
     * \brief Returns any specific stylesheet tweaks for Material Dark
     */
    QString getMaterialDarkStyleSheet();

    /**
     * \brief Returns the palette for the Nord theme
     */
    QPalette getNordPalette();

    /**
     * \brief Returns any specific stylesheet tweaks for Nord
     */
    QString getNordStyleSheet();

    /**
     * \brief Returns the palette for the Airy theme
     */
    QPalette getAiryPalette();

    /**
     * \brief Returns any specific stylesheet tweaks for Airy
     */
    QString getAiryStyleSheet();

    /**
     * \brief Returns the palette for the Logic theme (inspired by Logic Pro X)
     */
    QPalette getLogicPalette();

    /**
     * \brief Returns the stylesheet for the Logic theme
     */
    QString getLogicStyleSheet();

    /**
     * \brief Extra Logic rules appended to a workspace panel's own stylesheet,
     * keyed by the panel's objectName (empty when the panel has none).
     */
    QString getLogicWidgetStyleSheet(const QString &objectName);

    // === Skins built on the Logic skin ===
    // Soundtrap, FL Studio, Old School and Ableton reuse the Logic skin's layout and
    // paint paths. Each one recolours Logic's colours (greys through a lightness
    // curve and tint, Logic blue into the skin's accent) and sets its own colours
    // for the piano roll, track lanes, regions and notes.

    /** \brief How a region draws its name bar. */
    enum class RegionNameBar {
        Lighter, ///< Logic: a lighter band of the region colour
        Darker,  ///< FL Studio: a solid, darker title strip over a dim body
        Solid,   ///< Ableton: a solid title strip over a pale body
        None     ///< Soundtrap / Old School: one flat block
    };

    struct SkinSpec {
        bool light = false;               ///< Light UI (title bar and colour scheme)
        // Grey remap: (in, out) lightness points, applied after the Logic mapping.
        std::vector<std::pair<float, float>> curve; ///< empty = keep Logic's greys
        float greyHue = 240.0f;           ///< Hue of the remapped greys (degrees)
        float greySat = 0.03f;            ///< Saturation of the remapped greys
        float accentHue = -1.0f;          ///< Logic blue becomes this hue (<0 keeps it)
        float accentSatScale = 1.0f;
        float accentLightScale = 1.0f;
        bool greySatFade = false;         ///< Fade the grey tint out toward white (keeps text neutral)

        // Piano roll (invalid = the generic Logic path)
        QColor stripWhite, stripBlack;
        QColor keyWhite, keyBlack, keyWhiteHover, keyBlackHover;
        QColor keyWhiteSelected, keyBlackSelected, keyWhiteActive, keyBlackActive;
        QColor rulerBackground, velocityBackground, velocityGrid;
        QColor measureText, measureBar, measureLine, timelineGrid, keyLineHighlight;

        // Arrangement track headers and lanes
        QColor header, headerSelected, lane, laneSelected, headerDivider;
        QColor headerName, headerDetail;

        // Regions
        int regionAlpha = 135, regionAlphaSelected = 165;
        int regionSatMin = 150, regionSatMax = 225, regionLightMin = 100, regionLightMax = 132;
        RegionNameBar nameBar = RegionNameBar::Lighter;
        int regionBodyLighter = 100;      ///< Body lightening for Darker/Solid bars (100 = none)
        int regionOutlineDarker = 170;    ///< 0 = use regionOutline
        QColor regionOutline;
        QColor regionText = QColor(255, 255, 255);
        QColor regionNote = QColor(255, 255, 255); ///< invalid = region colour lightened by regionNoteLighter
        int regionNoteLighter = 160;
        QColor regionSelectedFrame = QColor(255, 255, 255);

        // Piano roll notes
        int noteSatMin = 150, noteSatMax = 225, noteLightMin = 100, noteLightMax = 132;
        bool noteTopHighlight = true;
        int noteOutlineDarker = 185;      ///< 0 = use noteOutline
        QColor noteOutline;
        QColor noteSelectedOutline = QColor(255, 255, 255);
        QColor noteSelectedFill;          ///< invalid = note colour lightened
        bool noteLabels = false;          ///< Note names inside notes that are wide enough
        QColor noteLabelColor = QColor(20, 20, 20);

        // Track control buttons in the Arrangement header
        QColor muteOn = QColor(92, 160, 247), muteOnBottom = QColor(59, 125, 221);
        QColor soloOn = QColor(250, 214, 92), soloOnBottom = QColor(232, 186, 48);
        QColor soloOnText = QColor(40, 32, 8);

        QColor instrumentFill, instrumentBorder; ///< Track instrument button (invalid = Logic's)

        // Fonts (bundled, freely licensed) and Final Fantasy window styling
        QString fontFamily;               ///< Whole-UI font (empty = system font)
        QString headingFamily;            ///< Track and region names, menu bar, group titles
        int fontPixelSize = 0;            ///< 0 = keep the size
        bool ff7Window = false;           ///< FF7-style windows: four-corner colour blend, silver frame

        QColor iconTint;                  ///< invalid = original (black) icons
        QColor glyph;                     ///< Painted button glyphs (invalid = Logic's mapping)
        QColor caption;                   ///< Windows title bar colour
        QString extraStyleSheet;          ///< Appended to the application stylesheet
        QHash<QString, QString> extraWidgetStyleSheet; ///< Appended per panel objectName
        std::function<QColor(const QColor &)> post; ///< Final adjustment of every recoloured colour (FF Classic)
    };

    /** \brief The spec of a skin built on Logic, by its ApplicationTheme value. */
    const SkinSpec &skinSpec(int applicationTheme);

    /**
     * \brief Sets FF Classic's window corner colours (top-left, top-right,
     * bottom-left, bottom-right). Every blue in the FF Classic skin follows their
     * average, so the whole skin takes on the chosen colours.
     */
    void setFf7Corners(const QColor corners[4]);

    /**
     * \brief What an FF Classic colour would become with the given corners, without
     * changing the skin. Used for the cheap preview in the Window Colours dialog.
     */
    QColor ff7TintFor(const QColor &color, const QColor corners[4]);

    /** \brief Registers the bundled skin fonts with Qt (once). */
    void loadSkinFonts();

    /**
     * \brief Draws an FF7-style window: the four corner colours blended across the
     * rectangle, inside a rounded silver frame.
     */
    QImage ff7WindowImage(const QColor corners[4], int width, int height, bool frame);

    /**
     * \brief Stylesheet rules for FF7-style windows: windows are painted as one blend
     * of the four corner colours (see Appearance), so panels on top are see-through.
     */
    QString ff7WindowStyleSheet();

    /** \brief Recolours a Logic-skin colour for a skin built on Logic. */
    QColor recolor(const QColor &color, const SkinSpec &spec);

    /** \brief Maps every #RRGGBB / rgb() / rgba() colour in a stylesheet. */
    QString mapStyleSheetColors(const QString &styleSheet,
                                const std::function<QColor(const QColor &)> &map);

    QPalette getSkinPalette(const SkinSpec &spec);
    QString getSkinStyleSheet(const SkinSpec &spec);
    QString getSkinWidgetStyleSheet(const QString &objectName, const SkinSpec &spec);

}

#endif // THEMEPALETTES_H_
