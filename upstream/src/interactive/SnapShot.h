#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace interactive {
class SnapShot : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777199LL;
    static interactive::SnapShot* get_instance(QString p_name, interactive::BoardHandling* p_board_handling);
    SnapShot(QString p_name, interactive::BoardHandling* p_board_handling);
    QString toString() override;
    virtual QPoint copy_viewport_position();
    virtual void go_to(interactive::BoardHandling* p_board_handling);
    virtual interactive::InteractiveState* get_interactive_state(interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile);
    static int32_t get_no(interactive::InteractiveState* p_interactive_state);
    QString name{};
    interactive::Settings* settings = nullptr;
    int32_t interactive_state_no = 0;
    boardgraphics::GraphicsContext* graphics_context = nullptr;
    QPoint viewport_position{};
    gui::BoardFrame_SubwindowSelections* subwindow_filters = nullptr;
    SnapShot() = default;
    virtual ~SnapShot() = default;
};
class SnapShot_Attributes : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777200LL;
    SnapShot_Attributes();
    SnapShot_Attributes(interactive::SnapShot_Attributes* p_attributes);
    bool object_colors = false;
    bool object_visibility = false;
    bool layer_visibility = false;
    bool display_region = false;
    bool interactive_state = false;
    bool selection_layers = false;
    bool selectable_items = false;
    bool current_layer = false;
    bool rule_selection = false;
    bool manual_rule_settings = false;
    bool push_and_shove_enabled = false;
    bool drag_components_enabled = false;
    bool pull_tight_region = false;
    bool component_grid = false;
    bool info_list_selections = false;
    virtual ~SnapShot_Attributes() = default;
};
}
