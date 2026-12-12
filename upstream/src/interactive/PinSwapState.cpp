#include "interactive/PinSwapState.h"
#include "interactive/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "board/Pin.h"
#include "board/Item.h"
#include "board/ItemSelectionFilter.h"
#include "board/Pin.h"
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
PinSwapState::PinSwapState(board::Pin* p_pin_to_swap, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) : interactive::InteractiveState(p_return_state, p_board_handling, p_logfile) {
    this->to_pin = nullptr;
    (java::fr_assign(this->from_pin, p_pin_to_swap));
    (java::fr_assign(this->swappable_pins, p_pin_to_swap->get_swappable_pins()));
}

PinSwapState::PinSwapState() {
    this->to_pin = nullptr;
}

interactive::InteractiveState* PinSwapState::get_instance(board::Pin* p_pin_to_swap, interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) {
    interactive::PinSwapState* new_state = java::narrow<interactive::PinSwapState*>(new interactive::PinSwapState(p_pin_to_swap, p_return_state, p_board_handling, p_logfile));
    if (new_state->swappable_pins->isEmpty()) {
        new_state->hdlg->screen_messages->set_status_message(new_state->resources.getString(QString::fromUtf8("\x6e\x6f\x5f\x73\x77\x61\x70\x70\x61\x62\x6c\x65\x5f\x70\x69\x6e\x5f\x66\x6f\x75\x6e\x64", 22)));
        return java::narrow<interactive::InteractiveState*>(p_return_state);
    }
    new_state->hdlg->screen_messages->set_status_message(new_state->resources.getString(QString::fromUtf8("\x70\x6c\x65\x61\x73\x65\x5f\x63\x6c\x69\x63\x6b\x5f\x73\x65\x63\x6f\x6e\x64\x5f\x70\x69\x6e\x5f\x77\x69\x74\x68\x5f\x74\x68\x65\x5f\x6c\x65\x66\x74\x5f\x6d\x6f\x75\x73\x65\x5f\x62\x75\x74\x74\x6f\x6e", 50)));
    return java::narrow<interactive::InteractiveState*>(new_state);
}

interactive::InteractiveState* PinSwapState::left_button_clicked(geometry::planar::FloatPoint* p_location) {
    board::ItemSelectionFilter* selection_filter = java::narrow<board::ItemSelectionFilter*>(new board::ItemSelectionFilter(board::ItemSelectionFilter_SelectableChoices::PINS));
    java::util::Collection<board::Item*>* picked_items = java::narrow<java::util::Collection<board::Item*>*>(this->hdlg->pick_items(java::narrow<geometry::planar::FloatPoint*>(p_location), java::narrow<board::ItemSelectionFilter*>(selection_filter)));
    if (picked_items->isEmpty()) {
        this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x6e\x6f\x5f\x70\x69\x6e\x5f\x73\x65\x6c\x65\x63\x74\x65\x64", 15)));
        return java::narrow<interactive::InteractiveState*>(this->cancel());
    }
    board::Item* to_item = java::narrow<board::Item*>(java::narrow<board::Item*>(picked_items->iterator()->next()));
    if (!(java::narrow<board::Pin*>(to_item) != nullptr)) {
        this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x70\x69\x63\x6b\x65\x64\x5f\x70\x69\x6e\x5f\x65\x78\x70\x65\x63\x74\x65\x64", 19)));
        return java::narrow<interactive::InteractiveState*>(this->cancel());
    }
    (java::fr_assign(this->to_pin, java::narrow<board::Pin*>(to_item)));
    if (!swappable_pins->contains(this->to_pin)) {
        return java::narrow<interactive::InteractiveState*>(this->cancel());
    }
    return java::narrow<interactive::InteractiveState*>(this->complete());
}

