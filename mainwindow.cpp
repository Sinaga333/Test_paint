#include "mainwindow.h"
#include "ui_mainwindow.h"
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    Paint_zone* pz = new Paint_zone(this);
    QHBoxLayout* l = new QHBoxLayout;
    Button* b = new Button("Круг");
    connect(b, &Button::signal_send_name, pz, &Paint_zone::slot_get_tool);
    l->addWidget(b);

    b = new Button("Прямоугольник");
    connect(b, &Button::signal_send_name, pz, &Paint_zone::slot_get_tool);
    l->addWidget(b);

    b = new Button("Треугольник");
    connect(b, &Button::signal_send_name, pz, &Paint_zone::slot_get_tool);
    l->addWidget(b);

    b = new Button("Связь");
    connect(b, &Button::signal_send_name, pz, &Paint_zone::slot_get_tool);
    l->addWidget(b);

    b = new Button("Удалить");
    connect(b, &Button::signal_send_name, pz, &Paint_zone::slot_get_tool);
    l->addWidget(b);

    b = new Button("Переместить");
    connect(b, &Button::signal_send_name, pz, &Paint_zone::slot_get_tool);
    l->addWidget(b);

    b = new Button("Сохранить");
    connect(b, &Button::signal_send_name, pz, &Paint_zone::slot_get_tool);
    l->addWidget(b);

    b = new Button("Загрузить");
    connect(b, &Button::signal_send_name, pz, &Paint_zone::slot_get_tool);
    l->addWidget(b);

    ui->Layout->addLayout(l);
    ui->Layout->addWidget(pz, 10);

}

MainWindow::~MainWindow()
{
    delete ui;
}

