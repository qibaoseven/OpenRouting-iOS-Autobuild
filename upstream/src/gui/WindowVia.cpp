#include "gui/WindowVia.h"
#include "gui/fr_package.h"
#include "rules/ViaRule.h"
#include "rules/BoardRules.h"
#include "board/Layer.h"
#include "board/BasicBoard.h"
#include "board/CoordinateTransform.h"
#include "board/Layer.h"
#include "board/LayerStructure.h"
#include "rules/ViaRule.h"
#include "rules/ViaInfos.h"
#include "rules/ViaInfo.h"
#include "rules/BoardRules.h"
#include "library/BoardLibrary.h"
#include "library/Padstack.h"
#include "geometry/planar/Circle.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/ConvexShape.h"

namespace gui {
WindowVia::WindowVia(gui::BoardFrame* p_board_frame) {
    this->subwindows = new java::util::LinkedList<gui::BoardSubWindow*>();
    resources = bundle("gui.resources.WindowVia", p_board_frame->get_locale());
    this->setTitle(resources.getString(QStringLiteral("title")));
    this->board_frame = p_board_frame;
    main_panel = new QWidget();
    auto* lay = new QVBoxLayout(main_panel);
    lay->setContentsMargins(20, 20, 20, 20);
    auto* available_via_padstack_label = new QLabel(resources.getString(QStringLiteral("available_via_padstacks")));
    lay->addWidget(available_via_padstack_label);
    auto* padstack_button_panel = new QWidget();
    auto* pbl = new QHBoxLayout(padstack_button_panel);
    pbl->setContentsMargins(0, 0, 0, 0);
    auto* show_padstack_button = new QPushButton(resources.getString(QStringLiteral("info")));
    show_padstack_button->setToolTip(resources.getString(QStringLiteral("info_tooltip")));
    QObject::connect(show_padstack_button, &QPushButton::clicked, this, [this](bool) {
        WindowVia_ShowPadstacksListener lis(this);
        java::awt::event::ActionEvent ev;
        lis.actionPerformed(ev);
    });
    pbl->addWidget(show_padstack_button);
    auto* add_padstack_button = new QPushButton(resources.getString(QStringLiteral("create")));
    add_padstack_button->setToolTip(resources.getString(QStringLiteral("create_tooltip")));
    QObject::connect(add_padstack_button, &QPushButton::clicked, this, [this](bool) {
        WindowVia_AddPadstackListener lis(this);
        java::awt::event::ActionEvent ev;
        lis.actionPerformed(ev);
    });
    pbl->addWidget(add_padstack_button);
    auto* remove_padstack_button = new QPushButton(resources.getString(QStringLiteral("remove")));
    remove_padstack_button->setToolTip(resources.getString(QStringLiteral("remove_tooltip")));
    QObject::connect(remove_padstack_button, &QPushButton::clicked, this, [this](bool) {
        WindowVia_RemovePadstackListener lis(this);
        java::awt::event::ActionEvent ev;
        lis.actionPerformed(ev);
    });
    pbl->addWidget(remove_padstack_button);
    lay->addWidget(padstack_button_panel);
    lay->addWidget(gui_hline());
    lay->addWidget(new QLabel(resources.getString(QStringLiteral("available_vias"))));
    auto* via_button_panel = new QWidget();
    auto* vbl = new QHBoxLayout(via_button_panel);
    pbl->setContentsMargins(0, 0, 0, 0);
    vbl->setContentsMargins(0, 0, 0, 0);
    auto* show_vias_button = new QPushButton(resources.getString(QStringLiteral("info")));
    show_vias_button->setToolTip(resources.getString(QStringLiteral("info_tooltip_2")));
    QObject::connect(show_vias_button, &QPushButton::clicked, this, [this](bool) {
        WindowVia_ShowViasListener lis(this);
        java::awt::event::ActionEvent ev;
        lis.actionPerformed(ev);
    });
    vbl->addWidget(show_vias_button);
    auto* edit_vias_button = new QPushButton(resources.getString(QStringLiteral("edit")));
    edit_vias_button->setToolTip(resources.getString(QStringLiteral("edit_tooltip")));
    QObject::connect(edit_vias_button, &QPushButton::clicked, this, [this](bool) {
        WindowVia_EditViasListener lis(this);
        java::awt::event::ActionEvent ev;
        lis.actionPerformed(ev);
    });
    vbl->addWidget(edit_vias_button);
    lay->addWidget(via_button_panel);
    lay->addWidget(gui_hline());
    lay->addWidget(new QLabel(resources.getString(QStringLiteral("via_rules"))));
    rule_list_model = new javax::swing::DefaultListModel();
    rule_list = new FrList();
    rule_list->setSelectionModeSingle();
    rule_list->setModel(rule_list_model);
    rule_list->setMinimumHeight(100);
    lay->addWidget(rule_list);
    rules::BoardRules* board_rules = this->board_frame->board_panel->board_handling->get_routing_board()->rules;
    for (auto* fr_fe_curr_rule : java::iterate(board_rules->via_rules)) {
        rules::ViaRule* curr_rule = java::narrow<rules::ViaRule*>(fr_fe_curr_rule);
        this->rule_list_model->addElement(curr_rule);
    }
    auto* via_rule_button_panel = new QWidget();
    auto* rbl = new QHBoxLayout(via_rule_button_panel);
    rbl->setContentsMargins(0, 0, 0, 0);
    auto* show_rule_button = new QPushButton(resources.getString(QStringLiteral("info")));
    show_rule_button->setToolTip(resources.getString(QStringLiteral("info_tooltip_3")));
    QObject::connect(show_rule_button, &QPushButton::clicked, this, [this](bool) {
        WindowVia_ShowViaRuleListener lis(this);
        java::awt::event::ActionEvent ev;
        lis.actionPerformed(ev);
    });
    rbl->addWidget(show_rule_button);
    auto* add_rule_button = new QPushButton(resources.getString(QStringLiteral("create")));
    add_rule_button->setToolTip(resources.getString(QStringLiteral("create_tooltip_2")));
    QObject::connect(add_rule_button, &QPushButton::clicked, this, [this](bool) {
        WindowVia_AddViaRuleListener lis(this);
        java::awt::event::ActionEvent ev;
        lis.actionPerformed(ev);
    });
    rbl->addWidget(add_rule_button);
    auto* edit_rule_button = new QPushButton(resources.getString(QStringLiteral("edit")));
    edit_rule_button->setToolTip(resources.getString(QStringLiteral("edit_tooltip_2")));
    QObject::connect(edit_rule_button, &QPushButton::clicked, this, [this](bool) {
        WindowVia_EditViaRuleListener lis(this);
        java::awt::event::ActionEvent ev;
        lis.actionPerformed(ev);
    });
    rbl->addWidget(edit_rule_button);
    auto* remove_rule_button = new QPushButton(resources.getString(QStringLiteral("remove")));
    remove_rule_button->setToolTip(resources.getString(QStringLiteral("remove_tooltip_2")));
    QObject::connect(remove_rule_button, &QPushButton::clicked, this, [this](bool) {
        WindowVia_RemoveViaRuleListener lis(this);
        java::awt::event::ActionEvent ev;
        lis.actionPerformed(ev);
    });
    rbl->addWidget(remove_rule_button);
    lay->addWidget(via_rule_button_panel);
    p_board_frame->set_context_sensitive_help(this, QStringLiteral("WindowVia"));
    this->add(this->main_panel);
    this->pack();
    this->setDefaultCloseOperation(DISPOSE_ON_CLOSE);
}

WindowVia::WindowVia() {
    this->subwindows = new java::util::LinkedList<gui::BoardSubWindow*>();
}

void WindowVia::refresh() {
    this->rule_list_model->removeAllElements();
    rules::BoardRules* board_rules = java::narrow<rules::BoardRules*>(this->board_frame->board_panel->board_handling->get_routing_board()->rules);
    for (auto* fr_fe_curr_rule : java::iterate(board_rules->via_rules)) {
        rules::ViaRule* curr_rule = java::narrow<rules::ViaRule*>(fr_fe_curr_rule);
{
        this->rule_list_model->addElement(curr_rule);
    }
    }
    java::util::Iterator<gui::BoardSubWindow*>* it = java::narrow<java::util::Iterator<gui::BoardSubWindow*>*>(this->subwindows->iterator());
    while (it->hasNext()) {
            gui::BoardSubWindow* curr_subwindow = java::narrow<gui::BoardSubWindow*>(java::narrow<gui::BoardSubWindow*>(it->next()));
            if ((!java::fr_eq(curr_subwindow, nullptr))) {
                curr_subwindow->dispose();
            }
            it->remove();
        }
}

void WindowVia::dispose() {
    for (auto* fr_fe_curr_subwindow : java::iterate(this->subwindows)) {
        gui::BoardSubWindow* curr_subwindow = java::narrow<gui::BoardSubWindow*>(fr_fe_curr_subwindow);
{
        if ((!java::fr_eq(curr_subwindow, nullptr))) {
            curr_subwindow->dispose();
        }
    }
    }
    if ((!java::fr_eq(board_frame->edit_vias_window, nullptr))) {
        this->board_frame->edit_vias_window->dispose();
    }
    gui::BoardSavableSubWindow::dispose();
}

WindowVia_ShowPadstacksListener::WindowVia_ShowPadstacksListener(gui::WindowVia* p_this$0) : this$0(p_this$0) {
}

void WindowVia_ShowPadstacksListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    java::util::Collection<board::ObjectInfoPanel_Printable*>* object_list = java::narrow<java::util::Collection<board::ObjectInfoPanel_Printable*>*>(new java::util::LinkedList<board::ObjectInfoPanel_Printable*>());
    library::BoardLibrary* board_library = java::narrow<library::BoardLibrary*>(this$0->board_frame->board_panel->board_handling->get_routing_board()->library);
    for (int32_t i = 0; (java::fr_cmp(i, board_library->via_padstack_count()) < 0); ++i) {
        object_list->add(board_library->get_via_padstack(i));
    }
    board::CoordinateTransform* coordinate_transform = java::narrow<board::CoordinateTransform*>(this$0->board_frame->board_panel->board_handling->coordinate_transform);
    gui::WindowObjectInfo* new_window = java::narrow<gui::WindowObjectInfo*>(gui::WindowObjectInfo::display(this$0->resources.getString(QString::fromUtf8("\x61\x76\x61\x69\x6c\x61\x62\x6c\x65\x5f\x76\x69\x61\x5f\x70\x61\x64\x73\x74\x61\x63\x6b\x73", 23)), object_list, this$0->board_frame, coordinate_transform));
    java::awt::Point loc = this$0->getLocation();
    java::awt::Point new_window_location = java::awt::Point(static_cast<int32_t>((loc.getX() + this$0->WINDOW_OFFSET)), static_cast<int32_t>((loc.getY() + this$0->WINDOW_OFFSET)));
    new_window->setLocation(new_window_location);
    this$0->subwindows->add(new_window);
}

