#include "triangle.h"

Triangle::Triangle(QRect r)
    :Shape(r)
{
    calc_center();
}

void Triangle::draw(QPainter *p)
{
    QPolygon polya;
    polya << QPoint(r.x(), r.y()+r.height()) //left
          << QPoint(r.x()+r.width(), r.y()+r.height())//right
          <<QPoint(r.x()+r.width()/2, r.y()); //top
    p->drawPolygon(polya);
    calc_center();
}

bool Triangle::is_it_me(QPoint &p)
{
    QPolygon polya;
    polya << QPoint(r.x(), r.y()+r.height()) //left
          << QPoint(r.x()+r.width(), r.y()+r.height())//right
          <<QPoint(r.x()+r.width()/2, r.y()); //top
    return polya.containsPoint(p, Qt::OddEvenFill);
}

QString Triangle::type_name()
{
    return "Triangle";
}
