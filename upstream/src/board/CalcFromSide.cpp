#include "board/CalcFromSide.h"
#include <memory>
#include "board/fr_package.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Line.h"
#include "geometry/planar/LineSegment.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/Side.h"
#include "geometry/planar/LineSegment.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Side.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Line.h"
#include "geometry/planar/TileShape.h"
#include "rules/Nets.h"
#include "rules/ClearanceMatrix.h"
#include "rules/BoardRules.h"
#include "rules/NetClass.h"
#include "board/Layer.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Circle.h"
#include "geometry/planar/Simplex.h"
#include "geometry/planar/Polygon.h"
#include "datastructures/ArrayStack.h"
#include "library/BoardLibrary.h"
#include "library/Padstacks.h"
#include "library/Packages.h"
#include "library/Package.h"
#include "interactive/AutorouteSettings.h"

namespace board {
board::CalcFromSide* CalcFromSide::NOT_CALCULATED = new board::CalcFromSide(-1, nullptr);

CalcFromSide::CalcFromSide(geometry::planar::Polyline* p_polyline, int32_t p_no, geometry::planar::TileShape* p_shape) {
    int32_t fromside_no = java::fr_num(-1);
    geometry::planar::FloatPoint* intersection = nullptr;
    bool border_intersection_found = java::fr_num(false);
    const bool fresh_border_lines = java::narrow<geometry::planar::Simplex*>(p_shape) == nullptr;
    auto drop_border_line = [fresh_border_lines](geometry::planar::Line* p_line) {
        if (fresh_border_lines) {
            delete p_line->a;
            delete p_line->b;
            delete p_line->dir;
            delete p_line;
        }
    };
    for (int32_t curr_no = p_no; (java::fr_cmp(curr_no, 0) > 0); --curr_no) {
        std::unique_ptr<geometry::planar::LineSegment> curr_seg(new geometry::planar::LineSegment(p_polyline, curr_no));
        java::Array<int32_t> intersections = curr_seg->border_intersections(java::narrow<geometry::planar::TileShape*>(p_shape));
        delete curr_seg->precalculated_start_point;
        delete curr_seg->precalculated_end_point;
        if ((java::fr_cmp(intersections.length, 0) > 0)) {
            (java::fr_assign(fromside_no, intersections[0]));
            geometry::planar::Line* border = p_shape->border_line(java::fr_num(fromside_no));
            (java::fr_assign(intersection, curr_seg->get_line()->intersection_approx(border)));
            drop_border_line(border);
            (java::fr_assign(border_intersection_found, true));
            break;
        }
    }
    if (!border_intersection_found) {
        geometry::planar::FloatPoint* from_point = java::narrow<geometry::planar::FloatPoint*>(p_polyline->corner_approx(java::fr_num(0)));
        geometry::planar::Line* check_line = java::narrow<geometry::planar::Line*>(p_polyline->arr[1]);
        double min_dist = java::fr_num(java::lang::Double::MAX_VALUE);
        int32_t edge_count = java::fr_num(p_shape->border_line_count());
        for (int32_t i = 0; (java::fr_cmp(i, edge_count) < 0); ++i) {
            geometry::planar::Line* curr_line = java::narrow<geometry::planar::Line*>(p_shape->border_line(java::fr_num(i)));
            geometry::planar::FloatPoint* curr_intersection = java::narrow<geometry::planar::FloatPoint*>(check_line->intersection_approx(java::narrow<geometry::planar::Line*>(curr_line)));
            drop_border_line(curr_line);
            double curr_dist = java::fr_num(java::lang::Math::abs(curr_intersection->distance(java::narrow<geometry::planar::FloatPoint*>(from_point))));
            if ((java::fr_cmp(curr_dist, min_dist) < 0)) {
                (java::fr_assign(fromside_no, i));
                delete intersection;
                (java::fr_assign(intersection, curr_intersection));
                (java::fr_assign(min_dist, curr_dist));
            } else {
                delete curr_intersection;
            }
        }
    }
    (java::fr_assign(this->no, fromside_no));
    (java::fr_assign(this->border_intersection, intersection));
}

CalcFromSide::CalcFromSide(geometry::planar::Point* p_from_point, geometry::planar::TileShape* p_shape) {
    geometry::planar::Point* border_projection = java::narrow<geometry::planar::Point*>(p_shape->nearest_border_point(java::narrow<geometry::planar::Point*>(p_from_point)));
    (java::fr_assign(this->no, p_shape->contains_on_border_line_no(java::narrow<geometry::planar::Point*>(border_projection))));
    if ((java::fr_cmp(this->no, 0) < 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x43\x61\x6c\x63\x46\x72\x6f\x6d\x53\x69\x64\x65\x3a\x20\x74\x68\x69\x73\x2e\x6e\x6f\x20\x3e\x3d\x20\x30\x20\x65\x78\x70\x65\x63\x74\x65\x64", 35));
    }
    (java::fr_assign(this->border_intersection, border_projection->to_float()));
}

CalcFromSide::CalcFromSide(geometry::planar::LineSegment* p_line_segment, geometry::planar::TileShape* p_shape, bool p_shove_to_the_left) {
    geometry::planar::FloatPoint* start_corner = java::narrow<geometry::planar::FloatPoint*>(p_line_segment->start_point_approx());
    geometry::planar::FloatPoint* end_corner = java::narrow<geometry::planar::FloatPoint*>(p_line_segment->end_point_approx());
    // Simplex caches its corners and shares its border lines; the other tile shapes build them fresh.
    const bool fresh_parts = java::narrow<geometry::planar::Simplex*>(p_shape) == nullptr;
    auto drop_corner = [fresh_parts](geometry::planar::FloatPoint* p_corner) {
        if (fresh_parts)
            delete p_corner;
    };
    int32_t border_line_count = java::fr_num(p_shape->border_line_count());
    geometry::planar::Line* check_line = java::narrow<geometry::planar::Line*>(p_line_segment->get_line());
    geometry::planar::FloatPoint* first_corner = java::narrow<geometry::planar::FloatPoint*>(p_shape->corner_approx(0));
    geometry::planar::Side* prev_side = java::narrow<geometry::planar::Side*>(check_line->side_of(first_corner));
    int32_t front_side_no = java::fr_num(-1);
    for (int32_t i = 1; (java::fr_cmp(i, border_line_count) <= 0); ++i) {
        geometry::planar::FloatPoint* next_corner = nullptr;
        if (java::fr_eq(i, border_line_count)) {
            (java::fr_assign(next_corner, first_corner));
        } else {
            (java::fr_assign(next_corner, p_shape->corner_approx(i)));
        }
        geometry::planar::Side* next_side = java::narrow<geometry::planar::Side*>(check_line->side_of(next_corner));
        if (next_corner != first_corner)
            drop_corner(next_corner);
        if ((!java::fr_eq(prev_side, next_side))) {
            geometry::planar::Line* curr_border_line = p_shape->border_line(java::fr_num((i - 1)));
            geometry::planar::FloatPoint* curr_intersection = java::narrow<geometry::planar::FloatPoint*>(curr_border_line->intersection_approx(java::narrow<geometry::planar::Line*>(check_line)));
            if (fresh_parts) {
                delete curr_border_line->a;
                delete curr_border_line->b;
                delete curr_border_line->dir;
                delete curr_border_line;
            }
            const bool is_front = java::fr_cmp(curr_intersection->distance_square(java::narrow<geometry::planar::FloatPoint*>(start_corner)), curr_intersection->distance_square(java::narrow<geometry::planar::FloatPoint*>(end_corner))) < 0;
            delete curr_intersection;
            if (is_front) {
                (java::fr_assign(front_side_no, (i - 1)));
                break;
            }
        }
        (java::fr_assign(prev_side, next_side));
    }
    drop_corner(first_corner);
    delete start_corner;
    delete end_corner;
    if ((java::fr_cmp(front_side_no, 0) < 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x43\x61\x6c\x63\x46\x72\x6f\x6d\x53\x69\x64\x65\x3a\x20\x73\x74\x61\x72\x74\x20\x63\x6f\x72\x6e\x65\x72\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 36));
        (java::fr_assign(this->no, -1));
        (java::fr_assign(this->border_intersection, nullptr));
        return;
    }
    if (p_shove_to_the_left) {
        (java::fr_assign(this->no, java::fr_mod((front_side_no + 2), border_line_count)));
    } else {
        (java::fr_assign(this->no, java::fr_mod(((front_side_no + border_line_count) - 2), border_line_count)));
    }
    geometry::planar::FloatPoint* prev_corner = java::narrow<geometry::planar::FloatPoint*>(p_shape->corner_approx(this->no));
    geometry::planar::FloatPoint* next_corner = java::narrow<geometry::planar::FloatPoint*>(p_shape->corner_approx(java::fr_mod((this->no + 1), border_line_count)));
    (java::fr_assign(this->border_intersection, prev_corner->middle_point(java::narrow<geometry::planar::FloatPoint*>(next_corner))));
    if (!fresh_parts && this->border_intersection == prev_corner)
        this->border_intersection = new geometry::planar::FloatPoint(prev_corner->x, prev_corner->y);
    if (prev_corner != this->border_intersection)
        drop_corner(prev_corner);
    drop_corner(next_corner);
}

CalcFromSide::CalcFromSide(int32_t p_no, geometry::planar::FloatPoint* p_border_intersection) {
    (java::fr_assign(this->no, p_no));
    (java::fr_assign(this->border_intersection, p_border_intersection));
}
}