WindowVia_AddPadstackListener::WindowVia_AddPadstackListener(gui::WindowVia* p_this$0) : this$0(p_this$0) {
}

void WindowVia_AddPadstackListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    if (this$0->board_frame != nullptr && this$0->board_frame->routing_blocks_gui())
        return;
    board::BasicBoard* pcb = java::narrow<board::BasicBoard*>(this$0->board_frame->board_panel->board_handling->get_routing_board());
    if ((java::fr_cmp(pcb->layer_structure->arr.length, 1) <= 0)) {
        return;
    }
    QString padstack_name = input_text_dialog(this$0, this$0->resources.getString(QStringLiteral("message_1")));
    if (padstack_name.isEmpty()) {
        return;
    }
    while ((!java::fr_eq(pcb->library->padstacks->get(padstack_name), nullptr))) {
            padstack_name = input_text_dialog(this$0, this$0->resources.getString(QStringLiteral("message_2")), padstack_name);
            if (padstack_name.isEmpty()) {
                return;
            }
        }
    board::Layer* start_layer = java::narrow<board::Layer*>(pcb->layer_structure->arr[0]);
    board::Layer* end_layer = java::narrow<board::Layer*>(pcb->layer_structure->arr[(pcb->layer_structure->arr.length - 1)]);
    bool layers_selected = java::fr_num(false);
    if (java::fr_eq(pcb->layer_structure->arr.length, 2)) {
        (java::fr_assign(layers_selected, true));
    } else {
        java::Array<board::Layer*> possible_start_layers = java::Array<board::Layer*>((pcb->layer_structure->arr.length - 1));
        for (int32_t i = 0; (java::fr_cmp(i, possible_start_layers.length) < 0); ++i) {
            (java::fr_assign(possible_start_layers[i], pcb->layer_structure->arr[i]));
        }
        board::Layer* selected_value = input_choice<board::Layer>(this$0, this$0->resources.getString(QStringLiteral("select_start_layer")), this$0->resources.getString(QStringLiteral("start_layer_selection")), possible_start_layers, possible_start_layers[0]);
        if (java::fr_eq(selected_value, nullptr)) {
            return;
        }
        (java::fr_assign(start_layer, java::narrow<board::Layer*>(selected_value)));
        if (java::fr_eq(start_layer, possible_start_layers[(possible_start_layers.length - 1)])) {
            (java::fr_assign(layers_selected, true));
        }
    }
    if (!layers_selected) {
        int32_t first_possible_end_layer_no = java::fr_num((pcb->layer_structure->get_no(start_layer) + 1));
        java::Array<board::Layer*> possible_end_layers = java::Array<board::Layer*>((pcb->layer_structure->arr.length - first_possible_end_layer_no));
        for (int32_t i = first_possible_end_layer_no; (java::fr_cmp(i, pcb->layer_structure->arr.length) < 0); ++i) {
            (java::fr_assign(possible_end_layers[(i - first_possible_end_layer_no)], pcb->layer_structure->arr[i]));
        }
        board::Layer* selected_value = input_choice<board::Layer>(this$0, this$0->resources.getString(QStringLiteral("select_end_layer")), this$0->resources.getString(QStringLiteral("end_layer_selection")), possible_end_layers, possible_end_layers[(possible_end_layers.length - 1)]);
        if (java::fr_eq(selected_value, nullptr)) {
            return;
        }
        (java::fr_assign(end_layer, java::narrow<board::Layer*>(selected_value)));
    }
    java::lang::Double* default_radius = java::lang::Double::valueOf(java::fr_num(100.0));
    java::swing::JPanel* default_radius_input_panel = java::narrow<java::swing::JPanel*>(new java::swing::JPanel());
    default_radius_input_panel->add(new java::swing::JLabel(this$0->resources.getString(QString::fromUtf8("\x6d\x65\x73\x73\x61\x67\x65\x5f\x33", 9))));
    java::text::NumberFormat* number_format = java::narrow<java::text::NumberFormat*>(java::text::NumberFormat::getInstance(this$0->board_frame->get_locale()));
    number_format->setMaximumFractionDigits(7);
    java::swing::JFormattedTextField* default_radius_input_field = java::narrow<java::swing::JFormattedTextField*>(new java::swing::JFormattedTextField(number_format));
    default_radius_input_field->setColumns(7);
    default_radius_input_panel->add(default_radius_input_field);
    show_widget_dialog(this$0->board_frame, default_radius_input_panel);
    java::lang::Object* input_value = java::narrow<java::lang::Object*>(default_radius_input_field->getValue());
    if ((java::narrow<Number*>(input_value) != nullptr)) {
        (java::fr_assign(default_radius, java::narrow<Number*>(input_value)->doubleValue()));
    }
    gui::WindowVia_PadstackInputPanel* padstack_input_panel = java::narrow<gui::WindowVia_PadstackInputPanel*>(new gui::WindowVia_PadstackInputPanel(this$0, start_layer, end_layer, default_radius));
    show_widget_dialog(this$0->board_frame, padstack_input_panel, this$0->resources.getString(QStringLiteral("adjust_circles")));
    int32_t from_layer_no = java::fr_num(pcb->layer_structure->get_no(start_layer));
    int32_t to_layer_no = java::fr_num(pcb->layer_structure->get_no(end_layer));
    java::Array<geometry::planar::ConvexShape*> padstack_shapes = java::Array<geometry::planar::ConvexShape*>(pcb->layer_structure->arr.length);
    board::CoordinateTransform* coordinate_transform = java::narrow<board::CoordinateTransform*>(this$0->board_frame->board_panel->board_handling->coordinate_transform);
    bool shape_exists = java::fr_num(false);
    for (int32_t i = from_layer_no; (java::fr_cmp(i, to_layer_no) <= 0); ++i) {
        java::lang::Object* input = java::narrow<java::lang::Object*>(padstack_input_panel->circle_radius[(i - from_layer_no)]->getValue());
        double radius = java::fr_num(default_radius);
        if ((java::narrow<Number*>(input) != nullptr)) {
            (java::fr_assign(radius, java::narrow<Number*>(input)->doubleValue()));
        }
        int32_t circle_radius = java::fr_num(static_cast<int32_t>(java::lang::Math::round(coordinate_transform->user_to_board(radius))));
        if ((java::fr_cmp(circle_radius, 0) > 0)) {
            (java::fr_assign(padstack_shapes[i], new geometry::planar::Circle(geometry::planar::Point::ZERO, circle_radius)));
            (java::fr_assign(shape_exists, true));
        }
    }
    if (!shape_exists) {
        return;
    }
    library::Padstack* new_padstack = java::narrow<library::Padstack*>(pcb->library->padstacks->add(padstack_name, padstack_shapes, java::fr_num(true), java::fr_num(true)));
    pcb->library->add_via_padstack(java::narrow<library::Padstack*>(new_padstack));
}

