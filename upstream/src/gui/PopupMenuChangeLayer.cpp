#include "gui/PopupMenuChangeLayer.h"
#include "gui/fr_package.h"
#include "board/Layer.h"
#include "board/LayerStructure.h"
#include <QtCore/QPointer>

namespace gui {
PopupMenuChangeLayer::PopupMenuChangeLayer(gui::BoardFrame* p_board_frame, QWidget* parent)
    : QMenu(parent)
{
    board_frame = p_board_frame;
    setWindowFlags(Qt::Popup);
    hide();
    board::LayerStructure* layer_structure = p_board_frame->board_panel->board_handling->get_routing_board()->layer_structure;
    item_arr = java::Array<PopupMenuChangeLayer_LayermenuItem*>(layer_structure->signal_layer_count());
    auto resources = bundle("gui.resources.Default", p_board_frame->get_locale());
    setTitle(resources.getString(QStringLiteral("change_layer")));
    setToolTip(resources.getString(QStringLiteral("change_layer_tooltip")));
    int32_t curr_signal_layer_no = 0;
    for (int32_t i = 0; i < layer_structure->arr.length; ++i) {
        if (layer_structure->arr[i]->is_signal) {
            item_arr[curr_signal_layer_no] = new PopupMenuChangeLayer_LayermenuItem(this, i);
            item_arr[curr_signal_layer_no]->setText(layer_structure->arr[i]->name);
            addAction(item_arr[curr_signal_layer_no]);
            ++curr_signal_layer_no;
        }
    }
}

void PopupMenuChangeLayer::disable_item(int32_t p_no)
{
    for (int32_t i = 0; i < item_arr.length; ++i) {
        if (item_arr[i])
            item_arr[i]->setEnabled(i != p_no);
    }
}

PopupMenuChangeLayer_LayermenuItem::PopupMenuChangeLayer_LayermenuItem(gui::PopupMenuChangeLayer* p_this$0, int32_t p_layer_no)
    : QAction(p_this$0), this$0(p_this$0)
{
    auto resources = bundle("gui.resources.Default", this$0->board_frame->get_locale());
    message1 = resources.getString(QStringLiteral("layer_changed_to")) + QLatin1Char(' ');
    layer_no = p_layer_no;
    QPointer<gui::BoardPanel> panel = this$0->board_frame->board_panel;
    const int32_t no = layer_no;
    const QString prefix = message1;
    // Java runs this listener synchronously from the menu item. Keep DirectConnection
    // so --repro-change-layer can hit the same teardown as a real click.
    connect(this, &QAction::triggered, panel.data(), [panel, no, prefix](bool) {
        if (!panel || !panel->board_handling)
            return;
        // Java: change_layer_action then move_mouse. prev_corner is already
        // at the click from BoardPanel::mouse_clicked_action.
        if (panel->board_handling->change_layer_action(no)) {
            auto* ls = panel->board_handling->get_routing_board()->layer_structure;
            if (no >= 0 && no < ls->arr.length && ls->arr[no])
                panel->screen_messages->set_status_message(prefix + ls->arr[no]->name);
        }
        panel->move_mouse(panel->right_button_click_location);
    });
}
}
