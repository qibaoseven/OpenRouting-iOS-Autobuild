#include "designformats/specctra/PolygonPath.h"
#include "designformats/specctra/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntOctagon.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/PolygonShape.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntOctagon.h"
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
PolygonPath::PolygonPath(designformats::specctra::Layer* p_layer, double p_width, java::Array<double> p_coordinate_arr) : designformats::specctra::Path(p_layer, p_width, p_coordinate_arr) {

}

void PolygonPath::write_scope(datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier_type) {
    p_file->start_scope();
    p_file->write(QString::fromUtf8("\x70\x61\x74\x68\x20", 5));
    p_identifier_type->write(this->layer->name, java::narrow<java::io::OutputStreamWriter*>(p_file));
    p_file->write(QString::fromUtf8("\x20", 1));
    p_file->write(java::lang::Double::toString(this->width));
    int32_t corner_count = java::fr_num((coordinate_arr.length / 2));
    for (int32_t i = 0; (java::fr_cmp(i, corner_count) < 0); ++i) {
        p_file->new_line();
        p_file->write(java::lang::Double::toString(coordinate_arr[(2 * i)]));
        p_file->write(QString::fromUtf8("\x20", 1));
        p_file->write(java::lang::Double::toString(coordinate_arr[((2 * i) + 1)]));
    }
    p_file->end_scope();
}

void PolygonPath::write_scope_int(datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier_type) {
    p_file->start_scope();
    p_file->write(QString::fromUtf8("\x70\x61\x74\x68\x20", 5));
    p_identifier_type->write(this->layer->name, java::narrow<java::io::OutputStreamWriter*>(p_file));
    p_file->write(QString::fromUtf8("\x20", 1));
    p_file->write(java::lang::Double::toString(this->width));
    int32_t corner_count = java::fr_num((coordinate_arr.length / 2));
    for (int32_t i = 0; (java::fr_cmp(i, corner_count) < 0); ++i) {
        p_file->new_line();
        java::lang::Integer* curr_coor = java::lang::Integer::valueOf(java::fr_num(static_cast<int32_t>(java::lang::Math::round(coordinate_arr[(2 * i)]))));
        p_file->write(curr_coor->toString());
        p_file->write(QString::fromUtf8("\x20", 1));
        (java::fr_assign(curr_coor, static_cast<int32_t>(java::lang::Math::round(coordinate_arr[((2 * i) + 1)]))));
        p_file->write(curr_coor->toString());
    }
    p_file->end_scope();
}

geometry::planar::Shape* PolygonPath::transform_to_board(designformats::specctra::CoordinateTransform* p_coordinate_transform) {
    java::Array<geometry::planar::FloatPoint*> corner_arr = java::Array<geometry::planar::FloatPoint*>((this->coordinate_arr.length / 2));
    java::Array<double> curr_point = java::Array<double>(2);
    for (int32_t i = 0; (java::fr_cmp(i, corner_arr.length) < 0); ++i) {
        (java::fr_assign(curr_point[0], this->coordinate_arr[(2 * i)]));
        (java::fr_assign(curr_point[1], this->coordinate_arr[((2 * i) + 1)]));
        (java::fr_assign(corner_arr[i], p_coordinate_transform->dsn_to_board(curr_point)));
    }
    double offset = java::fr_num((p_coordinate_transform->dsn_to_board(this->width) / 2));
    if ((java::fr_cmp(corner_arr.length, 2) <= 0)) {
        geometry::planar::IntOctagon* bounding_oct = java::narrow<geometry::planar::IntOctagon*>(geometry::planar::FloatPoint::bounding_octagon(corner_arr));
        return java::narrow<geometry::planar::Shape*>(bounding_oct->enlarge(java::fr_num(offset)));
    }
    java::Array<geometry::planar::IntPoint*> rounded_corner_arr = java::Array<geometry::planar::IntPoint*>(corner_arr.length);
    for (int32_t i = 0; (java::fr_cmp(i, corner_arr.length) < 0); ++i) {
        (java::fr_assign(rounded_corner_arr[i], corner_arr[i]->round()));
    }
    geometry::planar::Shape* result = java::narrow<geometry::planar::Shape*>(new geometry::planar::PolygonShape(rounded_corner_arr));
    if ((java::fr_cmp(offset, 0) > 0)) {
        (java::fr_assign(result, result->bounding_tile()->enlarge(offset)));
    }
    return java::narrow<geometry::planar::Shape*>(result);
}