WindowVia_PadstackInputPanel::WindowVia_PadstackInputPanel(gui::WindowVia* p_this$0, board::Layer* p_from_layer, board::Layer* p_to_layer, java::lang::Double* p_default_radius) : this$0(p_this$0) {
    auto* form = new QFormLayout();
    setLayout(form);
    board::LayerStructure* layer_structure = this$0->board_frame->board_panel->board_handling->get_routing_board()->layer_structure;
    int32_t from_layer_no = layer_structure->get_no(p_from_layer);
    int32_t to_layer_no = layer_structure->get_no(p_to_layer);
    int32_t layer_count = (to_layer_no - from_layer_no) + 1;
    this->layer_names = java::Array<java::swing::JLabel*>(layer_count);
    this->circle_radius = java::Array<java::swing::JFormattedTextField*>(layer_count);
    for (int32_t i = 0; i < layer_count; ++i) {
        QString label_string = this$0->resources.getString(QStringLiteral("radius_on_layer")) + QLatin1Char(' ') + layer_structure->arr[(from_layer_no + i)]->name + QStringLiteral(": ");
        this->layer_names[i] = new java::swing::JLabel(label_string);
        java::text::NumberFormat* number_format = java::text::NumberFormat::getInstance(this$0->board_frame->get_locale());
        number_format->setMaximumFractionDigits(7);
        this->circle_radius[i] = new java::swing::JFormattedTextField(number_format);
        this->circle_radius[i]->setColumns(7);
        this->circle_radius[i]->setValue(p_default_radius);
        form->addRow(this->layer_names[i], this->circle_radius[i]);
    }
}

