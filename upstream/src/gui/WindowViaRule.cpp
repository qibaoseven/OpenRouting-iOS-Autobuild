#include "gui/WindowViaRule.h"
#include "gui/fr_package.h"
#include "rules/ViaRule.h"
#include "rules/ViaInfo.h"
#include "rules/ViaInfos.h"
#include "rules/ViaRule.h"
#include "rules/ViaInfos.h"
#include "rules/ViaInfo.h"

namespace gui {
WindowViaRule::WindowViaRule(rules::ViaRule* p_via_rule, rules::ViaInfos* p_via_list, gui::BoardFrame* p_board_frame)
    : gui::BoardTemporarySubWindow(p_board_frame)
{
    via_rule = p_via_rule;
    via_list = p_via_list;
    resources = bundle("gui.resources.WindowViaRule", p_board_frame->get_locale());
    setTitle(resources.getString(QStringLiteral("title")) + QLatin1Char(' ') + p_via_rule->name);
    auto* lay = vbox(this, 20);
    rule_list_model = new javax::swing::DefaultListModel();
    rule_list = new FrList();
    rule_list->setSelectionModeSingle();
    rule_list->setModel(rule_list_model);
    rule_list->setMinimumHeight(100);
    for (int32_t i = 0; i < p_via_rule->via_count(); ++i)
        rule_list_model->addElement(p_via_rule->get_via(i));
    lay->addWidget(rule_list);
    auto* button_panel = new QWidget();
    auto* bl = new QGridLayout(button_panel);
    auto* add_button = new QPushButton(resources.getString(QStringLiteral("append")));
    add_button->setToolTip(resources.getString(QStringLiteral("append_tooltip")));
    QObject::connect(add_button, &QPushButton::clicked, this, [this](bool) {
        WindowViaRule_AppendListener lis(this);
        java::awt::event::ActionEvent ev;
        lis.actionPerformed(ev);
    });
    auto* delete_button = new QPushButton(resources.getString(QStringLiteral("remove")));
    delete_button->setToolTip(resources.getString(QStringLiteral("remove_tooltip")));
    QObject::connect(delete_button, &QPushButton::clicked, this, [this](bool) {
        WindowViaRule_DeleteListener lis(this);
        java::awt::event::ActionEvent ev;
        lis.actionPerformed(ev);
    });
    auto* move_up_button = new QPushButton(resources.getString(QStringLiteral("move_up")));
    move_up_button->setToolTip(resources.getString(QStringLiteral("move_up_tooltip")));
    QObject::connect(move_up_button, &QPushButton::clicked, this, [this](bool) {
        WindowViaRule_MoveUpListener lis(this);
        java::awt::event::ActionEvent ev;
        lis.actionPerformed(ev);
    });
    auto* move_down_button = new QPushButton(resources.getString(QStringLiteral("move_down")));
    move_down_button->setToolTip(resources.getString(QStringLiteral("move_down_tooltip")));
    QObject::connect(move_down_button, &QPushButton::clicked, this, [this](bool) {
        WindowViaRule_MoveDownListener lis(this);
        java::awt::event::ActionEvent ev;
        lis.actionPerformed(ev);
    });
    bl->addWidget(add_button, 0, 0);
    bl->addWidget(delete_button, 0, 1);
    bl->addWidget(move_up_button, 1, 0);
    bl->addWidget(move_down_button, 1, 1);
    lay->addWidget(button_panel);
    p_board_frame->set_context_sensitive_help(this, QStringLiteral("WindowVia_EditViaRule"));
    pack();
    setVisible(true);
}

void WindowViaRule::swap_position(int32_t p_1, int32_t p_2) {
    rules::ViaInfo* via_1 = java::narrow<rules::ViaInfo*>(java::narrow<rules::ViaInfo*>(this->rule_list_model->get(p_1)));
    rules::ViaInfo* via_2 = java::narrow<rules::ViaInfo*>(java::narrow<rules::ViaInfo*>(this->rule_list_model->get(p_2)));
    if ((java::fr_eq(via_1, nullptr) || java::fr_eq(via_2, nullptr))) {
        return;
    }
    this->rule_list_model->set(p_1, via_2);
    this->rule_list_model->set(p_2, via_1);
    this->via_rule->swap(java::narrow<rules::ViaInfo*>(via_1), java::narrow<rules::ViaInfo*>(via_2));
}

WindowViaRule_AppendListener::WindowViaRule_AppendListener(gui::WindowViaRule* p_this$0) : this$0(p_this$0) {
}

void WindowViaRule_AppendListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    if (this$0->board_frame != nullptr && this$0->board_frame->routing_blocks_gui())
        return;
    java::Array<java::lang::Object*> possible_values = java::Array<java::lang::Object*>((this$0->via_list->count() - this$0->via_rule->via_count()));
    if ((java::fr_cmp(possible_values.length, 0) <= 0)) {
        return;
    }
    int32_t curr_index = java::fr_num(0);
    for (int32_t i = 0; (java::fr_cmp(i, this$0->via_list->count()) < 0); ++i) {
        rules::ViaInfo* curr_via = java::narrow<rules::ViaInfo*>(this$0->via_list->get(i));
        if (!this$0->via_rule->contains(java::narrow<rules::ViaInfo*>(curr_via))) {
            if ((java::fr_cmp(curr_index, possible_values.length) >= 0)) {
                java::lang::System::out.println(QString::fromUtf8("\x56\x69\x61\x52\x75\x6c\x65\x57\x69\x6e\x64\x6f\x77\x2e\x41\x70\x70\x65\x6e\x64\x4c\x69\x73\x74\x65\x6e\x65\x72\x2e\x61\x63\x74\x69\x6f\x6e\x50\x65\x72\x66\x6f\x72\x6d\x65\x64\x3a\x20\x69\x6e\x64\x65\x78\x20\x69\x6e\x63\x6f\x6e\x73\x69\x73\x74\x65\x6e\x74", 64));
                break;
            }
            (java::fr_assign(possible_values[curr_index], curr_via));
            ++curr_index;
        }
    }
    /* assert java::fr_eq(curr_index, possible_values.length) */;
    java::lang::Object* selected_value = input_choice<java::lang::Object>(this$0, this$0->resources.getString(QStringLiteral("choose_via_to_append")), this$0->resources.getString(QStringLiteral("append_via_to_rule")), possible_values, possible_values[0]);
    if ((!java::fr_eq(selected_value, nullptr))) {
        rules::ViaInfo* selected_via = java::narrow<rules::ViaInfo*>(java::narrow<rules::ViaInfo*>(selected_value));
        this$0->via_rule->append_via(java::narrow<rules::ViaInfo*>(selected_via));
        this$0->rule_list_model->addElement(selected_via);
    }
}

