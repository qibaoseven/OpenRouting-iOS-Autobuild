#include "interactive/InteractiveState.h"
#include "interactive/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "board/Layer.h"
#include "board/LayerStructure.h"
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
InteractiveState::InteractiveState(interactive::InteractiveState* p_return_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) {
    (java::fr_assign(this->return_state, p_return_state));
    (java::fr_assign(this->hdlg, p_board_handling));
    (java::fr_assign(this->logfile, p_logfile));
    (java::fr_assign(this->resources, java::util::ResourceBundle::getBundle(QString::fromUtf8("\x69\x6e\x74\x65\x72\x61\x63\x74\x69\x76\x65\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x49\x6e\x74\x65\x72\x61\x63\x74\x69\x76\x65\x53\x74\x61\x74\x65", 38), p_board_handling->get_locale())));
}

void InteractiveState::draw(java::awt::Graphics* p_graphics) {

}

interactive::InteractiveState* InteractiveState::left_button_clicked(geometry::planar::FloatPoint* p_location) {
    return java::narrow<interactive::InteractiveState*>(this);
}

interactive::InteractiveState* InteractiveState::button_released() {
    return java::narrow<interactive::InteractiveState*>(this);
}

interactive::InteractiveState* InteractiveState::mouse_moved() {
    geometry::planar::FloatPoint* mouse_position = java::narrow<geometry::planar::FloatPoint*>(this->hdlg->coordinate_transform->board_to_user(hdlg->get_current_mouse_position()));
    this->hdlg->screen_messages->set_mouse_position(java::narrow<geometry::planar::FloatPoint*>(mouse_position));
    return java::narrow<interactive::InteractiveState*>(this);
}

interactive::InteractiveState* InteractiveState::mouse_dragged(geometry::planar::FloatPoint* p_point) {
    return java::narrow<interactive::InteractiveState*>(this);
}

interactive::InteractiveState* InteractiveState::mouse_pressed(geometry::planar::FloatPoint* p_point) {
    return java::narrow<interactive::InteractiveState*>(this);
}

interactive::InteractiveState* InteractiveState::mouse_wheel_moved(int32_t p_rotation) {
    if (java::fr_eq(hdlg->get_current_mouse_position(), nullptr)
        || java::fr_eq(this->hdlg->graphics_context, nullptr)
        || java::fr_eq(this->hdlg->graphics_context->coordinate_transform, nullptr)) {
        return java::narrow<interactive::InteractiveState*>(this);
    }
    java::awt::geom::Point2D* screen_mouse_pos = java::narrow<java::awt::geom::Point2D*>(this->hdlg->graphics_context->coordinate_transform->board_to_screen(hdlg->get_current_mouse_position()));
    hdlg->get_panel()->zoom_with_mouse_wheel(java::narrow<java::awt::geom::Point2D*>(screen_mouse_pos), java::fr_num(p_rotation));
    return java::narrow<interactive::InteractiveState*>(this);
}

interactive::InteractiveState* InteractiveState::key_typed(int32_t p_key_char) {
    interactive::InteractiveState* result = java::narrow<interactive::InteractiveState*>(this);
    java::awt::geom::Point2D* screen_mouse_pos = java::narrow<java::awt::geom::Point2D*>(this->hdlg->graphics_context->coordinate_transform->board_to_screen(hdlg->get_current_mouse_position()));
    if (java::fr_eq(p_key_char, 'a')) {
        hdlg->get_panel()->board_frame->zoom_all();
    } else     if (java::fr_eq(p_key_char, 'c')) {
        hdlg->get_panel()->center_display(java::narrow<java::awt::geom::Point2D*>(screen_mouse_pos));
    } else     if (java::fr_eq(p_key_char, 'f')) {
        (java::fr_assign(result, interactive::ZoomRegionState::get_instance(java::narrow<geometry::planar::FloatPoint*>(hdlg->get_current_mouse_position()), java::narrow<interactive::InteractiveState*>(this), java::narrow<interactive::BoardHandling*>(this->hdlg), java::narrow<interactive::Logfile*>(this->logfile))));
    } else     if (java::fr_eq(p_key_char, 'h')) {
        hdlg->get_panel()->board_frame->select_previous_snapshot();
    }
    if (java::fr_eq(p_key_char, 'j')) {
        hdlg->get_panel()->board_frame->goto_selected_snapshot();
    } else     if (java::fr_eq(p_key_char, 'k')) {
        hdlg->get_panel()->board_frame->select_next_snapshot();
    } else     if (java::fr_eq(p_key_char, 'o')) {
        hdlg->get_panel()->zoom_out(java::narrow<java::awt::geom::Point2D*>(screen_mouse_pos));
    } else     if (java::fr_eq(p_key_char, 'z')) {
        hdlg->get_panel()->zoom_in(java::narrow<java::awt::geom::Point2D*>(screen_mouse_pos));
    } else     if (java::fr_eq(p_key_char, ',')) {
        hdlg->get_panel()->set_custom_crosshair_cursor(java::fr_num(!hdlg->get_panel()->is_custom_cross_hair_cursor()));
    } else     if ((java::fr_eq(p_key_char, '\n') || java::fr_eq(p_key_char, ' '))) {
        (java::fr_assign(result, this->complete()));
    } else     if (java::fr_eq(p_key_char, java::awt::event::KeyEvent::VK_ESCAPE)) {
        (java::fr_assign(result, this->cancel()));
    } else     if (java::lang::Character::isDigit(p_key_char)) {
        board::LayerStructure* layer_structure = java::narrow<board::LayerStructure*>(hdlg->get_routing_board()->layer_structure);
        int32_t d = java::fr_num(java::lang::Character::digit(p_key_char, 10));
        (java::fr_assign(d, java::lang::Math::min(d, layer_structure->signal_layer_count())));
        (java::fr_assign(d, java::lang::Math::max((d - 1), 0)));
        (java::fr_assign(d, layer_structure->get_no(layer_structure->get_signal_layer(java::fr_num(d)))));
        hdlg->set_current_layer(java::fr_num(d));
    }
    return java::narrow<interactive::InteractiveState*>(result);
}

interactive::InteractiveState* InteractiveState::complete() {
    if (((!java::fr_eq(this->return_state, this)) && (!java::fr_eq(this->logfile, nullptr)))) {
        logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::COMPLETE_SCOPE));
    }
    return java::narrow<interactive::InteractiveState*>(this->return_state);
}

interactive::InteractiveState* InteractiveState::cancel() {
    if (((!java::fr_eq(this->return_state, this)) && (!java::fr_eq(this->logfile, nullptr)))) {
        logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::CANCEL_SCOPE));
    }
    return java::narrow<interactive::InteractiveState*>(this->return_state);
}

bool InteractiveState::change_layer_action(int32_t p_new_layer) {
    hdlg->set_layer(java::fr_num(p_new_layer));
    return java::fr_num(true);
}

interactive::InteractiveState* InteractiveState::process_logfile_point(geometry::planar::FloatPoint* p_point) {
    return java::narrow<interactive::InteractiveState*>(this);
}

void InteractiveState::display_default_message() {

}

QString InteractiveState::get_help_id() {
    return QString::fromUtf8("\x4d\x65\x6e\x75\x53\x74\x61\x74\x65", 9);
}

java::swing::JPopupMenu* InteractiveState::get_popup_menu() {
    return nullptr;
}

void InteractiveState::set_toolbar() {

}
}
