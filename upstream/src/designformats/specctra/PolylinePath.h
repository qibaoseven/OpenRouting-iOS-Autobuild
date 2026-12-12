#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "designformats/specctra/Path.h"
namespace designformats { namespace specctra {
class PolylinePath : public designformats::specctra::Path {
public:
    PolylinePath(designformats::specctra::Layer* p_layer, double p_width, java::Array<double> p_corner_arr);
    virtual void write_scope(datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier);
    virtual void write_scope_int(datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier);
    virtual geometry::planar::Shape* transform_to_board_rel(designformats::specctra::CoordinateTransform* p_coordinate_transform);
    virtual geometry::planar::Shape* transform_to_board(designformats::specctra::CoordinateTransform* p_coordinate_transform);
    virtual designformats::specctra::Rectangle* bounding_box();
    using designformats::specctra::Shape::transform_to_board_rel;
    using designformats::specctra::Shape::transform_to_board;
    using designformats::specctra::Shape::bounding_box;
    using designformats::specctra::Path::write_scope;
    using designformats::specctra::Shape::write_scope_int;
    PolylinePath() = default;
    virtual ~PolylinePath() = default;
};
}}
