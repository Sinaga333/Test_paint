#ifndef LINE_H
#define LINE_H

#include <QObject>
#include <QWidget>
#include <QLine>
#include <QPoint>
#include <QPainter>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QFile>

class Line
{
    QPoint* p1;
    QPoint* p2 = NULL;
public:
    Line(QPoint* p1);
    Line();

    void add_p1(QPoint* p1);
    void add_p2(QPoint* p2);
    void add_t_p2(QPoint p2);
    void draw(QPainter* p);
    bool good_point(QPoint* p);
    bool exist_point(QPoint* p);

    QPoint* get_p1();
    QPoint* get_p2();

    static void save_lines(std::vector<Line*> lines);
    QJsonObject to_json();
    //void from_json(const QJsonObject obj);
    static std::vector<Line*> load_lines(std::vector<QPoint*> centers);
};

#endif // LINE_H
