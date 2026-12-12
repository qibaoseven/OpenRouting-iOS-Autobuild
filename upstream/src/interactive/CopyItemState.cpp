#include "interactive/CopyItemState.h"
#include "interactive/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/ConvexShape.h"
#include "library/Padstack.h"
#include "library/Package.h"
#include "board/Item.h"
#include "board/DrillItem.h"
#include "board/ObstacleArea.h"
#include "board/Via.h"
#include "board/Component.h"
#include "board/RoutingBoard.h"
#include "board/DrillItem.h"
#include "board/Component.h"
#include "board/ObstacleArea.h"
#include "board/RoutingBoard.h"
#include "board/Item.h"
#include "board/Via.h"
#include "library/Package.h"
#include "library/Padstack.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/ConvexShape.h"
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
CopyItemState::CopyItemState(geometry::planar::FloatPoint* p_location, java::util::Collection<board::Item*>* p_item_list, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) : interactive::InteractiveState(p_parent_state, p_board_handling, p_logfile) {
    (java::fr_assign(this->item_list, new java::util::LinkedList<board::Item*>()));
    (java::fr_assign(this->start_position, p_location->round()));
    (java::fr_assign(this->current_layer, p_board_handling->settings->layer));
    (java::fr_assign(this->layer_changed, false));
    (java::fr_assign(this->current_position, this->start_position));
    (java::fr_assign(this->previous_position, this->current_position));
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(p_item_list->iterator());
    while (it->hasNext()) {
            board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if (((java::narrow<board::DrillItem*>(curr_item) != nullptr) || (java::narrow<board::ObstacleArea*>(curr_item) != nullptr))) {
                board::Item* new_item = java::narrow<board::Item*>(curr_item->copy(java::fr_num(0)));
                item_list->add(new_item);
            }
        }
    if ((!java::fr_eq(logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::COPYING_ITEMS), p_location);
    }
}

interactive::CopyItemState* CopyItemState::get_instance(geometry::planar::FloatPoint* p_location, java::util::Collection<board::Item*>* p_item_list, interactive::InteractiveState* p_parent_state, interactive::BoardHandling* p_board_handling, interactive::Logfile* p_logfile) {
    if (java::fr_eq(p_item_list->size(), 0)) {
        return nullptr;
    }
    p_board_handling->remove_ratsnest();
    return java::narrow<interactive::CopyItemState*>(new interactive::CopyItemState(p_location, p_item_list, p_parent_state, p_board_handling, p_logfile));
}

interactive::InteractiveState* CopyItemState::mouse_moved() {
    interactive::InteractiveState::mouse_moved();
    this->change_position(java::narrow<geometry::planar::FloatPoint*>(this->hdlg->get_current_mouse_position()));
    return java::narrow<interactive::InteractiveState*>(this);
}

void CopyItemState::change_position(geometry::planar::FloatPoint* p_new_position) {
    (java::fr_assign(this->current_position, p_new_position->round()));
    if (!current_position->equals(this->previous_position)) {
        geometry::planar::Vector* translate_vector = java::narrow<geometry::planar::Vector*>(current_position->difference_by(this->previous_position));
        java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(item_list->iterator());
        while (it->hasNext()) {
                board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
                curr_item->translate_by(java::narrow<geometry::planar::Vector*>(translate_vector));
            }
        (java::fr_assign(this->previous_position, this->current_position));
        this->hdlg->repaint();
    }
}

bool CopyItemState::change_layer_action(int32_t p_new_layer) {
    if ((!java::fr_eq(logfile, nullptr))) {
        this->logfile->start_scope(java::narrow<interactive::LogfileScope*>(interactive::LogfileScope::CHANGE_LAYER), p_new_layer);
    }
    (java::fr_assign(this->current_layer, p_new_layer));
    (java::fr_assign(this->layer_changed, true));
    this->hdlg->set_layer(java::fr_num(p_new_layer));
    return java::fr_num(true);
}