WindowVia_RemovePadstackListener::WindowVia_RemovePadstackListener(gui::WindowVia* p_this$0) : this$0(p_this$0) {
}

void WindowVia_RemovePadstackListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    if (this$0->board_frame != nullptr && this$0->board_frame->routing_blocks_gui())
        return;
    board::BasicBoard* pcb = java::narrow<board::BasicBoard*>(this$0->board_frame->board_panel->board_handling->get_routing_board());
    java::Array<library::Padstack*> via_padstacks = pcb->library->get_via_padstacks();
    library::Padstack* selected_value = input_choice<library::Padstack>(this$0, this$0->resources.getString(QStringLiteral("choose_padstack_to_remove")), this$0->resources.getString(QStringLiteral("remove_via_padstack")), via_padstacks, via_padstacks[0]);
    if (java::fr_eq(selected_value, nullptr)) {
        return;
    }
    library::Padstack* selected_padstack = java::narrow<library::Padstack*>(java::narrow<library::Padstack*>(selected_value));
    rules::ViaInfo* via_with_selected_padstack = nullptr;
    for (int32_t i = 0; (java::fr_cmp(i, pcb->rules->via_infos->count()) < 0); ++i) {
        if (java::fr_eq(pcb->rules->via_infos->get(i)->get_padstack(), selected_padstack)) {
            (java::fr_assign(via_with_selected_padstack, pcb->rules->via_infos->get(i)));
            break;
        }
    }
    if ((!java::fr_eq(via_with_selected_padstack, nullptr))) {
        QString message = ((this$0->resources.getString(QString::fromUtf8("\x6d\x65\x73\x73\x61\x67\x65\x5f\x34", 9)) + QString::fromUtf8("\x20", 1)) + via_with_selected_padstack->get_name());
        this$0->board_frame->screen_messages->set_status_message(message);
        return;
    }
    pcb->library->remove_via_padstack(java::narrow<library::Padstack*>(selected_padstack), java::narrow<board::BasicBoard*>(pcb));
}

