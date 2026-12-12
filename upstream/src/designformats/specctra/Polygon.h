#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "designformats/specctra/Shape.h"
namespace designformats { namespace specctra {
class Polygon : public designformats::specctra::Shape {
public:
    Polygon(designformats::specctra::Layer* p_layer, java::Array<double> p_coor);
    virtual geometry::planar::Shape* transform_to_board(designformats::specctra::CoordinateTransform* p_coordinate_transform);
    virtual geometry::planar::Shape* transform_to_board_rel(designformats::specctra::CoordinateTransform* p_coordinate_transform);
    virtual designformats::specctra::Rectangle* bounding_box();
    virtual void write_scope(datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier_type);
    virtual void write_scope_int(datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier_type);
    java::Array<double> coor{};
    using designformats::specctra::Shape::transform_to_board_rel;
    using designformats::specctra::Shape::transform_to_board;
    using designformats::specctra::Shape::bounding_box;
    using designformats::specctra::Shape::write_scope;
    using designformats::specctra::Shape::write_scope_int;
    Polygon() = default;
    virtual ~Polygon() = default;
};
}}