void CopyItemState::insert() {
    if (java::fr_eq(this->item_list, nullptr)) {
        return;
    }
    java::util::TreeMap<library::Padstack*, library::Padstack*>* padstack_pairs = java::narrow<java::util::TreeMap<library::Padstack*, library::Padstack*>*>(new java::util::TreeMap<library::Padstack*, library::Padstack*>());
    board::RoutingBoard* board = java::narrow<board::RoutingBoard*>(this->hdlg->get_routing_board());
    if (this->layer_changed) {
        java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(item_list->iterator());
        while (it->hasNext()) {
                board::Item* curr_ob = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
                if ((java::narrow<board::Via*>(curr_ob) != nullptr)) {
                    board::Via* curr_via = java::narrow<board::Via*>(java::narrow<board::Via*>(curr_ob));
                    library::Padstack* new_padstack = java::narrow<library::Padstack*>(this->change_padstack_layers(java::narrow<library::Padstack*>(curr_via->get_padstack()), java::fr_num(this->current_layer), java::narrow<board::RoutingBoard*>(board), padstack_pairs));
                    curr_via->set_padstack(java::narrow<library::Padstack*>(new_padstack));
                }
            }
    }
    java::util::TreeMap<java::lang::Integer*, java::lang::Integer*>* cmp_no_pairs = java::narrow<java::util::TreeMap<java::lang::Integer*, java::lang::Integer*>*>(new java::util::TreeMap<java::lang::Integer*, java::lang::Integer*>());
    java::util::Collection<board::Component*>* copied_components = java::narrow<java::util::Collection<board::Component*>*>(new java::util::LinkedList<board::Component*>());
    geometry::planar::Vector* translate_vector = java::narrow<geometry::planar::Vector*>(current_position->difference_by(this->start_position));
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(item_list->iterator());
    while (it->hasNext()) {
            board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            int32_t curr_cmp_no = java::fr_num(curr_item->get_component_no());
            if ((java::fr_cmp(curr_cmp_no, 0) > 0)) {
                int32_t new_cmp_no;
                java::lang::Integer* curr_key = java::lang::Integer::valueOf(java::fr_num(java::lang::Integer::valueOf(curr_cmp_no)));
                if (cmp_no_pairs->containsKey(curr_key)) {
                    java::lang::Integer* curr_value = java::lang::Integer::valueOf(java::fr_num(cmp_no_pairs->get(curr_key)));
                    (java::fr_assign(new_cmp_no, curr_value->intValue()));
                } else {
                    board::Component* old_component = java::narrow<board::Component*>(board->components->get(curr_cmp_no));
                    if (java::fr_eq(old_component, nullptr)) {
                        java::lang::System::out.println(QString::fromUtf8("\x43\x6f\x70\x79\x49\x74\x65\x6d\x53\x74\x61\x74\x65\x3a\x20\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 34));
                        continue;
                    }
                    geometry::planar::Point* new_location = java::narrow<geometry::planar::Point*>(old_component->get_location()->translate_by(translate_vector));
                    library::Package* new_package = nullptr;
                    if (this->layer_changed) {
                        java::Array<library::Package_Pin*> new_pin_arr = java::Array<library::Package_Pin*>(old_component->get_package()->pin_count());
                        for (int32_t i = 0; (java::fr_cmp(i, new_pin_arr.length) < 0); ++i) {
                            library::Package_Pin* old_pin = java::narrow<library::Package_Pin*>(old_component->get_package()->get_pin(java::fr_num(i)));
                            library::Padstack* old_padstack = java::narrow<library::Padstack*>(board->library->padstacks->get(old_pin->padstack_no));
                            if (java::fr_eq(old_padstack, nullptr)) {
                                java::lang::System::out.println(QString::fromUtf8("\x43\x6f\x70\x79\x49\x74\x65\x6d\x53\x74\x61\x74\x65\x2e\x69\x6e\x73\x65\x72\x74\x3a\x20\x70\x61\x63\x6b\x61\x67\x65\x20\x70\x61\x64\x73\x74\x61\x63\x6b\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 48));
                                return;
                            }
                            library::Padstack* new_padstack = java::narrow<library::Padstack*>(this->change_padstack_layers(java::narrow<library::Padstack*>(old_padstack), java::fr_num(this->current_layer), java::narrow<board::RoutingBoard*>(board), padstack_pairs));
                            (java::fr_assign(new_pin_arr[i], new library::Package_Pin(old_pin->name, new_padstack->no, old_pin->relative_location, old_pin->rotation_in_degree)));
                        }
                        (java::fr_assign(new_package, board->library->packages->add(new_pin_arr)));
                    } else {
                        (java::fr_assign(new_package, old_component->get_package()));
                    }
                    board::Component* new_component = java::narrow<board::Component*>(board->components->add(java::narrow<geometry::planar::Point*>(new_location), java::fr_num(old_component->get_rotation_in_degree()), java::fr_num(old_component->placed_on_front()), java::narrow<library::Package*>(new_package)));
                    copied_components->add(new_component);
                    (java::fr_assign(new_cmp_no, new_component->no));
                    cmp_no_pairs->put(java::lang::Integer::valueOf(curr_cmp_no), java::lang::Integer::valueOf(new_cmp_no));
                }
                curr_item->assign_component_no(java::fr_num(new_cmp_no));
            }
        }
    bool all_items_inserted = java::fr_num(true);
    (java::fr_assign(it, item_list->iterator()));
    bool first_time = java::fr_num(true);
    while (it->hasNext()) {
            board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if (((!java::fr_eq(curr_item->board, nullptr)) && java::fr_eq(curr_item->clearance_violation_count(), 0))) {
                if (first_time) {
                    board->generate_snapshot();
                    (java::fr_assign(first_time, false));
                }
                board->insert_item(curr_item->copy(java::fr_num(0)));
            } else {
                (java::fr_assign(all_items_inserted, false));
            }
        }
    if (all_items_inserted) {
        this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x61\x6c\x6c\x5f\x69\x74\x65\x6d\x73\x5f\x69\x6e\x73\x65\x72\x74\x65\x64", 18)));
    } else {
        this->hdlg->screen_messages->set_status_message(this->resources.getString(QString::fromUtf8("\x73\x6f\x6d\x65\x5f\x69\x74\x65\x6d\x73\x5f\x6e\x6f\x74\x5f\x69\x6e\x73\x65\x72\x74\x65\x64\x5f\x62\x65\x63\x61\x75\x73\x65\x5f\x6f\x66\x5f\x6f\x62\x73\x74\x61\x63\x6c\x65\x73", 44)));
    }
    if ((!java::fr_eq(logfile, nullptr))) {
        this->logfile->add_corner(java::narrow<geometry::planar::FloatPoint*>(this->current_position->to_float()));
    }
    (java::fr_assign(this->start_position, this->current_position));
    (java::fr_assign(this->layer_changed, false));
    this->hdlg->repaint();
}

interactive::InteractiveState* CopyItemState::left_button_clicked(geometry::planar::FloatPoint* p_location) {
    this->insert();
    return java::narrow<interactive::InteractiveState*>(this);
}

interactive::InteractiveState* CopyItemState::process_logfile_point(geometry::planar::FloatPoint* p_location) {
    this->change_position(java::narrow<geometry::planar::FloatPoint*>(p_location));
    this->insert();
    return java::narrow<interactive::InteractiveState*>(this);
}

void CopyItemState::draw(java::awt::Graphics* p_graphics) {
    if (java::fr_eq(this->item_list, nullptr)) {
        return;
    }
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(item_list->iterator());
    while (it->hasNext()) {
            board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            curr_item->draw(java::narrow<java::awt::Graphics*>(p_graphics), java::narrow<boardgraphics::GraphicsContext*>(hdlg->graphics_context), java::fr_deref(this->hdlg->graphics_context->get_hilight_color()), java::fr_num(this->hdlg->graphics_context->get_hilight_color_intensity()));
        }
}

java::swing::JPopupMenu* CopyItemState::get_popup_menu() {
    return java::narrow<java::swing::JPopupMenu*>(this->hdlg->get_panel()->popup_menu_copy);
}

library::Padstack* CopyItemState::change_padstack_layers(library::Padstack* p_old_padstack, int32_t p_new_layer, board::RoutingBoard* p_board, java::util::TreeMap<library::Padstack*, library::Padstack*>* p_padstack_pairs) {
    library::Padstack* new_padstack = nullptr;
    int32_t old_layer = java::fr_num(p_old_padstack->from_layer());
    if (java::fr_eq(old_layer, p_new_layer)) {
        (java::fr_assign(new_padstack, p_old_padstack));
    } else     if (p_padstack_pairs->containsKey(p_old_padstack)) {
        (java::fr_assign(new_padstack, p_padstack_pairs->get(p_old_padstack)));
    } else {
        java::Array<geometry::planar::ConvexShape*> new_shapes = java::Array<geometry::planar::ConvexShape*>(p_board->get_layer_count());
        int32_t layer_diff = java::fr_num((old_layer - p_new_layer));
        for (int32_t i = 0; (java::fr_cmp(i, new_shapes.length) < 0); ++i) {
            int32_t new_layer_no = java::fr_num((i + layer_diff));
            if (((java::fr_cmp(new_layer_no, 0) >= 0) && (java::fr_cmp(new_layer_no, new_shapes.length) < 0))) {
                (java::fr_assign(new_shapes[i], p_old_padstack->get_shape(java::fr_num((i + layer_diff)))));
            }
        }
        (java::fr_assign(new_padstack, p_board->library->padstacks->add(new_shapes)));
        p_padstack_pairs->put(p_old_padstack, new_padstack);
    }
    return java::narrow<library::Padstack*>(new_padstack);
}
}
