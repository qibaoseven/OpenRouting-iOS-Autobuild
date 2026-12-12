#include "designformats/specctra/CoordinateTransform.h"
#include "designformats/specctra/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Line.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/PolylineShape.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Circle.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Line.h"
#include "geometry/planar/PolylineShape.h"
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
CoordinateTransform::CoordinateTransform(double p_scale_factor, double p_base_x, double p_base_y) {
    (java::fr_assign(this->scale_factor, p_scale_factor));
    (java::fr_assign(this->base_x, p_base_x));
    (java::fr_assign(this->base_y, p_base_y));
}

double CoordinateTransform::board_to_dsn(double p_val) {
    return java::fr_num((p_val / this->scale_factor));
}

double CoordinateTransform::dsn_to_board(double p_val) {
    return java::fr_num((p_val * this->scale_factor));
}

java::Array<double> CoordinateTransform::board_to_dsn(geometry::planar::FloatPoint* p_point) {
    java::Array<double> result = java::Array<double>(2);
    (java::fr_assign(result[0], (this->board_to_dsn(p_point->x) + this->base_x)));
    (java::fr_assign(result[1], (this->board_to_dsn(p_point->y) + this->base_y)));
    return result;
}

java::Array<double> CoordinateTransform::board_to_dsn_rel(geometry::planar::FloatPoint* p_point) {
    java::Array<double> result = java::Array<double>(2);
    (java::fr_assign(result[0], this->board_to_dsn(p_point->x)));
    (java::fr_assign(result[1], this->board_to_dsn(p_point->y)));
    return result;
}

java::Array<double> CoordinateTransform::board_to_dsn(java::Array<geometry::planar::FloatPoint*> p_points) {
    java::Array<double> result = java::Array<double>((2 * p_points.length));
    for (int32_t i = 0; (java::fr_cmp(i, p_points.length) < 0); ++i) {
        (java::fr_assign(result[(2 * i)], (this->board_to_dsn(p_points[i]->x) + this->base_x)));
        (java::fr_assign(result[((2 * i) + 1)], (this->board_to_dsn(p_points[i]->y) + this->base_y)));
    }
    return result;
}

java::Array<double> CoordinateTransform::board_to_dsn(java::Array<geometry::planar::Line*> p_lines) {
    java::Array<double> result = java::Array<double>((4 * p_lines.length));
    for (int32_t i = 0; (java::fr_cmp(i, p_lines.length) < 0); ++i) {
        geometry::planar::FloatPoint* a = java::narrow<geometry::planar::FloatPoint*>(p_lines[i]->a->to_float());
        geometry::planar::FloatPoint* b = java::narrow<geometry::planar::FloatPoint*>(p_lines[i]->b->to_float());
        (java::fr_assign(result[(4 * i)], (this->board_to_dsn(a->x) + this->base_x)));
        (java::fr_assign(result[((4 * i) + 1)], (this->board_to_dsn(a->y) + this->base_y)));
        (java::fr_assign(result[((4 * i) + 2)], (this->board_to_dsn(b->x) + this->base_x)));
        (java::fr_assign(result[((4 * i) + 3)], (this->board_to_dsn(b->y) + this->base_y)));
    }
    return result;
}

java::Array<double> CoordinateTransform::board_to_dsn_rel(java::Array<geometry::planar::FloatPoint*> p_points) {
    java::Array<double> result = java::Array<double>((2 * p_points.length));
    for (int32_t i = 0; (java::fr_cmp(i, p_points.length) < 0); ++i) {
        (java::fr_assign(result[(2 * i)], this->board_to_dsn(p_points[i]->x)));
        (java::fr_assign(result[((2 * i) + 1)], this->board_to_dsn(p_points[i]->y)));
    }
    return result;
}

java::Array<double> CoordinateTransform::board_to_dsn(geometry::planar::Vector* p_vector) {
    java::Array<double> result = java::Array<double>(2);
    geometry::planar::FloatPoint* v = java::narrow<geometry::planar::FloatPoint*>(p_vector->to_float());
    (java::fr_assign(result[0], this->board_to_dsn(v->x)));
    (java::fr_assign(result[1], this->board_to_dsn(v->y)));
    return result;
}

geometry::planar::FloatPoint* CoordinateTransform::dsn_to_board(java::Array<double> p_tuple) {
    double x = java::fr_num(this->dsn_to_board((p_tuple[0] - this->base_x)));
    double y = java::fr_num(this->dsn_to_board((p_tuple[1] - this->base_y)));
    return java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint(x, y));
}

geometry::planar::FloatPoint* CoordinateTransform::dsn_to_board_rel(java::Array<double> p_tuple) {
    double x = java::fr_num(this->dsn_to_board(p_tuple[0]));
    double y = java::fr_num(this->dsn_to_board(p_tuple[1]));
    return java::narrow<geometry::planar::FloatPoint*>(new geometry::planar::FloatPoint(x, y));
}

