#include "Ff7WindowColorDialog.h"

#include "Appearance.h"
#include "ThemePalettes.h"

#include <QApplication>
#include <functional>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPushButton>
#include <QSlider>
#include <QVBoxLayout>

namespace {

// The window preview: the four-corner blend with a handle on each corner.
// Clicking near a corner selects it, as the cursor does in FF7.
class CornerPreview : public QWidget {
public:
    explicit CornerPreview(QWidget *parent) : QWidget(parent) {
        setMinimumSize(260, 150);
        setCursor(Qt::PointingHandCursor);
        setToolTip(tr("Click a corner to choose its colour"));
    }
    int corner = 0;
    QList<QColor> colors; // the colours being edited, not yet applied
    std::function<void(int)> onCornerChanged;

protected:
    QRect handleRect(int i) const {
        const int s = 18;
        const int x = (i % 2 == 0) ? 4 : width() - s - 4;
        const int y = (i < 2) ? 4 : height() - s - 4;
        return QRect(x, y, s, s);
    }
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        const QColor corners[4] = {colors.value(0), colors.value(1), colors.value(2), colors.value(3)};
        p.drawImage(rect(), ThemePalettes::ff7WindowImage(corners, width(), height(), true));
        drawSample(p, corners);
        for (int i = 0; i < 4; ++i) {
            const QRect r = handleRect(i);
            p.setPen(QPen(i == corner ? QColor(Qt::white) : QColor(150, 150, 165), i == corner ? 2.5 : 1.2));
            p.setBrush(colors.value(i));
            p.drawRoundedRect(QRectF(r).adjusted(1, 1, -1, -1), 3, 3);
        }
        // A small pointer next to the chosen corner, like FF7's glove cursor.
        const QRect r = handleRect(corner);
        const bool left = corner % 2 == 0;
        const QPointF tip(left ? r.right() + 4 : r.left() - 4, r.center().y());
        const qreal dir = left ? 1 : -1;
        QPainterPath arrow;
        arrow.moveTo(tip);
        arrow.lineTo(tip.x() + 12 * dir, tip.y() - 6);
        arrow.lineTo(tip.x() + 12 * dir, tip.y() + 6);
        arrow.closeSubpath();
        p.setPen(QPen(QColor(60, 60, 70), 1));
        p.setBrush(QColor(240, 240, 246));
        p.drawPath(arrow);
    }
    // A small sample of FF Classic controls (a button, a slider and a ruler strip)
    // tinted with the colours being edited, so the result can be judged before
    // it is applied to the whole app.
    void drawSample(QPainter &p, const QColor corners[4]) const {
        const auto tint = [&](const QColor &c) { return ThemePalettes::ff7TintFor(c, corners); };
        const QRectF area(width() * 0.18, height() * 0.30, width() * 0.64, height() * 0.44);
        const QColor silver(200, 204, 214);
        // Ruler strip
        const QRectF ruler(area.left(), area.top(), area.width(), area.height() * 0.22);
        p.setPen(Qt::NoPen);
        p.setBrush(tint(QColor(14, 34, 92)));
        p.drawRect(ruler);
        p.setPen(QPen(tint(QColor(70, 120, 210)), 1));
        for (int i = 1; i < 8; ++i) {
            const qreal x = ruler.left() + ruler.width() * i / 8.0;
            p.drawLine(QPointF(x, ruler.bottom() - ruler.height() * 0.45), QPointF(x, ruler.bottom()));
        }
        // Button
        const QRectF button(area.left(), area.top() + area.height() * 0.38, area.width() * 0.42, area.height() * 0.30);
        p.setPen(QPen(silver, 1.2));
        p.setBrush(tint(QColor(10, 50, 150)));
        p.drawRoundedRect(button, 4, 4);
        p.setPen(Qt::white);
        p.drawText(button, Qt::AlignCenter, tr("Button"));
        // Slider
        const qreal sy = button.center().y();
        const QRectF groove(area.left() + area.width() * 0.52, sy - 2, area.width() * 0.48, 4);
        p.setPen(Qt::NoPen);
        p.setBrush(tint(QColor(10, 26, 70)));
        p.drawRoundedRect(groove, 2, 2);
        QRectF filled = groove;
        filled.setWidth(groove.width() * 0.6);
        p.setBrush(tint(QColor(80, 150, 240)));
        p.drawRoundedRect(filled, 2, 2);
        p.setBrush(silver);
        p.drawEllipse(QPointF(filled.right(), sy), 5, 5);
        // Note
        const QRectF note(area.left() + area.width() * 0.10, area.bottom() - area.height() * 0.16, area.width() * 0.34,
                          area.height() * 0.12);
        p.setPen(Qt::NoPen);
        p.setBrush(tint(QColor(90, 160, 250)));
        p.drawRect(note);
    }
    void mousePressEvent(QMouseEvent *e) override {
        const QPointF pos = e->position();
        const int i = (pos.x() < width() / 2.0 ? 0 : 1) + (pos.y() < height() / 2.0 ? 0 : 2);
        if (i != corner) {
            corner = i;
            if (onCornerChanged) onCornerChanged(i);
            update();
        }
    }
};

} // namespace

