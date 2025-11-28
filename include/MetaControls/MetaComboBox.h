#ifndef METACOMBOBOX_H
#define METACOMBOBOX_H

#include <QComboBox>
#include <QLineEdit>
#include <QListView>
#include <QPainter>
#include <QPainterPath>
#include <QPropertyAnimation>
#include <QEvent>
#include "MetaControls_global.h"

class METACONTROLS_EXPORT MetaComboBox: public QComboBox {
    Q_OBJECT
        
    Q_PROPERTY(qreal focusProgress READ focusProgress WRITE setFocusProgress)
    Q_PROPERTY(qreal arrowAngle READ arrowAngle WRITE setArrowAngle)

public:
    explicit MetaComboBox(QWidget* parent = nullptr);

    qreal focusProgress() const;
    void setFocusProgress(qreal p);
    qreal arrowAngle() const;
    void setArrowAngle(qreal a);

    void setEditable(bool editable);

    void showPopup() override;
    void hidePopup() override;

protected:
    void focusInEvent(QFocusEvent* e) override;
    void focusOutEvent(QFocusEvent* e) override;
    void enterEvent(QEnterEvent* e) override;

    void paintEvent(QPaintEvent*) override;

private:
    bool eventFilter(QObject* obj, QEvent* e) override;
    void installLineEditFilter();

    qreal m_focusProgress;
    qreal m_arrowAngle;
    QPropertyAnimation* m_anim;
    QPropertyAnimation* m_arrowAnim;
};

#endif // METACOMBOBOX_H
