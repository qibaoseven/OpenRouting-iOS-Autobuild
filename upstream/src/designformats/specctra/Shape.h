#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace designformats { namespace specctra {
class Shape : public virtual java::lang::Object {
public:
    virtual void write_scope(datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier) = 0;
    virtual void write_scope_int(datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier) = 0;
    static designformats::specctra::Shape* read_scope(designformats::specctra::Scanner* p_scanner, designformats::specctra::LayerStructure* p_layer_structure);
    static designformats::specctra::PolylinePath* read_polyline_path_scope(designformats::specctra::Scanner* p_scanner, designformats::specctra::LayerStructure* p_layer_structure);
    static designformats::specctra::Shape_ReadAreaScopeResult* read_area_scope(designformats::specctra::Scanner* p_scanner, designformats::specctra::LayerStructure* p_layer_structure, bool p_skip_window_scopes);
    static designformats::specctra::Rectangle* read_rectangle_scope(designformats::specctra::Scanner* p_scanner, designformats::specctra::LayerStructure* p_layer_structure);
    static designformats::specctra::Polygon* read_polygon_scope(designformats::specctra::Scanner* p_scanner, designformats::specctra::LayerStructure* p_layer_structure);
    static designformats::specctra::Circle* read_circle_scope(designformats::specctra::Scanner* p_scanner, designformats::specctra::LayerStructure* p_layer_structure);
    static designformats::specctra::PolygonPath* read_polygon_path_scope(designformats::specctra::Scanner* p_scanner, designformats::specctra::LayerStructure* p_layer_structure);
    static geometry::planar::Area* transform_area_to_board(java::util::Collection<designformats::specctra::Shape*>* p_area, designformats::specctra::CoordinateTransform* p_coordinate_transform);
    static geometry::planar::Area* transform_area_to_board_rel(java::util::Collection<designformats::specctra::Shape*>* p_area, designformats::specctra::CoordinateTransform* p_coordinate_transform);
    virtual void write_hole_scope(datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier_type);
    virtual geometry::planar::Shape* transform_to_board(designformats::specctra::CoordinateTransform* p_coordinate_transform) = 0;
    virtual designformats::specctra::Rectangle* bounding_box() = 0;
    virtual geometry::planar::Shape* transform_to_board_rel(designformats::specctra::CoordinateTransform* p_coordinate_transform) = 0;
    Shape(designformats::specctra::Layer* p_layer);
    designformats::specctra::Layer* layer = nullptr;
    Shape() = default;
    virtual ~Shape() = default;
};
class Shape_ReadAreaScopeResult : public virtual java::lang::Object {
public:
    Shape_ReadAreaScopeResult(QString p_area_name, java::util::Collection<designformats::specctra::Shape*>* p_shape_list, QString p_clearance_class_name);
    QString area_name{};
    java::util::Collection<designformats::specctra::Shape*>* shape_list = nullptr;
    QString clearance_class_name{};
    Shape_ReadAreaScopeResult() = default;
    virtual ~Shape_ReadAreaScopeResult() = default;
};
}}
