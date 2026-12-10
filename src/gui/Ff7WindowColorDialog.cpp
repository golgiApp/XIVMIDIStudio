#include "Ff7WindowColorDialog.h"

#include "Appearance.h"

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
#include <QTimer>
#include <QVBoxLayout>

namespace {

// Repaints every window so the new blend shows at once, and shortly after the
// last change re-applies the skin so every blue in FF Classic follows the corners.
void refreshWindows() {
    const auto widgets = QApplication::allWidgets();
    for (QWidget *w : widgets) w->update();
    static QTimer *restyle = nullptr;
    if (!restyle) {
        restyle = new QTimer(qApp);
        restyle->setSingleShot(true);
        restyle->setInterval(150);
        QObject::connect(restyle, &QTimer::timeout, []() {
            Appearance::applyStyle();
            Appearance::forceColorRefresh();
        });
    }
    restyle->start();
}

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
        p.drawImage(rect(), Appearance::ff7WindowImage(size(), true));
        const QList<QColor> colors = Appearance::ff7WindowColors();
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
    auto *close = new QPushButton(tr("Close"), this);
    close->setDefault(true);
    buttons->addWidget(reset);
    buttons->addStretch(1);
    buttons->addWidget(close);
    layout->addLayout(buttons);

    const QStringList cornerNames = {tr("Top-left corner"), tr("Top-right corner"),
                                     tr("Bottom-left corner"), tr("Bottom-right corner")};
    auto showCorner = [=]() {
        const QColor c = Appearance::ff7WindowColors().value(preview->corner);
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
            QList<QColor> colors = Appearance::ff7WindowColors();
            colors[preview->corner] = QColor(sliders[0]->value(), sliders[1]->value(), sliders[2]->value());
            Appearance::setFf7WindowColors(colors);
            for (int j = 0; j < 3; ++j)
                values[j]->setText(QStringLiteral("%1").arg(sliders[j]->value(), 3, 10, QLatin1Char('0')));
            refreshWindows();
        });
    }
    connect(reset, &QPushButton::clicked, this, [=]() {
        Appearance::setFf7WindowColors(Appearance::defaultFf7WindowColors());
        showCorner();
        refreshWindows();
    });
    connect(close, &QPushButton::clicked, this, &QDialog::accept);
    connect(this, &QDialog::finished, this, []() { Appearance::save(); });
    showCorner();
}
