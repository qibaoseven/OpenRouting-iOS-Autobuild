#include "gui/WindowVisibility.h"
#include "gui/fr_package.h"
#include "interactive/BoardHandling.h"
#include <QtCore/QSignalBlocker>

namespace gui {

WindowVisibility::WindowVisibility(gui::BoardFrame* p_board_frame, QString p_title, QString p_header_message, java::Array<QString> p_message_arr)
{
    board_panel = p_board_frame->board_panel;
    setTitle(p_title);
    auto* grid = new QGridLayout(this);
    grid->setContentsMargins(10, 8, 10, 8);
    header_message = new QLabel(p_header_message);
    grid->addWidget(header_message, 0, 0, 1, 2);
    slider_arr = java::Array<QSlider*>(p_message_arr.length);
    message_arr = java::Array<QLabel*>(p_message_arr.length);
    for (int32_t i = 0; i < p_message_arr.length; ++i) {
        message_arr[i] = new QLabel(p_message_arr[i]);
        slider_arr[i] = new QSlider(Qt::Horizontal);
        slider_arr[i]->setRange(0, MAX_SLIDER_VALUE);
        grid->addWidget(message_arr[i], i + 1, 0);
        grid->addWidget(slider_arr[i], i + 1, 1);
        connect(slider_arr[i], &QSlider::valueChanged, this, [this, i](int v) {
            set_changed_value(i, static_cast<double>(v) / static_cast<double>(MAX_SLIDER_VALUE));
            if (board_panel)
                board_panel->repaint();
        });
    }
    auto resources = bundle("gui.resources.Default", p_board_frame->get_locale());
    auto* min_all = new QPushButton(resources.getString(QStringLiteral("minimum_all")));
    min_all->setToolTip(resources.getString(QStringLiteral("minimum_all_tooltip")));
    auto* max_all = new QPushButton(resources.getString(QStringLiteral("maximum_all")));
    max_all->setToolTip(resources.getString(QStringLiteral("maximum_all_tooltip")));
    const int row = p_message_arr.length + 2;
    grid->addWidget(min_all, row, 0);
    grid->addWidget(max_all, row, 1);
    connect(min_all, &QPushButton::clicked, this, [this]() {
        set_all_minimum();
        if (board_panel)
            board_panel->repaint();
    });
    connect(max_all, &QPushButton::clicked, this, [this]() {
        set_all_maximum();
        if (board_panel)
            board_panel->repaint();
    });
    pack();
    setResizable(false);
}

void WindowVisibility::set_slider_value(int32_t p_no, double p_value)
{
    int32_t visibility = static_cast<int32_t>(java::lang::Math::round((p_value * MAX_SLIDER_VALUE)));
    QSignalBlocker block(slider_arr[p_no]);
    slider_arr[p_no]->setValue(visibility);
}

interactive::BoardHandling* WindowVisibility::get_board_handling()
{
    return board_panel->board_handling;
}

void WindowVisibility::set_all_minimum()
{
    for (int32_t i = 0; i < slider_arr.length; ++i) {
        set_slider_value(i, 0);
        set_changed_value(i, 0);
    }
}

void WindowVisibility::set_all_maximum()
{
    for (int32_t i = 0; i < slider_arr.length; ++i) {
        set_slider_value(i, MAX_SLIDER_VALUE);
        set_changed_value(i, 1);
    }
}

}
