#include "tests/Validate.h"
#include "tests/fr_package.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/TileShape.h"
#include "board/Item.h"
#include "board/BasicBoard.h"
#include "board/PolylineTrace.h"
#include "board/SearchTreeObject.h"
#include "board/PolylineTrace.h"
#include "board/BasicBoard.h"
#include "board/Trace.h"
#include "board/SearchTreeObject.h"
#include "board/TestLevel.h"
#include "board/Item.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/TileShape.h"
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

namespace tests {
java::Array<int32_t> Validate::last_violation_count = nullptr;

bool Validate::first_time = true;

int32_t Validate::prev_stub_count = 0;

bool Validate::check(QString p_s, board::BasicBoard* p_board) {
    if (java::fr_eq(p_board->get_test_level(), board::TestLevel::RELEASE_VERSION)) {
        return java::fr_num(true);
    }
    bool result = java::fr_num(true);
    geometry::planar::IntOctagon* surr_oct = java::narrow<geometry::planar::IntOctagon*>(p_board->bounding_box->to_IntOctagon());
    int32_t layer_count = java::fr_num(p_board->get_layer_count());
    if (java::fr_eq(Validate::last_violation_count, nullptr)) {
        (java::fr_assign(Validate::last_violation_count, java::Array<int32_t>(layer_count)));
    }
    for (int32_t layer = 0; (java::fr_cmp(layer, layer_count) < 0); ++layer) {
        if (Validate::first_time) {
            java::lang::System::out.println(QString::fromUtf8("\x20\x76\x61\x6c\x69\x64\x61\x74\x65\x20\x62\x6f\x61\x72\x64\x20\x69\x73\x20\x6f\x6e\x20", 22));
            (java::fr_assign(Validate::first_time, false));
        }
        java::util::Collection<board::SearchTreeObject*>* l = java::narrow<java::util::Collection<board::SearchTreeObject*>*>(p_board->overlapping_objects(java::narrow<geometry::planar::ConvexShape*>(surr_oct), java::fr_num(layer)));
        java::util::Iterator<board::SearchTreeObject*>* i = java::narrow<java::util::Iterator<board::SearchTreeObject*>*>(l->iterator());
        int32_t clearance_violation_count = java::fr_num(0);
        int32_t conflict_ob_count = java::fr_num(0);
        int32_t trace_count = java::fr_num(0);
        while (i->hasNext()) {
                board::Item* curr_ob = java::narrow<board::Item*>(java::narrow<board::Item*>(java::narrow<board::SearchTreeObject*>(i->next())));
                if (!curr_ob->validate()) {
                    java::lang::System::out.println(p_s);
                }
                int32_t cl_count = java::fr_num(curr_ob->clearance_violation_count());
                if ((java::fr_cmp(cl_count, 0) > 0)) {
                    ++conflict_ob_count;
                    (clearance_violation_count += cl_count);
                }
                if ((java::narrow<board::PolylineTrace*>(curr_ob) != nullptr)) {
                    ++trace_count;
                }
            }
        if (java::fr_eq(conflict_ob_count, 1)) {
            java::lang::System::out.println(QString::fromUtf8("\x63\x6f\x6e\x66\x6c\x69\x63\x74\x73\x20\x6e\x6f\x74\x20\x73\x79\x6d\x6d\x65\x74\x72\x69\x63", 23));
        }
        if ((!java::fr_eq(clearance_violation_count, Validate::last_violation_count[layer]))) {
            (java::fr_assign(result, false));
            java::lang::System::out.print(clearance_violation_count);
            java::lang::System::out.print(QString::fromUtf8("\x20\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x20\x76\x69\x6f\x6c\x61\x74\x69\x6f\x6e\x73\x20\x6f\x6e\x20\x6c\x61\x79\x65\x72\x20", 31));
            java::lang::System::out.print(layer);
            java::lang::System::out.print(QString::fromUtf8("\x20", 1));
            java::lang::System::out.println(p_s);
            if ((java::fr_cmp(clearance_violation_count, 0) > 0)) {
                java::lang::System::out.print(QString::fromUtf8("\x77\x69\x74\x68\x20\x69\x74\x65\x6d\x73\x20\x6f\x66\x20\x6e\x65\x74\x73\x3a\x20", 20));
            }
            (java::fr_assign(i, l->iterator()));
            while (i->hasNext()) {
                    board::Item* curr_ob = java::narrow<board::Item*>(java::narrow<board::Item*>(java::narrow<board::SearchTreeObject*>(i->next())));
                    int32_t cl_count = java::fr_num(curr_ob->clearance_violation_count());
                    if (java::fr_eq(cl_count, 0)) {
                        continue;
                    }
                    int32_t curr_net_no = java::fr_num(0);
                    if ((java::narrow<board::PolylineTrace*>(curr_ob) != nullptr)) {
                        board::PolylineTrace* curr_trace = java::narrow<board::PolylineTrace*>(java::narrow<board::PolylineTrace*>(curr_ob));
                        if ((java::fr_cmp(curr_trace->net_count(), 0) > 0)) {
                            (java::fr_assign(curr_net_no, curr_trace->get_net_no(0)));
                        }
                    }
                    java::lang::System::out.print(curr_net_no);
                    java::lang::System::out.print(QString::fromUtf8("\x2c\x20", 2));
                }
            java::lang::System::out.println();
        }
        if ((!java::fr_eq(clearance_violation_count, Validate::last_violation_count[layer]))) {
            (java::fr_assign(Validate::last_violation_count[layer], clearance_violation_count));
        }
    }
    return java::fr_num(result);
}

bool Validate::check(QString p_s, board::BasicBoard* p_board, geometry::planar::Polyline* p_polyline, int32_t p_layer, int32_t p_half_width, java::Array<int32_t> p_net_no_arr, int32_t p_cl_type) {
    java::Array<geometry::planar::TileShape*> offset_shapes = p_polyline->offset_shapes(java::fr_num(p_half_width), java::fr_num(0), java::fr_num((p_polyline->arr.length - 1)));
    for (int32_t i = 0; (java::fr_cmp(i, offset_shapes.length) < 0); ++i) {
        java::util::Collection<board::Item*>* obstacles = java::narrow<java::util::Collection<board::Item*>*>(p_board->search_tree_manager->get_default_tree()->overlapping_items_with_clearance(java::narrow<geometry::planar::ConvexShape*>(offset_shapes[i]), java::fr_num(p_layer), p_net_no_arr, java::fr_num(p_cl_type)));
        java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(obstacles->iterator());
        while (it->hasNext()) {
                board::Item* curr_obs = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
                if (!curr_obs->shares_net_no(p_net_no_arr)) {
                    java::lang::System::out.print(p_s);
                    java::lang::System::out.println(QString::fromUtf8("\x3a\x20\x63\x61\x6e\x6e\x6f\x74\x20\x69\x6e\x73\x65\x72\x74\x20\x74\x72\x61\x63\x65\x20\x77\x69\x74\x68\x6f\x75\x74\x20\x76\x69\x6f\x6c\x61\x74\x69\x6f\x6e\x73", 40));
                    return java::fr_num(false);
                }
            }
    }
    return java::fr_num(true);
}

void Validate::orthogonal(QString p_s, board::BasicBoard* p_board) {
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(p_board->get_items()->iterator());
    while (it->hasNext()) {
            board::Item* curr_ob = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if ((java::narrow<board::PolylineTrace*>(curr_ob) != nullptr)) {
                board::PolylineTrace* curr_trace = java::narrow<board::PolylineTrace*>(java::narrow<board::PolylineTrace*>(curr_ob));
                if (!curr_trace->polyline()->is_orthogonal()) {
                    java::lang::System::out.print(p_s);
                    java::lang::System::out.println(QString::fromUtf8("\x3a\x20\x74\x72\x61\x63\x65\x20\x6e\x6f\x74\x20\x6f\x72\x74\x68\x6f\x67\x6f\x6e\x61\x6c", 22));
                    break;
                }
            }
        }
}

void Validate::multiple_of_45_degree(QString p_s, board::BasicBoard* p_board) {
    int32_t count = java::fr_num(0);
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(p_board->get_items()->iterator());
    while (it->hasNext()) {
            board::Item* curr_ob = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if ((java::narrow<board::PolylineTrace*>(curr_ob) != nullptr)) {
                board::PolylineTrace* curr_trace = java::narrow<board::PolylineTrace*>(java::narrow<board::PolylineTrace*>(curr_ob));
                if (!curr_trace->polyline()->is_multiple_of_45_degree()) {
                    ++count;
                }
            }
        }
    if ((java::fr_cmp(count, 1) > 0)) {
        java::lang::System::out.print(p_s);
        java::lang::System::out.print(count);
        java::lang::System::out.println(QString::fromUtf8("\x20\x74\x72\x61\x63\x65\x73\x20\x6e\x6f\x74\x20\x34\x35\x20\x64\x65\x67\x72\x65\x65", 21));
    }
}

bool Validate::corners_on_grid(QString p_s, geometry::planar::Polyline* p_polyline) {
    for (int32_t i = 0; (java::fr_cmp(i, p_polyline->corner_count()) < 0); ++i) {
        if (!(java::narrow<geometry::planar::IntPoint*>(p_polyline->corner(java::fr_num(i))) != nullptr)) {
            java::lang::System::out.print(p_s);
            java::lang::System::out.println(QString::fromUtf8("\x3a\x20\x63\x6f\x72\x6e\x65\x72\x20\x6e\x6f\x74\x20\x6f\x6e\x20\x67\x72\x69\x64", 20));
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}

int32_t Validate::stub_count(QString p_s, board::BasicBoard* p_board, int32_t p_net_no) {
    if (Validate::first_time) {
        java::lang::System::out.println(QString::fromUtf8("\x20\x73\x74\x75\x62\x5f\x63\x6f\x75\x6e\x74\x20\x69\x73\x20\x6f\x6e\x20", 18));
        (java::fr_assign(Validate::first_time, false));
    }
    int32_t result = java::fr_num(0);
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(p_board->get_items()->iterator());
    while (it->hasNext()) {
            board::Item* curr_ob = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if ((java::narrow<board::PolylineTrace*>(curr_ob) != nullptr)) {
                board::PolylineTrace* curr_trace = java::narrow<board::PolylineTrace*>(java::narrow<board::PolylineTrace*>(curr_ob));
                if (curr_trace->contains_net(p_net_no)) {
                    if (java::fr_eq(curr_trace->get_start_contacts()->size(), 0)) {
                        ++result;
                    }
                    if (java::fr_eq(curr_trace->get_end_contacts()->size(), 0)) {
                        ++result;
                    }
                }
            }
        }
    if ((!java::fr_eq(result, Validate::prev_stub_count))) {
        java::lang::System::out.print((result + QString::fromUtf8("\x20\x73\x74\x75\x62\x73\x20", 7)));
        java::lang::System::out.println(p_s);
        (java::fr_assign(Validate::prev_stub_count, result));
    }
    return java::fr_num(result);
}

bool Validate::has_cycles(QString p_s, board::BasicBoard* p_board) {
    bool result = java::fr_num(false);
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(p_board->get_items()->iterator());
    while (it->hasNext()) {
            board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if (!(java::narrow<board::Trace*>(curr_item) != nullptr)) {
                continue;
            }
            if (java::narrow<board::Trace*>(curr_item)->is_cycle()) {
                java::lang::System::out.print(p_s);
                java::lang::System::out.println(QString::fromUtf8("\x3a\x20\x63\x79\x63\x6c\x65\x20\x66\x6f\x75\x6e\x64", 13));
                (java::fr_assign(result, true));
                break;
            }
        }
    return java::fr_num(result);
}

bool Validate::trace_count_exceeded(QString p_s, board::BasicBoard* p_board, int32_t p_net_no, int32_t p_max_count) {
    int32_t found_traces = java::fr_num(0);
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(p_board->get_items()->iterator());
    while (it->hasNext()) {
            board::Item* curr_ob = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if ((java::narrow<board::Trace*>(curr_ob) != nullptr)) {
                if (java::narrow<board::Trace*>(curr_ob)->contains_net(p_net_no)) {
                    ++found_traces;
                }
            }
        }
    if ((java::fr_cmp(found_traces, p_max_count) > 0)) {
        java::lang::System::out.print(p_s);
        java::lang::System::out.print(QString::fromUtf8("\x3a\x20", 2));
        java::lang::System::out.print(p_max_count);
        java::lang::System::out.println(QString::fromUtf8("\x20\x74\x72\x61\x63\x65\x73\x20\x65\x78\x63\x65\x65\x64\x65\x64", 16));
        return java::fr_num(true);
    }
    return java::fr_num(false);
}

bool Validate::unconnnected_routing_items(QString p_s, board::BasicBoard* p_board) {
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(p_board->get_items()->iterator());
    while (it->hasNext()) {
            board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            if (curr_item->is_route()) {
                java::util::Collection<board::Item*>* contact_list = java::narrow<java::util::Collection<board::Item*>*>(curr_item->get_normal_contacts());
                if (java::fr_eq(contact_list->size(), 0)) {
                    java::lang::System::out.print(p_s);
                    java::lang::System::out.print(QString::fromUtf8("\x3a\x20\x75\x6e\x63\x6f\x6e\x74\x61\x63\x74\x65\x64\x20\x72\x6f\x75\x74\x69\x6e\x67\x20\x69\x74\x65\x6d\x20\x66\x6f\x75\x6e\x64\x20", 33));
                    return java::fr_num(true);
                }
            }
        }
    return java::fr_num(false);
}
}
