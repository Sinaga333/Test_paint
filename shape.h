#ifndef SHAPE_H
#define SHAPE_H

#include <QObject>
#include <QWidget>
#include <QPainter>
#include <vector>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QFile>
class Shape
{
protected:
    QRect r;
    QPoint* center = NULL;
public:
    virtual void draw(QPainter* p) = 0;

    void new_size(QPoint& point);
    virtual bool is_it_me(QPoint& p);

    void calc_center();
    QPoint* my_center();
    void move(QPoint& p);

    virtual QString type_name() = 0;

    static void save_shapes(std::vector<Shape*>& shapes);
    QJsonObject to_json();
    virtual void from_json(const QJsonObject& obj, QString& type);

    Shape(QRect r);
    Shape();

    QRect get_rect();
};

#endif // SHAPE_H
