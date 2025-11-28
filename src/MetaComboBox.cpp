#include "MetaControls/MetaComboBox.h"

MetaComboBox::MetaComboBox(QWidget* parent)
    : QComboBox(parent), m_focusProgress(0), m_arrowAngle(0) {
    if (auto view = qobject_cast<QWidget*>(this->view())) {
        view->window()->setAttribute(Qt::WA_TranslucentBackground);
    }
    m_anim = new QPropertyAnimation(this, "focusProgress", this);
    m_anim->setStartValue(0);
    m_anim->setEndValue(1);
    m_anim->setDuration(200);

    m_arrowAnim = new QPropertyAnimation(this, "arrowAngle", this);
    m_arrowAnim->setStartValue(0);
    m_arrowAnim->setEndValue(180);
    m_arrowAnim->setDuration(200);
    installLineEditFilter();
}

qreal MetaComboBox::focusProgress() const {
    return m_focusProgress;
}

void MetaComboBox::setFocusProgress(qreal p) {
    m_focusProgress = p; update();
}

qreal MetaComboBox::arrowAngle() const {
    return m_arrowAngle;
}

void MetaComboBox::setArrowAngle(qreal a) {
    m_arrowAngle = a; update();
}

void MetaComboBox::setEditable(bool editable) {
    QComboBox::setEditable(editable);
    installLineEditFilter();
    if (editable && lineEdit()) {
        // 修正 editable 时的文字位置
        lineEdit()->setStyleSheet("QLineEdit { background: transparent; border: none; padding: 0px 0px 0px 4px; selection-background-color: #0067C0; }");
    }
    update();
}

void MetaComboBox::showPopup() {
    m_arrowAnim->setDirection(QAbstractAnimation::Forward);
    m_arrowAnim->start();
    QComboBox::showPopup();
}

void MetaComboBox::hidePopup() {
    m_arrowAnim->setDirection(QAbstractAnimation::Backward);
    m_arrowAnim->start();
    QComboBox::hidePopup();
}

void MetaComboBox::focusInEvent(QFocusEvent* e) {
    m_anim->setDirection(QAbstractAnimation::Forward);
    m_anim->start();
    QComboBox::focusInEvent(e);
}

void MetaComboBox::focusOutEvent(QFocusEvent* e) {
    m_anim->setDirection(QAbstractAnimation::Backward);
    m_anim->start();
    QComboBox::focusOutEvent(e);
}

void MetaComboBox::enterEvent(QEnterEvent* e) {
    if (!hasFocus())
        update();
    QComboBox::enterEvent(e);
}

void MetaComboBox::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    QRectF rect(1, 1, width() - 2, height() - 2);

    // 1. 背景
    QBrush disableBgBrush = palette().brush(QPalette::Active, QPalette::Button);
    disableBgBrush.setColor(palette().color(QPalette::Active, QPalette::Button).darker(120));
    p.setBrush(isEnabled() ? palette().brush(QPalette::Active, QPalette::Base) : disableBgBrush);
    p.setPen(Qt::NoPen);
    p.drawRoundedRect(rect, 4, 4);

    // 2. 边框
    QColor borderColor = palette().color(QPalette::Active, QPalette::Dark);
    if (underMouse() && m_focusProgress < 0.1) borderColor = "#8D8D8D";
    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(borderColor, 1));
    p.drawRoundedRect(rect, 4, 4);

    // 3. 底部强调线 (Focus)
    if (m_focusProgress > 0.01 && isEnabled()) {
        p.setPen(Qt::NoPen);
        p.setBrush(palette().brush(QPalette::Active, QPalette::Accent));
        qreal lineHeight = 2.0 * m_focusProgress;
        QRectF lineRect(rect.left(), rect.bottom() - lineHeight + 1, rect.width(), lineHeight);
        p.save();
        QPainterPath clipPath; clipPath.addRoundedRect(rect, 4, 4); p.setClipPath(clipPath);
        p.drawRect(lineRect);
        p.restore();
    }

    p.save();
    qreal arrowX = width() - 10;
    qreal arrowY = height() / 2.0 + 1.0;

    p.translate(arrowX, arrowY);
    p.rotate(m_arrowAngle);

    QPainterPath arrowPath;
    // 稍微把箭头画扁一点点，更精致
    arrowPath.moveTo(-4.5, -2.5);
    arrowPath.lineTo(0, 2);
    arrowPath.lineTo(4.5, -2.5);

    p.setPen(QPen(palette().color(QPalette::Active, QPalette::WindowText), 1.2));
    p.setBrush(Qt::NoBrush);
    p.drawPath(arrowPath);
    p.restore();

    // 5. 绘制文字 (仅非编辑模式)
    if (!isEditable()) {
        // 调整文字边距，与 SpinBox 对齐
        QRect textRect = this->rect().adjusted(8, 0, -30, 0);
        p.setPen(isEnabled() ? palette().color(QPalette::Active, QPalette::ButtonText) : palette().color(QPalette::Inactive, QPalette::ButtonText));

        QString text = currentText();
        if (text.isEmpty() && count() > 0) text = itemText(currentIndex());


        p.drawText(textRect, Qt::AlignLeft | Qt::AlignVCenter, fontMetrics().elidedText(text, Qt::ElideRight, textRect.width()));
    }
}

bool MetaComboBox::eventFilter(QObject* obj, QEvent* e) {
    if (obj == lineEdit()) {
        if (e->type() == QEvent::FocusIn) {
            m_anim->setDirection(QAbstractAnimation::Forward);
            m_anim->start();
        }
        else if (e->type() == QEvent::FocusOut) {
            m_anim->setDirection(QAbstractAnimation::Backward);
            m_anim->start();
        }
    }
    return QComboBox::eventFilter(obj, e);
}

void MetaComboBox::installLineEditFilter() {
    if (lineEdit()) {
        lineEdit()->installEventFilter(this);
        lineEdit()->setStyleSheet("QLineEdit { background: transparent; border: none; padding: 0px; }");
    }
}