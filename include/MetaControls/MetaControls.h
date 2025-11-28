#ifndef METACONTROLS_METACONTROLS_H
#define METACONTROLS_METACONTROLS_H

#include "MetaControls_global.h"
#include <QColor>
#include <QPalette>

class METACONTROLS_EXPORT MetaControls {
public:
    static QPalette metaPalette(const QPalette& pal);

    static QColor metaMixColor(const QColor& a, const QColor& b, qreal ratio);
};

#endif
