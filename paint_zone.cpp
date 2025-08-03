#include "paint_zone.h"

void Paint_zone::draw_new(QPainter *p)
{
    if(new_Shape)
    {
        switch (tools[tool_name]) {
        case 1:
        {
            QSize s(20,20);
            QRect r(point, s);
            shapes.push_back(new Circle(r));
            new_Shape = false;
            break;
        }
        case 2:
        {
            QSize s(20,20);
            QRect r(point, s);
            shapes.push_back(new Rect(r));
            new_Shape = false;
            break;
        }
        case 3:
        {
            QSize s(20,20);
            QRect r(point, s);
            shapes.push_back(new Triangle(r));
            new_Shape = false;
            break;
        }
        default:
            break;
        }
    }
    else
    {
        if(!right_mouse_button_Press && !esc_Press)
        {
            shapes[shapes.size()-1]->new_size(point);
        }
        else
        {
            shapes.pop_back();
            new_Shape = true;
        }
    }
}

void Paint_zone::connect(QPainter *p)
{
    if (!connect_1 && left_mouse_button_Press)
    {
        for(Shape* shape:shapes)
        {
            if(shape->is_it_me(point))
            {
                lines.push_back(new Line(shape->my_center()));
                lines[lines.size()-1]->add_p2(new QPoint(point));
                connect_1 = true;
            }
        }
    }
    else
    {
        if(connect_1)
        {
            lines[lines.size()-1]->add_t_p2(point);
            if(right_mouse_button_Press || esc_Press)
            {
                lines.pop_back();
                connect_1 = false;
                return;
            }
            if (left_mouse_button_Press)
            {
                for(Shape* shape:shapes)
                {
                    if(shape->is_it_me(point)
                        && lines[lines.size()-1]->good_point(shape->my_center()))
                    {
                        lines[lines.size()-1]->add_p2(shape->my_center());
                        connect_1 = false;
                        return;
                    }
                }
                connect_1 = false;
                lines.pop_back();
            }
        }
    }
}

void Paint_zone::move(QPainter *p)
{
    if(shape_to_move == NULL)
    {
        for(Shape* shape: shapes)
        {
            if(shape->is_it_me(point))
            {
                shape_to_move = shape;
                break;
            }
        }
    }
    if(shape_to_move!=NULL)
    {
        if(right_mouse_button_Press || esc_Press)
        {
            shape_to_move = NULL;
        }
        else
        {
            shape_to_move->move(point);
        }
    }

}

void Paint_zone::delete_shape(QPainter *p)
{
    if(left_mouse_button_Press)
    {
    for(int i = 0; i < shapes.size(); i++)
    {
        if(shapes[i]->is_it_me(point))
        {
            delete_lines(shapes[i]->my_center());
            shapes.erase(shapes.begin() + i);
            break;
        }
    }
    }
}

void Paint_zone::delete_lines(QPoint* p)
{
    for(int i = 0; i < lines.size(); i++)
    {
        if(lines[i]->exist_point(p))
        {
            lines.erase(lines.begin()+i);
            i--;
        }
    }
}

void Paint_zone::save_shapes()
{
    Shape::save_shapes(shapes);
}

void Paint_zone::load_shapes()
{
    QFile file("Shapes.json");
    if(file.open(QIODevice::ReadOnly))
    {
        QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
        QJsonArray arr = doc.array();
        for(const QJsonValue& val : arr)
        {
            Rect r;
            QString type;
            r.from_json(val.toObject(), type);
            if(type == "Circle")
            {
                shapes.push_back(new Circle(r.get_rect()));
            }
            else
            {
                if (type == "Rect")
                {
                    shapes.push_back(new Rect(r.get_rect()));
                }
                else
                {
                    shapes.push_back(new Triangle(r.get_rect()));
                }
            }
        }
        file.close();
    }
}

void Paint_zone::save_lines()
{
    Line::save_lines(lines);
}

void Paint_zone::load_lines()
{
    std::vector<QPoint*> centers;
    for(Shape* shape: shapes)
    {
        centers.push_back(shape->my_center());
    }
    lines = Line::load_lines(centers);
}

void Paint_zone::paintEvent(QPaintEvent * event)
{
    QPainter p;
    p.begin(this);
    p.setPen(QPen(Qt::red, 5));

    switch (tools[tool_name]) {
    case 1: case 2: case 3:
    {
        draw_new(&p);
        break;
    }
    case 4:
    {
        connect(&p);
        break;
    }
    case 5:
    {
        delete_shape(&p);
        break;
    }
    case 6:
    {
        move(&p);
        break;
    }
    case 7:
    {
        //save_shapes();
        break;
    }
    case 8:
    {
        //load_shapes();
        break;
    }
    default:
        break;
    }
    for(Shape* shape : shapes)
    {
        shape->draw(&p);
    }
    for(Line* line:lines)
    {
        line->draw(&p);
    }
    p.end();
}

Paint_zone::Paint_zone(QWidget* parent)
    : QWidget(parent)
{
    setMouseTracking(true);
    tools["Круг"] = 1;
    tools["Прямоугольник"] = 2;
    tools["Треугольник"] = 3;
    tools["Связь"]=4;
    tools["Удалить"]=5;
    tools["Переместить"]=6;
    tools["Сохранить"] = 7;
    tools["Загрузить"] = 8;
}

void Paint_zone::mousePressEvent(QMouseEvent *event)
{
    if(event->button() & Qt::LeftButton)
    {
        point = event->pos();
        left_mouse_button_Press = true;
        repaint();
    }
    else
    {
        right_mouse_button_Press = true;
        repaint();
    }
}

void Paint_zone::mouseReleaseEvent(QMouseEvent *event)
{
    if(event->button() & Qt::LeftButton)
    {
        left_mouse_button_Press = false;
        new_Shape = true;
        shape_to_move = NULL;
    }
    else
    {
        right_mouse_button_Press = false;
    }
}

void Paint_zone::mouseMoveEvent(QMouseEvent *event)
{
    if(left_mouse_button_Press || tools[tool_name] == 4)
    {
        point = event->pos();
        repaint();
    }
}

void Paint_zone::keyPressEvent(QKeyEvent *event)
{
    if(event->key() & Qt::Key_Escape)
    {
        esc_Press = true;
        qDebug("esc down");
    }
}

void Paint_zone::keyReleaseEvent(QKeyEvent *event)
{
    if(event->key() & Qt::Key_Escape)
    {
        esc_Press = false;
        qDebug("esc up");
    }
}

void Paint_zone::slot_get_tool(QString str)
{
    tool_name = str;
    switch(tools[tool_name])
    {
    case 7:
    {
        save_shapes();
        save_lines();
        break;
    }
    case 8:
    {
        load_shapes();
        load_lines();
        repaint();
        break;
    }
    default:
        break;
    }
}
