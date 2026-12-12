#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "designformats/specctra/Shape.h"
namespace designformats { namespace specctra {
class Path : public designformats::specctra::Shape {
public:
    Path(designformats::specctra::Layer* p_layer, double p_width, java::Array<double> p_coordinate_arr);
    virtual void write_scope(datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier) = 0;
    double width = 0;
    java::Array<double> coordinate_arr{};
    using designformats::specctra::Shape::write_scope;
    Path() = default;
    virtual ~Path() = default;
};
}}
