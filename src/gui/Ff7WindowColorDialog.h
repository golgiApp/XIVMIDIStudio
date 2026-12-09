#ifndef FF7WINDOWCOLORDIALOG_H_
#define FF7WINDOWCOLORDIALOG_H_

#include <QDialog>

/**
 * \brief FF Classic window colours, modelled on Final Fantasy VII's Config menu:
 * choose one of the window's four corners, then set its red, green and blue
 * (0-255). The window blends smoothly between the four corners. Changes show
 * immediately and are saved when the dialog closes.
 */
class Ff7WindowColorDialog : public QDialog {
public:
    explicit Ff7WindowColorDialog(QWidget *parent = nullptr);
};

#endif // FF7WINDOWCOLORDIALOG_H_
