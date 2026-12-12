#include "geometry/planar/Polyline.h"
#include "geometry/planar/fr_package.h"

#include <algorithm>
#include <memory>
#include <vector>

namespace geometry { namespace planar {
void Polyline::trace(debugMemoryLeak::Mark& mark)
{
    debugMemoryLeak_trace_arr(mark, arr);
    debugMemoryLeak_trace_arr(mark, precalculated_float_corners);
    debugMemoryLeak_trace_arr(mark, precalculated_corners);
    debugMemoryLeak_trace_ptr(mark, precalculated_bounding_box);
}
const char* Polyline::type_name() const { return "Polyline"; }
namespace {
// Line through p_anchor perpendicular to p_from -> p_to; both directions are temporaries.
geometry::planar::Line* end_line(geometry::planar::Point* p_anchor, geometry::planar::Point* p_from, geometry::planar::Point* p_to)
{
    geometry::planar::Direction* dir = geometry::planar::Direction::get_instance(p_from, p_to);
    geometry::planar::Direction* turned = dir->turn_45_degree(2);
    geometry::planar::Line* result = geometry::planar::Line::get_instance(p_anchor, turned);
    if (turned != dir)
        delete turned;
    delete dir;
    return result;
}
}

Polyline::Polyline(geometry::planar::Polygon* p_polygon) {
    this->precalculated_float_corners = nullptr;
    this->precalculated_corners = nullptr;
    this->precalculated_bounding_box = nullptr;
    java::Array<geometry::planar::Point*> point_arr = p_polygon->corner_array();
    if ((java::fr_cmp(point_arr.length, 2) < 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x6f\x6c\x79\x6c\x69\x6e\x65\x3a\x20\x6d\x75\x73\x74\x20\x63\x6f\x6e\x74\x61\x69\x6e\x20\x61\x74\x20\x6c\x65\x61\x73\x74\x20\x32\x20\x64\x69\x66\x66\x65\x72\x65\x6e\x74\x20\x70\x6f\x69\x6e\x74\x73", 50));
        (java::fr_assign(this->arr, java::Array<geometry::planar::Line*>(0)));
        return;
    }
    (java::fr_assign(this->arr, java::Array<geometry::planar::Line*>((point_arr.length + 1))));
    for (int32_t i = 1; (java::fr_cmp(i, point_arr.length) < 0); ++i) {
        (java::fr_assign(this->arr[i], new geometry::planar::Line(point_arr[(i - 1)], point_arr[i])));
    }
    this->arr[0] = end_line(point_arr[0], point_arr[0], point_arr[1]);
    this->arr[point_arr.length] = end_line(point_arr[(point_arr.length - 1)], point_arr[(point_arr.length - 1)], point_arr[(point_arr.length - 2)]);
}

Polyline::Polyline(java::Array<geometry::planar::Point*> p_points) : Polyline(std::unique_ptr<geometry::planar::Polygon>(new geometry::planar::Polygon(p_points)).get()) {

}

Polyline::Polyline(geometry::planar::Point* p_from_corner, geometry::planar::Point* p_to_corner) {
    this->precalculated_float_corners = nullptr;
    this->precalculated_corners = nullptr;
    this->precalculated_bounding_box = nullptr;
    if (p_from_corner->equals(p_to_corner)) {
        (java::fr_assign(this->arr, java::Array<geometry::planar::Line*>(0)));
        return;
    }
    (java::fr_assign(this->arr, java::Array<geometry::planar::Line*>(3)));
    this->arr[0] = end_line(p_from_corner, p_from_corner, p_to_corner);
    (java::fr_assign(this->arr[1], new geometry::planar::Line(p_from_corner, p_to_corner)));
    this->arr[2] = end_line(p_to_corner, p_from_corner, p_to_corner);
}

Polyline::Polyline(java::Array<geometry::planar::Line*> p_line_arr) {
    this->precalculated_float_corners = nullptr;
    this->precalculated_corners = nullptr;
    this->precalculated_bounding_box = nullptr;
    java::Array<geometry::planar::Line*> lines = this->remove_consecutive_parallel_lines(p_line_arr);
    (java::fr_assign(lines, this->remove_overlaps(lines)));
    if ((java::fr_cmp(lines.length, 3) < 0)) {
        (java::fr_assign(this->arr, java::Array<geometry::planar::Line*>(0)));
        return;
    }
    (java::fr_assign(this->precalculated_float_corners, java::Array<geometry::planar::FloatPoint*>((lines.length - 1))));
    for (int32_t i = 1; (java::fr_cmp(i, (lines.length - 1)) < 0); ++i) {
        (java::fr_assign(this->precalculated_float_corners[i], lines[i]->intersection_approx(java::narrow<geometry::planar::Line*>(lines[(i + 1)]))));
        geometry::planar::Side* side_of_line = java::narrow<geometry::planar::Side*>(lines[(i - 1)]->side_of(this->precalculated_float_corners[i]));
        if ((!java::fr_eq(side_of_line, geometry::planar::Side::COLLINEAR))) {
            geometry::planar::Direction* d0 = java::narrow<geometry::planar::Direction*>(lines[(i - 1)]->direction());
            geometry::planar::Direction* d1 = java::narrow<geometry::planar::Direction*>(lines[i]->direction());
            geometry::planar::Side* side1 = java::narrow<geometry::planar::Side*>(d0->side_of(java::narrow<geometry::planar::Direction*>(d1)));
            if ((!java::fr_eq(side1, side_of_line))) {
                (java::fr_assign(lines[i], lines[i]->opposite()));
            }
        }
    }
    (java::fr_assign(this->arr, lines));
}

Polyline::Polyline() {
    this->precalculated_float_corners = nullptr;
    this->precalculated_corners = nullptr;
    this->precalculated_bounding_box = nullptr;
}

Polyline::~Polyline()
{
    for (int32_t i = 0; i < precalculated_float_corners.length; ++i)
        delete precalculated_float_corners[i];
    precalculated_float_corners = nullptr;
}

int32_t Polyline::corner_count() {
    return java::fr_num((arr.length - 1));
}

bool Polyline::is_empty() {
    return java::fr_num((java::fr_cmp(arr.length, 3) < 0));
}

bool Polyline::is_point() {
    if ((java::fr_cmp(arr.length, 3) < 0)) {
        return java::fr_num(true);
    }
    geometry::planar::Point* first_corner = java::narrow<geometry::planar::Point*>(this->corner(java::fr_num(0)));
    for (int32_t i = 1; (java::fr_cmp(i, (arr.length - 1)) < 0); ++i) {
        if (!(this->corner(java::fr_num(i))->equals(first_corner))) {
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}

bool Polyline::is_orthogonal() {
    for (int32_t i = 0; (java::fr_cmp(i, arr.length) < 0); ++i) {
        if (!this->arr[i]->is_orthogonal()) {
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}

bool Polyline::is_multiple_of_45_degree() {
    for (int32_t i = 0; (java::fr_cmp(i, arr.length) < 0); ++i) {
        if (!this->arr[i]->is_multiple_of_45_degree()) {
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}

geometry::planar::Point* Polyline::first_corner() {
    return java::narrow<geometry::planar::Point*>(this->corner(java::fr_num(0)));
}

geometry::planar::Point* Polyline::last_corner() {
    return java::narrow<geometry::planar::Point*>(this->corner(java::fr_num((arr.length - 2))));
}

java::Array<geometry::planar::Point*> Polyline::corner_arr() {
    if ((java::fr_cmp(arr.length, 2) < 0)) {
        return java::Array<geometry::planar::Point*>(0);
    }
    if (java::fr_eq(this->precalculated_corners, nullptr)) {
        (java::fr_assign(this->precalculated_corners, java::Array<geometry::planar::Point*>((arr.length - 1))));
    }
    for (int32_t i = 0; (java::fr_cmp(i, precalculated_corners.length) < 0); ++i) {
        if (java::fr_eq(this->precalculated_corners[i], nullptr)) {
            (java::fr_assign(this->precalculated_corners[i], this->arr[i]->intersection(java::narrow<geometry::planar::Line*>(this->arr[(i + 1)]))));
        }
    }
    return this->precalculated_corners;
}

java::Array<geometry::planar::FloatPoint*> Polyline::corner_approx_arr() {
    if ((java::fr_cmp(arr.length, 2) < 0)) {
        return java::Array<geometry::planar::FloatPoint*>(0);
    }
    if (java::fr_eq(this->precalculated_float_corners, nullptr)) {
        (java::fr_assign(this->precalculated_float_corners, java::Array<geometry::planar::FloatPoint*>((arr.length - 1))));
    }
    for (int32_t i = 0; (java::fr_cmp(i, precalculated_float_corners.length) < 0); ++i) {
        if (java::fr_eq(this->precalculated_float_corners[i], nullptr)) {
            (java::fr_assign(this->precalculated_float_corners[i], this->arr[i]->intersection_approx(java::narrow<geometry::planar::Line*>(this->arr[(i + 1)]))));
        }
    }
    return this->precalculated_float_corners;
}

geometry::planar::FloatPoint* Polyline::corner_approx(int32_t p_no) {
    int32_t no;
    if ((java::fr_cmp(p_no, 0) < 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x6f\x6c\x79\x6c\x69\x6e\x65\x2e\x63\x6f\x72\x6e\x65\x72\x5f\x61\x70\x70\x72\x6f\x78\x3a\x20\x70\x5f\x6e\x6f\x20\x69\x73\x20\x3c\x20\x30", 35));
        (java::fr_assign(no, 0));
    } else     if ((java::fr_cmp(p_no, (arr.length - 1)) >= 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x6f\x6c\x79\x6c\x69\x6e\x65\x2e\x63\x6f\x72\x6e\x65\x72\x5f\x61\x70\x70\x72\x6f\x78\x3a\x20\x70\x5f\x6e\x6f\x20\x6d\x75\x73\x74\x20\x62\x65\x20\x6c\x65\x73\x73\x20\x74\x68\x61\x6e\x20\x61\x72\x72\x2e\x6c\x65\x6e\x67\x74\x68\x20\x2d\x20\x31", 61));
        (java::fr_assign(no, (arr.length - 2)));
    } else {
        (java::fr_assign(no, p_no));
    }
    if (java::fr_eq(this->precalculated_float_corners, nullptr)) {
        (java::fr_assign(this->precalculated_float_corners, java::Array<geometry::planar::FloatPoint*>((arr.length - 1))));
        for (int32_t i = 0; (java::fr_cmp(i, precalculated_float_corners.length) < 0); ++i) {
            (java::fr_assign(this->precalculated_float_corners[i], nullptr));
        }
    }
    if (java::fr_eq(this->precalculated_float_corners[no], nullptr)) {
        (java::fr_assign(this->precalculated_float_corners[no], this->arr[no]->intersection_approx(java::narrow<geometry::planar::Line*>(this->arr[(no + 1)]))));
    }
    return java::narrow<geometry::planar::FloatPoint*>(this->precalculated_float_corners[no]);
}

geometry::planar::Point* Polyline::corner(int32_t p_no) {
    if ((java::fr_cmp(arr.length, 2) < 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x6f\x6c\x79\x6c\x69\x6e\x65\x2e\x63\x6f\x72\x6e\x65\x72\x3a\x20\x61\x72\x72\x2e\x6c\x65\x6e\x67\x74\x68\x20\x69\x73\x20\x3c\x20\x32", 34));
        return nullptr;
    }
    int32_t no;
    if ((java::fr_cmp(p_no, 0) < 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x6f\x6c\x79\x6c\x69\x6e\x65\x2e\x63\x6f\x72\x6e\x65\x72\x3a\x20\x70\x5f\x6e\x6f\x20\x69\x73\x20\x3c\x20\x30", 28));
        (java::fr_assign(no, 0));
    } else     if ((java::fr_cmp(p_no, (arr.length - 1)) >= 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x6f\x6c\x79\x6c\x69\x6e\x65\x2e\x63\x6f\x72\x6e\x65\x72\x3a\x20\x70\x5f\x6e\x6f\x20\x6d\x75\x73\x74\x20\x62\x65\x20\x6c\x65\x73\x73\x20\x74\x68\x61\x6e\x20\x61\x72\x72\x2e\x6c\x65\x6e\x67\x74\x68\x20\x2d\x20\x31", 54));
        (java::fr_assign(no, (arr.length - 2)));
    } else {
        (java::fr_assign(no, p_no));
    }
    if (java::fr_eq(this->precalculated_corners, nullptr)) {
        (java::fr_assign(this->precalculated_corners, java::Array<geometry::planar::Point*>((arr.length - 1))));
        for (int32_t i = 0; (java::fr_cmp(i, precalculated_corners.length) < 0); ++i) {
            (java::fr_assign(this->precalculated_corners[i], nullptr));
        }
    }
    if (java::fr_eq(this->precalculated_corners[no], nullptr)) {
        (java::fr_assign(this->precalculated_corners[no], this->arr[no]->intersection(java::narrow<geometry::planar::Line*>(this->arr[(no + 1)]))));
    }
    return java::narrow<geometry::planar::Point*>(this->precalculated_corners[no]);
}

geometry::planar::Polyline* Polyline::reverse() {
    java::Array<geometry::planar::Line*> reversed_lines = java::Array<geometry::planar::Line*>(arr.length);
    for (int32_t i = 0; (java::fr_cmp(i, arr.length) < 0); ++i) {
        (java::fr_assign(reversed_lines[i], this->arr[((arr.length - i) - 1)]->opposite()));
    }
    return java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(reversed_lines));
}

double Polyline::length_approx(int32_t p_from_corner, int32_t p_to_corner) {
    int32_t from_corner = java::fr_num(java::lang::Math::max(p_from_corner, 0));
    int32_t to_corner = java::fr_num(java::lang::Math::min(p_to_corner, (arr.length - 2)));
    double result = java::fr_num(0);
    for (int32_t i = from_corner; (java::fr_cmp(i, to_corner) < 0); ++i) {
        (result += this->corner_approx(java::fr_num((i + 1)))->distance(java::narrow<geometry::planar::FloatPoint*>(this->corner_approx(java::fr_num(i)))));
    }
    return java::fr_num(result);
}

double Polyline::length_approx() {
    return java::fr_num(this->length_approx(java::fr_num(0), java::fr_num((arr.length - 2))));
}

java::Array<geometry::planar::TileShape*> Polyline::offset_shapes(int32_t p_half_width) {
    return this->offset_shapes(java::fr_num(p_half_width), java::fr_num(0), java::fr_num((arr.length - 1)));
}

namespace {
// Owns everything offset_shapes builds for one segment except the result shape.
struct OffsetShapeScratch {
    std::vector<geometry::planar::Line*> lines;
    std::vector<geometry::planar::Line*> opposite_lines;
    std::vector<geometry::planar::Vector*> vectors;
    std::vector<geometry::planar::FloatPoint*> points;
    std::vector<geometry::planar::TileShape*> shapes;
    java::util::Collection<geometry::planar::Line*>* cut_dog_ear_lines = nullptr;
    geometry::planar::TileShape* result = nullptr;
    std::vector<geometry::planar::Line*> kept_lines;
    // simplify() may return a cached box, and to_Simplex() builds lines on the box corners
    std::vector<geometry::planar::Point*> kept_points;
    std::vector<geometry::planar::TileShape*> dropped_shapes;

    void drop_point(geometry::planar::Point* p_point) {
        if (p_point != nullptr && std::find(kept_points.begin(), kept_points.end(), p_point) == kept_points.end()) {
            delete p_point;
        }
    }

    template <typename T>
    static bool add_once(std::vector<T*>& p_vec, T* p_elem) {
        if (std::find(p_vec.begin(), p_vec.end(), p_elem) != p_vec.end()) {
            return false;
        }
        p_vec.push_back(p_elem);
        return true;
    }

    geometry::planar::Line* fresh(geometry::planar::Line* p_line) {
        lines.push_back(p_line);
        return p_line;
    }

    // opposite() shares a and b with the polyline line.
    geometry::planar::Line* opposite(geometry::planar::Line* p_line) {
        geometry::planar::Line* line = p_line->opposite();
        opposite_lines.push_back(line);
        return line;
    }

    geometry::planar::TileShape* shape(geometry::planar::TileShape* p_shape) {
        shapes.push_back(p_shape);
        return p_shape;
    }

    void drop_line(geometry::planar::Line* p_line) {
        if (p_line == nullptr || !add_once(kept_lines, p_line)) {
            return;
        }
        drop_point(p_line->a);
        drop_point(p_line->b);
        delete p_line->dir;
        delete p_line;
    }

    void drop_box(geometry::planar::IntBox* p_box) {
        if (p_box == nullptr || p_box == geometry::planar::IntBox::EMPTY || p_box == result) {
            return;
        }
        drop_point(p_box->ll);
        drop_point(p_box->ur);
        delete p_box;
    }

    void drop_simplex_caches(geometry::planar::Simplex* p_simplex) {
        for (int32_t k = 0; k < p_simplex->precalculated_corners.length; ++k) {
            drop_point(p_simplex->precalculated_corners[k]);
        }
        for (int32_t k = 0; k < p_simplex->precalculated_float_corners.length; ++k) {
            delete p_simplex->precalculated_float_corners[k];
        }
        drop_box(p_simplex->precalculated_bounding_box);
        geometry::planar::IntOctagon* oct = p_simplex->precalculated_bounding_octagon;
        if (oct != nullptr && oct != geometry::planar::IntOctagon::EMPTY && oct != result) {
            delete oct;
        }
    }

    ~OffsetShapeScratch() {
        geometry::planar::Simplex* result_simplex = java::narrow<geometry::planar::Simplex*>(result);
        if (result_simplex != nullptr) {
            for (int32_t k = 0; k < result_simplex->arr.length; ++k) {
                kept_lines.push_back(result_simplex->arr[k]);
                kept_points.push_back(result_simplex->arr[k]->a);
                kept_points.push_back(result_simplex->arr[k]->b);
            }
        } else if (geometry::planar::IntBox* result_box = java::narrow<geometry::planar::IntBox*>(result)) {
            kept_points.push_back(result_box->ll);
            kept_points.push_back(result_box->ur);
        }
        for (geometry::planar::TileShape* curr : shapes) {
            if (curr == nullptr || curr == result || curr == geometry::planar::IntOctagon::EMPTY || curr == geometry::planar::IntBox::EMPTY || curr == geometry::planar::Simplex::EMPTY || !add_once(dropped_shapes, curr)) {
                continue;
            }
            if (geometry::planar::IntOctagon* oct = java::narrow<geometry::planar::IntOctagon*>(curr)) {
                geometry::planar::Simplex* cached = oct->precalculated_to_simplex;
                if (cached != nullptr && cached != geometry::planar::Simplex::EMPTY && cached != result && add_once(dropped_shapes, static_cast<geometry::planar::TileShape*>(cached))) {
                    oct->precalculated_to_simplex = nullptr;
                    for (int32_t k = 0; k < cached->arr.length; ++k) {
                        drop_line(cached->arr[k]);
                    }
                    drop_simplex_caches(cached);
                    delete cached;
                }
                delete oct;
            } else if (geometry::planar::IntBox* box = java::narrow<geometry::planar::IntBox*>(curr)) {
                drop_box(box);
            } else {
                if (geometry::planar::Simplex* simplex = java::narrow<geometry::planar::Simplex*>(curr)) {
                    drop_simplex_caches(simplex);
                }
                delete curr;
            }
        }
        for (geometry::planar::Line* curr : lines) {
            drop_line(curr);
        }
        for (geometry::planar::Line* curr : opposite_lines) {
            delete curr->dir;
            delete curr;
        }
        for (geometry::planar::Vector* curr : vectors) {
            delete curr;
        }
        for (geometry::planar::FloatPoint* curr : points) {
            delete curr;
        }
        delete cut_dog_ear_lines;
    }
};
}

java::Array<geometry::planar::TileShape*> Polyline::offset_shapes(int32_t p_half_width, int32_t p_from_no, int32_t p_to_no) {
    int32_t from_no = java::fr_num(java::lang::Math::max(p_from_no, 0));
    int32_t to_no = java::fr_num(java::lang::Math::min(p_to_no, (arr.length - 1)));
    int32_t shape_count = java::fr_num(java::lang::Math::max(((to_no - from_no) - 1), 0));
    java::Array<geometry::planar::TileShape*> shape_arr = java::Array<geometry::planar::TileShape*>(shape_count);
    if (java::fr_eq(shape_count, 0)) {
        return shape_arr;
    }
    geometry::planar::Vector* prev_dir = java::narrow<geometry::planar::Vector*>(this->arr[from_no]->direction()->get_vector());
    geometry::planar::Vector* curr_dir = java::narrow<geometry::planar::Vector*>(this->arr[(from_no + 1)]->direction()->get_vector());
    for (int32_t i = (from_no + 1); (java::fr_cmp(i, to_no) < 0); ++i) {
        geometry::planar::Vector* next_dir = java::narrow<geometry::planar::Vector*>(this->arr[(i + 1)]->direction()->get_vector());
        OffsetShapeScratch scratch;
        java::Array<geometry::planar::Line*> lines = java::Array<geometry::planar::Line*>(4);
        (java::fr_assign(lines[0], scratch.fresh(this->arr[i]->translate(java::fr_num(-p_half_width)))));
        geometry::planar::Side* next_dir_from_curr_dir = java::narrow<geometry::planar::Side*>(next_dir->side_of(curr_dir));
        if (java::fr_eq(next_dir_from_curr_dir, geometry::planar::Side::ON_THE_LEFT)) {
            (java::fr_assign(lines[1], scratch.fresh(this->arr[(i + 1)]->translate(java::fr_num(-p_half_width)))));
        } else {
            (java::fr_assign(lines[1], scratch.fresh(scratch.opposite(this->arr[(i + 1)])->translate(java::fr_num(-p_half_width)))));
        }
        (java::fr_assign(lines[2], scratch.fresh(scratch.opposite(this->arr[i])->translate(java::fr_num(-p_half_width)))));
        geometry::planar::Side* curr_dir_from_prev_dir = java::narrow<geometry::planar::Side*>(curr_dir->side_of(prev_dir));
        if (java::fr_eq(curr_dir_from_prev_dir, geometry::planar::Side::ON_THE_LEFT)) {
            (java::fr_assign(lines[3], scratch.fresh(this->arr[(i - 1)]->translate(java::fr_num(-p_half_width)))));
        } else {
            (java::fr_assign(lines[3], scratch.fresh(scratch.opposite(this->arr[(i - 1)])->translate(java::fr_num(-p_half_width)))));
        }
        geometry::planar::FloatPoint* corner_to_check = nullptr;
        geometry::planar::Line* curr_line = java::narrow<geometry::planar::Line*>(lines[1]);
        geometry::planar::Line* check_line = nullptr;
        if (java::fr_eq(next_dir_from_curr_dir, geometry::planar::Side::ON_THE_LEFT)) {
            (java::fr_assign(check_line, lines[2]));
        } else {
            (java::fr_assign(check_line, lines[0]));
        }
        geometry::planar::FloatPoint* check_distance_corner = java::narrow<geometry::planar::FloatPoint*>(this->corner_approx(java::fr_num(i)));
        double check_dist_square = java::fr_num(((2.0 * p_half_width) * p_half_width));
        java::util::Collection<geometry::planar::Line*>* cut_dog_ear_lines = java::narrow<java::util::Collection<geometry::planar::Line*>*>(new java::util::LinkedList<geometry::planar::Line*>());
        scratch.cut_dog_ear_lines = cut_dog_ear_lines;
        geometry::planar::Vector* tmp_curr_dir = java::narrow<geometry::planar::Vector*>(next_dir);
        bool direction_changed = java::fr_num(false);
        for (int32_t j = (i + 2); (java::fr_cmp(j, (arr.length - 1)) < 0); ++j) {
            if ((java::fr_cmp(this->corner_approx(java::fr_num((j - 1)))->distance_square(java::narrow<geometry::planar::FloatPoint*>(check_distance_corner)), check_dist_square) > 0)) {
                break;
            }
            if (!direction_changed) {
                (java::fr_assign(corner_to_check, curr_line->intersection_approx(java::narrow<geometry::planar::Line*>(check_line))));
                scratch.points.push_back(corner_to_check);
            }
            geometry::planar::Vector* tmp_next_dir = java::narrow<geometry::planar::Vector*>(this->arr[j]->direction()->get_vector());
            scratch.vectors.push_back(tmp_next_dir);
            geometry::planar::Line* next_border_line = nullptr;
            geometry::planar::Side* tmp_next_dir_from_tmp_curr_dir = java::narrow<geometry::planar::Side*>(tmp_next_dir->side_of(tmp_curr_dir));
            (java::fr_assign(direction_changed, (!java::fr_eq(tmp_next_dir_from_tmp_curr_dir, next_dir_from_curr_dir))));
            if (!direction_changed) {
                if (java::fr_eq(tmp_next_dir_from_tmp_curr_dir, geometry::planar::Side::ON_THE_LEFT)) {
                    (java::fr_assign(next_border_line, scratch.fresh(this->arr[j]->translate(java::fr_num(-p_half_width)))));
                } else {
                    (java::fr_assign(next_border_line, scratch.fresh(scratch.opposite(this->arr[j])->translate(java::fr_num(-p_half_width)))));
                }
                if (((java::fr_eq(next_border_line->side_of(corner_to_check), geometry::planar::Side::ON_THE_LEFT) && java::fr_eq(next_border_line->side_of(this->corner(java::fr_num(i))), geometry::planar::Side::ON_THE_RIGHT)) && java::fr_eq(next_border_line->side_of(this->corner(java::fr_num((i - 1)))), geometry::planar::Side::ON_THE_RIGHT))) {
                    cut_dog_ear_lines->add(next_border_line);
                }
                (java::fr_assign(tmp_curr_dir, tmp_next_dir));
                (java::fr_assign(curr_line, next_border_line));
            }
        }
        (java::fr_assign(check_distance_corner, this->corner_approx(java::fr_num((i - 1)))));
        if (java::fr_eq(curr_dir_from_prev_dir, geometry::planar::Side::ON_THE_LEFT)) {
            (java::fr_assign(check_line, lines[2]));
        } else {
            (java::fr_assign(check_line, lines[0]));
        }
        (java::fr_assign(curr_line, lines[3]));
        (java::fr_assign(tmp_curr_dir, prev_dir));
        (java::fr_assign(direction_changed, false));
        for (int32_t j = (i - 2); (java::fr_cmp(j, 1) >= 0); --j) {
            if ((java::fr_cmp(this->corner_approx(java::fr_num(j))->distance_square(java::narrow<geometry::planar::FloatPoint*>(check_distance_corner)), check_dist_square) > 0)) {
                break;
            }
            if (!direction_changed) {
                (java::fr_assign(corner_to_check, curr_line->intersection_approx(java::narrow<geometry::planar::Line*>(check_line))));
                scratch.points.push_back(corner_to_check);
            }
            geometry::planar::Vector* tmp_prev_dir = java::narrow<geometry::planar::Vector*>(this->arr[j]->direction()->get_vector());
            scratch.vectors.push_back(tmp_prev_dir);
            geometry::planar::Line* prev_border_line = nullptr;
            geometry::planar::Side* tmp_curr_dir_from_tmp_prev_dir = java::narrow<geometry::planar::Side*>(tmp_curr_dir->side_of(tmp_prev_dir));
            (java::fr_assign(direction_changed, (!java::fr_eq(tmp_curr_dir_from_tmp_prev_dir, curr_dir_from_prev_dir))));
            if (!direction_changed) {
                if (java::fr_eq(tmp_curr_dir->side_of(tmp_prev_dir), geometry::planar::Side::ON_THE_LEFT)) {
                    (java::fr_assign(prev_border_line, scratch.fresh(this->arr[j]->translate(java::fr_num(-p_half_width)))));
                } else {
                    (java::fr_assign(prev_border_line, scratch.fresh(scratch.opposite(this->arr[j])->translate(java::fr_num(-p_half_width)))));
                }
                if (((java::fr_eq(prev_border_line->side_of(corner_to_check), geometry::planar::Side::ON_THE_LEFT) && java::fr_eq(prev_border_line->side_of(this->corner(java::fr_num(i))), geometry::planar::Side::ON_THE_RIGHT)) && java::fr_eq(prev_border_line->side_of(this->corner(java::fr_num((i - 1)))), geometry::planar::Side::ON_THE_RIGHT))) {
                    cut_dog_ear_lines->add(prev_border_line);
                }
                (java::fr_assign(tmp_curr_dir, tmp_prev_dir));
                (java::fr_assign(curr_line, prev_border_line));
            }
        }
        geometry::planar::TileShape* s1 = scratch.shape(java::narrow<geometry::planar::TileShape*>(geometry::planar::TileShape::get_instance(lines)));
        int32_t cut_line_count = java::fr_num(cut_dog_ear_lines->size());
        if ((java::fr_cmp(cut_line_count, 0) > 0)) {
            java::Array<geometry::planar::Line*> cut_lines = java::Array<geometry::planar::Line*>(cut_line_count);
            std::unique_ptr<java::util::Iterator<geometry::planar::Line*>> it(cut_dog_ear_lines->iterator());
            for (int32_t j = 0; (java::fr_cmp(j, cut_line_count) < 0); ++j) {
                (java::fr_assign(cut_lines[j], java::narrow<geometry::planar::Line*>(it->next())));
            }
            geometry::planar::TileShape* cut_shape = scratch.shape(geometry::planar::TileShape::get_instance(cut_lines));
            (java::fr_assign(s1, scratch.shape(s1->intersection(cut_shape))));
        }
        int32_t curr_shape_no = java::fr_num(((i - from_no) - 1));
        geometry::planar::TileShape* bounding_shape = nullptr;
        if (this->USE_BOUNDING_OCTAGON_FOR_OFFSET_SHAPES) {
            geometry::planar::IntOctagon* surr_oct = java::narrow<geometry::planar::IntOctagon*>(scratch.shape(this->bounding_octagon(java::fr_num((i - 1)), java::fr_num(i))));
            (java::fr_assign(bounding_shape, scratch.shape(java::narrow<geometry::planar::TileShape*>(surr_oct->offset(java::fr_num(p_half_width))))));
        } else {
            geometry::planar::IntBox* surr_box = java::narrow<geometry::planar::IntBox*>(scratch.shape(this->bounding_box(java::fr_num((i - 1)), java::fr_num(i))));
            geometry::planar::IntBox* offset_box = java::narrow<geometry::planar::IntBox*>(scratch.shape(java::narrow<geometry::planar::TileShape*>(surr_box->offset(java::fr_num(p_half_width)))));
            (java::fr_assign(bounding_shape, scratch.shape(offset_box->to_Simplex())));
        }
        geometry::planar::TileShape* intersection = scratch.shape(java::narrow<geometry::planar::TileShape*>(bounding_shape->intersection(java::narrow<geometry::planar::TileShape*>(s1))));
        (java::fr_assign(shape_arr[curr_shape_no], java::narrow<geometry::planar::TileShape*>(intersection->simplify())));
        scratch.result = shape_arr[curr_shape_no];
        if (shape_arr[curr_shape_no]->is_empty()) {
            java::lang::System::out.println(QString::fromUtf8("\x6f\x66\x66\x73\x65\x74\x5f\x73\x68\x61\x70\x65\x73\x3a\x20\x73\x68\x61\x70\x65\x20\x69\x73\x20\x65\x6d\x70\x74\x79", 29));
        }
        delete prev_dir;
        (java::fr_assign(prev_dir, curr_dir));
        (java::fr_assign(curr_dir, next_dir));
    }
    delete prev_dir;
    delete curr_dir;
    return shape_arr;
}

geometry::planar::TileShape* Polyline::offset_shape(int32_t p_half_width, int32_t p_no) {
    if (((java::fr_cmp(p_no, 0) < 0) || (java::fr_cmp(p_no, (arr.length - 3)) > 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x6f\x6c\x79\x6c\x69\x6e\x65\x2e\x6f\x66\x66\x73\x65\x74\x5f\x73\x68\x61\x70\x65\x3a\x20\x70\x5f\x6e\x6f\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 40));
        return nullptr;
    }
    java::Array<geometry::planar::TileShape*> result = this->offset_shapes(java::fr_num(p_half_width), java::fr_num(p_no), java::fr_num((p_no + 2)));
    return java::narrow<geometry::planar::TileShape*>(result[0]);
}

geometry::planar::IntBox* Polyline::offset_box(int32_t p_half_width, int32_t p_no) {
    geometry::planar::LineSegment* curr_line_segment = java::narrow<geometry::planar::LineSegment*>(new geometry::planar::LineSegment(this, (p_no + 1)));
    geometry::planar::IntBox* result = java::narrow<geometry::planar::IntBox*>(curr_line_segment->bounding_box()->offset(java::fr_num(p_half_width)));
    return java::narrow<geometry::planar::IntBox*>(result);
}

geometry::planar::Polyline* Polyline::translate_by(geometry::planar::Vector* p_vector) {
    if (p_vector->equals(geometry::planar::Vector::ZERO)) {
        return java::narrow<geometry::planar::Polyline*>(this);
    }
    java::Array<geometry::planar::Line*> new_arr = java::Array<geometry::planar::Line*>(arr.length);
    for (int32_t i = 0; (java::fr_cmp(i, new_arr.length) < 0); ++i) {
        (java::fr_assign(new_arr[i], this->arr[i]->translate_by(java::narrow<geometry::planar::Vector*>(p_vector))));
    }
    return java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(new_arr));
}

geometry::planar::Polyline* Polyline::turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole) {
    java::Array<geometry::planar::Line*> new_arr = java::Array<geometry::planar::Line*>(arr.length);
    for (int32_t i = 0; (java::fr_cmp(i, new_arr.length) < 0); ++i) {
        (java::fr_assign(new_arr[i], this->arr[i]->turn_90_degree(java::fr_num(p_factor), java::narrow<geometry::planar::IntPoint*>(p_pole))));
    }
    return java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(new_arr));
}

geometry::planar::Polyline* Polyline::rotate_approx(double p_angle, geometry::planar::FloatPoint* p_pole) {
    if (java::fr_eq(p_angle, 0)) {
        return java::narrow<geometry::planar::Polyline*>(this);
    }
    java::Array<geometry::planar::IntPoint*> new_corners = java::Array<geometry::planar::IntPoint*>(this->corner_count());
    for (int32_t i = 0; (java::fr_cmp(i, new_corners.length) < 0); ++i) {
        (java::fr_assign(new_corners[i], this->corner_approx(java::fr_num(i))->rotate(java::fr_num(p_angle), java::narrow<geometry::planar::FloatPoint*>(p_pole))->round()));
    }
    return java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(new_corners));
}

geometry::planar::Polyline* Polyline::mirror_vertical(geometry::planar::IntPoint* p_pole) {
    java::Array<geometry::planar::Line*> new_arr = java::Array<geometry::planar::Line*>(arr.length);
    for (int32_t i = 0; (java::fr_cmp(i, new_arr.length) < 0); ++i) {
        (java::fr_assign(new_arr[i], this->arr[i]->mirror_vertical(java::narrow<geometry::planar::IntPoint*>(p_pole))));
    }
    return java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(new_arr));
}

geometry::planar::Polyline* Polyline::mirror_horizontal(geometry::planar::IntPoint* p_pole) {
    java::Array<geometry::planar::Line*> new_arr = java::Array<geometry::planar::Line*>(arr.length);
    for (int32_t i = 0; (java::fr_cmp(i, new_arr.length) < 0); ++i) {
        (java::fr_assign(new_arr[i], this->arr[i]->mirror_horizontal(java::narrow<geometry::planar::IntPoint*>(p_pole))));
    }
    return java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(new_arr));
}

geometry::planar::IntBox* Polyline::bounding_box(int32_t p_from_corner_no, int32_t p_to_corner_no) {
    int32_t from_corner_no = java::fr_num(java::lang::Math::max(p_from_corner_no, 0));
    int32_t to_corner_no = java::fr_num(java::lang::Math::min(p_to_corner_no, (arr.length - 2)));
    double llx = java::fr_num(java::lang::Integer::MAX_VALUE);
    double lly = java::fr_num(llx);
    double urx = java::fr_num(java::lang::Integer::MIN_VALUE);
    double ury = java::fr_num(urx);
    for (int32_t i = from_corner_no; (java::fr_cmp(i, to_corner_no) <= 0); ++i) {
        geometry::planar::FloatPoint* curr_corner = java::narrow<geometry::planar::FloatPoint*>(this->corner_approx(java::fr_num(i)));
        (java::fr_assign(llx, java::lang::Math::min(llx, curr_corner->x)));
        (java::fr_assign(lly, java::lang::Math::min(lly, curr_corner->y)));
        (java::fr_assign(urx, java::lang::Math::max(urx, curr_corner->x)));
        (java::fr_assign(ury, java::lang::Math::max(ury, curr_corner->y)));
    }
    geometry::planar::IntPoint* lower_left = java::narrow<geometry::planar::IntPoint*>(new geometry::planar::IntPoint(static_cast<int32_t>(java::lang::Math::floor(llx)), static_cast<int32_t>(java::lang::Math::floor(lly))));
    geometry::planar::IntPoint* upper_right = java::narrow<geometry::planar::IntPoint*>(new geometry::planar::IntPoint(static_cast<int32_t>(java::lang::Math::ceil(urx)), static_cast<int32_t>(java::lang::Math::ceil(ury))));
    return java::narrow<geometry::planar::IntBox*>(new geometry::planar::IntBox(lower_left, upper_right));
}

geometry::planar::IntBox* Polyline::bounding_box() {
    if (java::fr_eq(this->precalculated_bounding_box, nullptr)) {
        (java::fr_assign(this->precalculated_bounding_box, this->bounding_box(java::fr_num(0), java::fr_num((this->corner_count() - 1)))));
    }
    return java::narrow<geometry::planar::IntBox*>(this->precalculated_bounding_box);
}

geometry::planar::IntOctagon* Polyline::bounding_octagon(int32_t p_from_corner_no, int32_t p_to_corner_no) {
    int32_t from_corner_no = java::fr_num(java::lang::Math::max(p_from_corner_no, 0));
    int32_t to_corner_no = java::fr_num(java::lang::Math::min(p_to_corner_no, (arr.length - 2)));
    double lx = java::fr_num(java::lang::Integer::MAX_VALUE);
    double ly = java::fr_num(java::lang::Integer::MAX_VALUE);
    double rx = java::fr_num(java::lang::Integer::MIN_VALUE);
    double uy = java::fr_num(java::lang::Integer::MIN_VALUE);
    double ulx = java::fr_num(java::lang::Integer::MAX_VALUE);
    double lrx = java::fr_num(java::lang::Integer::MIN_VALUE);
    double llx = java::fr_num(java::lang::Integer::MAX_VALUE);
    double urx = java::fr_num(java::lang::Integer::MIN_VALUE);
    for (int32_t i = from_corner_no; (java::fr_cmp(i, to_corner_no) <= 0); ++i) {
        geometry::planar::FloatPoint* curr = java::narrow<geometry::planar::FloatPoint*>(this->corner_approx(java::fr_num(i)));
        (java::fr_assign(lx, java::lang::Math::min(lx, curr->x)));
        (java::fr_assign(ly, java::lang::Math::min(ly, curr->y)));
        (java::fr_assign(rx, java::lang::Math::max(rx, curr->x)));
        (java::fr_assign(uy, java::lang::Math::max(uy, curr->y)));
        double tmp = java::fr_num((curr->x - curr->y));
        (java::fr_assign(ulx, java::lang::Math::min(ulx, tmp)));
        (java::fr_assign(lrx, java::lang::Math::max(lrx, tmp)));
        (java::fr_assign(tmp, (curr->x + curr->y)));
        (java::fr_assign(llx, java::lang::Math::min(llx, tmp)));
        (java::fr_assign(urx, java::lang::Math::max(urx, tmp)));
    }
    geometry::planar::IntOctagon* surrounding_octagon = java::narrow<geometry::planar::IntOctagon*>(new geometry::planar::IntOctagon(static_cast<int32_t>(java::lang::Math::floor(lx)), static_cast<int32_t>(java::lang::Math::floor(ly)), static_cast<int32_t>(java::lang::Math::ceil(rx)), static_cast<int32_t>(java::lang::Math::ceil(uy)), static_cast<int32_t>(java::lang::Math::floor(ulx)), static_cast<int32_t>(java::lang::Math::ceil(lrx)), static_cast<int32_t>(java::lang::Math::floor(llx)), static_cast<int32_t>(java::lang::Math::ceil(urx))));
    return java::narrow<geometry::planar::IntOctagon*>(surrounding_octagon);
}

geometry::planar::FloatPoint* Polyline::nearest_point_approx(geometry::planar::FloatPoint* p_from_point) {
    double min_distance = java::fr_num(java::lang::Double::MAX_VALUE);
    geometry::planar::FloatPoint* nearest_point = nullptr;
    java::Array<geometry::planar::FloatPoint*> corners = this->corner_approx_arr();
    for (int32_t i = 0; (java::fr_cmp(i, corners.length) < 0); ++i) {
        double curr_distance = java::fr_num(corners[i]->distance(java::narrow<geometry::planar::FloatPoint*>(p_from_point)));
        if ((java::fr_cmp(curr_distance, min_distance) < 0)) {
            (java::fr_assign(min_distance, curr_distance));
            (java::fr_assign(nearest_point, corners[i]));
        }
    }
    double c_tolerance = java::fr_num(1);
    for (int32_t i = 1; (java::fr_cmp(i, (arr.length - 1)) < 0); ++i) {
        geometry::planar::FloatPoint* projection = java::narrow<geometry::planar::FloatPoint*>(p_from_point->projection_approx(java::narrow<geometry::planar::Line*>(this->arr[i])));
        double curr_distance = java::fr_num(projection->distance(java::narrow<geometry::planar::FloatPoint*>(p_from_point)));
        if ((java::fr_cmp(curr_distance, min_distance) < 0)) {
            double segment_length = java::fr_num(corners[i]->distance(java::narrow<geometry::planar::FloatPoint*>(corners[(i - 1)])));
            if ((java::fr_cmp((projection->distance(java::narrow<geometry::planar::FloatPoint*>(corners[i])) + projection->distance(java::narrow<geometry::planar::FloatPoint*>(corners[(i - 1)]))), (segment_length + c_tolerance)) < 0)) {
                (java::fr_assign(min_distance, curr_distance));
                (java::fr_assign(nearest_point, projection));
            }
        }
    }
    return java::narrow<geometry::planar::FloatPoint*>(nearest_point);
}

double Polyline::distance(geometry::planar::FloatPoint* p_from_point) {
    double result = java::fr_num(p_from_point->distance(java::narrow<geometry::planar::FloatPoint*>(this->nearest_point_approx(java::narrow<geometry::planar::FloatPoint*>(p_from_point)))));
    return java::fr_num(result);
}

geometry::planar::Polyline* Polyline::combine(geometry::planar::Polyline* p_other) {
    if (((java::fr_eq(p_other, nullptr) || (java::fr_cmp(arr.length, 3) < 0)) || (java::fr_cmp(p_other->arr.length, 3) < 0))) {
        return java::narrow<geometry::planar::Polyline*>(this);
    }
    bool combine_at_start;
    bool combine_other_at_start;
    if (this->first_corner()->equals(p_other->first_corner())) {
        (java::fr_assign(combine_at_start, true));
        (java::fr_assign(combine_other_at_start, true));
    } else     if (this->first_corner()->equals(p_other->last_corner())) {
        (java::fr_assign(combine_at_start, true));
        (java::fr_assign(combine_other_at_start, false));
    } else     if (this->last_corner()->equals(p_other->first_corner())) {
        (java::fr_assign(combine_at_start, false));
        (java::fr_assign(combine_other_at_start, true));
    } else     if (this->last_corner()->equals(p_other->last_corner())) {
        (java::fr_assign(combine_at_start, false));
        (java::fr_assign(combine_other_at_start, false));
    } else {
        return java::narrow<geometry::planar::Polyline*>(this);
    }
    java::Array<geometry::planar::Line*> line_arr = java::Array<geometry::planar::Line*>(((arr.length + p_other->arr.length) - 2));
    if (combine_at_start) {
        if (combine_other_at_start) {
            for (int32_t i = 0; (java::fr_cmp(i, (p_other->arr.length - 1)) < 0); ++i) {
                (java::fr_assign(line_arr[i], p_other->arr[((p_other->arr.length - i) - 1)]->opposite()));
            }
        } else {
            for (int32_t i = 0; (java::fr_cmp(i, (p_other->arr.length - 1)) < 0); ++i) {
                (java::fr_assign(line_arr[i], p_other->arr[i]));
            }
        }
        for (int32_t i = 1; (java::fr_cmp(i, arr.length) < 0); ++i) {
            (java::fr_assign(line_arr[((p_other->arr.length + i) - 2)], this->arr[i]));
        }
    } else {
        for (int32_t i = 0; (java::fr_cmp(i, (arr.length - 1)) < 0); ++i) {
            (java::fr_assign(line_arr[i], this->arr[i]));
        }
        if (combine_other_at_start) {
            for (int32_t i = 1; (java::fr_cmp(i, p_other->arr.length) < 0); ++i) {
                (java::fr_assign(line_arr[((arr.length + i) - 2)], p_other->arr[i]));
            }
        } else {
            for (int32_t i = 1; (java::fr_cmp(i, p_other->arr.length) < 0); ++i) {
                (java::fr_assign(line_arr[((arr.length + i) - 2)], p_other->arr[((p_other->arr.length - i) - 1)]->opposite()));
            }
        }
    }
    return java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(line_arr));
}

java::Array<geometry::planar::Polyline*> Polyline::split(int32_t p_line_no, geometry::planar::Line* p_end_line) {
    if (((java::fr_cmp(p_line_no, 1) < 0) || (java::fr_cmp(p_line_no, (arr.length - 2)) > 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x6f\x6c\x79\x6c\x69\x6e\x65\x2e\x73\x70\x6c\x69\x74\x3a\x20\x70\x5f\x6c\x69\x6e\x65\x5f\x6e\x6f\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 38));
        return {};
    }
    if (this->arr[p_line_no]->is_parallel(java::narrow<geometry::planar::Line*>(p_end_line))) {
        return {};
    }
    geometry::planar::Point* new_end_corner = java::narrow<geometry::planar::Point*>(this->arr[p_line_no]->intersection(java::narrow<geometry::planar::Line*>(p_end_line)));
    std::unique_ptr<geometry::planar::Point> new_end_corner_owner(new_end_corner);
    if ((((java::fr_cmp(p_line_no, 1) <= 0) && new_end_corner->equals(this->first_corner())) || ((java::fr_cmp(p_line_no, (arr.length - 2)) >= 0) && new_end_corner->equals(this->last_corner())))) {
        return {};
    }
    java::Array<geometry::planar::Line*> first_piece;
    if (this->corner(java::fr_num((p_line_no - 1)))->equals(new_end_corner)) {
        (java::fr_assign(first_piece, java::Array<geometry::planar::Line*>((p_line_no + 1))));
        java::arraycopy(this->arr, 0, first_piece, 0, first_piece.length);
    } else {
        (java::fr_assign(first_piece, java::Array<geometry::planar::Line*>((p_line_no + 2))));
        java::arraycopy(this->arr, 0, first_piece, 0, (p_line_no + 1));
        (java::fr_assign(first_piece[(p_line_no + 1)], p_end_line));
    }
    java::Array<geometry::planar::Line*> second_piece;
    if (this->corner(java::fr_num(p_line_no))->equals(new_end_corner)) {
        (java::fr_assign(second_piece, java::Array<geometry::planar::Line*>((arr.length - p_line_no))));
        java::arraycopy(this->arr, p_line_no, second_piece, 0, second_piece.length);
    } else {
        (java::fr_assign(second_piece, java::Array<geometry::planar::Line*>(((arr.length - p_line_no) + 1))));
        (java::fr_assign(second_piece[0], p_end_line));
        java::arraycopy(this->arr, p_line_no, second_piece, 1, (second_piece.length - 1));
    }
    java::Array<geometry::planar::Polyline*> result = java::Array<geometry::planar::Polyline*>(2);
    (java::fr_assign(result[0], new geometry::planar::Polyline(first_piece)));
    (java::fr_assign(result[1], new geometry::planar::Polyline(second_piece)));
    if ((result[0]->is_point() || result[1]->is_point())) {
        return {};
    }
    return result;
}

geometry::planar::Polyline* Polyline::skip_lines(int32_t p_from_no, int32_t p_to_no) {
    if ((((java::fr_cmp(p_from_no, 0) < 0) || (java::fr_cmp(p_to_no, (arr.length - 1)) > 0)) || (java::fr_cmp(p_from_no, p_to_no) > 0))) {
        return java::narrow<geometry::planar::Polyline*>(this);
    }
    java::Array<geometry::planar::Line*> new_lines = java::Array<geometry::planar::Line*>((arr.length - ((p_to_no - p_from_no) + 1)));
    java::arraycopy(this->arr, 0, new_lines, 0, p_from_no);
    java::arraycopy(this->arr, (p_to_no + 1), new_lines, p_from_no, (new_lines.length - p_from_no));
    return java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(new_lines));
}

bool Polyline::contains(geometry::planar::Point* p_point) {
    for (int32_t i = 1; (java::fr_cmp(i, (arr.length - 1)) < 0); ++i) {
        geometry::planar::LineSegment* curr_segment = java::narrow<geometry::planar::LineSegment*>(new geometry::planar::LineSegment(this, i));
        if (curr_segment->contains(java::narrow<geometry::planar::Point*>(p_point))) {
            return java::fr_num(true);
        }
    }
    return java::fr_num(false);
}

geometry::planar::LineSegment* Polyline::projection_line(geometry::planar::Point* p_from_point) {
    geometry::planar::FloatPoint* from_point = java::narrow<geometry::planar::FloatPoint*>(p_from_point->to_float());
    double min_distance = java::fr_num(java::lang::Double::MAX_VALUE);
    geometry::planar::Line* result_line = nullptr;
    geometry::planar::Line* nearest_line = nullptr;
    for (int32_t i = 1; (java::fr_cmp(i, (arr.length - 1)) < 0); ++i) {
        geometry::planar::FloatPoint* projection = java::narrow<geometry::planar::FloatPoint*>(from_point->projection_approx(java::narrow<geometry::planar::Line*>(this->arr[i])));
        double curr_distance = java::fr_num(projection->distance(java::narrow<geometry::planar::FloatPoint*>(from_point)));
        if ((java::fr_cmp(curr_distance, min_distance) < 0)) {
            geometry::planar::Direction* direction_towards_line = java::narrow<geometry::planar::Direction*>(this->arr[i]->perpendicular_direction(java::narrow<geometry::planar::Point*>(p_from_point)));
            if (java::fr_eq(direction_towards_line, nullptr)) {
                continue;
            }
            geometry::planar::Line* curr_result_line = java::narrow<geometry::planar::Line*>(new geometry::planar::Line(p_from_point, direction_towards_line));
            geometry::planar::Point* prev_corner = java::narrow<geometry::planar::Point*>(this->corner(java::fr_num((i - 1))));
            geometry::planar::Point* next_corner = java::narrow<geometry::planar::Point*>(this->corner(java::fr_num(i)));
            geometry::planar::Side* prev_corner_side = java::narrow<geometry::planar::Side*>(curr_result_line->side_of(prev_corner));
            geometry::planar::Side* next_corner_side = java::narrow<geometry::planar::Side*>(curr_result_line->side_of(next_corner));
            if ((((!java::fr_eq(prev_corner_side, geometry::planar::Side::COLLINEAR)) && (!java::fr_eq(next_corner_side, geometry::planar::Side::COLLINEAR))) && java::fr_eq(prev_corner_side, next_corner_side))) {
                continue;
            }
            (java::fr_assign(nearest_line, this->arr[i]));
            (java::fr_assign(min_distance, curr_distance));
            (java::fr_assign(result_line, curr_result_line));
        }
    }
    if (java::fr_eq(nearest_line, nullptr)) {
        return nullptr;
    }
    geometry::planar::Line* start_line = java::narrow<geometry::planar::Line*>(new geometry::planar::Line(p_from_point, nearest_line->direction()));
    geometry::planar::LineSegment* result = java::narrow<geometry::planar::LineSegment*>(new geometry::planar::LineSegment(start_line, result_line, nearest_line));
    return java::narrow<geometry::planar::LineSegment*>(result);
}

geometry::planar::Polyline* Polyline::shorten(int32_t p_new_line_count, double p_last_segment_length) {
    geometry::planar::FloatPoint* last_corner = java::narrow<geometry::planar::FloatPoint*>(this->corner_approx(java::fr_num((p_new_line_count - 2))));
    geometry::planar::FloatPoint* prev_last_corner = java::narrow<geometry::planar::FloatPoint*>(this->corner_approx(java::fr_num((p_new_line_count - 3))));
    geometry::planar::IntPoint* new_last_corner = java::narrow<geometry::planar::IntPoint*>(prev_last_corner->change_length(java::narrow<geometry::planar::FloatPoint*>(last_corner), java::fr_num(p_last_segment_length))->round());
    if (new_last_corner->equals(this->corner(java::fr_num((this->corner_count() - 2))))) {
        return java::narrow<geometry::planar::Polyline*>(this->skip_lines(java::fr_num((p_new_line_count - 1)), java::fr_num((p_new_line_count - 1))));
    }
    java::Array<geometry::planar::Line*> new_lines = java::Array<geometry::planar::Line*>(p_new_line_count);
    java::arraycopy(this->arr, 0, new_lines, 0, (p_new_line_count - 2));
    geometry::planar::Point* first_line_point = java::narrow<geometry::planar::Point*>(this->arr[(p_new_line_count - 2)]->a);
    if (first_line_point->equals(new_last_corner)) {
        (java::fr_assign(first_line_point, this->arr[(p_new_line_count - 2)]->b));
    }
    geometry::planar::Line* new_prev_last_line = java::narrow<geometry::planar::Line*>(new geometry::planar::Line(first_line_point, new_last_corner));
    (java::fr_assign(new_lines[(p_new_line_count - 2)], new_prev_last_line));
    (java::fr_assign(new_lines[(p_new_line_count - 1)], geometry::planar::Line::get_instance(java::narrow<geometry::planar::Point*>(new_last_corner), java::narrow<geometry::planar::Direction*>(new_prev_last_line->direction()->turn_45_degree(java::fr_num(6))))));
    return java::narrow<geometry::planar::Polyline*>(new geometry::planar::Polyline(new_lines));
}

java::Array<geometry::planar::Line*> Polyline::remove_consecutive_parallel_lines(java::Array<geometry::planar::Line*> p_line_arr) {
    if ((java::fr_cmp(p_line_arr.length, 3) < 0)) {
        return p_line_arr;
    }
    java::Array<geometry::planar::Line*> tmp_arr = java::Array<geometry::planar::Line*>(p_line_arr.length);
    int32_t new_length = java::fr_num(0);
    (java::fr_assign(tmp_arr[0], p_line_arr[0]));
    for (int32_t i = 1; (java::fr_cmp(i, p_line_arr.length) < 0); ++i) {
        if (!tmp_arr[new_length]->is_parallel(java::narrow<geometry::planar::Line*>(p_line_arr[i]))) {
            ++new_length;
            (java::fr_assign(tmp_arr[new_length], p_line_arr[i]));
        }
    }
    ++new_length;
    if (java::fr_eq(new_length, p_line_arr.length)) {
        return p_line_arr;
    }
    if ((java::fr_cmp(new_length, 3) < 0)) {
        return java::Array<geometry::planar::Line*>(0);
    }
    java::Array<geometry::planar::Line*> result = java::Array<geometry::planar::Line*>(new_length);
    java::arraycopy(tmp_arr, 0, result, 0, new_length);
    return result;
}

java::Array<geometry::planar::Line*> Polyline::remove_overlaps(java::Array<geometry::planar::Line*> p_line_arr) {
    if ((java::fr_cmp(p_line_arr.length, 4) < 0)) {
        return p_line_arr;
    }
    int32_t new_length = java::fr_num(0);
    java::Array<geometry::planar::Line*> tmp_arr = java::Array<geometry::planar::Line*>(p_line_arr.length);
    (java::fr_assign(tmp_arr[0], p_line_arr[0]));
    if (!p_line_arr[0]->is_equal_or_opposite(java::narrow<geometry::planar::Line*>(p_line_arr[2]))) {
        ++new_length;
    }
    (java::fr_assign(tmp_arr[new_length], p_line_arr[1]));
    ++new_length;
    for (int32_t i = 2; (java::fr_cmp(i, (p_line_arr.length - 2)) < 0); ++i) {
        if (tmp_arr[(new_length - 1)]->is_equal_or_opposite(java::narrow<geometry::planar::Line*>(p_line_arr[(i + 1)]))) {
            --new_length;
        } else {
            (java::fr_assign(tmp_arr[new_length], p_line_arr[i]));
            ++new_length;
        }
    }
    (java::fr_assign(tmp_arr[new_length], p_line_arr[(p_line_arr.length - 2)]));
    ++new_length;
    if (!p_line_arr[(p_line_arr.length - 1)]->is_equal_or_opposite(java::narrow<geometry::planar::Line*>(tmp_arr[(new_length - 2)]))) {
        (java::fr_assign(tmp_arr[new_length], p_line_arr[(p_line_arr.length - 1)]));
        ++new_length;
    }
    if (java::fr_eq(new_length, p_line_arr.length)) {
        return p_line_arr;
    }
    if ((java::fr_cmp(new_length, 3) < 0)) {
        return java::Array<geometry::planar::Line*>(0);
    }
    java::Array<geometry::planar::Line*> result = java::Array<geometry::planar::Line*>(new_length);
    java::arraycopy(tmp_arr, 0, result, 0, new_length);
    return result;
}
}}
