#include "interactive/MenuState.h"
#include "interactive/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "board/Item.h"
#include "board/ItemSelectionFilter.h"
#include "board/TestLevel.h"
#include "board/Pin.h"
#include "board/Layer.h"
#include "board/LayerStructure.h"
#include "board/TestLevel.h"
#include "board/Item.h"
#include "board/ItemSelectionFilter.h"
#include "geometry/planar/FloatPoint.h"
#include "rules/BoardRules.h"
#include "rules/ClearanceMatrix.h"
#include "rules/Nets.h"
#include "rules/Net.h"
#include "rules/NetClass.h"
#include "board/BoardObservers.h"
#include "board/ItemSelectionFilter.h"
#include "library/Padstack.h"
#include "rules/ViaInfos.h"
#include "rules/NetClasses.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/FloatPoint.h"
#include "board/Layer.h"
#include "board/BasicBoard.h"
#include "board/LayerStructure.h"
#include "board/Components.h"
#include "board/Communication.h"
#include "library/BoardLibrary.h"
#include "library/Padstacks.h"
#include "library/Packages.h"
#include "library/Package.h"
#include "library/LogicalParts.h"
#include "library/LogicalPart.h"
#include "board/RoutingBoard.h"
#include "board/FixedState.h"
#include "board/SearchTreeManager.h"
#include "board/ShapeSearchTree.h"
#include "board/ConductionArea.h"
#include "board/Item.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Direction.h"
#include "geometry/planar/IntPoint.h"
#include "rules/ViaInfo.h"
#include "rules/ViaRule.h"
#include "interactive/BoardHandling.h"
#include "interactive/Settings.h"
#include "interactive/AutorouteSettings.h"
#include "interactive/ScreenMessages.h"
#include "interactive/RatsNest.h"
#include "board/CoordinateTransform.h"
#include "boardgraphics/GraphicsContext.h"
#include "gui/BoardPanel.h"
#include "gui/BoardFrame.h"
#include "boardgraphics/CoordinateTransform.h"
#include "designformats/specctra/CoordinateTransform.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"

namespace interactive {
MenuState::MenuState(interactive::BoardHandling* p_board_handle, interactive::Logfile* p_logfile) : interactive::InteractiveState(nullptr, p_board_handle, p_logfile) {
    (java::fr_assign(this->return_state, this));
}

java::swing::JPopupMenu* MenuState::get_popup_menu() {
    return java::narrow<java::swing::JPopupMenu*>(this->hdlg->get_panel()->popup_menu_main);
}

interactive::InteractiveState* MenuState::select_items(geometry::planar::FloatPoint* p_location) {
    this->hdlg->display_layer_messsage();
    java::util::TreeSet<board::Item*>* picked_items = java::narrow<java::util::TreeSet<board::Item*>*>(this->hdlg->pick_items(java::narrow<geometry::planar::FloatPoint*>(p_location)));
    bool something_found = java::fr_num((java::fr_cmp(picked_items->size(), 0) > 0));
    interactive::InteractiveState* result = nullptr;
    if (something_found) {
        (java::fr_assign(result, interactive::SelectedItemState::get_instance(picked_items, java::narrow<interactive::InteractiveState*>(this), java::narrow<interactive::BoardHandling*>(hdlg), java::narrow<interactive::Logfile*>(this->logfile))));
        this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x69\x6e\x5f\x73\x65\x6c\x65\x63\x74\x5f\x6d\x6f\x64\x65", 14)));
        if ((!java::fr_eq(logfile, nullptr))) {
            this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::START_SELECT), p_location);
        }
    } else {
        (java::fr_assign(result, this));
    }
    this->hdlg->repaint();
    return java::narrow<interactive::InteractiveState*>(result);
}

