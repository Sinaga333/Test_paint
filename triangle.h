#ifndef TRIANGLE_H
#define TRIANGLE_H

#include <shape.h>

class Triangle : public Shape
{
public:
    Triangle(QRect r);
    void draw(QPainter* p);
    bool is_it_me(QPoint& p);
    QString type_name();
};

#endif // TRIANGLE_H
