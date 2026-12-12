#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"
#include <QtWidgets/QLabel>

namespace interactive {
class ScreenMessages : public virtual java::lang::Object {
public:
    ScreenMessages(QLabel* p_status_field, QLabel* p_add_field, QLabel* p_layer_field, QLabel* p_mouse_position, java::util::Locale p_locale);
    virtual void set_status_message(QString p_message);
    virtual void set_add_message(QString p_message);
    virtual void set_layer(QString p_layer_name);
    virtual void set_interactive_autoroute_info(int32_t p_found, int32_t p_not_found, int32_t p_items_to_go);
    virtual void set_batch_autoroute_info(int32_t p_items_to_go, int32_t p_routed, int32_t p_ripped, int32_t p_failed);
    virtual void set_batch_fanout_info(int32_t p_pass_no, int32_t p_components_to_go);
    virtual void set_post_route_info(int32_t p_via_count, double p_trace_length);
    virtual void set_target_layer(QString p_layer_name);
    virtual void set_mouse_position(geometry::planar::FloatPoint* p_pos);
    virtual void clear_add_field();
    virtual void clear();
    virtual void set_write_protected(bool p_value);
    java::util::ResourceBundle resources{};
    java::util::Locale locale{};
    QString active_layer_string{};
    QString target_layer_string{};
    static QString empty_string;
    QLabel* add_field = nullptr;
    QLabel* status_field = nullptr;
    QLabel* layer_field = nullptr;
    QLabel* mouse_position = nullptr;
    QString prev_target_layer_name{};
    bool write_protected = false;
    java::text::NumberFormat* number_format = nullptr;
    ScreenMessages();
    virtual ~ScreenMessages() = default;
};
}
