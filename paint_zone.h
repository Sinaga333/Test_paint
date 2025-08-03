#ifndef PAINT_ZONE_H
#define PAINT_ZONE_H

#include <QObject>
#include <QWidget>
#include <QPainter>
#include <circle.h>
#include <vector>
#include <triangle.h>
#include <rect.h>
#include <unordered_map>
#include <QPicture>
#include <QMouseEvent>
#include <line.h>
#include <QJsonArray>

class Paint_zone : public QWidget
{
    Q_OBJECT

    std::unordered_map<QString, int> tools;
    QString tool_name;
    QPoint point;

    bool left_mouse_button_Press = false;
    bool right_mouse_button_Press = false;
    bool esc_Press = false;

    bool new_Shape = true;
    bool connect_1 = false;

    std::vector<Shape*> shapes;
    std::vector<Line*> lines;

    void draw_new(QPainter* p);
    void connect(QPainter* p);

    void move(QPainter* p);
    Shape* shape_to_move = NULL;

    void delete_shape(QPainter* p);
    void delete_lines(QPoint* p);

    void save_shapes();
    void load_shapes();

    void save_lines();
    void load_lines();

public:
    void paintEvent(QPaintEvent* event);
    Paint_zone(QWidget *parent = nullptr);

    void mousePressEvent(QMouseEvent* event);
    void mouseReleaseEvent(QMouseEvent* event);
    void mouseMoveEvent(QMouseEvent* event);
    void keyPressEvent(QKeyEvent* event);
    void keyReleaseEvent(QKeyEvent* event);

public slots:
   void slot_get_tool(QString str);
};

#endif // PAINT_ZONE_H