WindowVia_ShowViasListener::WindowVia_ShowViasListener(gui::WindowVia* p_this$0) : this$0(p_this$0) {
}

void WindowVia_ShowViasListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    java::util::Collection<board::ObjectInfoPanel_Printable*>* object_list = java::narrow<java::util::Collection<board::ObjectInfoPanel_Printable*>*>(new java::util::LinkedList<board::ObjectInfoPanel_Printable*>());
    rules::ViaInfos* via_infos = java::narrow<rules::ViaInfos*>(this$0->board_frame->board_panel->board_handling->get_routing_board()->rules->via_infos);
    for (int32_t i = 0; (java::fr_cmp(i, via_infos->count()) < 0); ++i) {
        object_list->add(via_infos->get(i));
    }
    board::CoordinateTransform* coordinate_transform = java::narrow<board::CoordinateTransform*>(this$0->board_frame->board_panel->board_handling->coordinate_transform);
    gui::WindowObjectInfo* new_window = java::narrow<gui::WindowObjectInfo*>(gui::WindowObjectInfo::display(this$0->resources.getString(QString::fromUtf8("\x61\x76\x61\x69\x6c\x61\x62\x6c\x65\x5f\x76\x69\x61\x73", 14)), object_list, this$0->board_frame, coordinate_transform));
    java::awt::Point loc = this$0->getLocation();
    java::awt::Point new_window_location = java::awt::Point(static_cast<int32_t>((loc.getX() + this$0->WINDOW_OFFSET)), static_cast<int32_t>((loc.getY() + this$0->WINDOW_OFFSET)));
    new_window->setLocation(new_window_location);
    this$0->subwindows->add(new_window);
}

