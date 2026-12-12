#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "board/ObjectInfoPanel.h"
#include "gui/BoardTemporarySubWindow.h"
namespace gui {
class WindowObjectInfo : public gui::BoardTemporarySubWindow, public virtual board::ObjectInfoPanel {
public:
    static void display(java::util::Collection<board::Item*>* p_item_list, gui::BoardFrame* p_board_frame, board::CoordinateTransform* p_coordinate_transform, java::awt::Point p_location);
    static gui::WindowObjectInfo* display(QString p_title, java::util::Collection<board::ObjectInfoPanel_Printable*>* p_object_list, gui::BoardFrame* p_board_frame, board::CoordinateTransform* p_coordinate_transform);
    WindowObjectInfo(gui::BoardFrame* p_board_frame, board::CoordinateTransform* p_coordinate_transform);
    virtual bool append(QString p_string, QString p_style);
    virtual bool append(QString p_string);
    virtual bool append_bold(QString p_string);
    virtual bool append(double p_value);
    virtual bool append_without_transforming(double p_value);
    virtual bool append(geometry::planar::FloatPoint* p_point);
    virtual bool append(geometry::planar::Shape* p_shape, java::util::Locale p_locale);
    virtual bool newline();
    virtual bool indent();
    virtual bool append(QString p_button_name, QString p_window_title, board::ObjectInfoPanel_Printable* p_object);
    virtual bool append_items(QString p_button_name, QString p_window_title, java::util::Collection<board::Item*>* p_items);
    virtual bool append_objects(QString p_button_name, QString p_window_title, java::util::Collection<board::ObjectInfoPanel_Printable*>* p_objects);
    virtual void dispose();
    QTextBrowser* text_pane = nullptr;
    board::CoordinateTransform* coordinate_transform = nullptr;
    java::util::ResourceBundle resources{};
    java::text::NumberFormat* number_format = nullptr;
    java::util::Collection<gui::WindowObjectInfo*>* subwindows = nullptr;
    static constexpr int32_t MAX_WINDOW_HEIGHT = 500;
    static constexpr int32_t SCROLLBAR_ADD = 30;
    using board::ObjectInfoPanel::newline;
    using board::ObjectInfoPanel::append_without_transforming;
    using board::ObjectInfoPanel::append_items;
    using board::ObjectInfoPanel::indent;
    using board::ObjectInfoPanel::append_bold;
    using gui::BoardTemporarySubWindow::dispose;
    using board::ObjectInfoPanel::append_objects;
    using board::ObjectInfoPanel::append;
    WindowObjectInfo();
    virtual ~WindowObjectInfo() = default;
};
class WindowObjectInfo_InfoButtonListener : public virtual java::lang::Object {
public:
    gui::WindowObjectInfo* this$0 = nullptr;
    WindowObjectInfo_InfoButtonListener(gui::WindowObjectInfo* p_this$0, QString p_title, java::util::Collection<board::ObjectInfoPanel_Printable*>* p_objects);
    virtual void actionPerformed(java::awt::event::ActionEvent p_evt);
    QString title{};
    java::util::Collection<board::ObjectInfoPanel_Printable*>* objects = nullptr;
    static constexpr int32_t WINDOW_OFFSET = 30;
    WindowObjectInfo_InfoButtonListener() = default;
    virtual ~WindowObjectInfo_InfoButtonListener() = default;
};
}
