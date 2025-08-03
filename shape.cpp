#include "shape.h"

void Shape::new_size(QPoint &point)
{
    r.setSize(QSize(
        point.x() - r.x(),
        point.y() - r.y()
        ));
}

bool Shape::is_it_me(QPoint& p)
{
   return r.contains(p);
}

void Shape::calc_center()
{
    if (center == NULL)
    {
        center = new QPoint(r.center());
    }
    else
    {
        center->rx() = r.center().x();
        center->ry() = r.center().y();
    }
}

QPoint *Shape::my_center()
{
    return center;
}

void Shape::move(QPoint &p)
{
    r.moveTo(p.x(), p.y());
}

void Shape::from_json(const QJsonObject& obj, QString& type)
{
    type = obj["type"].toString();
    QPoint point(obj["x"].toInt(), obj["y"].toInt());
    QSize size(obj["size_x"].toInt(), obj["size_y"].toInt());
    r = QRect(point, size);
}

void Shape::save_shapes(std::vector<Shape *> &shapes)
{
    QJsonArray arr;
    for(Shape* shape : shapes)
    {
        arr.append(shape->to_json());
    }
    QJsonDocument doc(arr);

    QFile file("Shapes.json");
    if(file.open(QIODevice::WriteOnly))
    {
        file.write(doc.toJson());
        file.close();
    }
}

QJsonObject Shape::to_json()
{
    QJsonObject obj;
    obj["type"] = type_name();
    obj["x"] = r.x();
    obj["y"] = r.y();
    obj["size_x"] = r.width();
    obj["size_y"] = r.height();
    return obj;
}

Shape::Shape(QRect r)
    : r(r)
{
}

Shape::Shape()
{

}


QRect Shape::get_rect()
{
    return r;
}
