#include <QApplication>
#include <QWidget>
#include <QStyleHints>
#include <QStyle>
#include "MetaControls.h"

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    a.styleHints()->setColorScheme(Qt::ColorScheme::Light);
    a.setPalette(MetaControls::metaPalette(a.palette()));

    QWidget w;
    w.show();

    MetaButton* button = new MetaButton("Click me!", &w);
    button->move(100, 100);
    button->show();

    MetaComboBox* combo = new MetaComboBox(&w);
    combo->addItem("item 1");
    combo->addItem("item 2");
    combo->move(100, 200);
    combo->show();

    return a.exec();
}