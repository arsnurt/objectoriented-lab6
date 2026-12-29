#include "widget.h"
#include "ccircle.h"
#include "crectangle.h"
#include <QMouseEvent>
#include <QPainter>
#include <QKeyEvent>
#include <QColorDialog>

Widget::Widget(QWidget* parent)
    : QWidget(parent)
{
    resize(640, 480);
    setFocusPolicy(Qt::StrongFocus);

}

Widget::~Widget() = default;

void Widget::mousePressEvent(QMouseEvent* event)
{
    if (event->button() != Qt::LeftButton) {
        QWidget::mousePressEvent(event);
        return;
    }

    const QPointF click = event->position();
    const QRectF workspace{rect()};

    if (tool_ == Tool::Select) {
        const bool extend = event->modifiers().testFlag(Qt::ControlModifier);
        scene_.selectAt(click, extend);
    } else if (tool_ == Tool::Circle) {
        scene_.add(std::make_unique<CCircle>(click, 30.0), workspace);
    } else {
        scene_.add(std::make_unique<CRectangle>(click, 90.0, 50.0), workspace);
    }

    refreshCanvas();
}


void Widget::paintEvent(QPaintEvent*)
{
    QPainter painter(this);

    for (std::size_t i = 0; i < scene_.size(); ++i) {
        const CShape& shape = scene_.at(i);
        shape.draw(painter, shape.isSelected());
    }
}

void Widget::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Delete || event->key() == Qt::Key_Backspace) {
        scene_.removeSelected();
        refreshCanvas();
        event->accept();
        return;
    }

    const int key = event->key();
    if (key == Qt::Key_Plus || key == Qt::Key_Equal || key == Qt::Key_Minus) {
        constexpr qreal scaleStep = 1.1;
        const qreal factor = (key == Qt::Key_Minus)
                                 ? 1.0 / scaleStep
                                 : scaleStep;

        if (scene_.scaleSelected(factor, QRectF{rect()})) {
            refreshCanvas();
        }

        event->accept();
        return;
    }

    constexpr qreal step = 5.0;
    QPointF delta;

    switch (event->key()) {
    case Qt::Key_Left:  delta = QPointF{-step, 0.0}; break;
    case Qt::Key_Right: delta = QPointF{step, 0.0};  break;
    case Qt::Key_Up:    delta = QPointF{0.0, -step}; break;
    case Qt::Key_Down:  delta = QPointF{0.0, step};  break;
    default:
        QWidget::keyPressEvent(event);
        return;
    }

    if (scene_.moveSelected(delta, QRectF{rect()})) {
        refreshCanvas();
    }

    event->accept();
}


void Widget::refreshCanvas()
{
    setMinimumSize(scene_.minimumCanvasSize());
    update();
}
void Widget::chooseColor()
{
    const QColor initial = scene_.selectedColor();
    if (!initial.isValid()) {
        return;
    }

    const QColor color = QColorDialog::getColor(
        initial, this, QStringLiteral("Цвет выделенных фигур"));

    if (color.isValid()) {
        scene_.setSelectedColor(color);
        update();
    }
}

void Widget::groupSelection()
{
    if (scene_.groupSelected()) {
        refreshCanvas();
    }
}

void Widget::ungroupSelection()
{
    if (scene_.ungroupSelected()) {
        refreshCanvas();
    }
}
