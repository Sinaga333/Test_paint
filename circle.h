#ifndef CIRCLE_H
#define CIRCLE_H

#include <shape.h>

class Circle : public Shape
{

public:
    Circle(QRect r);
    void draw(QPainter* p);
    QString type_name();
};

#endif // CIRCLE_H
