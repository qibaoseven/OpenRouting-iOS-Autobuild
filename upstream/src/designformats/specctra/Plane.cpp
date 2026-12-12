#include "designformats/specctra/Plane.h"
#include "designformats/specctra/fr_package.h"
#include "board/ConductionArea.h"
#include "board/Layer.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/Area.h"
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

namespace designformats { namespace specctra {
Plane::Plane() : designformats::specctra::ScopeKeyword(QString::fromUtf8("\x70\x6c\x61\x6e\x65", 5)) {

}

bool Plane::read_scope(designformats::specctra::ReadScopeParameter* p_par) {
    QString net_name = nullptr;
    bool skip_window_scopes = java::fr_num(((!java::fr_eq(p_par->host_cad, nullptr)) && (p_par->host_cad.compare(QString::fromUtf8("\x61\x6c\x6c\x65\x67\x72\x6f", 7), Qt::CaseInsensitive) == 0)));
    designformats::specctra::Shape_ReadAreaScopeResult* conduction_area = nullptr;
    try {
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_par->scanner->next_token());
    if (!java::is_string(next_token)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x6c\x61\x6e\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x53\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 33));
        return java::fr_num(false);
    }
    (java::fr_assign(net_name, java::as_string(next_token)));
    (java::fr_assign(conduction_area, designformats::specctra::Shape::read_area_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner), java::narrow<designformats::specctra::LayerStructure*>(p_par->layer_structure), java::fr_num(skip_window_scopes))));
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x50\x6c\x61\x6e\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 40));
    java::lang::System::out.println(e);
    return java::fr_num(false);
    }
    designformats::specctra::ReadScopeParameter_PlaneInfo* plane_info = java::narrow<designformats::specctra::ReadScopeParameter_PlaneInfo*>(new designformats::specctra::ReadScopeParameter_PlaneInfo(conduction_area, net_name));
    p_par->plane_list->add(plane_info);
    return java::fr_num(true);
}

void Plane::write_scope(designformats::specctra::WriteScopeParameter* p_par, board::ConductionArea* p_conduction) {
    int32_t net_count = java::fr_num(p_conduction->net_count());
    if (((java::fr_cmp(net_count, 0) <= 0) || (java::fr_cmp(net_count, 1) > 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x6c\x61\x6e\x65\x2e\x77\x72\x69\x74\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x6e\x65\x74\x20\x63\x6f\x75\x6e\x74", 39));
        return;
    }
    QString net_name = p_par->board->rules->nets->get(p_conduction->get_net_no(0))->name;
    geometry::planar::Area* curr_area = java::narrow<geometry::planar::Area*>(p_conduction->get_area());
    int32_t layer_no = java::fr_num(p_conduction->get_layer());
    board::Layer* board_layer = java::narrow<board::Layer*>(p_par->board->layer_structure->arr[layer_no]);
    designformats::specctra::Layer* plane_layer = java::narrow<designformats::specctra::Layer*>(new designformats::specctra::Layer(board_layer->name, layer_no, board_layer->is_signal));
    geometry::planar::Shape* boundary_shape = nullptr;
    java::Array<geometry::planar::Shape*> holes;
    if ((java::narrow<geometry::planar::Shape*>(curr_area) != nullptr)) {
        (java::fr_assign(boundary_shape, java::narrow<geometry::planar::Shape*>(curr_area)));
        (java::fr_assign(holes, java::Array<geometry::planar::Shape*>(0)));
    } else {
        (java::fr_assign(boundary_shape, curr_area->get_border()));
        (java::fr_assign(holes, curr_area->get_holes()));
    }
    p_par->file->start_scope();
    p_par->file->write(QString::fromUtf8("\x70\x6c\x61\x6e\x65\x20", 6));
    p_par->identifier_type->write(net_name, java::narrow<java::io::OutputStreamWriter*>(p_par->file));
    designformats::specctra::Shape* dsn_shape = java::narrow<designformats::specctra::Shape*>(p_par->coordinate_transform->board_to_dsn(java::narrow<geometry::planar::Shape*>(boundary_shape), java::narrow<designformats::specctra::Layer*>(plane_layer)));
    if ((!java::fr_eq(dsn_shape, nullptr))) {
        dsn_shape->write_scope(java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<datastructures::IdentifierType*>(p_par->identifier_type));
    }
    for (int32_t i = 0; (java::fr_cmp(i, holes.length) < 0); ++i) {
        designformats::specctra::Shape* dsn_hole = java::narrow<designformats::specctra::Shape*>(p_par->coordinate_transform->board_to_dsn(java::narrow<geometry::planar::Shape*>(holes[i]), java::narrow<designformats::specctra::Layer*>(plane_layer)));
        dsn_hole->write_hole_scope(java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<datastructures::IdentifierType*>(p_par->identifier_type));
    }
    p_par->file->end_scope();
}
}}