geometry::planar::Shape* PolygonPath::transform_to_board_rel(designformats::specctra::CoordinateTransform* p_coordinate_transform) {
    java::Array<geometry::planar::FloatPoint*> corner_arr = java::Array<geometry::planar::FloatPoint*>((this->coordinate_arr.length / 2));
    java::Array<double> curr_point = java::Array<double>(2);
    for (int32_t i = 0; (java::fr_cmp(i, corner_arr.length) < 0); ++i) {
        (java::fr_assign(curr_point[0], this->coordinate_arr[(2 * i)]));
        (java::fr_assign(curr_point[1], this->coordinate_arr[((2 * i) + 1)]));
        (java::fr_assign(corner_arr[i], p_coordinate_transform->dsn_to_board_rel(curr_point)));
    }
    double offset = java::fr_num((p_coordinate_transform->dsn_to_board(this->width) / 2));
    if ((java::fr_cmp(corner_arr.length, 2) <= 0)) {
        geometry::planar::IntOctagon* bounding_oct = java::narrow<geometry::planar::IntOctagon*>(geometry::planar::FloatPoint::bounding_octagon(corner_arr));
        return java::narrow<geometry::planar::Shape*>(bounding_oct->enlarge(java::fr_num(offset)));
    }
    java::Array<geometry::planar::IntPoint*> rounded_corner_arr = java::Array<geometry::planar::IntPoint*>(corner_arr.length);
    for (int32_t i = 0; (java::fr_cmp(i, corner_arr.length) < 0); ++i) {
        (java::fr_assign(rounded_corner_arr[i], corner_arr[i]->round()));
    }
    geometry::planar::Shape* result = java::narrow<geometry::planar::Shape*>(new geometry::planar::PolygonShape(rounded_corner_arr));
    if ((java::fr_cmp(offset, 0) > 0)) {
        (java::fr_assign(result, result->bounding_tile()->enlarge(offset)));
    }
    return java::narrow<geometry::planar::Shape*>(result);
}

designformats::specctra::Rectangle* PolygonPath::bounding_box() {
    double offset = java::fr_num((this->width / 2));
    java::Array<double> bounds = java::Array<double>(4);
    (java::fr_assign(bounds[0], java::lang::Integer::MAX_VALUE));
    (java::fr_assign(bounds[1], java::lang::Integer::MAX_VALUE));
    (java::fr_assign(bounds[2], java::lang::Integer::MIN_VALUE));
    (java::fr_assign(bounds[3], java::lang::Integer::MIN_VALUE));
    for (int32_t i = 0; (java::fr_cmp(i, coordinate_arr.length) < 0); ++i) {
        if (java::fr_eq(java::fr_mod(i, 2), 0)) {
            (java::fr_assign(bounds[0], java::lang::Math::min(bounds[0], (coordinate_arr[i] - offset))));
            (java::fr_assign(bounds[2], (java::lang::Math::max(bounds[2], coordinate_arr[i]) + offset)));
        } else {
            (java::fr_assign(bounds[1], java::lang::Math::min(bounds[1], (coordinate_arr[i] - offset))));
            (java::fr_assign(bounds[3], java::lang::Math::max(bounds[3], (coordinate_arr[i] + offset))));
        }
    }
    return java::narrow<designformats::specctra::Rectangle*>(new designformats::specctra::Rectangle(layer, bounds));
}
}}