WindowVia_EditViasListener::WindowVia_EditViasListener(gui::WindowVia* p_this$0) : this$0(p_this$0) {
}

void WindowVia_EditViasListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    this$0->board_frame->edit_vias_window->setVisible(true);
}

WindowVia_ShowViaRuleListener::WindowVia_ShowViaRuleListener(gui::WindowVia* p_this$0) : this$0(p_this$0) {
}

void WindowVia_ShowViaRuleListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    java::util::LinkedList<java::lang::Object*>* selected_objects = java::narrow<java::util::LinkedList<java::lang::Object*>*>(this$0->rule_list->getSelectedValuesList());
    if ((java::fr_cmp(selected_objects->size(), 0) <= 0)) {
        return;
    }
    java::util::Collection<board::ObjectInfoPanel_Printable*>* object_list = java::narrow<java::util::Collection<board::ObjectInfoPanel_Printable*>*>(new java::util::LinkedList<board::ObjectInfoPanel_Printable*>());
    for (int32_t i = 0; (java::fr_cmp(i, selected_objects->size()) < 0); ++i) {
        object_list->add(java::narrow<board::ObjectInfoPanel_Printable*>(selected_objects->get(i)));
    }
    board::CoordinateTransform* coordinate_transform = java::narrow<board::CoordinateTransform*>(this$0->board_frame->board_panel->board_handling->coordinate_transform);
    gui::WindowObjectInfo* new_window = java::narrow<gui::WindowObjectInfo*>(gui::WindowObjectInfo::display(this$0->resources.getString(QString::fromUtf8("\x73\x65\x6c\x65\x63\x74\x65\x64\x5f\x72\x75\x6c\x65", 13)), object_list, this$0->board_frame, coordinate_transform));
    java::awt::Point loc = this$0->getLocation();
    java::awt::Point new_window_location = java::awt::Point(static_cast<int32_t>((loc.getX() + this$0->WINDOW_OFFSET)), static_cast<int32_t>((loc.getY() + this$0->WINDOW_OFFSET)));
    new_window->setLocation(new_window_location);
    this$0->subwindows->add(new_window);
}

