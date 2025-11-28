#ifndef METACONTROLS_METABUTTON_H
#define METACONTROLS_METABUTTON_H

#include <QPushButton>
#include <QPainter>
#include <QPainterPath>
#include <QPropertyAnimation>
#include <QEvent>
#include "MetaControls_global.h"

class METACONTROLS_EXPORT MetaButton: public QPushButton {
    Q_OBJECT

    Q_PROPERTY(qreal hoverProgress READ hoverProgress WRITE setHoverProgress)
    Q_PROPERTY(qreal clickProgress READ clickProgress WRITE setClickProgress)

public:
    explicit MetaButton(QWidget* parent = nullptr);

    explicit MetaButton(const QString& text, QWidget* parent = nullptr);

    qreal hoverProgress() const;
    void setHoverProgress(qreal p);

    qreal clickProgress() const;
    void setClickProgress(qreal p);

protected:
    void enterEvent(QEnterEvent*) override;
    void leaveEvent(QEvent*) override;
    void mousePressEvent(QMouseEvent* e) override;
    void mouseReleaseEvent(QMouseEvent* e) override;

    void paintEvent(QPaintEvent*) override;

private:
    qreal m_hoverProgress;
    qreal m_clickProgress;
    QPropertyAnimation* m_hoverAnim;
    QPropertyAnimation* m_clickAnim;
};

#endif // METABUTTON_H
