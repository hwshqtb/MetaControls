#include "MetaControls/MetaControls.h"

QPalette MetaControls::metaPalette(const QPalette& pal) {
    QPalette p = pal;
    p.setColor(QPalette::Accent, QColor(0x00, 0x67, 0xC0));
    p.setColor(QPalette::ButtonText, QColor(0x1A, 0x1A, 0x1A));
    p.setColor(QPalette::WindowText, QColor(0x5D, 0x5D, 0x5D));
    p.setColor(QPalette::Base, QColor(0xFF, 0xFF, 0xFF));
    p.setColor(QPalette::Button, QColor(0xFB, 0xFB, 0xFB));
    p.setColor(QPalette::Mid, QColor(0xD1, 0xD1, 0xD1));
    p.setColor(QPalette::Dark, QColor(0xB1, 0xB1, 0xB1));
    p.setColor(QPalette::Shadow, QColor(0x8D, 0x8D, 0x8D));
    return p;
}

QColor MetaControls::metaMixColor(const QColor& a, const QColor& b, qreal ratio) {
    int r = a.red() + (b.red() - a.red()) * ratio;
    int g = a.green() + (b.green() - a.green()) * ratio;
    int b_ = a.blue() + (b.blue() - a.blue()) * ratio;
    int alpha = a.alpha() + (b.alpha() - a.alpha()) * ratio;
    return QColor(r, g, b_, alpha);
}
