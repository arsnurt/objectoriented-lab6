#ifndef CGROUP_H
#define CGROUP_H
#pragma once

#include "cshape.h"
#include "cstorage.h"

#include <memory>

class CGroup : public CShape
{
public:
    CGroup();

    void addChild(std::unique_ptr<CShape> child);
    void draw(QPainter& painter) const override;
    bool contains(const QPointF& point) const override;
    QRectF bounds() const override;

private:
    CStorage<std::unique_ptr<CShape>> children_;
};

#endif // CGROUP_H