interactive::InteractiveState* MenuState::swap_pin(geometry::planar::FloatPoint* p_location) {
    board::ItemSelectionFilter* selection_filter = java::narrow<board::ItemSelectionFilter*>(new board::ItemSelectionFilter(board::ItemSelectionFilter_SelectableChoices::PINS));
    java::util::Collection<board::Item*>* picked_items = java::narrow<java::util::Collection<board::Item*>*>(this->hdlg->pick_items(java::narrow<geometry::planar::FloatPoint*>(p_location), java::narrow<board::ItemSelectionFilter*>(selection_filter)));
    interactive::InteractiveState* result = java::narrow<interactive::InteractiveState*>(this);
    if ((java::fr_cmp(picked_items->size(), 0) > 0)) {
        board::Item* first_item = java::narrow<board::Item*>(java::narrow<board::Item*>(picked_items->iterator()->next()));
        if (!(java::narrow<board::Pin*>(first_item) != nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x4d\x65\x6e\x75\x53\x74\x61\x74\x65\x2e\x73\x77\x61\x70\x5f\x70\x69\x6e\x3a\x20\x50\x69\x6e\x20\x65\x78\x70\x65\x63\x74\x65\x64", 32));
            return java::narrow<interactive::InteractiveState*>(this);
        }
        board::Pin* selected_pin = java::narrow<board::Pin*>(java::narrow<board::Pin*>(first_item));
        (java::fr_assign(result, interactive::PinSwapState::get_instance(java::narrow<board::Pin*>(selected_pin), java::narrow<interactive::InteractiveState*>(this), java::narrow<interactive::BoardHandling*>(hdlg), java::narrow<interactive::Logfile*>(this->logfile))));
    } else {
        this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x6e\x6f\x5f\x70\x69\x6e\x5f\x73\x65\x6c\x65\x63\x74\x65\x64", 15)));
    }
    this->hdlg->repaint();
    return java::narrow<interactive::InteractiveState*>(result);
}

interactive::InteractiveState* MenuState::key_typed(int32_t p_key_char) {
    interactive::InteractiveState* curr_return_state = java::narrow<interactive::InteractiveState*>(this);
    if (java::fr_eq(p_key_char, 'b')) {
        this->hdlg->redo();
    } else     if (java::fr_eq(p_key_char, 'd')) {
        (java::fr_assign(curr_return_state, interactive::DragMenuState::get_instance(java::narrow<interactive::BoardHandling*>(hdlg), java::narrow<interactive::Logfile*>(logfile))));
    } else     if (java::fr_eq(p_key_char, 'g')) {
        this->hdlg->toggle_ratsnest();
    } else     if (java::fr_eq(p_key_char, 'i')) {
        (java::fr_assign(curr_return_state, this->select_items(java::narrow<geometry::planar::FloatPoint*>(this->hdlg->get_current_mouse_position()))));
    } else     if (java::fr_eq(p_key_char, 'p')) {
        this->hdlg->settings->set_push_enabled(java::fr_num(!this->hdlg->settings->push_enabled));
        this->hdlg->get_panel()->board_frame->refresh_windows();
    } else     if (java::fr_eq(p_key_char, 'r')) {
        (java::fr_assign(curr_return_state, interactive::RouteMenuState::get_instance(java::narrow<interactive::BoardHandling*>(hdlg), java::narrow<interactive::Logfile*>(logfile))));
    } else     if (java::fr_eq(p_key_char, 's')) {
        (java::fr_assign(curr_return_state, interactive::SelectMenuState::get_instance(java::narrow<interactive::BoardHandling*>(hdlg), java::narrow<interactive::Logfile*>(logfile))));
    } else     if (java::fr_eq(p_key_char, 't')) {
        (java::fr_assign(curr_return_state, interactive::RouteState::get_instance(java::narrow<geometry::planar::FloatPoint*>(this->hdlg->get_current_mouse_position()), java::narrow<interactive::InteractiveState*>(this), java::narrow<interactive::BoardHandling*>(hdlg), java::narrow<interactive::Logfile*>(logfile))));
    } else     if (java::fr_eq(p_key_char, 'u')) {
        this->hdlg->undo();
    } else     if (java::fr_eq(p_key_char, 'v')) {
        this->hdlg->toggle_clearance_violations();
    } else     if (java::fr_eq(p_key_char, 'w')) {
        (java::fr_assign(curr_return_state, this->swap_pin(java::narrow<geometry::planar::FloatPoint*>(this->hdlg->get_current_mouse_position()))));
    } else     if (java::fr_eq(p_key_char, '+')) {
        board::LayerStructure* layer_structure = java::narrow<board::LayerStructure*>(this->hdlg->get_routing_board()->layer_structure);
        int32_t current_layer_no = java::fr_num(this->hdlg->settings->layer);
        for (; ; ) {
            ++current_layer_no;
            if (((java::fr_cmp(current_layer_no, layer_structure->arr.length) >= 0) || layer_structure->arr[current_layer_no]->is_signal)) {
                break;
            }
        }
        if ((java::fr_cmp(current_layer_no, layer_structure->arr.length) < 0)) {
            this->hdlg->set_current_layer(java::fr_num(current_layer_no));
        }
    } else     if (java::fr_eq(p_key_char, '-')) {
        board::LayerStructure* layer_structure = java::narrow<board::LayerStructure*>(this->hdlg->get_routing_board()->layer_structure);
        int32_t current_layer_no = java::fr_num(this->hdlg->settings->layer);
        for (; ; ) {
            --current_layer_no;
            if (((java::fr_cmp(current_layer_no, 0) < 0) || layer_structure->arr[current_layer_no]->is_signal)) {
                break;
            }
        }
        if ((java::fr_cmp(current_layer_no, 0) >= 0)) {
            this->hdlg->set_current_layer(java::fr_num(current_layer_no));
        }
    } else {
        (java::fr_assign(curr_return_state, interactive::InteractiveState::key_typed(p_key_char)));
    }
    return java::narrow<interactive::InteractiveState*>(curr_return_state);
}

interactive::InteractiveState* MenuState::complete() {
    return java::narrow<interactive::InteractiveState*>(this);
}

interactive::InteractiveState* MenuState::cancel() {
    return java::narrow<interactive::InteractiveState*>(this);
}

void MenuState::set_toolbar() {
    this->hdlg->get_panel()->board_frame->set_menu_toolbar();
}
}
