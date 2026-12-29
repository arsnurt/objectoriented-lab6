#include "cgroup.h"

#include <cstddef>
#include <utility>

CGroup::CGroup()
    : CShape(QRectF{})
{
}

void CGroup::addChild(std::unique_ptr<CShape> child)
{
    children_.add(std::move(child));
}

void CGroup::draw(QPainter& painter) const
{
    for (std::size_t i = 0; i < children_.size(); ++i) {
        children_.at(i)->draw(painter);
    }
}

bool CGroup::contains(const QPointF& point) const
{
    for (std::size_t i = 0; i < children_.size(); ++i) {
        if (children_.at(i)->contains(point)) {
            return true;
        }
    }

    return false;
}

QRectF CGroup::bounds() const
{
    if (children_.size() == 0) {
        return {};
    }

    QRectF result = children_.at(0)->bounds();

    for (std::size_t i = 1; i < children_.size(); ++i) {
        result = result.united(children_.at(i)->bounds());
    }

    return result;
}
