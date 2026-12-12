#include "designformats/specctra/Polygon.h"
#include "designformats/specctra/fr_package.h"
#include "geometry/planar/IntPoint.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/PolygonShape.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/Simplex.h"
#include "geometry/planar/Polygon.h"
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
Polygon::Polygon(designformats::specctra::Layer* p_layer, java::Array<double> p_coor) : designformats::specctra::Shape(p_layer) {
    (java::fr_assign(this->coor, p_coor));
}

geometry::planar::Shape* Polygon::transform_to_board(designformats::specctra::CoordinateTransform* p_coordinate_transform) {
    java::Array<geometry::planar::IntPoint*> corner_arr = java::Array<geometry::planar::IntPoint*>((coor.length / 2));
    java::Array<double> curr_point = java::Array<double>(2);
    for (int32_t i = 0; (java::fr_cmp(i, corner_arr.length) < 0); ++i) {
        (java::fr_assign(curr_point[0], this->coor[(2 * i)]));
        (java::fr_assign(curr_point[1], this->coor[((2 * i) + 1)]));
        (java::fr_assign(corner_arr[i], p_coordinate_transform->dsn_to_board(curr_point)->round()));
    }
    return java::narrow<geometry::planar::Shape*>(new geometry::planar::PolygonShape(corner_arr));
}

geometry::planar::Shape* Polygon::transform_to_board_rel(designformats::specctra::CoordinateTransform* p_coordinate_transform) {
    if ((java::fr_cmp(coor.length, 2) < 0)) {
        return java::narrow<geometry::planar::Shape*>(geometry::planar::Simplex::EMPTY);
    }
    java::Array<geometry::planar::IntPoint*> corner_arr = java::Array<geometry::planar::IntPoint*>((coor.length / 2));
    for (int32_t i = 0; (java::fr_cmp(i, corner_arr.length) < 0); ++i) {
        int32_t curr_x = java::fr_num(static_cast<int32_t>(java::lang::Math::round(p_coordinate_transform->dsn_to_board(this->coor[(2 * i)]))));
        int32_t curr_y = java::fr_num(static_cast<int32_t>(java::lang::Math::round(p_coordinate_transform->dsn_to_board(this->coor[((2 * i) + 1)]))));
        (java::fr_assign(corner_arr[i], new geometry::planar::IntPoint(curr_x, curr_y)));
    }
    return java::narrow<geometry::planar::Shape*>(new geometry::planar::PolygonShape(corner_arr));
}

designformats::specctra::Rectangle* Polygon::bounding_box() {
    java::Array<double> bounds = java::Array<double>(4);
    (java::fr_assign(bounds[0], java::lang::Integer::MAX_VALUE));
    (java::fr_assign(bounds[1], java::lang::Integer::MAX_VALUE));
    (java::fr_assign(bounds[2], java::lang::Integer::MIN_VALUE));
    (java::fr_assign(bounds[3], java::lang::Integer::MIN_VALUE));
    for (int32_t i = 0; (java::fr_cmp(i, coor.length) < 0); ++i) {
        if (java::fr_eq(java::fr_mod(i, 2), 0)) {
            (java::fr_assign(bounds[0], java::lang::Math::min(bounds[0], this->coor[i])));
            (java::fr_assign(bounds[2], java::lang::Math::max(bounds[2], this->coor[i])));
        } else {
            (java::fr_assign(bounds[1], java::lang::Math::min(bounds[1], this->coor[i])));
            (java::fr_assign(bounds[3], java::lang::Math::max(bounds[3], this->coor[i])));
        }
    }
    return java::narrow<designformats::specctra::Rectangle*>(new designformats::specctra::Rectangle(layer, bounds));
}

void Polygon::write_scope(datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier_type) {
    p_file->start_scope();
    p_file->write(QString::fromUtf8("\x70\x6f\x6c\x79\x67\x6f\x6e\x20", 8));
    p_identifier_type->write(this->layer->name, java::narrow<java::io::OutputStreamWriter*>(p_file));
    p_file->write(QString::fromUtf8("\x20", 1));
    p_file->write(java::lang::Integer::toString(0));
    int32_t corner_count = java::fr_num((coor.length / 2));
    for (int32_t i = 0; (java::fr_cmp(i, corner_count) < 0); ++i) {
        p_file->new_line();
        p_file->write(java::lang::Double::toString(this->coor[(2 * i)]));
        p_file->write(QString::fromUtf8("\x20", 1));
        p_file->write(java::lang::Double::toString(this->coor[((2 * i) + 1)]));
    }
    p_file->end_scope();
}

void Polygon::write_scope_int(datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier_type) {
    p_file->start_scope();
    p_file->write(QString::fromUtf8("\x70\x6f\x6c\x79\x67\x6f\x6e\x20", 8));
    p_identifier_type->write(this->layer->name, java::narrow<java::io::OutputStreamWriter*>(p_file));
    p_file->write(QString::fromUtf8("\x20", 1));
    p_file->write(java::lang::Integer::toString(0));
    int32_t corner_count = java::fr_num((coor.length / 2));
    for (int32_t i = 0; (java::fr_cmp(i, corner_count) < 0); ++i) {
        p_file->new_line();
        java::lang::Integer* curr_coor = java::lang::Integer::valueOf(java::fr_num(static_cast<int32_t>(java::lang::Math::round(this->coor[(2 * i)]))));
        p_file->write(curr_coor->toString());
        p_file->write(QString::fromUtf8("\x20", 1));
        (java::fr_assign(curr_coor, static_cast<int32_t>(java::lang::Math::round(this->coor[((2 * i) + 1)]))));
        p_file->write(curr_coor->toString());
    }
    p_file->end_scope();
}
}}
