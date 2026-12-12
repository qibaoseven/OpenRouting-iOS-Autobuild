#include "gui/WindowObjectInfo.h"
#include "gui/fr_package.h"
#include "board/PrintableShape.h"
#include "board/CoordinateTransform.h"
#include "board/Pin.h"
#include "board/Trace.h"
#include "board/Item.h"
#include "board/Via.h"
#include "board/ObjectInfoPanel.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/FloatPoint.h"

namespace gui {
WindowObjectInfo::WindowObjectInfo(gui::BoardFrame* p_board_frame, board::CoordinateTransform* p_coordinate_transform) : gui::BoardTemporarySubWindow(p_board_frame) {
    this->subwindows = new java::util::LinkedList<gui::WindowObjectInfo*>();
    resources = bundle("gui.resources.WindowObjectInfo", p_board_frame->get_locale());
    coordinate_transform = p_coordinate_transform;
    auto* pane = new java::swing::JTextPane();
    pane->setEditable(false);
    text_pane = pane;
    number_format = java::text::NumberFormat::getInstance(p_board_frame->get_locale());
    number_format->setMaximumFractionDigits(4);
    javax::swing::text::StyledDocument* document = pane->getStyledDocument();
    javax::swing::text::Style* default_style = javax::swing::text::StyleContext::getDefaultStyleContext()->getStyle(javax::swing::text::StyleContext::DEFAULT_STYLE);
    javax::swing::text::Style* bold_style = document->addStyle(QStringLiteral("bold"), default_style);
    javax::swing::text::StyleConstants::setBold(bold_style, true);
    auto* lay = new QVBoxLayout(this);
    lay->addWidget(text_pane);
    addWindowListener([this](java::awt::event::WindowEvent) { dispose(); });
}

WindowObjectInfo::WindowObjectInfo() {
    this->subwindows = new java::util::LinkedList<gui::WindowObjectInfo*>();
}

void WindowObjectInfo::display(java::util::Collection<board::Item*>* p_item_list, gui::BoardFrame* p_board_frame, board::CoordinateTransform* p_coordinate_transform, java::awt::Point p_location) {
    gui::WindowObjectInfo* new_instance = java::narrow<gui::WindowObjectInfo*>(new gui::WindowObjectInfo(p_board_frame, p_coordinate_transform));
    new_instance->setTitle(new_instance->resources.getString(QString::fromUtf8("\x74\x69\x74\x6c\x65", 5)));
    int32_t pin_count = 0;
    int32_t via_count = 0;
    int32_t trace_count = 0;
    double cumulative_trace_length = java::fr_num(0);
    for (auto* fr_fe_curr_object : java::iterate(p_item_list)) {
        board::ObjectInfoPanel_Printable* curr_object = java::narrow<board::ObjectInfoPanel_Printable*>(fr_fe_curr_object);
{
        curr_object->print_info(new_instance, p_board_frame->get_locale());
        if ((java::narrow<board::Pin*>(curr_object) != nullptr)) {
            ++pin_count;
        } else         if ((java::narrow<board::Via*>(curr_object) != nullptr)) {
            ++via_count;
        } else         if ((java::narrow<board::Trace*>(curr_object) != nullptr)) {
            ++trace_count;
            (cumulative_trace_length += java::narrow<board::Trace*>(curr_object)->get_length());
        }
    }
    }
    new_instance->append_bold((new_instance->resources.getString(QString::fromUtf8("\x73\x75\x6d\x6d\x61\x72\x79", 7)) + QString::fromUtf8("\x20", 1)));
    java::text::NumberFormat* number_format = java::narrow<java::text::NumberFormat*>(java::text::NumberFormat::getInstance(p_board_frame->get_locale()));
    if ((java::fr_cmp(pin_count, 0) > 0)) {
        new_instance->append(number_format->format(pin_count));
        if (java::fr_eq(pin_count, 1)) {
            new_instance->append((QString::fromUtf8("\x20", 1) + new_instance->resources.getString(QString::fromUtf8("\x70\x69\x6e", 3))));
        } else {
            new_instance->append((QString::fromUtf8("\x20", 1) + new_instance->resources.getString(QString::fromUtf8("\x70\x69\x6e\x73", 4))));
        }
        if ((java::fr_cmp((via_count + trace_count), 0) > 0)) {
            new_instance->append(QString::fromUtf8("\x2c\x20", 2));
        }
    }
    if ((java::fr_cmp(via_count, 0) > 0)) {
        new_instance->append(number_format->format(via_count));
        if (java::fr_eq(via_count, 1)) {
            new_instance->append((QString::fromUtf8("\x20", 1) + new_instance->resources.getString(QString::fromUtf8("\x76\x69\x61", 3))));
        } else {
            new_instance->append((QString::fromUtf8("\x20", 1) + new_instance->resources.getString(QString::fromUtf8("\x76\x69\x61\x73", 4))));
        }
        if ((java::fr_cmp(trace_count, 0) > 0)) {
            new_instance->append(QString::fromUtf8("\x2c\x20", 2));
        }
    }
    if ((java::fr_cmp(trace_count, 0) > 0)) {
        new_instance->append(number_format->format(trace_count));
        if (java::fr_eq(trace_count, 1)) {
            new_instance->append(((QString::fromUtf8("\x20", 1) + new_instance->resources.getString(QString::fromUtf8("\x74\x72\x61\x63\x65", 5))) + QString::fromUtf8("\x20", 1)));
        } else {
            new_instance->append(((QString::fromUtf8("\x20", 1) + new_instance->resources.getString(QString::fromUtf8("\x74\x72\x61\x63\x65\x73", 6))) + QString::fromUtf8("\x20", 1)));
        }
        new_instance->append(cumulative_trace_length);
    }
    new_instance->pack();
    java::awt::Dimension size = new_instance->getSize();
    if ((java::fr_cmp(size.getHeight(), WindowObjectInfo::MAX_WINDOW_HEIGHT) > 0)) {
        new_instance->setPreferredSize(java::awt::Dimension((static_cast<int32_t>(size.getWidth()) + WindowObjectInfo::SCROLLBAR_ADD), WindowObjectInfo::MAX_WINDOW_HEIGHT));
        new_instance->pack();
    }
    new_instance->setLocation(p_location);
    new_instance->setVisible(true);
}

gui::WindowObjectInfo* WindowObjectInfo::display(QString p_title, java::util::Collection<board::ObjectInfoPanel_Printable*>* p_object_list, gui::BoardFrame* p_board_frame, board::CoordinateTransform* p_coordinate_transform) {
    gui::WindowObjectInfo* new_window = java::narrow<gui::WindowObjectInfo*>(new gui::WindowObjectInfo(p_board_frame, p_coordinate_transform));
    new_window->setTitle(p_title);
    if (p_object_list->isEmpty()) {
        new_window->append(new_window->resources.getString(QString::fromUtf8("\x6c\x69\x73\x74\x5f\x65\x6d\x70\x74\x79", 10)));
    }
    for (auto* fr_fe_curr_object : java::iterate(p_object_list)) {
        board::ObjectInfoPanel_Printable* curr_object = java::narrow<board::ObjectInfoPanel_Printable*>(fr_fe_curr_object);
{
        curr_object->print_info(new_window, p_board_frame->get_locale());
    }
    }
    new_window->pack();
    java::awt::Dimension size = new_window->getSize();
    if ((java::fr_cmp(size.getHeight(), WindowObjectInfo::MAX_WINDOW_HEIGHT) > 0)) {
        new_window->setPreferredSize(java::awt::Dimension((static_cast<int32_t>(size.getWidth()) + WindowObjectInfo::SCROLLBAR_ADD), WindowObjectInfo::MAX_WINDOW_HEIGHT));
        new_window->pack();
    }
    new_window->setVisible(true);
    return java::narrow<gui::WindowObjectInfo*>(new_window);
}

bool WindowObjectInfo::append(QString p_string, QString p_style) {
    auto* pane = static_cast<java::swing::JTextPane*>(text_pane);
    if (!pane)
        return false;
    javax::swing::text::StyledDocument* document = pane->getStyledDocument();
    try {
    document->insertString(document->getLength(), p_string, document->getStyle(p_style));
    } catch (javax::swing::text::BadLocationException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x4f\x62\x6a\x65\x63\x74\x49\x6e\x66\x6f\x57\x69\x6e\x64\x6f\x77\x2e\x61\x70\x70\x65\x6e\x64\x3a\x20\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x69\x6e\x73\x65\x72\x74\x20\x74\x65\x78\x74\x20\x69\x6e\x74\x6f\x20\x74\x65\x78\x74\x20\x70\x61\x6e\x65\x2e", 62));
    return java::fr_num(false);
    }
    return java::fr_num(true);
}

bool WindowObjectInfo::append(QString p_string) {
    return java::fr_num(this->append(p_string, QString::fromUtf8("\x6e\x6f\x72\x6d\x61\x6c", 6)));
}

bool WindowObjectInfo::append_bold(QString p_string) {
    return java::fr_num(this->append(p_string, QString::fromUtf8("\x62\x6f\x6c\x64", 4)));
}

bool WindowObjectInfo::append(double p_value) {
    java::lang::Float* value = java::lang::Float::valueOf(java::fr_num(static_cast<float>(this->coordinate_transform->board_to_user(p_value))));
    return java::fr_num(this->append(number_format->format(value)));
}

bool WindowObjectInfo::append_without_transforming(double p_value) {
    java::lang::Float* value = java::lang::Float::valueOf(java::fr_num(static_cast<float>(p_value)));
    return java::fr_num(this->append(number_format->format(value)));
}

bool WindowObjectInfo::append(geometry::planar::FloatPoint* p_point) {
    geometry::planar::FloatPoint* transformed_point = java::narrow<geometry::planar::FloatPoint*>(this->coordinate_transform->board_to_user(p_point));
    return java::fr_num(this->append(transformed_point->to_string(java::fr_deref(this->board_frame->get_locale()))));
}

bool WindowObjectInfo::append(geometry::planar::Shape* p_shape, java::util::Locale p_locale) {
    board::PrintableShape* transformed_shape = java::narrow<board::PrintableShape*>(this->coordinate_transform->board_to_user(p_shape, java::fr_deref(p_locale)));
    if (java::fr_eq(transformed_shape, nullptr)) {
        return java::fr_num(false);
    }
    return java::fr_num(this->append(transformed_shape->toString()));
}

bool WindowObjectInfo::newline() {
    return java::fr_num(this->append(QString::fromUtf8("\x0a", 1)));
}

bool WindowObjectInfo::indent() {
    return java::fr_num(this->append(QString::fromUtf8("\x20\x20\x20\x20\x20\x20\x20", 7)));
}

bool WindowObjectInfo::append(QString p_button_name, QString p_window_title, board::ObjectInfoPanel_Printable* p_object) {
    java::util::Collection<board::ObjectInfoPanel_Printable*>* object_list = java::narrow<java::util::Collection<board::ObjectInfoPanel_Printable*>*>(new java::util::LinkedList<board::ObjectInfoPanel_Printable*>());
    object_list->add(p_object);
    return java::fr_num(this->append_objects(p_button_name, p_window_title, object_list));
}

bool WindowObjectInfo::append_items(QString p_button_name, QString p_window_title, java::util::Collection<board::Item*>* p_items) {
    java::util::Collection<board::ObjectInfoPanel_Printable*>* object_list = java::narrow<java::util::Collection<board::ObjectInfoPanel_Printable*>*>(new java::util::LinkedList<board::ObjectInfoPanel_Printable*>());
    object_list->addAll(p_items);
    return java::fr_num(this->append_objects(p_button_name, p_window_title, object_list));
}

bool WindowObjectInfo::append_objects(QString p_button_name, QString p_window_title, java::util::Collection<board::ObjectInfoPanel_Printable*>* p_objects) {
    java::swing::JButton* button = java::narrow<java::swing::JButton*>(new java::swing::JButton());
    button->setText(p_button_name);
    button->setBorderPainted(false);
    button->setContentAreaFilled(false);
    button->setMargin(QMargins(0, 0, 0, 0));
    button->setAlignmentY(0.75f);
    button->setForeground(java::awt::Color::blue);
    button->addActionListener(new gui::WindowObjectInfo_InfoButtonListener(this, p_window_title, p_objects));
    auto* pane = static_cast<java::swing::JTextPane*>(text_pane);
    if (!pane)
        return false;
    javax::swing::text::StyledDocument* document = pane->getStyledDocument();
    javax::swing::text::Style* default_style = java::narrow<javax::swing::text::Style*>(javax::swing::text::StyleContext::getDefaultStyleContext()->getStyle(javax::swing::text::StyleContext::DEFAULT_STYLE));
    javax::swing::text::Style* button_style = java::narrow<javax::swing::text::Style*>(document->addStyle(p_button_name, default_style));
    javax::swing::text::StyleConstants::setAlignment(button_style, javax::swing::text::StyleConstants::ALIGN_CENTER);
    javax::swing::text::StyleConstants::setComponent(button_style, button);
    try {
    document->insertString(document->getLength(), p_button_name, button_style);
    } catch (javax::swing::text::BadLocationException* e) {
    java::lang::System::err.println(QString::fromUtf8("\x4f\x62\x6a\x65\x63\x74\x49\x6e\x66\x6f\x57\x69\x6e\x64\x6f\x77\x2e\x61\x70\x70\x65\x6e\x64\x3a\x20\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x69\x6e\x73\x65\x72\x74\x20\x74\x65\x78\x74\x20\x69\x6e\x74\x6f\x20\x74\x65\x78\x74\x20\x70\x61\x6e\x65\x2e", 62));
    return java::fr_num(false);
    }
    return java::fr_num(true);
}

void WindowObjectInfo::dispose() {
    for (auto* fr_fe_curr_subwindow : java::iterate(this->subwindows)) {
        gui::WindowObjectInfo* curr_subwindow = java::narrow<gui::WindowObjectInfo*>(fr_fe_curr_subwindow);
{
        if ((!java::fr_eq(curr_subwindow, nullptr))) {
            curr_subwindow->dispose();
        }
    }
    }
    gui::BoardTemporarySubWindow::dispose();
}

WindowObjectInfo_InfoButtonListener::WindowObjectInfo_InfoButtonListener(gui::WindowObjectInfo* p_this$0, QString p_title, java::util::Collection<board::ObjectInfoPanel_Printable*>* p_objects) : this$0(p_this$0) {
    (java::fr_assign(this->title, p_title));
    (java::fr_assign(this->objects, p_objects));
}

void WindowObjectInfo_InfoButtonListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    if (this$0->board_frame != nullptr && this$0->board_frame->routing_blocks_gui())
        return;
    gui::WindowObjectInfo* new_window = java::narrow<gui::WindowObjectInfo*>(this$0->display(this->title, this->objects, this$0->board_frame, this$0->coordinate_transform));
    java::awt::Point loc = this$0->getLocation();
    java::awt::Point new_window_location = java::awt::Point(static_cast<int32_t>((loc.getX() + this->WINDOW_OFFSET)), static_cast<int32_t>((loc.getY() + this->WINDOW_OFFSET)));
    new_window->setLocation(new_window_location);
    this$0->subwindows->add(new_window);
}
}
