#ifndef RECT_H
#define RECT_H

#include <shape.h>

class Rect : public Shape
{
public:
    Rect(QRect r);
    Rect();
    void draw(QPainter* p);
    QString type_name();
};

#endif // RECT_H
