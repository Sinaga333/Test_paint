#include "button.h"

Button::Button(QString name)
{
    this->setText(name);
    connect(this, &Button::clicked, this, &Button::slot_send_name);
}

void Button::slot_send_name()
{
    emit signal_send_name(this->text());
}
