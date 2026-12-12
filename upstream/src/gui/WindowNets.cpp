#include "gui/WindowNets.h"
#include "gui/fr_package.h"
#include "rules/Net.h"
#include "rules/Nets.h"
#include "board/RoutingBoard.h"
#include "board/Item.h"
#include "rules/NetClass.h"
#include "rules/Net.h"
#include "rules/Nets.h"
#include "rules/NetClasses.h"
#include "interactive/BoardHandling.h"

namespace gui {
WindowNets::WindowNets(gui::BoardFrame* p_board_frame) : gui::WindowObjectListWithFilter(p_board_frame) {
    (java::fr_assign(this->resources, java::util::ResourceBundle::getBundle(QString::fromUtf8("\x67\x75\x69\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x57\x69\x6e\x64\x6f\x77\x4e\x65\x74\x73", 24), p_board_frame->get_locale())));
    this->setTitle(resources.getString(QString::fromUtf8("\x74\x69\x74\x6c\x65", 5)));
    auto* curr_button_panel = extra_button_row;
    auto* hl = qobject_cast<QHBoxLayout*>(curr_button_panel->layout());
    auto* assign_class_button = new QPushButton(resources.getString(QStringLiteral("assign_class")));
    hl->addWidget(assign_class_button);
    assign_class_button->setToolTip(resources.getString(QStringLiteral("assign_class_tooltip")));
    QObject::connect(assign_class_button, &QPushButton::clicked, this, [this](bool) {
        WindowNets_AssignClassListener lis(this);
        java::awt::event::ActionEvent ev;
        lis.actionPerformed(ev);
    });
    auto* filter_incompletes_button = new QPushButton(resources.getString(QStringLiteral("filter_incompletes")));
    hl->addWidget(filter_incompletes_button);
    filter_incompletes_button->setToolTip(resources.getString(QStringLiteral("filter_incompletes_tooltip")));
    QObject::connect(filter_incompletes_button, &QPushButton::clicked, this, [this](bool) {
        WindowNets_FilterIncompletesListener lis(this);
        java::awt::event::ActionEvent ev;
        lis.actionPerformed(ev);
    });
    p_board_frame->set_context_sensitive_help(this, QString::fromUtf8("\x57\x69\x6e\x64\x6f\x77\x4f\x62\x6a\x65\x63\x74\x4c\x69\x73\x74\x5f\x4e\x65\x74\x73", 21));
}

void WindowNets::fill_list() {
    rules::Nets* nets = java::narrow<rules::Nets*>(this->board_frame->board_panel->board_handling->get_routing_board()->rules->nets);
    java::Array<rules::Net*> sorted_arr = java::Array<rules::Net*>(nets->max_net_no());
    for (int32_t i = 0; (java::fr_cmp(i, sorted_arr.length) < 0); ++i) {
        (java::fr_assign(sorted_arr[i], nets->get((i + 1))));
    }
    java::util::Arrays::sort(sorted_arr);
    for (int32_t i = 0; (java::fr_cmp(i, sorted_arr.length) < 0); ++i) {
        this->add_to_list(sorted_arr[i]);
    }
    this->list->setVisibleRowCount(java::lang::Math::min(sorted_arr.length, DEFAULT_TABLE_SIZE));
}

void WindowNets::select_instances() {
    java::util::LinkedList<java::lang::Object*>* selected_nets = java::narrow<java::util::LinkedList<java::lang::Object*>*>(this->list->getSelectedValuesList());
    if ((java::fr_cmp(selected_nets->size(), 0) <= 0)) {
        return;
    }
    java::Array<int32_t> selected_net_numbers = java::Array<int32_t>(selected_nets->size());
    for (int32_t i = 0; (java::fr_cmp(i, selected_nets->size()) < 0); ++i) {
        (java::fr_assign(selected_net_numbers[i], java::narrow<rules::Net*>(selected_nets->get(i))->net_number));
    }
    board::RoutingBoard* routing_board = java::narrow<board::RoutingBoard*>(this->board_frame->board_panel->board_handling->get_routing_board());
    java::util::TreeSet<board::Item*>* selected_items = java::narrow<java::util::TreeSet<board::Item*>*>(new java::util::TreeSet<board::Item*>());
    java::util::Collection<board::Item*>* board_items = java::narrow<java::util::Collection<board::Item*>*>(routing_board->get_items());
    for (auto* fr_fe_curr_item : java::iterate(board_items)) {
        board::Item* curr_item = java::narrow<board::Item*>(fr_fe_curr_item);
{
        bool item_matches = java::fr_num(false);
        for (auto fr_fe_curr_net_no : java::iterate(selected_net_numbers)) {
            int32_t curr_net_no = java::narrow<int32_t>(fr_fe_curr_net_no);
{
            if (curr_item->contains_net(java::fr_num(curr_net_no))) {
                (java::fr_assign(item_matches, true));
                break;
            }
        }
        }
        if (item_matches) {
            selected_items->add(curr_item);
        }
    }
    }
    this->board_frame->board_panel->board_handling->select_items(selected_items);
    this->board_frame->board_panel->board_handling->zoom_selection();
}

WindowNets_AssignClassListener::WindowNets_AssignClassListener(gui::WindowNets* p_this$0) : this$0(p_this$0) {
}

void WindowNets_AssignClassListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    if (this$0->board_frame != nullptr && this$0->board_frame->routing_blocks_gui())
        return;
    java::util::LinkedList<java::lang::Object*>* selected_nets = java::narrow<java::util::LinkedList<java::lang::Object*>*>(this$0->list->getSelectedValuesList());
    if ((java::fr_cmp(selected_nets->size(), 0) <= 0)) {
        return;
    }
    rules::NetClasses* net_classes = java::narrow<rules::NetClasses*>(this$0->board_frame->board_panel->board_handling->get_routing_board()->rules->net_classes);
    java::Array<rules::NetClass*> class_arr = java::Array<rules::NetClass*>(net_classes->count());
    for (int32_t i = 0; (java::fr_cmp(i, class_arr.length) < 0); ++i) {
        (java::fr_assign(class_arr[i], net_classes->get(i)));
    }
    java::lang::Object* selected_value = input_choice<rules::NetClass>(nullptr, this$0->resources.getString(QStringLiteral("message_1")), this$0->resources.getString(QStringLiteral("message_2")), class_arr, class_arr[0]);
    if (!(java::narrow<rules::NetClass*>(selected_value) != nullptr)) {
        return;
    }
    rules::NetClass* selected_class = java::narrow<rules::NetClass*>(java::narrow<rules::NetClass*>(selected_value));
    for (int32_t i = 0; (java::fr_cmp(i, selected_nets->size()) < 0); ++i) {
        java::narrow<rules::Net*>(selected_nets->get(i))->set_class(java::narrow<rules::NetClass*>(selected_class));
    }
    this$0->board_frame->refresh_windows();
}

WindowNets_FilterIncompletesListener::WindowNets_FilterIncompletesListener(gui::WindowNets* p_this$0) : this$0(p_this$0) {
}

void WindowNets_FilterIncompletesListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    java::util::LinkedList<java::lang::Object*>* selected_nets = java::narrow<java::util::LinkedList<java::lang::Object*>*>(this$0->list->getSelectedValuesList());
    if ((java::fr_cmp(selected_nets->size(), 0) <= 0)) {
        return;
    }
    interactive::BoardHandling* board_handling = java::narrow<interactive::BoardHandling*>(this$0->board_frame->board_panel->board_handling);
    int32_t max_net_no = java::fr_num(board_handling->get_routing_board()->rules->nets->max_net_no());
    for (int32_t i = 1; (java::fr_cmp(i, max_net_no) <= 0); ++i) {
        board_handling->set_incompletes_filter(java::fr_num(i), java::fr_num(true));
    }
    for (int32_t i = 0; (java::fr_cmp(i, selected_nets->size()) < 0); ++i) {
        board_handling->set_incompletes_filter(java::fr_num(java::narrow<rules::Net*>(selected_nets->get(i))->net_number), java::fr_num(false));
    }
    this$0->board_frame->board_panel->repaint();
}
}
