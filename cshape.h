#ifndef CSHAPE_H
#define CSHAPE_H
#pragma once
#include <QRectF>
#include <QColor>
#include <QPainter>
#include <QPen>
class QPointF;

class CShape
{
public:
    virtual ~CShape() = default;
    virtual void draw(QPainter& painter, bool highlighted) const = 0;
    virtual bool contains(const QPointF& point) const = 0;

    bool isSelected() const { return selected_; }
    void setSelected(bool selected) { selected_ = selected; }
    virtual QRectF bounds() const { return bounds_; }
    virtual void setBounds(const QRectF& bounds)
    {
        bounds_ = bounds;
    }



    static QRectF withOutlineMargin(const QRectF& bounds)
    {
        constexpr qreal margin = 1.0;
        return bounds.adjusted(-margin, -margin, margin, margin);
    }

    static bool fitsInside(const QRectF& candidate, const QRectF& workspace)
    {
        return candidate.isValid() && workspace.isValid()
        && workspace.contains(withOutlineMargin(candidate));
    }
    virtual QColor color() const { return color_; }
    virtual void setColor(const QColor& color) { color_ = color; }
    virtual bool meetsMinimumSize(const QRectF& candidate, qreal minimumExtent) const
    {
        return candidate.width() >= minimumExtent
               && candidate.height() >= minimumExtent;
    }



protected:
    explicit CShape(const QRectF& bounds) : bounds_(bounds) {}

    void applyPen(QPainter& painter, bool highlighted) const
    {
        QPen pen(color());
        pen.setStyle(highlighted ? Qt::DashLine : Qt::SolidLine);
        painter.setPen(pen);
    }



private:
    bool selected_ = false;
    QRectF bounds_;
    QColor color_{Qt::red};

};

#endif // CSHAPE_H
