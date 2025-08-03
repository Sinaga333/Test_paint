#include "line.h"

Line::Line(QPoint* p1)
    :p1(p1)
{

}

Line::Line()
{
    this->p1 = NULL;
    this->p2 = NULL;
}

void Line::add_p1(QPoint *p1)
{
    qDebug("add p1");
    if(this->p1 != NULL)
    {
        delete this->p1;
    }
    this->p1 = p1;
}

void Line::add_p2(QPoint *p2)
{
     qDebug("add p2");
    if(this->p2 != NULL)
    {
        delete this->p2;
    }
    this->p2 = p2;
}

void Line::add_t_p2(QPoint p2)
{
    *(this->p2) = p2;
    qDebug("add t p2");
}

void Line::draw(QPainter *p)
{
    if(p1 != NULL && p2 != NULL)
    {
        p->drawLine(*p1, *p2);
    }
}



bool Line::good_point(QPoint *p)
{
    if(*p1 != *p)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool Line::exist_point(QPoint *p)
{
    if(p == p1 || p == p2)
    {
        return true;
    }
    else
    {
        return false;
    }
}

QPoint* Line::get_p1()
{
    return p1;
}

QPoint* Line::get_p2()
{
    return p2;
}

void Line::save_lines(std::vector<Line *> lines)
{
    QJsonArray arr;
    for(Line* line: lines)
    {
        arr.append(line->to_json());
    }
    QJsonDocument doc(arr);

    QFile file("Lines.json");
    if(file.open(QIODevice::WriteOnly))
    {
        file.write(doc.toJson());
        file.close();
    }
}

QJsonObject Line::to_json()
{
    QJsonObject obj;
    obj["x1"] = p1->x();
    obj["y1"] = p1->y();
    obj["x2"] = p2->x();
    obj["y2"] = p2->y();
    return obj;
}

std::vector<Line *> Line::load_lines(std::vector<QPoint *> centers)
{
    std::vector<Line *> lines;
    QFile file("Lines.json");
    if(file.open(QIODevice::ReadOnly))
    {
        QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
        QJsonArray arr = doc.array();
        for(const QJsonValue& val : arr)
        {
            Line line;
            QPoint point1, point2;
            QJsonObject obj = val.toObject();
            point1.setX(obj["x1"].toInt());
            point1.setY(obj["y1"].toInt());
            point2.setX(obj["x2"].toInt());
            point2.setY(obj["y2"].toInt());
            for(QPoint* center: centers)
            {
                if(point1 == *center)
                {
                     qDebug("point1 == *center");
                    line.add_p1(center);
                }
                if(point2 == *center)
                {
                     qDebug("point2 == *center");
                    line.add_p2(center);
                }
            }
            if(line.get_p1() != NULL && line.get_p2() != NULL)
            {
                qDebug("lines.push_back(new Line(line));");
                lines.push_back(new Line(line));
            }
        }
        file.close();
        qDebug("file.close();");
    }
    return lines;
}