java::Array<double> CoordinateTransform::board_to_dsn(geometry::planar::IntBox* p_box) {
    java::Array<double> result = java::Array<double>(4);
    (java::fr_assign(result[0], ((p_box->ll->x / this->scale_factor) + this->base_x)));
    (java::fr_assign(result[1], ((p_box->ll->y / this->scale_factor) + this->base_y)));
    (java::fr_assign(result[2], ((p_box->ur->x / this->scale_factor) + this->base_x)));
    (java::fr_assign(result[3], ((p_box->ur->y / this->scale_factor) + this->base_y)));
    return result;
}

java::Array<double> CoordinateTransform::board_to_dsn_rel(geometry::planar::IntBox* p_box) {
    java::Array<double> result = java::Array<double>(4);
    (java::fr_assign(result[0], (p_box->ll->x / this->scale_factor)));
    (java::fr_assign(result[1], (p_box->ll->y / this->scale_factor)));
    (java::fr_assign(result[2], (p_box->ur->x / this->scale_factor)));
    (java::fr_assign(result[3], (p_box->ur->y / this->scale_factor)));
    return result;
}

designformats::specctra::Shape* CoordinateTransform::board_to_dsn(geometry::planar::Shape* p_board_shape, designformats::specctra::Layer* p_layer) {
    designformats::specctra::Shape* result = nullptr;
    if ((java::narrow<geometry::planar::IntBox*>(p_board_shape) != nullptr)) {
        (java::fr_assign(result, new designformats::specctra::Rectangle(p_layer, this->board_to_dsn(java::narrow<geometry::planar::IntBox*>(p_board_shape)))));
    } else     if ((java::narrow<geometry::planar::PolylineShape*>(p_board_shape) != nullptr)) {
        java::Array<geometry::planar::FloatPoint*> corners = java::narrow<geometry::planar::PolylineShape*>(p_board_shape)->corner_approx_arr();
        java::Array<double> coors = this->board_to_dsn(corners);
        (java::fr_assign(result, new designformats::specctra::Polygon(p_layer, coors)));
    } else     if ((java::narrow<geometry::planar::Circle*>(p_board_shape) != nullptr)) {
        geometry::planar::Circle* board_circle = java::narrow<geometry::planar::Circle*>(java::narrow<geometry::planar::Circle*>(p_board_shape));
        double diameter = java::fr_num((2 * this->board_to_dsn(board_circle->radius)));
        java::Array<double> center_coor = this->board_to_dsn(board_circle->center->to_float());
        (java::fr_assign(result, new designformats::specctra::Circle(p_layer, diameter, center_coor[0], center_coor[1])));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x43\x6f\x6f\x72\x64\x69\x6e\x61\x74\x65\x54\x72\x61\x6e\x73\x66\x6f\x72\x6d\x2e\x62\x6f\x61\x72\x64\x5f\x74\x6f\x5f\x64\x73\x6e\x20\x6e\x6f\x74\x20\x79\x65\x74\x20\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x64\x20\x66\x6f\x72\x20\x70\x5f\x62\x6f\x61\x72\x64\x5f\x73\x68\x61\x70\x65", 70));
        (java::fr_assign(result, nullptr));
    }
    return java::narrow<designformats::specctra::Shape*>(result);
}

designformats::specctra::Shape* CoordinateTransform::board_to_dsn_rel(geometry::planar::Shape* p_board_shape, designformats::specctra::Layer* p_layer) {
    designformats::specctra::Shape* result = nullptr;
    if ((java::narrow<geometry::planar::IntBox*>(p_board_shape) != nullptr)) {
        (java::fr_assign(result, new designformats::specctra::Rectangle(p_layer, this->board_to_dsn_rel(java::narrow<geometry::planar::IntBox*>(p_board_shape)))));
    } else     if ((java::narrow<geometry::planar::PolylineShape*>(p_board_shape) != nullptr)) {
        java::Array<geometry::planar::FloatPoint*> corners = java::narrow<geometry::planar::PolylineShape*>(p_board_shape)->corner_approx_arr();
        java::Array<double> coors = this->board_to_dsn_rel(corners);
        (java::fr_assign(result, new designformats::specctra::Polygon(p_layer, coors)));
    } else     if ((java::narrow<geometry::planar::Circle*>(p_board_shape) != nullptr)) {
        geometry::planar::Circle* board_circle = java::narrow<geometry::planar::Circle*>(java::narrow<geometry::planar::Circle*>(p_board_shape));
        double diameter = java::fr_num((2 * this->board_to_dsn(board_circle->radius)));
        java::Array<double> center_coor = this->board_to_dsn_rel(board_circle->center->to_float());
        (java::fr_assign(result, new designformats::specctra::Circle(p_layer, diameter, center_coor[0], center_coor[1])));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x43\x6f\x6f\x72\x64\x69\x6e\x61\x74\x65\x54\x72\x61\x6e\x73\x66\x6f\x72\x6d\x2e\x62\x6f\x61\x72\x64\x5f\x74\x6f\x5f\x64\x73\x6e\x20\x6e\x6f\x74\x20\x79\x65\x74\x20\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x64\x20\x66\x6f\x72\x20\x70\x5f\x62\x6f\x61\x72\x64\x5f\x73\x68\x61\x70\x65", 70));
        (java::fr_assign(result, nullptr));
    }
    return java::narrow<designformats::specctra::Shape*>(result);
}
}}