interactive::InteractiveState* PinSwapState::complete() {
    if ((java::fr_eq(this->from_pin, nullptr) || java::fr_eq(this->to_pin, nullptr))) {
        this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x70\x69\x6e\x5f\x74\x6f\x5f\x73\x77\x61\x70\x5f\x6d\x69\x73\x73\x69\x6e\x67", 19)));
        return java::narrow<interactive::InteractiveState*>(this->cancel());
    }
    if (((java::fr_cmp(this->from_pin->net_count(), 1) > 0) || (java::fr_cmp(this->to_pin->net_count(), 1) > 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x69\x6e\x53\x77\x61\x70\x53\x74\x61\x74\x65\x2e\x63\x6f\x6d\x70\x6c\x65\x74\x65\x3a\x20\x70\x69\x6e\x20\x73\x77\x61\x70\x20\x6e\x6f\x74\x20\x79\x65\x74\x20\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x64\x20\x66\x6f\x72\x20\x70\x69\x6e\x73\x20\x62\x65\x6c\x6f\x6e\x67\x69\x6e\x67\x20\x74\x6f\x20\x6d\x6f\x72\x65\x20\x74\x68\x61\x6e\x20\x31\x20\x6e\x65\x74\x20", 90));
        return java::narrow<interactive::InteractiveState*>(this->cancel());
    }
    int32_t from_net_no;
    if ((java::fr_cmp(this->from_pin->net_count(), 0) > 0)) {
        (java::fr_assign(from_net_no, this->from_pin->get_net_no(0)));
    } else {
        (java::fr_assign(from_net_no, -1));
    }
    int32_t to_net_no;
    if ((java::fr_cmp(this->to_pin->net_count(), 0) > 0)) {
        (java::fr_assign(to_net_no, this->to_pin->get_net_no(0)));
    } else {
        (java::fr_assign(to_net_no, -1));
    }
    if (!this->hdlg->get_routing_board()->check_change_net(java::narrow<board::Item*>(this->from_pin), java::fr_num(to_net_no))) {
        this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x70\x69\x6e\x5f\x6e\x6f\x74\x5f\x73\x77\x61\x70\x70\x65\x64\x5f\x62\x65\x63\x61\x75\x73\x65\x5f\x69\x74\x5f\x69\x73\x5f\x61\x6c\x72\x65\x61\x64\x79\x5f\x63\x6f\x6e\x6e\x65\x63\x74\x65\x64", 47)));
        return java::narrow<interactive::InteractiveState*>(this->cancel());
    }
    if (!this->hdlg->get_routing_board()->check_change_net(java::narrow<board::Item*>(this->to_pin), java::fr_num(from_net_no))) {
        this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x70\x69\x6e\x5f\x6e\x6f\x74\x5f\x73\x77\x61\x70\x70\x65\x64\x5f\x62\x65\x63\x61\x75\x73\x65\x5f\x73\x65\x63\x6f\x6e\x64\x5f\x70\x69\x6e\x5f\x69\x73\x5f\x61\x6c\x72\x65\x61\x64\x79\x5f\x63\x6f\x6e\x6e\x65\x63\x74\x65\x64", 55)));
        return java::narrow<interactive::InteractiveState*>(this->cancel());
    }
    this->hdlg->get_routing_board()->generate_snapshot();
    this->from_pin->swap(java::narrow<board::Pin*>(this->to_pin));
    for (int32_t i = 0; (java::fr_cmp(i, this->from_pin->net_count()) < 0); ++i) {
        this->hdlg->update_ratsnest(java::fr_num(this->from_pin->get_net_no(i)));
    }
    for (int32_t i = 0; (java::fr_cmp(i, this->to_pin->net_count()) < 0); ++i) {
        this->hdlg->update_ratsnest(java::fr_num(this->to_pin->get_net_no(i)));
    }
    this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x70\x69\x6e\x5f\x73\x77\x61\x70\x5f\x63\x6f\x6d\x70\x6c\x65\x74\x65\x64", 18)));
    return java::narrow<interactive::InteractiveState*>(this->return_state);
}

void PinSwapState::draw(java::awt::Graphics* p_graphics) {
    java::awt::Color highlight_color = this->hdlg->graphics_context->get_hilight_color();
    double highligt_color_intensity = java::fr_num(this->hdlg->graphics_context->get_hilight_color_intensity());
    from_pin->draw(p_graphics, hdlg->graphics_context, highlight_color, (0.5 * highligt_color_intensity));
    for (auto* fr_fe_curr_pin : java::iterate(this->swappable_pins)) {
        board::Pin* curr_pin = java::narrow<board::Pin*>(fr_fe_curr_pin);
{
        curr_pin->draw(p_graphics, hdlg->graphics_context, highlight_color, highligt_color_intensity);
    }
    }
}
}
