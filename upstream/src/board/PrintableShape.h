#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "board/PrintableShape.h"
namespace board {
class PrintableShape : public virtual java::lang::Object {
public:
    PrintableShape(java::util::Locale p_locale);
    virtual QString toString() = 0;
    java::util::Locale locale{};
    PrintableShape() = default;
    virtual ~PrintableShape() = default;
};
class PrintableShape_Circle : public board::PrintableShape {
public:
    PrintableShape_Circle(geometry::planar::FloatPoint* p_center, double p_radius, java::util::Locale p_locale);
    virtual QString toString();
    geometry::planar::FloatPoint* center = nullptr;
    double radius = 0;
    using board::PrintableShape::toString;
    PrintableShape_Circle() = default;
    virtual ~PrintableShape_Circle() = default;
};
class PrintableShape_Rectangle : public board::PrintableShape {
public:
    PrintableShape_Rectangle(geometry::planar::FloatPoint* p_lower_left, geometry::planar::FloatPoint* p_upper_right, java::util::Locale p_locale);
    virtual QString toString();
    geometry::planar::FloatPoint* lower_left = nullptr;
    geometry::planar::FloatPoint* upper_right = nullptr;
    using board::PrintableShape::toString;
    PrintableShape_Rectangle() = default;
    virtual ~PrintableShape_Rectangle() = default;
};
class PrintableShape_Polygon : public board::PrintableShape {
public:
    PrintableShape_Polygon(java::Array<geometry::planar::FloatPoint*> p_corners, java::util::Locale p_locale);
    virtual QString toString();
    java::Array<geometry::planar::FloatPoint*> corner_arr{};
    using board::PrintableShape::toString;
    PrintableShape_Polygon() = default;
    virtual ~PrintableShape_Polygon() = default;
};
}
