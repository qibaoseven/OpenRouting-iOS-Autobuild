#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace board {
class ObjectInfoPanel : public virtual java::lang::Object {
public:
    virtual bool append(QString p_string) = 0;
    virtual bool append_bold(QString p_string) = 0;
    virtual bool append(double p_value) = 0;
    virtual bool append_without_transforming(double p_value) = 0;
    virtual bool append(geometry::planar::FloatPoint* p_point) = 0;
    virtual bool append(geometry::planar::Shape* p_shape, java::util::Locale p_locale) = 0;
    virtual bool newline() = 0;
    virtual bool indent() = 0;
    virtual bool append(QString p_link_name, QString p_window_title, board::ObjectInfoPanel_Printable* p_object) = 0;
    virtual bool append_items(QString p_link_name, QString p_window_title, java::util::Collection<board::Item*>* p_items) = 0;
    virtual bool append_objects(QString p_button_name, QString p_window_title, java::util::Collection<board::ObjectInfoPanel_Printable*>* p_objects) = 0;
    virtual ~ObjectInfoPanel() = default;
};
class ObjectInfoPanel_Printable : public virtual java::lang::Object {
public:
    virtual void print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) = 0;
    virtual ~ObjectInfoPanel_Printable() = default;
};
}
