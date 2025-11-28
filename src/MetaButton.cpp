#include "MetaControls/MetaButton.h"

MetaButton::MetaButton(QWidget* parent):
    QPushButton(parent), m_hoverProgress(0), m_clickProgress(0) {
    setMouseTracking(true);
    setMinimumSize(80, 30); // Win11 标准高度通常是 30-32px
    setCursor(Qt::PointingHandCursor);

    m_hoverAnim = new QPropertyAnimation(this, "hoverProgress", this);
    m_hoverAnim->setStartValue(0);
    m_hoverAnim->setEndValue(1);
    m_hoverAnim->setDuration(100); // Windows 动画很快
    m_hoverAnim->setEasingCurve(QEasingCurve::OutQuad);

    m_clickAnim = new QPropertyAnimation(this, "clickProgress", this);
    m_clickAnim->setStartValue(0);
    m_clickAnim->setEndValue(1);
    m_clickAnim->setDuration(60);
    m_clickAnim->setEasingCurve(QEasingCurve::OutQuad);
}

MetaButton::MetaButton(const QString& text, QWidget* parent)
    : MetaButton(parent) {
    this->setText(text);
}

qreal MetaButton::hoverProgress() const {
    return m_hoverProgress;
}

void MetaButton::setHoverProgress(qreal p) {
    m_hoverProgress = p;
    update();
}

qreal MetaButton::clickProgress() const {
    return m_clickProgress;
}

void MetaButton::setClickProgress(qreal p) {
    m_clickProgress = p;
    update();
}

void MetaButton::enterEvent(QEnterEvent*) {
    m_hoverAnim->setDirection(QAbstractAnimation::Forward);
    m_hoverAnim->start();
}

void MetaButton::leaveEvent(QEvent*) {
    m_hoverAnim->setDirection(QAbstractAnimation::Backward);
    m_hoverAnim->start();
}

void MetaButton::mousePressEvent(QMouseEvent* e) {
    m_hoverAnim->setCurrentTime(m_hoverAnim->duration());
    m_clickAnim->setDirection(QAbstractAnimation::Forward);
    m_clickAnim->start();

    QPushButton::mousePressEvent(e);
}

void MetaButton::mouseReleaseEvent(QMouseEvent* e) {
    m_clickAnim->setDirection(QAbstractAnimation::Backward);
    m_clickAnim->start();

    QPushButton::mouseReleaseEvent(e);
}

void MetaButton::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    // 1. 状态判定
    bool isHover = m_hoverProgress > 0.01;
    bool isPress = m_clickProgress > 0.01;

    // 2. 颜色计算 (Windows 风格)
    QColor bg = palette().color(QPalette::Active, QPalette::Button);
    QColor borderTop = palette().color(QPalette::Active, QPalette::Dark);
    QColor borderBot = palette().color(QPalette::Active, QPalette::Shadow);

    if (isPress) {
        bg = palette().color(QPalette::Active, QPalette::Button).darker(120);
        borderTop = palette().color(QPalette::Active, QPalette::Dark); // 按下时底部阴影消失
        borderBot = palette().color(QPalette::Active, QPalette::Dark);
    }
    else if (isHover) {
        bg = palette().color(QPalette::Active, QPalette::Button).darker(110);
    }

    // 缩放效果 (Windows 按下有微小缩放)
    qreal scale = 1.0 - (m_clickProgress * 0.025);
    p.save();
    p.translate(width() / 2, height() / 2);
    p.scale(scale, scale);
    p.translate(-width() / 2, -height() / 2);

    QRectF rect(1, 1, width() - 2, height() - 2);
    QPainterPath path;
    path.addRoundedRect(rect, 4, 4); // Win11 标准 4px 圆角

    // 3. 绘制背景
    p.setBrush(bg);
    p.setPen(Qt::NoPen);
    p.drawPath(path);

    // 4. 绘制边框 (模拟光照：上浅下深)
    // 我们用 LinearGradient 来模拟这个边框渐变
    QLinearGradient borderGrad(0, 0, 0, height());
    borderGrad.setColorAt(0.0, borderTop);
    borderGrad.setColorAt(1.0, borderBot);

    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(borderGrad, 1));
    p.drawPath(path);

    // 5. 绘制文字
    p.setPen(isEnabled() ? palette().color(QPalette::Active, QPalette::ButtonText) : palette().color(QPalette::Inactive, QPalette::ButtonText));
    p.setFont(font());
    p.drawText(rect, Qt::AlignCenter, text());

    p.restore();
}
