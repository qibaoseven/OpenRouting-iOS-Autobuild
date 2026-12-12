#include "gui/WindowMessage.h"
#include "gui/fr_package.h"

namespace gui {

WindowMessage::WindowMessage(java::Array<QString> p_message_arr)
{
    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(40, 40, 40, 40);
    for (int32_t i = 0; i < p_message_arr.length; ++i)
        lay->addWidget(new QLabel(p_message_arr[i]));
    pack();
    move(500, 400);
    setVisible(true);
}

gui::WindowMessage* WindowMessage::show(QString p_message)
{
    java::Array<QString> message_arr(1);
    message_arr[0] = p_message;
    return new WindowMessage(message_arr);
}

gui::WindowMessage* WindowMessage::show(java::Array<QString> p_messages)
{
    return new WindowMessage(p_messages);
}

bool WindowMessage::confirm(QString p_message)
{
    if (p_message.isNull() || p_message.isEmpty())
        return true;
    return confirm_yes_no_headless(nullptr, p_message) == QMessageBox::Yes;
}

void WindowMessage::ok(QString p_message)
{
    QMessageBox::information(nullptr, QString(), p_message);
}

}