WindowViaRule_DeleteListener::WindowViaRule_DeleteListener(gui::WindowViaRule* p_this$0) : this$0(p_this$0) {
}

void WindowViaRule_DeleteListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    if (this$0->board_frame != nullptr && this$0->board_frame->routing_blocks_gui())
        return;
    rules::ViaInfo* selected_via = java::narrow<rules::ViaInfo*>(java::narrow<rules::ViaInfo*>(this$0->rule_list->getSelectedValue()));
    if ((!java::fr_eq(selected_via, nullptr))) {
        QString message = (((((((this$0->resources.getString(QString::fromUtf8("\x72\x65\x6d\x6f\x76\x65\x5f\x32", 8)) + QString::fromUtf8("\x20", 1)) + selected_via->get_name()) + QString::fromUtf8("\x20", 1)) + this$0->resources.getString(QString::fromUtf8("\x66\x72\x6f\x6d\x5f\x74\x68\x65\x5f\x72\x75\x6c\x65", 13))) + QString::fromUtf8("\x20", 1)) + this$0->via_rule->name) + QString::fromUtf8("\x3f", 1));
        if (gui::WindowMessage::confirm(message)) {
            this$0->rule_list_model->removeElement(selected_via);
            this$0->via_rule->remove_via(java::narrow<rules::ViaInfo*>(selected_via));
        }
    }
}

WindowViaRule_MoveUpListener::WindowViaRule_MoveUpListener(gui::WindowViaRule* p_this$0) : this$0(p_this$0) {
}

void WindowViaRule_MoveUpListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    if (this$0->board_frame != nullptr && this$0->board_frame->routing_blocks_gui())
        return;
    int32_t selected_index = java::fr_num(this$0->rule_list->getSelectedIndex());
    if ((java::fr_cmp(selected_index, 0) <= 0)) {
        return;
    }
    this$0->swap_position((selected_index - 1), selected_index);
    this$0->rule_list->setSelectedIndex((selected_index - 1));
}

WindowViaRule_MoveDownListener::WindowViaRule_MoveDownListener(gui::WindowViaRule* p_this$0) : this$0(p_this$0) {
}

void WindowViaRule_MoveDownListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    if (this$0->board_frame != nullptr && this$0->board_frame->routing_blocks_gui())
        return;
    int32_t selected_index = java::fr_num(this$0->rule_list->getSelectedIndex());
    if (((java::fr_cmp(selected_index, 0) < 0) || (java::fr_cmp(selected_index, (this$0->rule_list_model->getSize() - 1)) >= 0))) {
        return;
    }
    this$0->swap_position(selected_index, (selected_index + 1));
    this$0->rule_list->setSelectedIndex((selected_index + 1));
}
}
