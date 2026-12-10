#ifndef FF7WINDOWCOLORDIALOG_H_
#define FF7WINDOWCOLORDIALOG_H_

#include <QDialog>

/**
 * \brief FF Classic window colours, modelled on Final Fantasy VII's Config menu:
 * choose one of the window's four corners, then set its red, green and blue
 * (0-255). The window blends smoothly between the four corners. While the
 * sliders move, only the dialog's own preview changes, which is cheap; Apply or
 * OK recolours the whole app once, and Cancel leaves it as it was.
 */
class Ff7WindowColorDialog : public QDialog {
public:
    explicit Ff7WindowColorDialog(QWidget *parent = nullptr);

    /** \brief Recolours the whole app with the given corners and saves them. */
    static void applyColors(const QList<QColor> &colors);
};

#endif // FF7WINDOWCOLORDIALOG_H_
