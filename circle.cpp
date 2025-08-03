#include "circle.h"

Circle::Circle(QRect r)
    :Shape(r)
{
    calc_center();
}

void Circle::draw(QPainter *p)
{
    p->drawRoundedRect(r, 100, 100);
    calc_center();
}

QString Circle::type_name()
{
    return "Circle";
}