Ff7WindowColorDialog::Ff7WindowColorDialog(QWidget *parent) : QDialog(parent) {
    setWindowTitle(tr("Window Colours"));
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(16, 14, 16, 14);
    layout->setSpacing(10);

    auto *title = new QLabel(tr("Select colours for the window"), this);
    QFont titleFont = title->font();
    titleFont.setPointSizeF(titleFont.pointSizeF() + 2);
    title->setFont(titleFont);
    layout->addWidget(title);

    auto *preview = new CornerPreview(this);
    preview->colors = Appearance::ff7WindowColors();
    layout->addWidget(preview, 1);

    auto *cornerLabel = new QLabel(this);
    layout->addWidget(cornerLabel);

    auto *grid = new QGridLayout();
    grid->setHorizontalSpacing(8);
    const char *names[] = {"R", "G", "B"};
    const char *tints[] = {"#E05050", "#50C060", "#5080F0"};
    QSlider *sliders[3];
    QLabel *values[3];
    for (int c = 0; c < 3; ++c) {
        auto *name = new QLabel(QString::fromLatin1(names[c]), this);
        name->setStyleSheet(QStringLiteral("QLabel { color:%1; font-weight:700; }").arg(QLatin1String(tints[c])));
        sliders[c] = new QSlider(Qt::Horizontal, this);
        sliders[c]->setRange(0, 255);
        sliders[c]->setMinimumWidth(200);
        values[c] = new QLabel(this);
        values[c]->setMinimumWidth(30);
        grid->addWidget(name, c, 0);
        grid->addWidget(values[c], c, 1);
        grid->addWidget(sliders[c], c, 2);
    }
    layout->addLayout(grid);

    auto *buttons = new QHBoxLayout();
    auto *reset = new QPushButton(tr("Default"), this);
    auto *cancel = new QPushButton(tr("Cancel"), this);
    auto *apply = new QPushButton(tr("Apply"), this);
    auto *ok = new QPushButton(tr("OK"), this);
    ok->setDefault(true);
    apply->setEnabled(false);
    buttons->addWidget(reset);
    buttons->addStretch(1);
    buttons->addWidget(cancel);
    buttons->addWidget(apply);
    buttons->addWidget(ok);
    layout->addLayout(buttons);

    const QStringList cornerNames = {tr("Top-left corner"), tr("Top-right corner"),
                                     tr("Bottom-left corner"), tr("Bottom-right corner")};
    auto showCorner = [=]() {
        const QColor c = preview->colors.value(preview->corner);
        const int rgb[3] = {c.red(), c.green(), c.blue()};
        for (int i = 0; i < 3; ++i) {
            const QSignalBlocker block(sliders[i]);
            sliders[i]->setValue(rgb[i]);
            values[i]->setText(QStringLiteral("%1").arg(rgb[i], 3, 10, QLatin1Char('0')));
        }
        cornerLabel->setText(cornerNames.at(preview->corner));
    };
    preview->onCornerChanged = [=](int) { showCorner(); };
    for (int i = 0; i < 3; ++i) {
        connect(sliders[i], &QSlider::valueChanged, this, [=](int) {
            preview->colors[preview->corner] = QColor(sliders[0]->value(), sliders[1]->value(), sliders[2]->value());
            for (int j = 0; j < 3; ++j)
                values[j]->setText(QStringLiteral("%1").arg(sliders[j]->value(), 3, 10, QLatin1Char('0')));
            apply->setEnabled(preview->colors != Appearance::ff7WindowColors());
            preview->update(); // only the preview repaints while dragging
        });
    }
    connect(reset, &QPushButton::clicked, this, [=]() {
        preview->colors = Appearance::defaultFf7WindowColors();
        showCorner();
        apply->setEnabled(preview->colors != Appearance::ff7WindowColors());
        preview->update();
    });
    connect(apply, &QPushButton::clicked, this, [=]() {
        applyColors(preview->colors);
        apply->setEnabled(false);
    });
    connect(ok, &QPushButton::clicked, this, [=]() {
        if (preview->colors != Appearance::ff7WindowColors()) applyColors(preview->colors);
        accept();
    });
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
    showCorner();
}

void Ff7WindowColorDialog::applyColors(const QList<QColor> &colors) {
    QApplication::setOverrideCursor(Qt::WaitCursor);
    Appearance::setFf7WindowColors(colors);
    Appearance::applyStyle();
    Appearance::forceColorRefresh();
    const auto widgets = QApplication::allWidgets();
    for (QWidget *w : widgets) w->update();
    Appearance::save();
    QApplication::restoreOverrideCursor();
}
