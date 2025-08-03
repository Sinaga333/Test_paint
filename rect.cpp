#include "rect.h"

Rect::Rect(QRect r)
    :Shape(r)
{
    calc_center();
}

Rect::Rect()
    :Shape()
{
}

void Rect::draw(QPainter *p)
{
    p->drawRect(r);
    calc_center();
}

QString Rect::type_name()
{
    return "Rect";
}
