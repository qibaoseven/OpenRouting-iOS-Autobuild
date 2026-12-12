#include "geometry/planar/Simplex.h"
#include "geometry/planar/fr_package.h"

namespace geometry { namespace planar {
void Simplex::trace(debugMemoryLeak::Mark& mark)
{
    debugMemoryLeak_trace_arr(mark, arr);
    debugMemoryLeak_trace_arr(mark, precalculated_corners);
    debugMemoryLeak_trace_arr(mark, precalculated_float_corners);
    debugMemoryLeak_trace_ptr(mark, precalculated_bounding_box);
    debugMemoryLeak_trace_ptr(mark, precalculated_bounding_octagon);
}
const char* Simplex::type_name() const { return "Simplex"; }
namespace {
// Frees the lines of p_owner not shared with p_keeper. Only for simplices whose
// lines were built fresh for them (translate, IntOctagon::border_line).
void drop_unshared_lines(geometry::planar::Simplex* p_owner, geometry::planar::Simplex* p_keeper)
{
    for (int32_t i = 0; i < p_owner->arr.length; ++i) {
        geometry::planar::Line* line = p_owner->arr[i];
        bool shared = false;
        for (int32_t j = 0; j < p_keeper->arr.length && !shared; ++j)
            shared = p_keeper->arr[j] == line;
        if (!shared) {
            delete line->a;
            delete line->b;
            delete line->dir;
            delete line;
        }
    }
}
}

geometry::planar::Simplex* Simplex::EMPTY = new geometry::planar::Simplex(java::Array<geometry::planar::Line*>(0));

Simplex::Simplex(java::Array<geometry::planar::Line*> p_line_arr) {
    this->precalculated_corners = nullptr;
    this->precalculated_float_corners = nullptr;
    this->precalculated_bounding_box = nullptr;
    this->precalculated_bounding_octagon = nullptr;
    (java::fr_assign(this->arr, p_line_arr));
}

Simplex::Simplex() {
    this->precalculated_corners = nullptr;
    this->precalculated_float_corners = nullptr;
    this->precalculated_bounding_box = nullptr;
    this->precalculated_bounding_octagon = nullptr;
}

geometry::planar::Simplex* Simplex::get_instance(java::Array<geometry::planar::Line*> p_line_arr) {
    if ((java::fr_cmp(p_line_arr.length, 0) <= 0)) {
        return java::narrow<geometry::planar::Simplex*>(geometry::planar::Simplex::EMPTY);
    }
    java::Array<geometry::planar::Line*> curr_arr = java::Array<geometry::planar::Line*>(p_line_arr.length);
    java::arraycopy(p_line_arr, 0, curr_arr, 0, p_line_arr.length);
    java::util::Arrays::sort(curr_arr);
    geometry::planar::Simplex* curr_simplex = java::narrow<geometry::planar::Simplex*>(new geometry::planar::Simplex(curr_arr));
    geometry::planar::Simplex* result = java::narrow<geometry::planar::Simplex*>(curr_simplex->remove_redundant_lines());
    if (result != curr_simplex)
        delete curr_simplex;
    return java::narrow<geometry::planar::Simplex*>(result);
}

bool Simplex::is_empty() {
    return java::fr_num(java::fr_eq(arr.length, 0));
}

geometry::planar::TileShape* Simplex::simplify() {
    geometry::planar::TileShape* result = java::narrow<geometry::planar::TileShape*>(this);
    if (this->is_empty()) {
        (java::fr_assign(result, geometry::planar::Simplex::EMPTY));
    } else     if (this->is_IntBox()) {
        (java::fr_assign(result, this->bounding_box()));
    } else     if (this->is_IntOctagon()) {
        (java::fr_assign(result, this->to_IntOctagon()));
    }
    return java::narrow<geometry::planar::TileShape*>(result);
}

bool Simplex::corner_is_bounded(int32_t p_no) {
    int32_t no;
    if ((java::fr_cmp(p_no, 0) < 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x63\x6f\x72\x6e\x65\x72\x3a\x20\x70\x5f\x6e\x6f\x20\x69\x73\x20\x3c\x20\x30", 19));
        (java::fr_assign(no, 0));
    } else     if ((java::fr_cmp(p_no, arr.length) >= 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x63\x6f\x72\x6e\x65\x72\x3a\x20\x70\x5f\x69\x6e\x64\x65\x78\x20\x6d\x75\x73\x74\x20\x62\x65\x20\x6c\x65\x73\x73\x20\x74\x68\x61\x6e\x20\x61\x72\x72\x2e\x6c\x65\x6e\x67\x74\x68\x20\x2d\x20\x31", 48));
        (java::fr_assign(no, (arr.length - 1)));
    } else {
        (java::fr_assign(no, p_no));
    }
    if (java::fr_eq(arr.length, 1)) {
        return java::fr_num(false);
    }
    int32_t prev_no;
    if (java::fr_eq(no, 0)) {
        (java::fr_assign(prev_no, (arr.length - 1)));
    } else {
        (java::fr_assign(prev_no, (no - 1)));
    }
    geometry::planar::IntVector* prev_dir = java::narrow<geometry::planar::IntVector*>(java::narrow<geometry::planar::IntVector*>(this->arr[prev_no]->direction()->get_vector()));
    geometry::planar::IntVector* curr_dir = java::narrow<geometry::planar::IntVector*>(java::narrow<geometry::planar::IntVector*>(this->arr[no]->direction()->get_vector()));
    bool result = java::fr_cmp(prev_dir->determinant(java::narrow<geometry::planar::IntVector*>(curr_dir)), 0) > 0;
    delete prev_dir;
    delete curr_dir;
    return result;
}

bool Simplex::is_bounded() {
    if (java::fr_eq(arr.length, 0)) {
        return java::fr_num(true);
    }
    if ((java::fr_cmp(arr.length, 3) < 0)) {
        return java::fr_num(false);
    }
    for (int32_t i = 0; (java::fr_cmp(i, arr.length) < 0); ++i) {
        if (!this->corner_is_bounded(java::fr_num(i))) {
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}

int32_t Simplex::border_line_count() {
    return java::fr_num(arr.length);
}

geometry::planar::Point* Simplex::corner(int32_t p_no) {
    int32_t no;
    if ((java::fr_cmp(p_no, 0) < 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x69\x6d\x70\x6c\x65\x78\x2e\x63\x6f\x72\x6e\x65\x72\x3a\x20\x70\x5f\x6e\x6f\x20\x69\x73\x20\x3c\x20\x30", 27));
        (java::fr_assign(no, 0));
    } else     if ((java::fr_cmp(p_no, arr.length) >= 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x69\x6d\x70\x6c\x65\x78\x2e\x63\x6f\x72\x6e\x65\x72\x3a\x20\x70\x5f\x6e\x6f\x20\x6d\x75\x73\x74\x20\x62\x65\x20\x6c\x65\x73\x73\x20\x74\x68\x61\x6e\x20\x61\x72\x72\x2e\x6c\x65\x6e\x67\x74\x68\x20\x2d\x20\x31", 53));
        (java::fr_assign(no, (arr.length - 1)));
    } else {
        (java::fr_assign(no, p_no));
    }
    if (java::fr_eq(this->precalculated_corners, nullptr)) {
        (java::fr_assign(this->precalculated_corners, java::Array<geometry::planar::Point*>(arr.length)));
    }
    if (java::fr_eq(this->precalculated_corners[no], nullptr)) {
        geometry::planar::Line* prev = nullptr;
        if (java::fr_eq(no, 0)) {
            (java::fr_assign(prev, this->arr[(arr.length - 1)]));
        } else {
            (java::fr_assign(prev, this->arr[(no - 1)]));
        }
        (java::fr_assign(this->precalculated_corners[no], this->arr[no]->intersection(java::narrow<geometry::planar::Line*>(prev))));
    }
    return java::narrow<geometry::planar::Point*>(this->precalculated_corners[no]);
}

geometry::planar::FloatPoint* Simplex::corner_approx(int32_t p_no) {
    if ((java::fr_cmp(arr.length, 0) <= 0)) {
        return nullptr;
    }
    int32_t no;
    if ((java::fr_cmp(p_no, 0) < 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x69\x6d\x70\x6c\x65\x78\x2e\x63\x6f\x72\x6e\x65\x72\x5f\x61\x70\x70\x72\x6f\x78\x3a\x20\x70\x5f\x6e\x6f\x20\x69\x73\x20\x3c\x20\x30", 34));
        (java::fr_assign(no, 0));
    } else     if ((java::fr_cmp(p_no, arr.length) >= 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x69\x6d\x70\x6c\x65\x78\x2e\x63\x6f\x72\x6e\x65\x72\x5f\x61\x70\x70\x72\x6f\x78\x3a\x20\x70\x5f\x6e\x6f\x20\x6d\x75\x73\x74\x20\x62\x65\x20\x6c\x65\x73\x73\x20\x74\x68\x61\x6e\x20\x61\x72\x72\x2e\x6c\x65\x6e\x67\x74\x68\x20\x2d\x20\x31", 60));
        (java::fr_assign(no, (arr.length - 1)));
    } else {
        (java::fr_assign(no, p_no));
    }
    if (java::fr_eq(this->precalculated_float_corners, nullptr)) {
        (java::fr_assign(this->precalculated_float_corners, java::Array<geometry::planar::FloatPoint*>(arr.length)));
    }
    if (java::fr_eq(this->precalculated_float_corners[no], nullptr)) {
        geometry::planar::Line* prev = nullptr;
        if (java::fr_eq(no, 0)) {
            (java::fr_assign(prev, this->arr[(arr.length - 1)]));
        } else {
            (java::fr_assign(prev, this->arr[(no - 1)]));
        }
        (java::fr_assign(this->precalculated_float_corners[no], this->arr[no]->intersection_approx(java::narrow<geometry::planar::Line*>(prev))));
    }
    return java::narrow<geometry::planar::FloatPoint*>(this->precalculated_float_corners[no]);
}

java::Array<geometry::planar::FloatPoint*> Simplex::corner_approx_arr() {
    if (java::fr_eq(this->precalculated_float_corners, nullptr)) {
        (java::fr_assign(this->precalculated_float_corners, java::Array<geometry::planar::FloatPoint*>(arr.length)));
    }
    for (int32_t i = 0; (java::fr_cmp(i, precalculated_float_corners.length) < 0); ++i) {
        if (java::fr_eq(this->precalculated_float_corners[i], nullptr)) {
            geometry::planar::Line* prev = nullptr;
            if (java::fr_eq(i, 0)) {
                (java::fr_assign(prev, this->arr[(arr.length - 1)]));
            } else {
                (java::fr_assign(prev, this->arr[(i - 1)]));
            }
            (java::fr_assign(this->precalculated_float_corners[i], this->arr[i]->intersection_approx(java::narrow<geometry::planar::Line*>(prev))));
        }
    }
    return this->precalculated_float_corners;
}

geometry::planar::Line* Simplex::border_line(int32_t p_no) {
    if ((java::fr_cmp(arr.length, 0) <= 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x69\x6d\x70\x6c\x65\x78\x2e\x65\x64\x67\x65\x5f\x6c\x69\x6e\x65\x20\x3a\x20\x73\x69\x6d\x70\x6c\x65\x78\x20\x69\x73\x20\x65\x6d\x70\x74\x79", 36));
        return nullptr;
    }
    int32_t no;
    if ((java::fr_cmp(p_no, 0) < 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x69\x6d\x70\x6c\x65\x78\x2e\x65\x64\x67\x65\x5f\x6c\x69\x6e\x65\x20\x3a\x20\x70\x5f\x6e\x6f\x20\x69\x73\x20\x3c\x20\x30", 31));
        (java::fr_assign(no, 0));
    } else     if ((java::fr_cmp(p_no, arr.length) >= 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x69\x6d\x70\x6c\x65\x78\x2e\x65\x64\x67\x65\x5f\x6c\x69\x6e\x65\x3a\x20\x70\x5f\x6e\x6f\x20\x6d\x75\x73\x74\x20\x62\x65\x20\x6c\x65\x73\x73\x20\x74\x68\x61\x6e\x20\x61\x72\x72\x2e\x6c\x65\x6e\x67\x74\x68\x20\x2d\x20\x31", 56));
        (java::fr_assign(no, (arr.length - 1)));
    } else {
        (java::fr_assign(no, p_no));
    }
    return java::narrow<geometry::planar::Line*>(this->arr[no]);
}

int32_t Simplex::dimension() {
    if (java::fr_eq(arr.length, 0)) {
        return java::fr_num(-1);
    }
    if ((java::fr_cmp(arr.length, 4) > 0)) {
        return java::fr_num(2);
    }
    if (java::fr_eq(arr.length, 1)) {
        return java::fr_num(2);
    }
    if (java::fr_eq(arr.length, 2)) {
        if (this->arr[0]->overlaps(java::narrow<geometry::planar::Line*>(this->arr[1]))) {
            return java::fr_num(1);
        }
        return java::fr_num(2);
    }
    if (java::fr_eq(arr.length, 3)) {
        if (((this->arr[0]->overlaps(java::narrow<geometry::planar::Line*>(this->arr[1])) || this->arr[0]->overlaps(java::narrow<geometry::planar::Line*>(this->arr[2]))) || this->arr[1]->overlaps(java::narrow<geometry::planar::Line*>(this->arr[2])))) {
            return java::fr_num(1);
        }
        geometry::planar::Point* intersection = java::narrow<geometry::planar::Point*>(this->arr[1]->intersection(java::narrow<geometry::planar::Line*>(this->arr[2])));
        geometry::planar::Side* side_of_line0 = java::narrow<geometry::planar::Side*>(this->arr[0]->side_of(intersection));
        if (java::fr_eq(side_of_line0, geometry::planar::Side::ON_THE_RIGHT)) {
            return java::fr_num(2);
        }
        if (java::fr_eq(side_of_line0, geometry::planar::Side::ON_THE_LEFT)) {
            java::lang::System::out.println(QString::fromUtf8("\x65\x6d\x70\x74\x79\x20\x53\x69\x6d\x70\x6c\x65\x78\x20\x6e\x6f\x74\x20\x6e\x6f\x72\x6d\x61\x6c\x69\x7a\x65\x64", 28));
            return java::fr_num(-1);
        }
        return java::fr_num(0);
    }
    bool collinear_0_2 = java::fr_num(this->arr[0]->overlaps(java::narrow<geometry::planar::Line*>(this->arr[2])));
    bool collinear_1_3 = java::fr_num(this->arr[1]->overlaps(java::narrow<geometry::planar::Line*>(this->arr[3])));
    if ((collinear_0_2 && collinear_1_3)) {
        return java::fr_num(0);
    }
    if ((collinear_0_2 || collinear_1_3)) {
        return java::fr_num(1);
    }
    return java::fr_num(2);
}

double Simplex::max_width() {
    if (!this->is_bounded()) {
        return java::fr_num(java::lang::Integer::MAX_VALUE);
    }
    double max_distance = java::fr_num(java::lang::Integer::MIN_VALUE);
    double max_distance_2 = java::fr_num(java::lang::Integer::MIN_VALUE);
    geometry::planar::FloatPoint* gravity_point = java::narrow<geometry::planar::FloatPoint*>(this->centre_of_gravity());
    for (int32_t i = 0; (java::fr_cmp(i, this->border_line_count()) < 0); ++i) {
        double curr_distance = java::fr_num(java::lang::Math::abs(this->arr[i]->signed_distance(java::narrow<geometry::planar::FloatPoint*>(gravity_point))));
        if ((java::fr_cmp(curr_distance, max_distance) > 0)) {
            (java::fr_assign(max_distance_2, max_distance));
            (java::fr_assign(max_distance, curr_distance));
        } else         if ((java::fr_cmp(curr_distance, max_distance_2) > 0)) {
            (java::fr_assign(max_distance_2, curr_distance));
        }
    }
    return java::fr_num((max_distance + max_distance_2));
}

double Simplex::min_width() {
    if (!this->is_bounded()) {
        return java::fr_num(java::lang::Integer::MAX_VALUE);
    }
    double min_distance = java::fr_num(java::lang::Integer::MAX_VALUE);
    double min_distance_2 = java::fr_num(java::lang::Integer::MAX_VALUE);
    geometry::planar::FloatPoint* gravity_point = java::narrow<geometry::planar::FloatPoint*>(this->centre_of_gravity());
    for (int32_t i = 0; (java::fr_cmp(i, this->border_line_count()) < 0); ++i) {
        double curr_distance = java::fr_num(java::lang::Math::abs(this->arr[i]->signed_distance(java::narrow<geometry::planar::FloatPoint*>(gravity_point))));
        if ((java::fr_cmp(curr_distance, min_distance) < 0)) {
            (java::fr_assign(min_distance_2, min_distance));
            (java::fr_assign(min_distance, curr_distance));
        } else         if ((java::fr_cmp(curr_distance, min_distance_2) < 0)) {
            (java::fr_assign(min_distance_2, curr_distance));
        }
    }
    return java::fr_num((min_distance + min_distance_2));
}

bool Simplex::is_IntBox() {
    for (int32_t i = 0; (java::fr_cmp(i, arr.length) < 0); ++i) {
        geometry::planar::Line* curr_line = java::narrow<geometry::planar::Line*>(this->arr[i]);
        if (!((java::narrow<geometry::planar::IntPoint*>(curr_line->a) != nullptr) && (java::narrow<geometry::planar::IntPoint*>(curr_line->b) != nullptr))) {
            return java::fr_num(false);
        }
        if (!curr_line->is_orthogonal()) {
            return java::fr_num(false);
        }
        if (!this->corner_is_bounded(java::fr_num(i))) {
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}

bool Simplex::is_IntOctagon() {
    for (int32_t i = 0; (java::fr_cmp(i, arr.length) < 0); ++i) {
        geometry::planar::Line* curr_line = java::narrow<geometry::planar::Line*>(this->arr[i]);
        if (!((java::narrow<geometry::planar::IntPoint*>(curr_line->a) != nullptr) && (java::narrow<geometry::planar::IntPoint*>(curr_line->b) != nullptr))) {
            return java::fr_num(false);
        }
        if (!curr_line->is_multiple_of_45_degree()) {
            return java::fr_num(false);
        }
        if (!this->corner_is_bounded(java::fr_num(i))) {
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}

geometry::planar::IntOctagon* Simplex::to_IntOctagon() {
    if (!this->is_IntOctagon()) {
        return nullptr;
    }
    if (this->is_empty()) {
        return java::narrow<geometry::planar::IntOctagon*>(geometry::planar::IntOctagon::EMPTY);
    }
    int32_t rx = java::fr_num(geometry::planar::Limits::CRIT_INT);
    int32_t uy = java::fr_num(geometry::planar::Limits::CRIT_INT);
    int32_t lrx = java::fr_num(geometry::planar::Limits::CRIT_INT);
    int32_t urx = java::fr_num(geometry::planar::Limits::CRIT_INT);
    int32_t lx = java::fr_num(-geometry::planar::Limits::CRIT_INT);
    int32_t ly = java::fr_num(-geometry::planar::Limits::CRIT_INT);
    int32_t llx = java::fr_num(-geometry::planar::Limits::CRIT_INT);
    int32_t ulx = java::fr_num(-geometry::planar::Limits::CRIT_INT);
    for (int32_t i = 0; (java::fr_cmp(i, arr.length) < 0); ++i) {
        geometry::planar::Line* curr_line = java::narrow<geometry::planar::Line*>(this->arr[i]);
        geometry::planar::IntPoint* a = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(curr_line->a));
        geometry::planar::IntPoint* b = java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(curr_line->b));
        if (java::fr_eq(a->y, b->y)) {
            if ((java::fr_cmp(b->x, a->x) >= 0)) {
                (java::fr_assign(ly, a->y));
            }
            if ((java::fr_cmp(b->x, a->x) <= 0)) {
                (java::fr_assign(uy, a->y));
            }
        }
        if (java::fr_eq(a->x, b->x)) {
            if ((java::fr_cmp(b->y, a->y) >= 0)) {
                (java::fr_assign(rx, a->x));
            }
            if ((java::fr_cmp(b->y, a->y) <= 0)) {
                (java::fr_assign(lx, a->x));
            }
        }
        if ((java::fr_cmp(a->y, b->y) < 0)) {
            if ((java::fr_cmp(a->x, b->x) < 0)) {
                (java::fr_assign(lrx, (a->x - a->y)));
            } else             if ((java::fr_cmp(a->x, b->x) > 0)) {
                (java::fr_assign(urx, (a->x + a->y)));
            }
        } else         if ((java::fr_cmp(a->y, b->y) > 0)) {
            if ((java::fr_cmp(a->x, b->x) < 0)) {
                (java::fr_assign(llx, (a->x + a->y)));
            } else             if ((java::fr_cmp(a->x, b->x) > 0)) {
                (java::fr_assign(ulx, (a->x - a->y)));
            }
        }
    }
    geometry::planar::IntOctagon result(lx, ly, rx, uy, ulx, lrx, llx, urx);
    return result.normalize();
}

geometry::planar::PolylineShape* Simplex::translate_by(geometry::planar::Vector* p_vector) {
    if (p_vector->equals(geometry::planar::Vector::ZERO)) {
        return java::narrow<geometry::planar::PolylineShape*>(this);
    }
    java::Array<geometry::planar::Line*> new_arr = java::Array<geometry::planar::Line*>(arr.length);
    for (int32_t i = 0; (java::fr_cmp(i, arr.length) < 0); ++i) {
        (java::fr_assign(new_arr[i], this->arr[i]->translate_by(java::narrow<geometry::planar::Vector*>(p_vector))));
    }
    return java::narrow<geometry::planar::PolylineShape*>(new geometry::planar::Simplex(new_arr));
}

geometry::planar::IntBox* Simplex::bounding_box() {
    if (java::fr_eq(arr.length, 0)) {
        return java::narrow<geometry::planar::IntBox*>(geometry::planar::IntBox::EMPTY);
    }
    if (java::fr_eq(this->precalculated_bounding_box, nullptr)) {
        double llx = java::fr_num(java::lang::Integer::MAX_VALUE);
        double lly = java::fr_num(java::lang::Integer::MAX_VALUE);
        double urx = java::fr_num(java::lang::Integer::MIN_VALUE);
        double ury = java::fr_num(java::lang::Integer::MIN_VALUE);
        for (int32_t i = 0; (java::fr_cmp(i, arr.length) < 0); ++i) {
            geometry::planar::FloatPoint* curr = java::narrow<geometry::planar::FloatPoint*>(this->corner_approx(java::fr_num(i)));
            (java::fr_assign(llx, java::lang::Math::min(llx, curr->x)));
            (java::fr_assign(lly, java::lang::Math::min(lly, curr->y)));
            (java::fr_assign(urx, java::lang::Math::max(urx, curr->x)));
            (java::fr_assign(ury, java::lang::Math::max(ury, curr->y)));
        }
        geometry::planar::IntPoint* lower_left = java::narrow<geometry::planar::IntPoint*>(new geometry::planar::IntPoint(static_cast<int32_t>(java::lang::Math::floor(llx)), static_cast<int32_t>(java::lang::Math::floor(lly))));
        geometry::planar::IntPoint* upper_right = java::narrow<geometry::planar::IntPoint*>(new geometry::planar::IntPoint(static_cast<int32_t>(java::lang::Math::ceil(urx)), static_cast<int32_t>(java::lang::Math::ceil(ury))));
        (java::fr_assign(this->precalculated_bounding_box, new geometry::planar::IntBox(lower_left, upper_right)));
    }
    return java::narrow<geometry::planar::IntBox*>(this->precalculated_bounding_box);
}

geometry::planar::IntOctagon* Simplex::bounding_octagon() {
    if (java::fr_eq(this->precalculated_bounding_octagon, nullptr)) {
        double lx = java::fr_num(java::lang::Integer::MAX_VALUE);
        double ly = java::fr_num(java::lang::Integer::MAX_VALUE);
        double rx = java::fr_num(java::lang::Integer::MIN_VALUE);
        double uy = java::fr_num(java::lang::Integer::MIN_VALUE);
        double ulx = java::fr_num(java::lang::Integer::MAX_VALUE);
        double lrx = java::fr_num(java::lang::Integer::MIN_VALUE);
        double llx = java::fr_num(java::lang::Integer::MAX_VALUE);
        double urx = java::fr_num(java::lang::Integer::MIN_VALUE);
        for (int32_t i = 0; (java::fr_cmp(i, arr.length) < 0); ++i) {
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
        if (((((java::fr_cmp(java::lang::Math::min(lx, ly), -geometry::planar::Limits::CRIT_INT) < 0) || (java::fr_cmp(java::lang::Math::max(rx, uy), geometry::planar::Limits::CRIT_INT) > 0)) || (java::fr_cmp(java::lang::Math::min(ulx, llx), -geometry::planar::Limits::CRIT_INT) < 0)) || (java::fr_cmp(java::lang::Math::max(lrx, urx), geometry::planar::Limits::CRIT_INT) > 0))) {
            return nullptr;
        }
        (java::fr_assign(this->precalculated_bounding_octagon, new geometry::planar::IntOctagon(static_cast<int32_t>(java::lang::Math::floor(lx)), static_cast<int32_t>(java::lang::Math::floor(ly)), static_cast<int32_t>(java::lang::Math::ceil(rx)), static_cast<int32_t>(java::lang::Math::ceil(uy)), static_cast<int32_t>(java::lang::Math::floor(ulx)), static_cast<int32_t>(java::lang::Math::ceil(lrx)), static_cast<int32_t>(java::lang::Math::floor(llx)), static_cast<int32_t>(java::lang::Math::ceil(urx)))));
    }
    return java::narrow<geometry::planar::IntOctagon*>(this->precalculated_bounding_octagon);
}

geometry::planar::TileShape* Simplex::bounding_tile() {
    return java::narrow<geometry::planar::TileShape*>(this);
}

geometry::planar::RegularTileShape* Simplex::bounding_shape(geometry::planar::ShapeBoundingDirections* p_dirs) {
    return java::narrow<geometry::planar::RegularTileShape*>(p_dirs->bounds(this));
}

geometry::planar::ConvexShape* Simplex::offset(double p_width) {
    if (java::fr_eq(p_width, 0)) {
        return java::narrow<geometry::planar::ConvexShape*>(this);
    }
    java::Array<geometry::planar::Line*> new_arr = java::Array<geometry::planar::Line*>(arr.length);
    for (int32_t i = 0; (java::fr_cmp(i, arr.length) < 0); ++i) {
        (java::fr_assign(new_arr[i], this->arr[i]->translate(java::fr_num(-p_width))));
    }
    geometry::planar::Simplex* offset_simplex = java::narrow<geometry::planar::Simplex*>(new geometry::planar::Simplex(new_arr));
    if ((java::fr_cmp(p_width, 0) < 0)) {
        geometry::planar::Simplex* reduced = offset_simplex->remove_redundant_lines();
        if (reduced != offset_simplex) {
            drop_unshared_lines(offset_simplex, reduced);
            delete offset_simplex;
        }
        (java::fr_assign(offset_simplex, reduced));
    }
    return java::narrow<geometry::planar::ConvexShape*>(offset_simplex);
}

geometry::planar::Shape* Simplex::enlarge(double p_offset) {
    if (java::fr_eq(p_offset, 0)) {
        return java::narrow<geometry::planar::Shape*>(this);
    }
    geometry::planar::Simplex* offset_simplex = java::narrow<geometry::planar::Simplex*>(this->offset(java::fr_num(p_offset)));
    geometry::planar::IntOctagon* bounding_oct = java::narrow<geometry::planar::IntOctagon*>(this->bounding_octagon());
    if (java::fr_eq(bounding_oct, nullptr)) {
        return java::narrow<geometry::planar::Shape*>(geometry::planar::Simplex::EMPTY);
    }
    geometry::planar::IntOctagon* offset_oct = java::narrow<geometry::planar::IntOctagon*>(bounding_oct->offset(java::fr_num(p_offset)));
    geometry::planar::TileShape* result = offset_simplex->intersection(offset_oct->to_Simplex());
    geometry::planar::Simplex* result_simplex = java::narrow<geometry::planar::Simplex*>(result);
    if (offset_simplex != this && offset_simplex != result && offset_simplex != geometry::planar::Simplex::EMPTY) {
        drop_unshared_lines(offset_simplex, result_simplex);
        delete offset_simplex;
    }
    if (offset_oct != bounding_oct && offset_oct != geometry::planar::IntOctagon::EMPTY) {
        geometry::planar::Simplex* oct_simplex = offset_oct->precalculated_to_simplex;
        if (oct_simplex != nullptr && oct_simplex != geometry::planar::Simplex::EMPTY) {
            offset_oct->precalculated_to_simplex = nullptr;
            drop_unshared_lines(oct_simplex, result_simplex);
            delete oct_simplex;
        }
        delete offset_oct;
    }
    return java::narrow<geometry::planar::Shape*>(result);
}

int32_t Simplex::index_of_right_most_corner(geometry::planar::Point* p_from_point) {
    geometry::planar::Point* pole = java::narrow<geometry::planar::Point*>(p_from_point);
    geometry::planar::Point* right_most_corner = java::narrow<geometry::planar::Point*>(this->corner(java::fr_num(0)));
    int32_t result = java::fr_num(0);
    for (int32_t i = 1; (java::fr_cmp(i, arr.length) < 0); ++i) {
        geometry::planar::Point* curr_corner = java::narrow<geometry::planar::Point*>(this->corner(java::fr_num(i)));
        if (java::fr_eq(curr_corner->side_of(java::narrow<geometry::planar::Point*>(pole), java::narrow<geometry::planar::Point*>(right_most_corner)), geometry::planar::Side::ON_THE_RIGHT)) {
            (java::fr_assign(right_most_corner, curr_corner));
            (java::fr_assign(result, i));
        }
    }
    return java::fr_num(result);
}

geometry::planar::TileShape* Simplex::intersection(geometry::planar::IntBox* p_box) {
    return java::narrow<geometry::planar::TileShape*>(this->intersection(p_box->to_Simplex()));
}

geometry::planar::TileShape* Simplex::intersection(geometry::planar::Simplex* p_other) {
    if ((this->is_empty() || p_other->is_empty())) {
        return java::narrow<geometry::planar::TileShape*>(this->EMPTY);
    }
    java::Array<geometry::planar::Line*> new_arr = java::Array<geometry::planar::Line*>((arr.length + p_other->arr.length));
    java::arraycopy(this->arr, 0, new_arr, 0, arr.length);
    java::arraycopy(p_other->arr, 0, new_arr, arr.length, p_other->arr.length);
    java::util::Arrays::sort(new_arr);
    geometry::planar::Simplex* result = java::narrow<geometry::planar::Simplex*>(new geometry::planar::Simplex(new_arr));
    geometry::planar::Simplex* reduced = result->remove_redundant_lines();
    if (reduced != result)
        delete result;
    return java::narrow<geometry::planar::TileShape*>(reduced);
}

geometry::planar::TileShape* Simplex::intersection(geometry::planar::TileShape* p_other) {
    geometry::planar::TileShape* result = java::narrow<geometry::planar::TileShape*>(p_other->intersection(this));
    return java::narrow<geometry::planar::TileShape*>(result);
}

bool Simplex::intersects(geometry::planar::Shape* p_other) {
    return java::fr_num(p_other->intersects(this));
}

bool Simplex::intersects(geometry::planar::Simplex* p_other) {
    geometry::planar::TileShape* is = this->intersection(p_other);
    bool result = !is->is_empty();
    if (is != this && is != p_other && is != geometry::planar::Simplex::EMPTY)
        delete is;
    return result;
}

int32_t Simplex::border_line_index(geometry::planar::Line* p_line) {
    for (int32_t i = 0; (java::fr_cmp(i, arr.length) < 0); ++i) {
        if (p_line->equals(this->arr[i])) {
            return java::fr_num(i);
        }
    }
    return java::fr_num(-1);
}

geometry::planar::Simplex* Simplex::remove_border_line(int32_t p_no) {
    if (((java::fr_cmp(p_no, 0) < 0) || (java::fr_cmp(p_no, arr.length) >= 0))) {
        return java::narrow<geometry::planar::Simplex*>(this);
    }
    java::Array<geometry::planar::Line*> new_arr = java::Array<geometry::planar::Line*>((this->arr.length - 1));
    java::arraycopy(this->arr, 0, new_arr, 0, p_no);
    java::arraycopy(this->arr, (p_no + 1), new_arr, p_no, (new_arr.length - p_no));
    return java::narrow<geometry::planar::Simplex*>(new geometry::planar::Simplex(new_arr));
}

Simplex::~Simplex()
{
    for (int32_t i = 0; i < precalculated_float_corners.length; ++i)
        delete precalculated_float_corners[i];
    for (int32_t i = 0; i < precalculated_corners.length; ++i)
        delete precalculated_corners[i];
    precalculated_float_corners = nullptr;
    precalculated_corners = nullptr;
}

void Simplex::delete_precalculated() {
    for (int32_t i = 0; i < precalculated_corners.length; ++i)
        delete precalculated_corners[i];
    for (int32_t i = 0; i < precalculated_float_corners.length; ++i)
        delete precalculated_float_corners[i];
    if (precalculated_bounding_box != nullptr && precalculated_bounding_box != geometry::planar::IntBox::EMPTY) {
        delete precalculated_bounding_box->ll;
        delete precalculated_bounding_box->ur;
        delete precalculated_bounding_box;
    }
    if (precalculated_bounding_octagon != geometry::planar::IntOctagon::EMPTY)
        delete precalculated_bounding_octagon;
    precalculated_corners = nullptr;
    precalculated_float_corners = nullptr;
    precalculated_bounding_box = nullptr;
    precalculated_bounding_octagon = nullptr;
}

geometry::planar::Simplex* Simplex::to_Simplex() {
    return java::narrow<geometry::planar::Simplex*>(this);
}

geometry::planar::TileShape* Simplex::intersection(geometry::planar::IntOctagon* p_other) {
    return java::narrow<geometry::planar::TileShape*>(this->intersection(p_other->to_Simplex()));
}

java::Array<geometry::planar::TileShape*> Simplex::cutout(geometry::planar::TileShape* p_shape) {
    return p_shape->cutout_from(this);
}

java::Array<geometry::planar::TileShape*> Simplex::cutout_from(geometry::planar::Simplex* p_outer_simplex) {
    if ((java::fr_cmp(this->dimension(), 2) < 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x69\x6d\x70\x6c\x65\x78\x2e\x63\x75\x74\x6f\x75\x74\x5f\x66\x72\x6f\x6d\x20\x6f\x6e\x6c\x79\x20\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x64\x20\x66\x6f\x72\x20\x32\x2d\x64\x69\x6d\x20\x73\x69\x6d\x70\x6c\x65\x78", 54));
        return {};
    }
    geometry::planar::Simplex* inner_simplex = java::narrow<geometry::planar::Simplex*>(this->intersection(p_outer_simplex));
    if ((java::fr_cmp(inner_simplex->dimension(), 2) < 0)) {
        java::Array<geometry::planar::Simplex*> result = java::Array<geometry::planar::Simplex*>(1);
        (java::fr_assign(result[0], p_outer_simplex));
        return result;
    }
    int32_t inner_corner_count = java::fr_num(inner_simplex->arr.length);
    java::Array<java::Array<geometry::planar::Line*>> division_line_arr = java::Array<java::Array<geometry::planar::Line*>>(inner_corner_count);
    for (int32_t inner_corner_no = 0; (java::fr_cmp(inner_corner_no, inner_corner_count) < 0); ++inner_corner_no) {
        (java::fr_assign(division_line_arr[inner_corner_no], inner_simplex->calc_division_lines(java::fr_num(inner_corner_no), java::narrow<geometry::planar::Simplex*>(p_outer_simplex))));
        if (java::fr_eq(division_line_arr[inner_corner_no], nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x53\x69\x6d\x70\x6c\x65\x78\x2e\x63\x75\x74\x6f\x75\x74\x5f\x66\x72\x6f\x6d\x3a\x20\x64\x69\x76\x69\x73\x69\x6f\x6e\x20\x6c\x69\x6e\x65\x20\x69\x73\x20\x6e\x75\x6c\x6c", 42));
            java::Array<geometry::planar::Simplex*> result = java::Array<geometry::planar::Simplex*>(1);
            (java::fr_assign(result[0], p_outer_simplex));
            return result;
        }
    }
    bool check_cross_first_line = java::fr_num(false);
    geometry::planar::Line* prev_division_line = nullptr;
    geometry::planar::Line* first_division_line = java::narrow<geometry::planar::Line*>(division_line_arr[0][0]);
    geometry::planar::IntDirection* first_direction = java::narrow<geometry::planar::IntDirection*>(java::narrow<geometry::planar::IntDirection*>(first_division_line->direction()));
    java::util::Collection<geometry::planar::Simplex*>* result_list = java::narrow<java::util::Collection<geometry::planar::Simplex*>*>(new java::util::LinkedList<geometry::planar::Simplex*>());
    for (int32_t inner_corner_no = 0; (java::fr_cmp(inner_corner_no, inner_corner_count) < 0); ++inner_corner_no) {
        geometry::planar::Line* next_division_line = nullptr;
        if (java::fr_eq(inner_corner_no, (inner_simplex->arr.length - 1)))         (java::fr_assign(next_division_line, division_line_arr[0][0])); else         (java::fr_assign(next_division_line, division_line_arr[(inner_corner_no + 1)][0]));
        java::Array<geometry::planar::Line*> curr_division_lines = division_line_arr[inner_corner_no];
        if (java::fr_eq(curr_division_lines.length, 2)) {
            geometry::planar::IntDirection* curr_dir = java::narrow<geometry::planar::IntDirection*>(java::narrow<geometry::planar::IntDirection*>(curr_division_lines[0]->direction()));
            bool merge_prev_division_line = java::fr_num(false);
            bool merge_first_division_line = java::fr_num(false);
            if ((!java::fr_eq(prev_division_line, nullptr))) {
                geometry::planar::IntDirection* prev_dir = java::narrow<geometry::planar::IntDirection*>(java::narrow<geometry::planar::IntDirection*>(prev_division_line->direction()));
                if ((java::fr_cmp(curr_dir->determinant(java::narrow<geometry::planar::IntDirection*>(prev_dir)), 0) > 0)) {
                    (java::fr_assign(merge_prev_division_line, true));
                }
            }
            if (!check_cross_first_line) {
                (java::fr_assign(check_cross_first_line, ((java::fr_cmp(inner_corner_no, 0) > 0) && (java::fr_cmp(curr_dir->determinant(java::narrow<geometry::planar::IntDirection*>(first_direction)), 0) > 0))));
            }
            if (check_cross_first_line) {
                geometry::planar::IntDirection* curr_dir2 = java::narrow<geometry::planar::IntDirection*>(java::narrow<geometry::planar::IntDirection*>(curr_division_lines[1]->direction()));
                if ((java::fr_cmp(curr_dir2->determinant(java::narrow<geometry::planar::IntDirection*>(first_direction)), 0) < 0)) {
                    (java::fr_assign(merge_first_division_line, true));
                }
            }
            int32_t piece_line_count = java::fr_num(2);
            if (merge_prev_division_line)             ++piece_line_count;
            if (merge_first_division_line)             ++piece_line_count;
            java::Array<geometry::planar::Line*> piece_lines = java::Array<geometry::planar::Line*>(piece_line_count);
            (java::fr_assign(piece_lines[0], new geometry::planar::Line(curr_division_lines[1]->b, curr_division_lines[1]->a)));
            (java::fr_assign(piece_lines[1], curr_division_lines[0]));
            int32_t curr_line_no = java::fr_num(1);
            if (merge_prev_division_line) {
                ++curr_line_no;
                (java::fr_assign(piece_lines[curr_line_no], prev_division_line));
            }
            if (merge_first_division_line) {
                ++curr_line_no;
                (java::fr_assign(piece_lines[curr_line_no], new geometry::planar::Line(first_division_line->b, first_division_line->a)));
            }
            geometry::planar::Simplex* curr_piece = java::narrow<geometry::planar::Simplex*>(new geometry::planar::Simplex(piece_lines));
            result_list->add(curr_piece->intersection(p_outer_simplex));
        }
        bool merge_next_division_line = java::fr_num(!next_division_line->b->equals(next_division_line->a));
        geometry::planar::Line* last_curr_division_line = java::narrow<geometry::planar::Line*>(curr_division_lines[(curr_division_lines.length - 1)]);
        geometry::planar::IntDirection* last_curr_dir = java::narrow<geometry::planar::IntDirection*>(java::narrow<geometry::planar::IntDirection*>(last_curr_division_line->direction()));
        bool merge_last_curr_division_line = java::fr_num(!last_curr_division_line->b->equals(last_curr_division_line->a));
        bool merge_prev_division_line = java::fr_num(false);
        bool merge_first_division_line = java::fr_num(false);
        if ((!java::fr_eq(prev_division_line, nullptr))) {
            geometry::planar::IntDirection* prev_dir = java::narrow<geometry::planar::IntDirection*>(java::narrow<geometry::planar::IntDirection*>(prev_division_line->direction()));
            if ((java::fr_cmp(last_curr_dir->determinant(java::narrow<geometry::planar::IntDirection*>(prev_dir)), 0) > 0)) {
                (java::fr_assign(merge_prev_division_line, true));
            }
        }
        if (!check_cross_first_line) {
            (java::fr_assign(check_cross_first_line, (((java::fr_cmp(inner_corner_no, 0) > 0) && (java::fr_cmp(last_curr_dir->determinant(java::narrow<geometry::planar::IntDirection*>(first_direction)), 0) > 0)) && (java::fr_cmp(last_curr_dir->get_vector()->scalar_product(first_direction->get_vector()), 0) < 0))));
        }
        if (check_cross_first_line) {
            geometry::planar::IntDirection* next_dir = java::narrow<geometry::planar::IntDirection*>(java::narrow<geometry::planar::IntDirection*>(next_division_line->direction()));
            if ((java::fr_cmp(next_dir->determinant(java::narrow<geometry::planar::IntDirection*>(first_direction)), 0) < 0)) {
                (java::fr_assign(merge_first_division_line, true));
            }
        }
        int32_t piece_line_count = java::fr_num(1);
        if (merge_next_division_line)         ++piece_line_count;
        if (merge_last_curr_division_line)         ++piece_line_count;
        if (merge_prev_division_line)         ++piece_line_count;
        if (merge_first_division_line)         ++piece_line_count;
        java::Array<geometry::planar::Line*> piece_lines = java::Array<geometry::planar::Line*>(piece_line_count);
        geometry::planar::Line* curr_line = java::narrow<geometry::planar::Line*>(inner_simplex->arr[inner_corner_no]);
        (java::fr_assign(piece_lines[0], new geometry::planar::Line(curr_line->b, curr_line->a)));
        int32_t curr_line_no = java::fr_num(0);
        if (merge_next_division_line) {
            ++curr_line_no;
            (java::fr_assign(piece_lines[curr_line_no], new geometry::planar::Line(next_division_line->b, next_division_line->a)));
        }
        if (merge_last_curr_division_line) {
            ++curr_line_no;
            (java::fr_assign(piece_lines[curr_line_no], last_curr_division_line));
        }
        if (merge_prev_division_line) {
            ++curr_line_no;
            (java::fr_assign(piece_lines[curr_line_no], prev_division_line));
        }
        if (merge_first_division_line) {
            ++curr_line_no;
            (java::fr_assign(piece_lines[curr_line_no], new geometry::planar::Line(first_division_line->b, first_division_line->a)));
        }
        geometry::planar::Simplex* curr_piece = java::narrow<geometry::planar::Simplex*>(new geometry::planar::Simplex(piece_lines));
        result_list->add(curr_piece->intersection(p_outer_simplex));
        (java::fr_assign(next_division_line, prev_division_line));
    }
    java::Array<geometry::planar::Simplex*> result = java::Array<geometry::planar::Simplex*>(result_list->size());
    java::util::Iterator<geometry::planar::Simplex*>* it = java::narrow<java::util::Iterator<geometry::planar::Simplex*>*>(result_list->iterator());
    for (int32_t i = 0; (java::fr_cmp(i, result.length) < 0); ++i) {
        (java::fr_assign(result[i], java::narrow<geometry::planar::Simplex*>(it->next())));
    }
    return result;
}

java::Array<geometry::planar::TileShape*> Simplex::cutout_from(geometry::planar::IntOctagon* p_oct) {
    return this->cutout_from(p_oct->to_Simplex());
}

java::Array<geometry::planar::TileShape*> Simplex::cutout_from(geometry::planar::IntBox* p_box) {
    return this->cutout_from(p_box->to_Simplex());
}

geometry::planar::Simplex* Simplex::remove_redundant_lines() {
    java::Array<geometry::planar::Line*> line_arr = java::Array<geometry::planar::Line*>(arr.length);
    int32_t new_length = java::fr_num(1);
    (java::fr_assign(line_arr[0], this->arr[0]));
    geometry::planar::Line* prev = java::narrow<geometry::planar::Line*>(line_arr[0]);
    for (int32_t i = 1; (java::fr_cmp(i, arr.length) < 0); ++i) {
        if (!this->arr[i]->fast_equals(java::narrow<geometry::planar::Line*>(prev))) {
            (java::fr_assign(line_arr[new_length], this->arr[i]));
            (java::fr_assign(prev, line_arr[new_length]));
            ++new_length;
        }
    }
    java::Array<geometry::planar::Side*> intersection_sides = java::Array<geometry::planar::Side*>(new_length);
    bool try_again = java::fr_num((java::fr_cmp(new_length, 2) > 0));
    int32_t index_of_last_removed_line = java::fr_num(new_length);
    while (try_again) {
            (java::fr_assign(try_again, false));
            int32_t prev_ind = java::fr_num((new_length - 1));
            int32_t next_ind;
            geometry::planar::Line* prev_line = java::narrow<geometry::planar::Line*>(line_arr[prev_ind]);
            geometry::planar::Line* curr_line = java::narrow<geometry::planar::Line*>(line_arr[0]);
            geometry::planar::Line* next_line = nullptr;
            for (int32_t ind = 0; (java::fr_cmp(ind, new_length) < 0); ++ind) {
                if (java::fr_eq(ind, (new_length - 1))) {
                    (java::fr_assign(next_ind, 0));
                } else {
                    (java::fr_assign(next_ind, (ind + 1)));
                }
                (java::fr_assign(next_line, line_arr[next_ind]));
                bool remove_line = java::fr_num(false);
                geometry::planar::IntDirection* prev_dir = java::narrow<geometry::planar::IntDirection*>(java::narrow<geometry::planar::IntDirection*>(prev_line->direction()));
                geometry::planar::IntDirection* next_dir = java::narrow<geometry::planar::IntDirection*>(java::narrow<geometry::planar::IntDirection*>(next_line->direction()));
                double det = java::fr_num(prev_dir->determinant(java::narrow<geometry::planar::IntDirection*>(next_dir)));
                if ((!java::fr_eq(det, 0))) {
                    if (java::fr_eq(intersection_sides[ind], nullptr)) {
                        (java::fr_assign(intersection_sides[ind], curr_line->side_of_intersection(java::narrow<geometry::planar::Line*>(prev_line), java::narrow<geometry::planar::Line*>(next_line))));
                    }
                    if ((java::fr_cmp(det, 0) > 0)) {
                        (java::fr_assign(remove_line, (!java::fr_eq(intersection_sides[ind], geometry::planar::Side::ON_THE_LEFT))));
                    } else {
                        if (java::fr_eq(intersection_sides[ind], geometry::planar::Side::ON_THE_LEFT)) {
                            geometry::planar::IntDirection* curr_dir = java::narrow<geometry::planar::IntDirection*>(java::narrow<geometry::planar::IntDirection*>(curr_line->direction()));
                            if ((java::fr_cmp(prev_dir->determinant(java::narrow<geometry::planar::IntDirection*>(curr_dir)), 0) > 0)) {
                                (java::fr_assign(new_length, 0));
                                (java::fr_assign(try_again, false));
                                break;
                            }
                        }
                    }
                } else {
                    if (java::fr_eq(prev_line->side_of(next_line->a), geometry::planar::Side::ON_THE_LEFT)) {
                        (java::fr_assign(new_length, 0));
                        (java::fr_assign(try_again, false));
                        break;
                    }
                }
                if (remove_line) {
                    (java::fr_assign(try_again, true));
                    --new_length;
                    for (int32_t i = ind; (java::fr_cmp(i, new_length) < 0); ++i) {
                        (java::fr_assign(line_arr[i], line_arr[(i + 1)]));
                        (java::fr_assign(intersection_sides[i], intersection_sides[(i + 1)]));
                    }
                    if ((java::fr_cmp(new_length, 3) < 0)) {
                        (java::fr_assign(try_again, false));
                        break;
                    }
                    if (java::fr_eq(ind, 0)) {
                        (java::fr_assign(prev_ind, (new_length - 1)));
                    }
                    (java::fr_assign(intersection_sides[prev_ind], nullptr));
                    if ((java::fr_cmp(ind, new_length) >= 0)) {
                        (java::fr_assign(next_ind, 0));
                    } else {
                        (java::fr_assign(next_ind, ind));
                    }
                    (java::fr_assign(intersection_sides[next_ind], nullptr));
                    --ind;
                    (java::fr_assign(index_of_last_removed_line, ind));
                } else {
                    (java::fr_assign(prev_line, curr_line));
                    (java::fr_assign(prev_ind, ind));
                }
                (java::fr_assign(curr_line, next_line));
                if ((!try_again && (java::fr_cmp(ind, index_of_last_removed_line) >= 0))) {
                    break;
                }
            }
        }
    if (java::fr_eq(new_length, 2)) {
        if (line_arr[0]->is_parallel(java::narrow<geometry::planar::Line*>(line_arr[1]))) {
            if (line_arr[0]->direction()->equals(java::narrow<geometry::planar::Direction*>(line_arr[1]->direction()))) {
                if (java::fr_eq(line_arr[1]->side_of(line_arr[0]->a), geometry::planar::Side::ON_THE_LEFT)) {
                    (java::fr_assign(line_arr[0], line_arr[1]));
                }
                --new_length;
            } else {
                if (java::fr_eq(line_arr[1]->side_of(line_arr[0]->a), geometry::planar::Side::ON_THE_LEFT)) {
                    (java::fr_assign(new_length, 0));
                }
            }
        }
    }
    if (java::fr_eq(new_length, arr.length)) {
        return java::narrow<geometry::planar::Simplex*>(this);
    }
    if (java::fr_eq(new_length, 0)) {
        return java::narrow<geometry::planar::Simplex*>(geometry::planar::Simplex::EMPTY);
    }
    java::Array<geometry::planar::Line*> result = java::Array<geometry::planar::Line*>(new_length);
    java::arraycopy(line_arr, 0, result, 0, new_length);
    return java::narrow<geometry::planar::Simplex*>(new geometry::planar::Simplex(result));
}

bool Simplex::intersects(geometry::planar::IntBox* p_box) {
    return java::fr_num(this->intersects(p_box->to_Simplex()));
}

bool Simplex::intersects(geometry::planar::IntOctagon* p_octagon) {
    return java::fr_num(this->intersects(p_octagon->to_Simplex()));
}

bool Simplex::intersects(geometry::planar::Circle* p_circle) {
    return java::fr_num(p_circle->intersects(this));
}

java::Array<geometry::planar::Line*> Simplex::calc_division_lines(int32_t p_inner_corner_no, geometry::planar::Simplex* p_outer_simplex) {
    geometry::planar::Line* curr_inner_line = java::narrow<geometry::planar::Line*>(this->arr[p_inner_corner_no]);
    geometry::planar::Line* prev_inner_line = nullptr;
    if ((!java::fr_eq(p_inner_corner_no, 0)))     (java::fr_assign(prev_inner_line, this->arr[(p_inner_corner_no - 1)])); else     (java::fr_assign(prev_inner_line, this->arr[(arr.length - 1)]));
    geometry::planar::FloatPoint* intersection = java::narrow<geometry::planar::FloatPoint*>(curr_inner_line->intersection_approx(java::narrow<geometry::planar::Line*>(prev_inner_line)));
    if ((java::fr_cmp(intersection->x, java::lang::Integer::MAX_VALUE) >= 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x69\x6d\x70\x6c\x65\x78\x2e\x63\x61\x6c\x63\x5f\x64\x69\x76\x69\x73\x69\x6f\x6e\x5f\x6c\x69\x6e\x65\x73\x3a\x20\x69\x6e\x74\x65\x72\x73\x65\x63\x74\x69\x6f\x6e\x20\x65\x78\x70\x65\x78\x74\x65\x64", 50));
        return {};
    }
    geometry::planar::IntPoint* inner_corner = java::narrow<geometry::planar::IntPoint*>(intersection->round());
    double c_tolerance = java::fr_num(0.0001);
    bool is_exact = java::fr_num(((java::fr_cmp(java::lang::Math::abs((inner_corner->x - intersection->x)), c_tolerance) < 0) && (java::fr_cmp(java::lang::Math::abs((inner_corner->y - intersection->y)), c_tolerance) < 0)));
    if (!is_exact) {
        java::Array<geometry::planar::Line*> result = java::Array<geometry::planar::Line*>(1);
        (java::fr_assign(result[0], prev_inner_line));
        return result;
    }
    geometry::planar::IntDirection* first_projection_dir = java::narrow<geometry::planar::IntDirection*>(geometry::planar::Direction::NULL_);
    geometry::planar::IntDirection* second_projection_dir = java::narrow<geometry::planar::IntDirection*>(geometry::planar::Direction::NULL_);
    geometry::planar::IntDirection* prev_inner_dir = java::narrow<geometry::planar::IntDirection*>(java::narrow<geometry::planar::IntDirection*>(prev_inner_line->direction()->opposite()));
    geometry::planar::IntDirection* next_inner_dir = java::narrow<geometry::planar::IntDirection*>(java::narrow<geometry::planar::IntDirection*>(curr_inner_line->direction()));
    int32_t outer_line_no = java::fr_num(0);
    double min_distance = java::fr_num(java::lang::Integer::MAX_VALUE);
    for (int32_t ind = 0; (java::fr_cmp(ind, p_outer_simplex->arr.length) < 0); ++ind) {
        geometry::planar::Line* outer_line = java::narrow<geometry::planar::Line*>(p_outer_simplex->arr[outer_line_no]);
        geometry::planar::IntDirection* curr_projection_dir = java::narrow<geometry::planar::IntDirection*>(java::narrow<geometry::planar::IntDirection*>(inner_corner->perpendicular_direction(java::narrow<geometry::planar::Line*>(outer_line))));
        if (java::fr_eq(curr_projection_dir, geometry::planar::Direction::NULL_)) {
            java::Array<geometry::planar::Line*> result = java::Array<geometry::planar::Line*>(1);
            (java::fr_assign(result[0], new geometry::planar::Line(inner_corner, inner_corner)));
            return result;
        }
        bool projection_visible = java::fr_num((java::fr_cmp(prev_inner_dir->determinant(java::narrow<geometry::planar::IntDirection*>(curr_projection_dir)), 0) >= 0));
        if (projection_visible) {
            double curr_distance = java::fr_num(java::lang::Math::abs(outer_line->signed_distance(java::narrow<geometry::planar::FloatPoint*>(inner_corner->to_float()))));
            bool second_division_necessary = java::fr_num((java::fr_cmp(curr_projection_dir->determinant(java::narrow<geometry::planar::IntDirection*>(next_inner_dir)), 0) < 0));
            geometry::planar::IntDirection* curr_second_projection_dir = java::narrow<geometry::planar::IntDirection*>(curr_projection_dir);
            if (second_division_necessary) {
                bool second_projection_visible = java::fr_num(false);
                int32_t tmp_outer_line_no = java::fr_num(outer_line_no);
                while (!second_projection_visible) {
                        if (java::fr_eq(tmp_outer_line_no, (p_outer_simplex->arr.length - 1))) {
                            (java::fr_assign(tmp_outer_line_no, 0));
                        } else {
                            ++tmp_outer_line_no;
                        }
                        (java::fr_assign(curr_second_projection_dir, java::narrow<geometry::planar::IntDirection*>(inner_corner->perpendicular_direction(java::narrow<geometry::planar::Line*>(p_outer_simplex->arr[tmp_outer_line_no])))));
                        if (java::fr_eq(curr_second_projection_dir, geometry::planar::Direction::NULL_)) {
                            java::Array<geometry::planar::Line*> result = java::Array<geometry::planar::Line*>(1);
                            (java::fr_assign(result[0], new geometry::planar::Line(inner_corner, inner_corner)));
                            return result;
                        }
                        if ((java::fr_cmp(curr_projection_dir->determinant(java::narrow<geometry::planar::IntDirection*>(curr_second_projection_dir)), 0) < 0)) {
                            (java::fr_assign(curr_distance, java::lang::Integer::MAX_VALUE));
                            break;
                        }
                        (java::fr_assign(second_projection_visible, (java::fr_cmp(curr_second_projection_dir->determinant(java::narrow<geometry::planar::IntDirection*>(next_inner_dir)), 0) >= 0)));
                    }
                (curr_distance += java::lang::Math::abs(p_outer_simplex->arr[tmp_outer_line_no]->signed_distance(java::narrow<geometry::planar::FloatPoint*>(inner_corner->to_float()))));
            }
            if ((java::fr_cmp(curr_distance, min_distance) < 0)) {
                (java::fr_assign(min_distance, curr_distance));
                (java::fr_assign(first_projection_dir, curr_projection_dir));
                (java::fr_assign(second_projection_dir, curr_second_projection_dir));
            }
        }
        if (java::fr_eq(outer_line_no, (p_outer_simplex->arr.length - 1))) {
            (java::fr_assign(outer_line_no, 0));
        } else {
            ++outer_line_no;
        }
    }
    if (java::fr_eq(min_distance, java::lang::Integer::MAX_VALUE)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x69\x6d\x70\x6c\x65\x78\x2e\x63\x61\x6c\x63\x5f\x64\x69\x76\x69\x73\x69\x6f\x6e\x5f\x6c\x69\x6e\x65\x73\x3a\x20\x64\x69\x76\x69\x73\x69\x6f\x6e\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 47));
        return {};
    }
    java::Array<geometry::planar::Line*> result;
    if (first_projection_dir->equals(java::narrow<geometry::planar::Direction*>(second_projection_dir))) {
        (java::fr_assign(result, java::Array<geometry::planar::Line*>(1)));
        (java::fr_assign(result[0], new geometry::planar::Line(inner_corner, first_projection_dir)));
    } else {
        (java::fr_assign(result, java::Array<geometry::planar::Line*>(2)));
        (java::fr_assign(result[0], new geometry::planar::Line(inner_corner, first_projection_dir)));
        (java::fr_assign(result[1], new geometry::planar::Line(inner_corner, second_projection_dir)));
    }
    return result;
}
}}