WindowVia_EditViaRuleListener::WindowVia_EditViaRuleListener(gui::WindowVia* p_this$0) : this$0(p_this$0) {
}

void WindowVia_EditViaRuleListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    java::lang::Object* selected_object = java::narrow<java::lang::Object*>(this$0->rule_list->getSelectedValue());
    if ((java::fr_eq(selected_object, nullptr) || !(java::narrow<rules::ViaRule*>(selected_object) != nullptr))) {
        return;
    }
    rules::BoardRules* board_rules = java::narrow<rules::BoardRules*>(this$0->board_frame->board_panel->board_handling->get_routing_board()->rules);
    gui::WindowViaRule* new_window = java::narrow<gui::WindowViaRule*>(new gui::WindowViaRule(java::narrow<rules::ViaRule*>(selected_object), board_rules->via_infos, this$0->board_frame));
    java::awt::Point loc = this$0->getLocation();
    java::awt::Point new_window_location = java::awt::Point(static_cast<int32_t>((loc.getX() + this$0->WINDOW_OFFSET)), static_cast<int32_t>((loc.getY() + this$0->WINDOW_OFFSET)));
    new_window->setLocation(new_window_location);
    this$0->subwindows->add(new_window);
}

WindowVia_AddViaRuleListener::WindowVia_AddViaRuleListener(gui::WindowVia* p_this$0) : this$0(p_this$0) {
}

void WindowVia_AddViaRuleListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    if (this$0->board_frame != nullptr && this$0->board_frame->routing_blocks_gui())
        return;
    QString new_name = input_text_dialog(this$0, this$0->resources.getString(QStringLiteral("message_5")));
    if (java::fr_eq(new_name, nullptr)) {
        return;
    }
    (java::fr_assign(new_name, new_name.trimmed()));
    if (((new_name) == (QString()))) {
        return;
    }
    rules::ViaRule* new_via_rule = java::narrow<rules::ViaRule*>(new rules::ViaRule(new_name));
    rules::BoardRules* board_rules = java::narrow<rules::BoardRules*>(this$0->board_frame->board_panel->board_handling->get_routing_board()->rules);
    board_rules->via_rules->add(new_via_rule);
    this$0->rule_list_model->addElement(new_via_rule);
    this$0->board_frame->refresh_windows();
}

WindowVia_RemoveViaRuleListener::WindowVia_RemoveViaRuleListener(gui::WindowVia* p_this$0) : this$0(p_this$0) {
}

void WindowVia_RemoveViaRuleListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    if (this$0->board_frame != nullptr && this$0->board_frame->routing_blocks_gui())
        return;
    java::lang::Object* selected_object = java::narrow<java::lang::Object*>(this$0->rule_list->getSelectedValue());
    if ((java::fr_eq(selected_object, nullptr) || !(java::narrow<rules::ViaRule*>(selected_object) != nullptr))) {
        return;
    }
    rules::ViaRule* selected_rule = java::narrow<rules::ViaRule*>(java::narrow<rules::ViaRule*>(selected_object));
    QString message = (((this$0->resources.getString(QString::fromUtf8("\x72\x65\x6d\x6f\x76\x65\x5f\x76\x69\x61\x5f\x72\x75\x6c\x65", 15)) + QString::fromUtf8("\x20", 1)) + selected_rule->name) + QString::fromUtf8("\x3f", 1));
    if (gui::WindowMessage::confirm(message)) {
        rules::BoardRules* board_rules = java::narrow<rules::BoardRules*>(this$0->board_frame->board_panel->board_handling->get_routing_board()->rules);
        board_rules->via_rules->remove(selected_rule);
        this$0->rule_list_model->removeElement(selected_rule);
    }
}
}
