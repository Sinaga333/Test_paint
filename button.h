#ifndef BUTTON_H
#define BUTTON_H

#include <QObject>
#include <QWidget>
#include <QPushButton>

class Button : public QPushButton
{
    Q_OBJECT
public:
    Button(QString name);
signals:
    void signal_send_name(QString name);
public slots:
    void slot_send_name();
};

#endif // BUTTON_H
