#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/fr_package.h"

namespace geometry { namespace planar {
void IntOctagon::trace(debugMemoryLeak::Mark& mark)
{
    debugMemoryLeak_trace_ptr(mark, precalculated_to_simplex);
}
const char* IntOctagon::type_name() const { return "IntOctagon"; }
IntOctagon::~IntOctagon()
{
    geometry::planar::Simplex* simplex = this->precalculated_to_simplex;
    this->precalculated_to_simplex = nullptr;
    if (simplex == nullptr || simplex == geometry::planar::Simplex::EMPTY)
        return;
    for (int32_t i = 0; i < simplex->arr.length; ++i) {
        geometry::planar::Line* line = simplex->arr[i];
        if (line == nullptr)
            continue;
        delete line->a;
        delete line->b;
        delete line->dir;
        delete line;
    }
    simplex->delete_precalculated();
    delete simplex;
}

geometry::planar::IntOctagon* IntOctagon::EMPTY = new geometry::planar::IntOctagon(geometry::planar::Limits::CRIT_INT, geometry::planar::Limits::CRIT_INT, -geometry::planar::Limits::CRIT_INT, -geometry::planar::Limits::CRIT_INT, geometry::planar::Limits::CRIT_INT, -geometry::planar::Limits::CRIT_INT, geometry::planar::Limits::CRIT_INT, -geometry::planar::Limits::CRIT_INT);

IntOctagon::IntOctagon(int32_t p_lx, int32_t p_ly, int32_t p_rx, int32_t p_uy, int32_t p_ulx, int32_t p_lrx, int32_t p_llx, int32_t p_urx) {
    this->precalculated_to_simplex = nullptr;
    (java::fr_assign(this->lx, p_lx));
    (java::fr_assign(this->ly, p_ly));
    (java::fr_assign(this->rx, p_rx));
    (java::fr_assign(this->uy, p_uy));
    (java::fr_assign(this->ulx, p_ulx));
    (java::fr_assign(this->lrx, p_lrx));
    (java::fr_assign(this->llx, p_llx));
    (java::fr_assign(this->urx, p_urx));
}

IntOctagon::IntOctagon() {
    this->precalculated_to_simplex = nullptr;
}

bool IntOctagon::is_empty() {
    return java::fr_num(java::fr_eq(this, this->EMPTY));
}

bool IntOctagon::is_IntOctagon() {
    return java::fr_num(true);
}

bool IntOctagon::is_bounded() {
    return java::fr_num(true);
}

bool IntOctagon::corner_is_bounded(int32_t p_no) {
    return java::fr_num(true);
}

geometry::planar::IntBox* IntOctagon::bounding_box() {
    return java::narrow<geometry::planar::IntBox*>(new geometry::planar::IntBox(this->lx, this->ly, this->rx, this->uy));
}

geometry::planar::IntOctagon* IntOctagon::bounding_octagon() {
    return java::narrow<geometry::planar::IntOctagon*>(this);
}

geometry::planar::TileShape* IntOctagon::bounding_tile() {
    return java::narrow<geometry::planar::TileShape*>(this);
}

int32_t IntOctagon::dimension() {
    if (java::fr_eq(this, this->EMPTY)) {
        return java::fr_num(-1);
    }
    int32_t result;
    if (((((java::fr_cmp(this->rx, this->lx) > 0) && (java::fr_cmp(this->uy, this->ly) > 0)) && (java::fr_cmp(this->lrx, this->ulx) > 0)) && (java::fr_cmp(this->urx, this->llx) > 0))) {
        (java::fr_assign(result, 2));
    } else     if ((java::fr_eq(this->rx, this->lx) && java::fr_eq(this->uy, this->ly))) {
        (java::fr_assign(result, 0));
    } else {
        (java::fr_assign(result, 1));
    }
    return java::fr_num(result);
}

geometry::planar::Point* IntOctagon::corner(int32_t p_no) {
    int32_t x;
    int32_t y;
    {
      auto __fr_sw = (p_no);
      switch (__fr_sw) {
      case 0: {
    (java::fr_assign(x, (this->llx - this->ly)));
    (java::fr_assign(y, this->ly));
            }
        break;
      case 1: {
    (java::fr_assign(x, (this->lrx + this->ly)));
    (java::fr_assign(y, this->ly));
            }
        break;
      case 2: {
    (java::fr_assign(x, this->rx));
    (java::fr_assign(y, (this->rx - this->lrx)));
            }
        break;
      case 3: {
    (java::fr_assign(x, this->rx));
    (java::fr_assign(y, (this->urx - this->rx)));
            }
        break;
      case 4: {
    (java::fr_assign(x, (this->urx - this->uy)));
    (java::fr_assign(y, this->uy));
            }
        break;
      case 5: {
    (java::fr_assign(x, (this->ulx + this->uy)));
    (java::fr_assign(y, this->uy));
            }
        break;
      case 6: {
    (java::fr_assign(x, this->lx));
    (java::fr_assign(y, (this->lx - this->ulx)));
            }
        break;
      case 7: {
    (java::fr_assign(x, this->lx));
    (java::fr_assign(y, (this->llx - this->lx)));
            }
        break;
      default: {
    throw new java::lang::IllegalArgumentException(QString::fromUtf8("\x49\x6e\x74\x4f\x63\x74\x61\x67\x6f\x6e\x2e\x63\x6f\x72\x6e\x65\x72\x3a\x20\x70\x5f\x6e\x6f\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 36));
            }
        break;
      }
    }
    return java::narrow<geometry::planar::Point*>(new geometry::planar::IntPoint(x, y));
}

int32_t IntOctagon::corner_y(int32_t p_no) {
    int32_t y;
    {
      auto __fr_sw = (p_no);
      switch (__fr_sw) {
      case 0: {
    (java::fr_assign(y, this->ly));
            }
        break;
      case 1: {
    (java::fr_assign(y, this->ly));
            }
        break;
      case 2: {
    (java::fr_assign(y, (this->rx - this->lrx)));
            }
        break;
      case 3: {
    (java::fr_assign(y, (this->urx - this->rx)));
            }
        break;
      case 4: {
    (java::fr_assign(y, this->uy));
            }
        break;
      case 5: {
    (java::fr_assign(y, this->uy));
            }
        break;
      case 6: {
    (java::fr_assign(y, (this->lx - this->ulx)));
            }
        break;
      case 7: {
    (java::fr_assign(y, (this->llx - this->lx)));
            }
        break;
      default: {
    throw new java::lang::IllegalArgumentException(QString::fromUtf8("\x49\x6e\x74\x4f\x63\x74\x61\x67\x6f\x6e\x2e\x63\x6f\x72\x6e\x65\x72\x3a\x20\x70\x5f\x6e\x6f\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 36));
            }
        break;
      }
    }
    return java::fr_num(y);
}

int32_t IntOctagon::corner_x(int32_t p_no) {
    int32_t x;
    {
      auto __fr_sw = (p_no);
      switch (__fr_sw) {
      case 0: {
    (java::fr_assign(x, (this->llx - this->ly)));
            }
        break;
      case 1: {
    (java::fr_assign(x, (this->lrx + this->ly)));
            }
        break;
      case 2: {
    (java::fr_assign(x, this->rx));
            }
        break;
      case 3: {
    (java::fr_assign(x, this->rx));
            }
        break;
      case 4: {
    (java::fr_assign(x, (this->urx - this->uy)));
            }
        break;
      case 5: {
    (java::fr_assign(x, (this->ulx + this->uy)));
            }
        break;
      case 6: {
    (java::fr_assign(x, this->lx));
            }
        break;
      case 7: {
    (java::fr_assign(x, this->lx));
            }
        break;
      default: {
    throw new java::lang::IllegalArgumentException(QString::fromUtf8("\x49\x6e\x74\x4f\x63\x74\x61\x67\x6f\x6e\x2e\x63\x6f\x72\x6e\x65\x72\x3a\x20\x70\x5f\x6e\x6f\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 36));
            }
        break;
      }
    }
    return java::fr_num(x);
}

double IntOctagon::area() {
    double result = java::fr_num((static_cast<double>((this->llx - this->ly)) * static_cast<double>(((this->ly - this->llx) + this->lx))));
    (result += (static_cast<double>((this->lrx + this->ly)) * static_cast<double>(((this->rx - this->lrx) - this->ly))));
    (result += (static_cast<double>(this->rx) * static_cast<double>(((((this->urx - (2 * this->rx)) - this->ly) + this->uy) + this->lrx))));
    (result += (static_cast<double>((this->urx - this->uy)) * static_cast<double>(((this->uy - this->urx) + this->rx))));
    (result += (static_cast<double>((this->ulx + this->uy)) * static_cast<double>(((this->lx - this->ulx) - this->uy))));
    (result += (static_cast<double>(this->lx) * static_cast<double>(((((this->llx - (2 * this->lx)) - this->uy) + this->ly) + this->ulx))));
    return java::fr_num((0.5 * java::lang::Math::abs(result)));
}

int32_t IntOctagon::border_line_count() {
    return java::fr_num(8);
}

geometry::planar::Line* IntOctagon::border_line(int32_t p_no) {
    int32_t a_x;
    int32_t a_y;
    int32_t b_x;
    int32_t b_y;
    {
      auto __fr_sw = (p_no);
      switch (__fr_sw) {
      case 0: {
    (java::fr_assign(a_x, 0));
    (java::fr_assign(a_y, this->ly));
    (java::fr_assign(b_x, 1));
    (java::fr_assign(b_y, this->ly));
            }
        break;
      case 1: {
    (java::fr_assign(a_x, this->lrx));
    (java::fr_assign(a_y, 0));
    (java::fr_assign(b_x, (this->lrx + 1)));
    (java::fr_assign(b_y, 1));
            }
        break;
      case 2: {
    (java::fr_assign(a_x, this->rx));
    (java::fr_assign(a_y, 0));
    (java::fr_assign(b_x, this->rx));
    (java::fr_assign(b_y, 1));
            }
        break;
      case 3: {
    (java::fr_assign(a_x, this->urx));
    (java::fr_assign(a_y, 0));
    (java::fr_assign(b_x, (this->urx - 1)));
    (java::fr_assign(b_y, 1));
            }
        break;
      case 4: {
    (java::fr_assign(a_x, 0));
    (java::fr_assign(a_y, this->uy));
    (java::fr_assign(b_x, -1));
    (java::fr_assign(b_y, this->uy));
            }
        break;
      case 5: {
    (java::fr_assign(a_x, this->ulx));
    (java::fr_assign(a_y, 0));
    (java::fr_assign(b_x, (this->ulx - 1)));
    (java::fr_assign(b_y, -1));
            }
        break;
      case 6: {
    (java::fr_assign(a_x, this->lx));
    (java::fr_assign(a_y, 0));
    (java::fr_assign(b_x, this->lx));
    (java::fr_assign(b_y, -1));
            }
        break;
      case 7: {
    (java::fr_assign(a_x, this->llx));
    (java::fr_assign(a_y, 0));
    (java::fr_assign(b_x, (this->llx + 1)));
    (java::fr_assign(b_y, -1));
            }
        break;
      default: {
    throw new java::lang::IllegalArgumentException(QString::fromUtf8("\x49\x6e\x74\x4f\x63\x74\x61\x67\x6f\x6e\x2e\x65\x64\x67\x65\x5f\x6c\x69\x6e\x65\x3a\x20\x70\x5f\x6e\x6f\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 39));
            }
        break;
      }
    }
    return java::narrow<geometry::planar::Line*>(new geometry::planar::Line(a_x, a_y, b_x, b_y));
}

geometry::planar::PolylineShape* IntOctagon::translate_by(geometry::planar::Vector* p_rel_coor) {
    if (p_rel_coor->equals(geometry::planar::Vector::ZERO)) {
        return java::narrow<geometry::planar::PolylineShape*>(this);
    }
    geometry::planar::IntVector* rel_coor = java::narrow<geometry::planar::IntVector*>(java::narrow<geometry::planar::IntVector*>(p_rel_coor));
    return java::narrow<geometry::planar::PolylineShape*>(new geometry::planar::IntOctagon((this->lx + rel_coor->x), (this->ly + rel_coor->y), (this->rx + rel_coor->x), (this->uy + rel_coor->y), ((this->ulx + rel_coor->x) - rel_coor->y), ((this->lrx + rel_coor->x) - rel_coor->y), ((this->llx + rel_coor->x) + rel_coor->y), ((this->urx + rel_coor->x) + rel_coor->y)));
}

double IntOctagon::max_width() {
    double width_1 = java::fr_num(java::lang::Math::max((this->rx - this->lx), (this->uy - this->ly)));
    double width2 = java::fr_num(java::lang::Math::max((this->urx - this->llx), (this->lrx - this->ulx)));
    double result = java::fr_num(java::lang::Math::max(width_1, (width2 / geometry::planar::Limits::sqrt2)));
    return java::fr_num(result);
}

double IntOctagon::min_width() {
    double width_1 = java::fr_num(java::lang::Math::min((this->rx - this->lx), (this->uy - this->ly)));
    double width2 = java::fr_num(java::lang::Math::min((this->urx - this->llx), (this->lrx - this->ulx)));
    double result = java::fr_num(java::lang::Math::min(width_1, (width2 / geometry::planar::Limits::sqrt2)));
    return java::fr_num(result);
}

geometry::planar::ConvexShape* IntOctagon::offset(double p_distance) {
    int32_t width = java::fr_num(static_cast<int32_t>(java::lang::Math::round(p_distance)));
    if (java::fr_eq(width, 0)) {
        return java::narrow<geometry::planar::ConvexShape*>(this);
    }
    int32_t dia_width = java::fr_num(static_cast<int32_t>(java::lang::Math::round((geometry::planar::Limits::sqrt2 * p_distance))));
    geometry::planar::IntOctagon* result = java::narrow<geometry::planar::IntOctagon*>(new geometry::planar::IntOctagon((this->lx - width), (this->ly - width), (this->rx + width), (this->uy + width), (this->ulx - dia_width), (this->lrx + dia_width), (this->llx - dia_width), (this->urx + dia_width)));
    geometry::planar::IntOctagon* normalized = java::narrow<geometry::planar::IntOctagon*>(result->normalize());
    if (normalized != result)
        delete result;
    return java::narrow<geometry::planar::ConvexShape*>(normalized);
}

geometry::planar::Shape* IntOctagon::enlarge(double p_offset) {
    return java::narrow<geometry::planar::Shape*>(this->offset(java::fr_num(p_offset)));
}

bool IntOctagon::contains(geometry::planar::RegularTileShape* p_other) {
    return java::fr_num(p_other->is_contained_in(this));
}

geometry::planar::RegularTileShape* IntOctagon::union_(geometry::planar::RegularTileShape* p_other) {
    return java::narrow<geometry::planar::RegularTileShape*>(p_other->union_(this));
}

geometry::planar::TileShape* IntOctagon::intersection(geometry::planar::TileShape* p_other) {
    return java::narrow<geometry::planar::TileShape*>(p_other->intersection(this));
}

geometry::planar::IntOctagon* IntOctagon::normalize() {
    if (((((java::fr_cmp(this->lx, this->rx) > 0) || (java::fr_cmp(this->ly, this->uy) > 0)) || (java::fr_cmp(this->llx, this->urx) > 0)) || (java::fr_cmp(this->ulx, this->lrx) > 0))) {
        return java::narrow<geometry::planar::IntOctagon*>(this->EMPTY);
    }
    int32_t new_lx = java::fr_num(this->lx);
    int32_t new_rx = java::fr_num(this->rx);
    int32_t new_ly = java::fr_num(this->ly);
    int32_t new_uy = java::fr_num(this->uy);
    int32_t new_llx = java::fr_num(this->llx);
    int32_t new_ulx = java::fr_num(this->ulx);
    int32_t new_lrx = java::fr_num(this->lrx);
    int32_t new_urx = java::fr_num(this->urx);
    if ((java::fr_cmp(new_lx, (new_llx - new_uy)) < 0)) {
        (java::fr_assign(new_lx, (new_llx - new_uy)));
    }
    if ((java::fr_cmp(new_lx, (new_ulx + new_ly)) < 0)) {
        (java::fr_assign(new_lx, (new_ulx + new_ly)));
    }
    if ((java::fr_cmp(new_rx, (new_urx - new_ly)) > 0)) {
        (java::fr_assign(new_rx, (new_urx - new_ly)));
    }
    if ((java::fr_cmp(new_rx, (new_lrx + new_uy)) > 0)) {
        (java::fr_assign(new_rx, (new_lrx + new_uy)));
    }
    if ((java::fr_cmp(new_ly, (new_lx - new_lrx)) < 0)) {
        (java::fr_assign(new_ly, (new_lx - new_lrx)));
    }
    if ((java::fr_cmp(new_ly, (new_llx - new_rx)) < 0)) {
        (java::fr_assign(new_ly, (new_llx - new_rx)));
    }
    if ((java::fr_cmp(new_uy, (new_urx - new_lx)) > 0)) {
        (java::fr_assign(new_uy, (new_urx - new_lx)));
    }
    if ((java::fr_cmp(new_uy, (new_rx - new_ulx)) > 0)) {
        (java::fr_assign(new_uy, (new_rx - new_ulx)));
    }
    if ((java::fr_cmp((new_llx - new_lx), new_ly) < 0)) {
        (java::fr_assign(new_llx, (new_lx + new_ly)));
    }
    if ((java::fr_cmp((new_rx - new_lrx), new_ly) < 0)) {
        (java::fr_assign(new_lrx, (new_rx - new_ly)));
    }
    if ((java::fr_cmp((new_urx - new_rx), new_uy) > 0)) {
        (java::fr_assign(new_urx, (new_uy + new_rx)));
    }
    if ((java::fr_cmp((new_lx - new_ulx), new_uy) > 0)) {
        (java::fr_assign(new_ulx, (new_lx - new_uy)));
    }
    int32_t diag_upper_y = java::fr_num(static_cast<int32_t>(java::lang::Math::ceil(((new_urx - new_ulx) / 2.0))));
    if ((java::fr_cmp(new_uy, diag_upper_y) > 0)) {
        (java::fr_assign(new_uy, diag_upper_y));
    }
    int32_t diag_lower_y = java::fr_num(static_cast<int32_t>(java::lang::Math::floor(((new_llx - new_lrx) / 2.0))));
    if ((java::fr_cmp(new_ly, diag_lower_y) < 0)) {
        (java::fr_assign(new_ly, diag_lower_y));
    }
    int32_t diag_right_x = java::fr_num(static_cast<int32_t>(java::lang::Math::ceil(((new_urx + new_lrx) / 2.0))));
    if ((java::fr_cmp(new_rx, diag_right_x) > 0)) {
        (java::fr_assign(new_rx, diag_right_x));
    }
    int32_t diag_left_x = java::fr_num(static_cast<int32_t>(java::lang::Math::floor(((new_llx + new_ulx) / 2.0))));
    if ((java::fr_cmp(new_lx, diag_left_x) < 0)) {
        (java::fr_assign(new_lx, diag_left_x));
    }
    if (((((java::fr_cmp(new_lx, new_rx) > 0) || (java::fr_cmp(new_ly, new_uy) > 0)) || (java::fr_cmp(new_llx, new_urx) > 0)) || (java::fr_cmp(new_ulx, new_lrx) > 0))) {
        return java::narrow<geometry::planar::IntOctagon*>(this->EMPTY);
    }
    return java::narrow<geometry::planar::IntOctagon*>(new geometry::planar::IntOctagon(new_lx, new_ly, new_rx, new_uy, new_ulx, new_lrx, new_llx, new_urx));
}

bool IntOctagon::is_normalized() {
    geometry::planar::IntOctagon* on = java::narrow<geometry::planar::IntOctagon*>(this->normalize());
    bool result = java::fr_num((((((((java::fr_eq(this->lx, on->lx) && java::fr_eq(this->ly, on->ly)) && java::fr_eq(this->rx, on->rx)) && java::fr_eq(this->uy, on->uy)) && java::fr_eq(this->llx, on->llx)) && java::fr_eq(this->lrx, on->lrx)) && java::fr_eq(this->ulx, on->ulx)) && java::fr_eq(this->urx, on->urx)));
    if (on != this->EMPTY)
        delete on;
    return java::fr_num(result);
}

geometry::planar::Simplex* IntOctagon::to_Simplex() {
    if (this->is_empty()) {
        return java::narrow<geometry::planar::Simplex*>(geometry::planar::Simplex::EMPTY);
    }
    if (java::fr_eq(this->precalculated_to_simplex, nullptr)) {
        java::Array<geometry::planar::Line*> line_arr = java::Array<geometry::planar::Line*>(8);
        for (int32_t i = 0; (java::fr_cmp(i, 8) < 0); ++i) {
            (java::fr_assign(line_arr[i], this->border_line(java::fr_num(i))));
        }
        geometry::planar::Simplex* curr_simplex = java::narrow<geometry::planar::Simplex*>(new geometry::planar::Simplex(line_arr));
        geometry::planar::Simplex* reduced = curr_simplex->remove_redundant_lines();
        if (reduced != curr_simplex) {
            // remove_redundant_lines keeps a subset of the same Line pointers.
            for (int32_t i = 0; i < 8; ++i) {
                bool kept = false;
                for (int32_t j = 0; j < reduced->arr.length && !kept; ++j)
                    kept = reduced->arr[j] == line_arr[i];
                if (!kept) {
                    delete line_arr[i]->a;
                    delete line_arr[i]->b;
                    delete line_arr[i]->dir;
                    delete line_arr[i];
                }
            }
            delete curr_simplex;
        }
        (java::fr_assign(this->precalculated_to_simplex, reduced));
    }
    return java::narrow<geometry::planar::Simplex*>(this->precalculated_to_simplex);
}

geometry::planar::RegularTileShape* IntOctagon::bounding_shape(geometry::planar::ShapeBoundingDirections* p_dirs) {
    return java::narrow<geometry::planar::RegularTileShape*>(p_dirs->bounds(this));
}

bool IntOctagon::intersects(geometry::planar::Shape* p_other) {
    return java::fr_num(p_other->intersects(this));
}

bool IntOctagon::contains(geometry::planar::FloatPoint* p_point) {
    if (((((java::fr_cmp(this->lx, p_point->x) > 0) || (java::fr_cmp(this->ly, p_point->y) > 0)) || (java::fr_cmp(this->rx, p_point->x) < 0)) || (java::fr_cmp(this->uy, p_point->y) < 0))) {
        return java::fr_num(false);
    }
    double tmp_1 = java::fr_num((p_point->x - p_point->y));
    double tmp_2 = java::fr_num((p_point->x + p_point->y));
    if (((((java::fr_cmp(this->ulx, tmp_1) > 0) || (java::fr_cmp(this->lrx, tmp_1) < 0)) || (java::fr_cmp(this->llx, tmp_2) > 0)) || (java::fr_cmp(this->urx, tmp_2) < 0))) {
        return java::fr_num(false);
    }
    return java::fr_num(true);
}

geometry::planar::Side* IntOctagon::side_of_border_line(int32_t p_x, int32_t p_y, int32_t p_border_line_no) {
    int32_t tmp;
    if (java::fr_eq(p_border_line_no, 0)) {
        (java::fr_assign(tmp, (this->ly - p_y)));
    } else     if (java::fr_eq(p_border_line_no, 2)) {
        (java::fr_assign(tmp, (p_x - this->rx)));
    } else     if (java::fr_eq(p_border_line_no, 4)) {
        (java::fr_assign(tmp, (p_y - this->uy)));
    } else     if (java::fr_eq(p_border_line_no, 6)) {
        (java::fr_assign(tmp, (this->lx - p_x)));
    } else     if (java::fr_eq(p_border_line_no, 1)) {
        (java::fr_assign(tmp, ((p_x - p_y) - this->lrx)));
    } else     if (java::fr_eq(p_border_line_no, 3)) {
        (java::fr_assign(tmp, ((p_x + p_y) - this->urx)));
    } else     if (java::fr_eq(p_border_line_no, 5)) {
        (java::fr_assign(tmp, ((this->ulx + p_y) - p_x)));
    } else     if (java::fr_eq(p_border_line_no, 7)) {
        (java::fr_assign(tmp, ((this->llx - p_x) - p_y)));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x49\x6e\x74\x4f\x63\x74\x61\x67\x6f\x6e\x2e\x73\x69\x64\x65\x5f\x6f\x66\x5f\x62\x6f\x72\x64\x65\x72\x5f\x6c\x69\x6e\x65\x3a\x20\x70\x5f\x62\x6f\x72\x64\x65\x72\x5f\x6c\x69\x6e\x65\x5f\x6e\x6f\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 61));
        (java::fr_assign(tmp, 0));
    }
    geometry::planar::Side* result = nullptr;
    if ((java::fr_cmp(tmp, 0) < 0)) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_LEFT));
    } else     if ((java::fr_cmp(tmp, 0) > 0)) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_RIGHT));
    } else {
        (java::fr_assign(result, geometry::planar::Side::COLLINEAR));
    }
    return java::narrow<geometry::planar::Side*>(result);
}

geometry::planar::TileShape* IntOctagon::intersection(geometry::planar::Simplex* p_other) {
    return java::narrow<geometry::planar::TileShape*>(p_other->intersection(this));
}

geometry::planar::TileShape* IntOctagon::intersection(geometry::planar::IntOctagon* p_other) {
    geometry::planar::IntOctagon result(java::lang::Math::max(this->lx, p_other->lx), java::lang::Math::max(this->ly, p_other->ly), java::lang::Math::min(this->rx, p_other->rx), java::lang::Math::min(this->uy, p_other->uy), java::lang::Math::max(this->ulx, p_other->ulx), java::lang::Math::min(this->lrx, p_other->lrx), java::lang::Math::max(this->llx, p_other->llx), java::lang::Math::min(this->urx, p_other->urx));
    return java::narrow<geometry::planar::TileShape*>(result.normalize());
}

geometry::planar::TileShape* IntOctagon::intersection(geometry::planar::IntBox* p_other) {
    geometry::planar::IntOctagon* oct = p_other->to_IntOctagon();
    geometry::planar::TileShape* result = this->intersection(oct);
    delete oct;
    return result;
}

bool IntOctagon::is_contained_in(geometry::planar::IntBox* p_box) {
    return java::fr_num(((((java::fr_cmp(this->lx, p_box->ll->x) >= 0) && (java::fr_cmp(this->ly, p_box->ll->y) >= 0)) && (java::fr_cmp(this->rx, p_box->ur->x) <= 0)) && (java::fr_cmp(this->uy, p_box->ur->y) <= 0)));
}

bool IntOctagon::is_contained_in(geometry::planar::IntOctagon* p_other) {
    bool result = java::fr_num(((((((((java::fr_cmp(this->lx, p_other->lx) >= 0) && (java::fr_cmp(this->ly, p_other->ly) >= 0)) && (java::fr_cmp(this->rx, p_other->rx) <= 0)) && (java::fr_cmp(this->uy, p_other->uy) <= 0)) && (java::fr_cmp(this->llx, p_other->llx) >= 0)) && (java::fr_cmp(this->ulx, p_other->ulx) >= 0)) && (java::fr_cmp(this->lrx, p_other->lrx) <= 0)) && (java::fr_cmp(this->urx, p_other->urx) <= 0)));
    return java::fr_num(result);
}

geometry::planar::RegularTileShape* IntOctagon::union_(geometry::planar::IntOctagon* p_other) {
    geometry::planar::IntOctagon* result = java::narrow<geometry::planar::IntOctagon*>(new geometry::planar::IntOctagon(java::lang::Math::min(this->lx, p_other->lx), java::lang::Math::min(this->ly, p_other->ly), java::lang::Math::max(this->rx, p_other->rx), java::lang::Math::max(this->uy, p_other->uy), java::lang::Math::min(this->ulx, p_other->ulx), java::lang::Math::max(this->lrx, p_other->lrx), java::lang::Math::min(this->llx, p_other->llx), java::lang::Math::max(this->urx, p_other->urx)));
    return java::narrow<geometry::planar::RegularTileShape*>(result);
}

bool IntOctagon::intersects(geometry::planar::IntBox* p_other) {
    geometry::planar::IntOctagon* oct = java::narrow<geometry::planar::IntOctagon*>(p_other->to_IntOctagon());
    bool result = java::fr_num(this->intersects(oct));
    delete oct;
    return result;
}

bool IntOctagon::intersects(geometry::planar::IntOctagon* p_other) {
    int32_t is_lx;
    int32_t is_rx;
    if ((java::fr_cmp(p_other->lx, this->lx) > 0)) {
        (java::fr_assign(is_lx, p_other->lx));
    } else {
        (java::fr_assign(is_lx, this->lx));
    }
    if ((java::fr_cmp(p_other->rx, this->rx) < 0)) {
        (java::fr_assign(is_rx, p_other->rx));
    } else {
        (java::fr_assign(is_rx, this->rx));
    }
    if ((java::fr_cmp(is_lx, is_rx) > 0)) {
        return java::fr_num(false);
    }
    int32_t is_ly;
    int32_t is_uy;
    if ((java::fr_cmp(p_other->ly, this->ly) > 0)) {
        (java::fr_assign(is_ly, p_other->ly));
    } else {
        (java::fr_assign(is_ly, this->ly));
    }
    if ((java::fr_cmp(p_other->uy, this->uy) < 0)) {
        (java::fr_assign(is_uy, p_other->uy));
    } else {
        (java::fr_assign(is_uy, this->uy));
    }
    if ((java::fr_cmp(is_ly, is_uy) > 0)) {
        return java::fr_num(false);
    }
    int32_t is_llx;
    int32_t is_urx;
    if ((java::fr_cmp(p_other->llx, this->llx) > 0)) {
        (java::fr_assign(is_llx, p_other->llx));
    } else {
        (java::fr_assign(is_llx, this->llx));
    }
    if ((java::fr_cmp(p_other->urx, this->urx) < 0)) {
        (java::fr_assign(is_urx, p_other->urx));
    } else {
        (java::fr_assign(is_urx, this->urx));
    }
    if ((java::fr_cmp(is_llx, is_urx) > 0)) {
        return java::fr_num(false);
    }
    int32_t is_ulx;
    int32_t is_lrx;
    if ((java::fr_cmp(p_other->ulx, this->ulx) > 0)) {
        (java::fr_assign(is_ulx, p_other->ulx));
    } else {
        (java::fr_assign(is_ulx, this->ulx));
    }
    if ((java::fr_cmp(p_other->lrx, this->lrx) < 0)) {
        (java::fr_assign(is_lrx, p_other->lrx));
    } else {
        (java::fr_assign(is_lrx, this->lrx));
    }
    if ((java::fr_cmp(is_ulx, is_lrx) > 0)) {
        return java::fr_num(false);
    }
    return java::fr_num(true);
}

bool IntOctagon::overlaps(geometry::planar::IntOctagon* p_other) {
    int32_t is_lx;
    int32_t is_rx;
    if ((java::fr_cmp(p_other->lx, this->lx) > 0)) {
        (java::fr_assign(is_lx, p_other->lx));
    } else {
        (java::fr_assign(is_lx, this->lx));
    }
    if ((java::fr_cmp(p_other->rx, this->rx) < 0)) {
        (java::fr_assign(is_rx, p_other->rx));
    } else {
        (java::fr_assign(is_rx, this->rx));
    }
    if ((java::fr_cmp(is_lx, is_rx) >= 0)) {
        return java::fr_num(false);
    }
    int32_t is_ly;
    int32_t is_uy;
    if ((java::fr_cmp(p_other->ly, this->ly) > 0)) {
        (java::fr_assign(is_ly, p_other->ly));
    } else {
        (java::fr_assign(is_ly, this->ly));
    }
    if ((java::fr_cmp(p_other->uy, this->uy) < 0)) {
        (java::fr_assign(is_uy, p_other->uy));
    } else {
        (java::fr_assign(is_uy, this->uy));
    }
    if ((java::fr_cmp(is_ly, is_uy) >= 0)) {
        return java::fr_num(false);
    }
    int32_t is_llx;
    int32_t is_urx;
    if ((java::fr_cmp(p_other->llx, this->llx) > 0)) {
        (java::fr_assign(is_llx, p_other->llx));
    } else {
        (java::fr_assign(is_llx, this->llx));
    }
    if ((java::fr_cmp(p_other->urx, this->urx) < 0)) {
        (java::fr_assign(is_urx, p_other->urx));
    } else {
        (java::fr_assign(is_urx, this->urx));
    }
    if ((java::fr_cmp(is_llx, is_urx) >= 0)) {
        return java::fr_num(false);
    }
    int32_t is_ulx;
    int32_t is_lrx;
    if ((java::fr_cmp(p_other->ulx, this->ulx) > 0)) {
        (java::fr_assign(is_ulx, p_other->ulx));
    } else {
        (java::fr_assign(is_ulx, this->ulx));
    }
    if ((java::fr_cmp(p_other->lrx, this->lrx) < 0)) {
        (java::fr_assign(is_lrx, p_other->lrx));
    } else {
        (java::fr_assign(is_lrx, this->lrx));
    }
    if ((java::fr_cmp(is_ulx, is_lrx) >= 0)) {
        return java::fr_num(false);
    }
    return java::fr_num(true);
}

bool IntOctagon::intersects(geometry::planar::Simplex* p_other) {
    return java::fr_num(p_other->intersects(this));
}

bool IntOctagon::intersects(geometry::planar::Circle* p_other) {
    return java::fr_num(p_other->intersects(this));
}

geometry::planar::RegularTileShape* IntOctagon::union_(geometry::planar::IntBox* p_other) {
    geometry::planar::IntOctagon* oct = java::narrow<geometry::planar::IntOctagon*>(p_other->to_IntOctagon());
    geometry::planar::RegularTileShape* result = java::narrow<geometry::planar::RegularTileShape*>(this->union_(oct));
    delete oct;
    return result;
}

int32_t IntOctagon::left_x_value(int32_t p_y) {
    int32_t result = java::fr_num(java::lang::Math::max(this->lx, (this->ulx + p_y)));
    return java::fr_num(java::lang::Math::max(result, (this->llx - p_y)));
}

int32_t IntOctagon::right_x_value(int32_t p_y) {
    int32_t result = java::fr_num(java::lang::Math::min(this->rx, (this->urx - p_y)));
    return java::fr_num(java::lang::Math::min(result, (this->lrx + p_y)));
}

int32_t IntOctagon::lower_y_value(int32_t p_x) {
    int32_t result = java::fr_num(java::lang::Math::max(this->ly, (this->llx - p_x)));
    return java::fr_num(java::lang::Math::max(result, (p_x - this->lrx)));
}

int32_t IntOctagon::upper_y_value(int32_t p_x) {
    int32_t result = java::fr_num(java::lang::Math::min(this->uy, (p_x - this->ulx)));
    return java::fr_num(java::lang::Math::min(result, (this->urx - p_x)));
}

geometry::planar::Side* IntOctagon::compare(geometry::planar::RegularTileShape* p_other, int32_t p_edge_no) {
    geometry::planar::Side* result = java::narrow<geometry::planar::Side*>(p_other->compare(this, java::fr_num(p_edge_no)));
    return java::narrow<geometry::planar::Side*>(result->negate());
}

geometry::planar::Side* IntOctagon::compare(geometry::planar::IntOctagon* p_other, int32_t p_edge_no) {
    geometry::planar::Side* result = nullptr;
    {
      auto __fr_sw = (p_edge_no);
      switch (__fr_sw) {
      case 0: {
    if ((java::fr_cmp(this->ly, p_other->ly) > 0)) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_LEFT));
    } else     if ((java::fr_cmp(this->ly, p_other->ly) < 0)) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_RIGHT));
    } else {
        (java::fr_assign(result, geometry::planar::Side::COLLINEAR));
    }
            }
        break;
      case 1: {
    if ((java::fr_cmp(this->lrx, p_other->lrx) < 0)) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_LEFT));
    } else     if ((java::fr_cmp(this->lrx, p_other->lrx) > 0)) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_RIGHT));
    } else {
        (java::fr_assign(result, geometry::planar::Side::COLLINEAR));
    }
            }
        break;
      case 2: {
    if ((java::fr_cmp(this->rx, p_other->rx) < 0)) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_LEFT));
    } else     if ((java::fr_cmp(this->rx, p_other->rx) > 0)) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_RIGHT));
    } else {
        (java::fr_assign(result, geometry::planar::Side::COLLINEAR));
    }
            }
        break;
      case 3: {
    if ((java::fr_cmp(this->urx, p_other->urx) < 0)) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_LEFT));
    } else     if ((java::fr_cmp(this->urx, p_other->urx) > 0)) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_RIGHT));
    } else {
        (java::fr_assign(result, geometry::planar::Side::COLLINEAR));
    }
            }
        break;
      case 4: {
    if ((java::fr_cmp(this->uy, p_other->uy) < 0)) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_LEFT));
    } else     if ((java::fr_cmp(this->uy, p_other->uy) > 0)) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_RIGHT));
    } else {
        (java::fr_assign(result, geometry::planar::Side::COLLINEAR));
    }
            }
        break;
      case 5: {
    if ((java::fr_cmp(this->ulx, p_other->ulx) > 0)) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_LEFT));
    } else     if ((java::fr_cmp(this->ulx, p_other->ulx) < 0)) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_RIGHT));
    } else {
        (java::fr_assign(result, geometry::planar::Side::COLLINEAR));
    }
            }
        break;
      case 6: {
    if ((java::fr_cmp(this->lx, p_other->lx) > 0)) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_LEFT));
    } else     if ((java::fr_cmp(this->lx, p_other->lx) < 0)) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_RIGHT));
    } else {
        (java::fr_assign(result, geometry::planar::Side::COLLINEAR));
    }
            }
        break;
      case 7: {
    if ((java::fr_cmp(this->llx, p_other->llx) > 0)) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_LEFT));
    } else     if ((java::fr_cmp(this->llx, p_other->llx) < 0)) {
        (java::fr_assign(result, geometry::planar::Side::ON_THE_RIGHT));
    } else {
        (java::fr_assign(result, geometry::planar::Side::COLLINEAR));
    }
            }
        break;
      default: {
    throw new java::lang::IllegalArgumentException(QString::fromUtf8("\x49\x6e\x74\x42\x6f\x78\x2e\x63\x6f\x6d\x70\x61\x72\x65\x3a\x20\x70\x5f\x65\x64\x67\x65\x5f\x6e\x6f\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 38));
            }
        break;
      }
    }
    return java::narrow<geometry::planar::Side*>(result);
}

geometry::planar::Side* IntOctagon::compare(geometry::planar::IntBox* p_other, int32_t p_edge_no) {
    return java::narrow<geometry::planar::Side*>(this->compare(p_other->to_IntOctagon(), java::fr_num(p_edge_no)));
}

int32_t IntOctagon::border_line_index(geometry::planar::Line* p_line) {
    java::lang::System::out.println(QString::fromUtf8("\x65\x64\x67\x65\x5f\x69\x6e\x64\x65\x78\x5f\x6f\x66\x5f\x6c\x69\x6e\x65\x20\x6e\x6f\x74\x20\x79\x65\x74\x20\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x64\x20\x66\x6f\x72\x20\x6f\x63\x74\x61\x67\x6f\x6e\x73", 51));
    return java::fr_num(-1);
}

geometry::planar::IntPoint* IntOctagon::border_point(geometry::planar::IntPoint* p_point, geometry::planar::FortyfiveDegreeDirection* p_dir) {
    int32_t result_x;
    int32_t result_y;
    {
      auto __fr_sw = (p_dir);
      if (((__fr_sw) == (geometry::planar::FortyfiveDegreeDirection::RIGHT))) {
    (java::fr_assign(result_x, java::lang::Math::min(this->rx, (this->urx - p_point->y))));
    (java::fr_assign(result_x, java::lang::Math::min(result_x, (this->lrx + p_point->y))));
    (java::fr_assign(result_y, p_point->y));
      }
      else if (((__fr_sw) == (geometry::planar::FortyfiveDegreeDirection::LEFT))) {
    (java::fr_assign(result_x, java::lang::Math::max(this->lx, (this->ulx + p_point->y))));
    (java::fr_assign(result_x, java::lang::Math::max(result_x, (this->llx - p_point->y))));
    (java::fr_assign(result_y, p_point->y));
      }
      else if (((__fr_sw) == (geometry::planar::FortyfiveDegreeDirection::UP))) {
    (java::fr_assign(result_x, p_point->x));
    (java::fr_assign(result_y, java::lang::Math::min(this->uy, (p_point->x - this->ulx))));
    (java::fr_assign(result_y, java::lang::Math::min(result_y, (this->urx - p_point->x))));
      }
      else if (((__fr_sw) == (geometry::planar::FortyfiveDegreeDirection::DOWN))) {
    (java::fr_assign(result_x, p_point->x));
    (java::fr_assign(result_y, java::lang::Math::max(this->ly, (this->llx - p_point->x))));
    (java::fr_assign(result_y, java::lang::Math::max(result_y, (p_point->x - this->lrx))));
      }
      else if (((__fr_sw) == (geometry::planar::FortyfiveDegreeDirection::RIGHT45))) {
    (java::fr_assign(result_x, static_cast<int32_t>(java::lang::Math::ceil((0.5 * ((p_point->x - p_point->y) + this->urx))))));
    (java::fr_assign(result_x, java::lang::Math::min(result_x, this->rx)));
    (java::fr_assign(result_x, java::lang::Math::min(result_x, ((p_point->x - p_point->x) + this->uy))));
    (java::fr_assign(result_y, ((p_point->y - p_point->x) + result_x)));
      }
      else if (((__fr_sw) == (geometry::planar::FortyfiveDegreeDirection::UP45))) {
    (java::fr_assign(result_x, static_cast<int32_t>(java::lang::Math::floor((0.5 * ((p_point->x + p_point->y) + this->ulx))))));
    (java::fr_assign(result_x, java::lang::Math::max(result_x, this->lx)));
    (java::fr_assign(result_x, java::lang::Math::max(result_x, ((p_point->x + p_point->y) - this->uy))));
    (java::fr_assign(result_y, ((p_point->y + p_point->x) - result_x)));
      }
      else if (((__fr_sw) == (geometry::planar::FortyfiveDegreeDirection::LEFT45))) {
    (java::fr_assign(result_x, static_cast<int32_t>(java::lang::Math::floor((0.5 * ((p_point->x - p_point->y) + this->llx))))));
    (java::fr_assign(result_x, java::lang::Math::max(result_x, this->lx)));
    (java::fr_assign(result_x, java::lang::Math::max(result_x, ((p_point->x - p_point->y) + this->ly))));
    (java::fr_assign(result_y, ((p_point->y - p_point->x) + result_x)));
      }
      else if (((__fr_sw) == (geometry::planar::FortyfiveDegreeDirection::DOWN45))) {
    (java::fr_assign(result_x, static_cast<int32_t>(java::lang::Math::ceil((0.5 * ((p_point->x + p_point->y) + this->lrx))))));
    (java::fr_assign(result_x, java::lang::Math::min(result_x, this->rx)));
    (java::fr_assign(result_x, java::lang::Math::min(result_x, ((p_point->x + p_point->y) - this->ly))));
    (java::fr_assign(result_y, ((p_point->y + p_point->x) - result_x)));
      }
      else {
    java::lang::System::out.println(QString::fromUtf8("\x49\x6e\x74\x4f\x63\x74\x61\x67\x6f\x6e\x2e\x62\x6f\x72\x64\x65\x72\x5f\x70\x6f\x69\x6e\x74\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x34\x35\x20\x64\x65\x67\x72\x65\x65\x20\x64\x69\x72\x65\x63\x74\x69\x6f\x6e", 55));
    (java::fr_assign(result_x, 0));
    (java::fr_assign(result_y, 0));
      }
    }
    return java::narrow<geometry::planar::IntPoint*>(new geometry::planar::IntPoint(result_x, result_y));
}

java::Array<geometry::planar::IntPoint*> IntOctagon::nearest_border_projections(geometry::planar::IntPoint* p_point, int32_t p_max_result_points) {
    if ((!this->contains(p_point) || (java::fr_cmp(p_max_result_points, 0) <= 0))) {
        return java::Array<geometry::planar::IntPoint*>(0);
    }
    (java::fr_assign(p_max_result_points, java::lang::Math::min(p_max_result_points, 8)));
    java::Array<geometry::planar::IntPoint*> result = java::Array<geometry::planar::IntPoint*>(p_max_result_points);
    java::Array<double> min_dist = java::Array<double>(p_max_result_points);
    for (int32_t i = 0; (java::fr_cmp(i, p_max_result_points) < 0); ++i) {
        (java::fr_assign(min_dist[i], java::lang::Double::MAX_VALUE));
    }
    geometry::planar::FloatPoint* inside_point = java::narrow<geometry::planar::FloatPoint*>(p_point->to_float());
    for (auto* fr_fe_curr_dir : java::iterate(geometry::planar::FortyfiveDegreeDirection::values())) {
        geometry::planar::FortyfiveDegreeDirection* curr_dir = java::narrow<geometry::planar::FortyfiveDegreeDirection*>(fr_fe_curr_dir);
{
        geometry::planar::IntPoint* curr_border_point = java::narrow<geometry::planar::IntPoint*>(this->border_point(java::narrow<geometry::planar::IntPoint*>(p_point), java::narrow<geometry::planar::FortyfiveDegreeDirection*>(curr_dir)));
        double curr_dist = java::fr_num(inside_point->distance_square(java::narrow<geometry::planar::FloatPoint*>(curr_border_point->to_float())));
        for (int32_t i = 0; (java::fr_cmp(i, p_max_result_points) < 0); ++i) {
            if ((java::fr_cmp(curr_dist, min_dist[i]) < 0)) {
                for (int32_t k = (p_max_result_points - 1); (java::fr_cmp(k, i) > 0); --k) {
                    (java::fr_assign(min_dist[k], min_dist[(k - 1)]));
                    (java::fr_assign(result[k], result[(k - 1)]));
                }
                (java::fr_assign(min_dist[i], curr_dist));
                (java::fr_assign(result[i], curr_border_point));
                break;
            }
        }
    }
    }
    return result;
}

geometry::planar::Side* IntOctagon::border_line_side_of(geometry::planar::FloatPoint* p_point, int32_t p_line_no, double p_tolerance) {
    geometry::planar::Side* result = nullptr;
    if (java::fr_eq(p_line_no, 0)) {
        if ((java::fr_cmp(p_point->y, (this->ly + p_tolerance)) > 0)) {
            (java::fr_assign(result, geometry::planar::Side::ON_THE_RIGHT));
        } else         if ((java::fr_cmp(p_point->y, (this->ly - p_tolerance)) < 0)) {
            (java::fr_assign(result, geometry::planar::Side::ON_THE_LEFT));
        } else {
            (java::fr_assign(result, geometry::planar::Side::COLLINEAR));
        }
    } else     if (java::fr_eq(p_line_no, 2)) {
        if ((java::fr_cmp(p_point->x, (this->rx - p_tolerance)) < 0)) {
            (java::fr_assign(result, geometry::planar::Side::ON_THE_RIGHT));
        } else         if ((java::fr_cmp(p_point->x, (this->rx + p_tolerance)) > 0)) {
            (java::fr_assign(result, geometry::planar::Side::ON_THE_LEFT));
        } else {
            (java::fr_assign(result, geometry::planar::Side::COLLINEAR));
        }
    } else     if (java::fr_eq(p_line_no, 4)) {
        if ((java::fr_cmp(p_point->y, (this->uy - p_tolerance)) < 0)) {
            (java::fr_assign(result, geometry::planar::Side::ON_THE_RIGHT));
        } else         if ((java::fr_cmp(p_point->y, (this->uy + p_tolerance)) > 0)) {
            (java::fr_assign(result, geometry::planar::Side::ON_THE_LEFT));
        } else {
            (java::fr_assign(result, geometry::planar::Side::COLLINEAR));
        }
    } else     if (java::fr_eq(p_line_no, 6)) {
        if ((java::fr_cmp(p_point->x, (this->lx + p_tolerance)) > 0)) {
            (java::fr_assign(result, geometry::planar::Side::ON_THE_RIGHT));
        } else         if ((java::fr_cmp(p_point->x, (this->lx - p_tolerance)) < 0)) {
            (java::fr_assign(result, geometry::planar::Side::ON_THE_LEFT));
        } else {
            (java::fr_assign(result, geometry::planar::Side::COLLINEAR));
        }
    } else     if (java::fr_eq(p_line_no, 1)) {
        double tmp = java::fr_num(((p_point->y - p_point->x) + this->lrx));
        if ((java::fr_cmp(tmp, p_tolerance) > 0)) {
            (java::fr_assign(result, geometry::planar::Side::ON_THE_RIGHT));
        } else         if ((java::fr_cmp(tmp, -p_tolerance) < 0)) {
            (java::fr_assign(result, geometry::planar::Side::ON_THE_LEFT));
        } else {
            (java::fr_assign(result, geometry::planar::Side::COLLINEAR));
        }
    } else     if (java::fr_eq(p_line_no, 3)) {
        double tmp = java::fr_num(((p_point->x + p_point->y) - this->urx));
        if ((java::fr_cmp(tmp, -p_tolerance) < 0)) {
            (java::fr_assign(result, geometry::planar::Side::ON_THE_RIGHT));
        } else         if ((java::fr_cmp(tmp, p_tolerance) > 0)) {
            (java::fr_assign(result, geometry::planar::Side::ON_THE_LEFT));
        } else {
            (java::fr_assign(result, geometry::planar::Side::COLLINEAR));
        }
    } else     if (java::fr_eq(p_line_no, 5)) {
        double tmp = java::fr_num(((p_point->y - p_point->x) + this->ulx));
        if ((java::fr_cmp(tmp, -p_tolerance) < 0)) {
            (java::fr_assign(result, geometry::planar::Side::ON_THE_RIGHT));
        } else         if ((java::fr_cmp(tmp, p_tolerance) > 0)) {
            (java::fr_assign(result, geometry::planar::Side::ON_THE_LEFT));
        } else {
            (java::fr_assign(result, geometry::planar::Side::COLLINEAR));
        }
    } else     if (java::fr_eq(p_line_no, 7)) {
        double tmp = java::fr_num(((p_point->x + p_point->y) - this->llx));
        if ((java::fr_cmp(tmp, p_tolerance) > 0)) {
            (java::fr_assign(result, geometry::planar::Side::ON_THE_RIGHT));
        } else         if ((java::fr_cmp(tmp, -p_tolerance) < 0)) {
            (java::fr_assign(result, geometry::planar::Side::ON_THE_LEFT));
        } else {
            (java::fr_assign(result, geometry::planar::Side::COLLINEAR));
        }
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x49\x6e\x74\x4f\x63\x74\x61\x67\x6f\x6e\x2e\x62\x6f\x72\x64\x65\x72\x5f\x6c\x69\x6e\x65\x5f\x73\x69\x64\x65\x5f\x6f\x66\x3a\x20\x70\x5f\x6c\x69\x6e\x65\x5f\x6e\x6f\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 54));
        (java::fr_assign(result, geometry::planar::Side::COLLINEAR));
    }
    return java::narrow<geometry::planar::Side*>(result);
}

bool IntOctagon::is_IntBox() {
    if ((!java::fr_eq(this->llx, (this->lx + this->ly))))     return java::fr_num(false);
    if ((!java::fr_eq(this->lrx, (this->rx - this->ly))))     return java::fr_num(false);
    if ((!java::fr_eq(this->urx, (this->rx + this->uy))))     return java::fr_num(false);
    if ((!java::fr_eq(this->ulx, (this->lx - this->uy))))     return java::fr_num(false);
    return java::fr_num(true);
}

geometry::planar::TileShape* IntOctagon::simplify() {
    if (this->is_IntBox()) {
        return java::narrow<geometry::planar::TileShape*>(this->bounding_box());
    }
    return java::narrow<geometry::planar::TileShape*>(this);
}

java::Array<geometry::planar::TileShape*> IntOctagon::cutout(geometry::planar::TileShape* p_shape) {
    return p_shape->cutout_from(this);
}

java::Array<geometry::planar::TileShape*> IntOctagon::cutout_from(geometry::planar::IntBox* p_d) {
    geometry::planar::IntOctagon* c = java::narrow<geometry::planar::IntOctagon*>(this->intersection(p_d));
    if ((this->is_empty() || (java::fr_cmp(c->dimension(), this->dimension()) < 0))) {
        java::Array<geometry::planar::IntOctagon*> result = java::Array<geometry::planar::IntOctagon*>(1);
        (java::fr_assign(result[0], p_d->to_IntOctagon()));
        if (c != geometry::planar::IntOctagon::EMPTY)
            delete c;
        return result;
    }
    // normalize() never returns its receiver.
    auto normalized = [](geometry::planar::IntOctagon* p_raw) {
        geometry::planar::IntOctagon* n = p_raw->normalize();
        delete p_raw;
        return n;
    };
    auto drop_box = [](geometry::planar::IntBox* p_box) {
        delete p_box->ll;
        delete p_box->ur;
        delete p_box;
    };
    java::Array<geometry::planar::IntBox*> boxes = java::Array<geometry::planar::IntBox*>(4);
    (java::fr_assign(boxes[0], new geometry::planar::IntBox(p_d->ll->x, (c->llx - c->lx), c->lx, (c->lx - c->ulx))));
    (java::fr_assign(boxes[1], new geometry::planar::IntBox(c->rx, (c->rx - c->lrx), p_d->ur->x, (c->urx - c->rx))));
    (java::fr_assign(boxes[2], new geometry::planar::IntBox((c->llx - c->ly), p_d->ll->y, (c->lrx + c->ly), c->ly)));
    (java::fr_assign(boxes[3], new geometry::planar::IntBox((c->ulx + c->uy), c->uy, (c->urx - c->uy), p_d->ur->y)));
    java::Array<geometry::planar::IntOctagon*> octagons = java::Array<geometry::planar::IntOctagon*>(4);
    geometry::planar::IntOctagon* curr_oct = java::narrow<geometry::planar::IntOctagon*>(new geometry::planar::IntOctagon(p_d->ll->x, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(boxes[0]->ur))->y, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(boxes[3]->ll))->x, p_d->ur->y, -geometry::planar::Limits::CRIT_INT, c->ulx, -geometry::planar::Limits::CRIT_INT, geometry::planar::Limits::CRIT_INT));
    (java::fr_assign(octagons[0], normalized(curr_oct)));
    (java::fr_assign(curr_oct, new geometry::planar::IntOctagon(p_d->ll->x, p_d->ll->y, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(boxes[2]->ll))->x, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(boxes[0]->ll))->y, -geometry::planar::Limits::CRIT_INT, geometry::planar::Limits::CRIT_INT, -geometry::planar::Limits::CRIT_INT, c->llx)));
    (java::fr_assign(octagons[1], normalized(curr_oct)));
    (java::fr_assign(curr_oct, new geometry::planar::IntOctagon(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(boxes[2]->ur))->x, p_d->ll->y, p_d->ur->x, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(boxes[1]->ll))->y, c->lrx, geometry::planar::Limits::CRIT_INT, -geometry::planar::Limits::CRIT_INT, geometry::planar::Limits::CRIT_INT)));
    (java::fr_assign(octagons[2], normalized(curr_oct)));
    (java::fr_assign(curr_oct, new geometry::planar::IntOctagon(java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(boxes[3]->ur))->x, java::narrow<geometry::planar::IntPoint*>(java::narrow<geometry::planar::IntPoint*>(boxes[1]->ur))->y, p_d->ur->x, p_d->ur->y, -geometry::planar::Limits::CRIT_INT, geometry::planar::Limits::CRIT_INT, c->urx, geometry::planar::Limits::CRIT_INT)));
    (java::fr_assign(octagons[3], normalized(curr_oct)));
    delete c;
    geometry::planar::IntBox* b = java::narrow<geometry::planar::IntBox*>(boxes[0]);
    geometry::planar::IntOctagon* o = java::narrow<geometry::planar::IntOctagon*>(octagons[0]);
    if ((java::fr_cmp((b->ur->x - b->ll->x), (o->uy - o->ly)) > 0)) {
        (java::fr_assign(boxes[0], new geometry::planar::IntBox(b->ll->x, b->ll->y, b->ur->x, o->uy)));
        (java::fr_assign(curr_oct, new geometry::planar::IntOctagon(b->ur->x, o->ly, o->rx, o->uy, o->ulx, o->lrx, o->llx, o->urx)));
        (java::fr_assign(octagons[0], normalized(curr_oct)));
        drop_box(b);
        if (o != geometry::planar::IntOctagon::EMPTY)
            delete o;
    }
    (java::fr_assign(b, boxes[3]));
    (java::fr_assign(o, octagons[0]));
    if ((java::fr_cmp((b->ur->y - b->ll->y), (o->rx - o->lx)) > 0)) {
        (java::fr_assign(boxes[3], new geometry::planar::IntBox(o->lx, b->ll->y, b->ur->x, b->ur->y)));
        (java::fr_assign(curr_oct, new geometry::planar::IntOctagon(o->lx, o->ly, o->rx, b->ll->y, o->ulx, o->lrx, o->llx, o->urx)));
        (java::fr_assign(octagons[0], normalized(curr_oct)));
        drop_box(b);
        if (o != geometry::planar::IntOctagon::EMPTY)
            delete o;
    }
    (java::fr_assign(b, boxes[3]));
    (java::fr_assign(o, octagons[3]));
    if ((java::fr_cmp((b->ur->y - b->ll->y), (o->rx - o->lx)) > 0)) {
        (java::fr_assign(boxes[3], new geometry::planar::IntBox(b->ll->x, b->ll->y, o->rx, b->ur->y)));
        (java::fr_assign(curr_oct, new geometry::planar::IntOctagon(o->lx, o->ly, o->rx, o->uy, o->ulx, o->lrx, o->llx, o->urx)));
        (java::fr_assign(octagons[3], normalized(curr_oct)));
        drop_box(b);
        if (o != geometry::planar::IntOctagon::EMPTY)
            delete o;
    }
    (java::fr_assign(b, boxes[1]));
    (java::fr_assign(o, octagons[3]));
    if ((java::fr_cmp((b->ur->x - b->ll->x), (o->uy - o->ly)) > 0)) {
        (java::fr_assign(boxes[1], new geometry::planar::IntBox(b->ll->x, b->ll->y, b->ur->x, o->uy)));
        (java::fr_assign(curr_oct, new geometry::planar::IntOctagon(o->lx, o->ly, b->ll->x, o->uy, o->ulx, o->lrx, o->llx, o->urx)));
        (java::fr_assign(octagons[3], normalized(curr_oct)));
        drop_box(b);
        if (o != geometry::planar::IntOctagon::EMPTY)
            delete o;
    }
    (java::fr_assign(b, boxes[1]));
    (java::fr_assign(o, octagons[2]));
    if ((java::fr_cmp((b->ur->x - b->ll->x), (o->uy - o->ly)) > 0)) {
        (java::fr_assign(boxes[1], new geometry::planar::IntBox(b->ll->x, o->ly, b->ur->x, b->ur->y)));
        (java::fr_assign(curr_oct, new geometry::planar::IntOctagon(o->lx, o->ly, b->ll->x, o->uy, o->ulx, o->lrx, o->llx, o->urx)));
        (java::fr_assign(octagons[2], normalized(curr_oct)));
        drop_box(b);
        if (o != geometry::planar::IntOctagon::EMPTY)
            delete o;
    }
    (java::fr_assign(b, boxes[2]));
    (java::fr_assign(o, octagons[2]));
    if ((java::fr_cmp((b->ur->y - b->ll->y), (o->rx - o->lx)) > 0)) {
        (java::fr_assign(boxes[2], new geometry::planar::IntBox(b->ll->x, b->ll->y, o->rx, b->ur->y)));
        (java::fr_assign(curr_oct, new geometry::planar::IntOctagon(o->lx, b->ur->y, o->rx, o->uy, o->ulx, o->lrx, o->llx, o->urx)));
        (java::fr_assign(octagons[2], normalized(curr_oct)));
        drop_box(b);
        if (o != geometry::planar::IntOctagon::EMPTY)
            delete o;
    }
    (java::fr_assign(b, boxes[2]));
    (java::fr_assign(o, octagons[1]));
    if ((java::fr_cmp((b->ur->y - b->ll->y), (o->rx - o->lx)) > 0)) {
        (java::fr_assign(boxes[2], new geometry::planar::IntBox(o->lx, b->ll->y, b->ur->x, b->ur->y)));
        (java::fr_assign(curr_oct, new geometry::planar::IntOctagon(o->lx, b->ur->y, o->rx, o->uy, o->ulx, o->lrx, o->llx, o->urx)));
        (java::fr_assign(octagons[1], normalized(curr_oct)));
        drop_box(b);
        if (o != geometry::planar::IntOctagon::EMPTY)
            delete o;
    }
    (java::fr_assign(b, boxes[0]));
    (java::fr_assign(o, octagons[1]));
    if ((java::fr_cmp((b->ur->x - b->ll->x), (o->uy - o->ly)) > 0)) {
        (java::fr_assign(boxes[0], new geometry::planar::IntBox(b->ll->x, o->ly, b->ur->x, b->ur->y)));
        (java::fr_assign(curr_oct, new geometry::planar::IntOctagon(b->ur->x, o->ly, o->rx, o->uy, o->ulx, o->lrx, o->llx, o->urx)));
        (java::fr_assign(octagons[1], normalized(curr_oct)));
        drop_box(b);
        if (o != geometry::planar::IntOctagon::EMPTY)
            delete o;
    }
    java::Array<geometry::planar::IntOctagon*> result = java::Array<geometry::planar::IntOctagon*>(8);
    for (int32_t i = 0; (java::fr_cmp(i, 4) < 0); ++i) {
        (java::fr_assign(result[i], boxes[i]->to_IntOctagon()));
        drop_box(boxes[i]);
    }
    for (int32_t i = 0; (java::fr_cmp(i, 4) < 0); ++i) {
        (java::fr_assign(result[(4 + i)], octagons[i]));
    }
    return result;
}

java::Array<geometry::planar::TileShape*> IntOctagon::cutout_from(geometry::planar::IntOctagon* p_d) {
    geometry::planar::IntOctagon* c = java::narrow<geometry::planar::IntOctagon*>(this->intersection(p_d));
    if ((this->is_empty() || (java::fr_cmp(c->dimension(), this->dimension()) < 0))) {
        java::Array<geometry::planar::IntOctagon*> result = java::Array<geometry::planar::IntOctagon*>(1);
        (java::fr_assign(result[0], p_d));
        if (c != geometry::planar::IntOctagon::EMPTY)
            delete c;
        return result;
    }
    // normalize() never returns its receiver.
    auto normalized = [](geometry::planar::IntOctagon* p_raw) {
        geometry::planar::IntOctagon* n = p_raw->normalize();
        delete p_raw;
        return n;
    };
    java::Array<geometry::planar::IntOctagon*> result = java::Array<geometry::planar::IntOctagon*>(8);
    int32_t tmp = java::fr_num((c->llx - c->lx));
    (java::fr_assign(result[0], new geometry::planar::IntOctagon(p_d->lx, tmp, c->lx, (c->lx - c->ulx), p_d->ulx, p_d->lrx, p_d->llx, p_d->urx)));
    int32_t tmp2 = java::fr_num((c->llx - c->ly));
    (java::fr_assign(result[1], new geometry::planar::IntOctagon(p_d->lx, p_d->ly, tmp2, tmp, p_d->ulx, p_d->lrx, p_d->llx, c->llx)));
    (java::fr_assign(tmp, (c->lrx + c->ly)));
    (java::fr_assign(result[2], new geometry::planar::IntOctagon(tmp2, p_d->ly, tmp, c->ly, p_d->ulx, p_d->lrx, p_d->llx, p_d->urx)));
    (java::fr_assign(tmp2, (c->rx - c->lrx)));
    (java::fr_assign(result[3], new geometry::planar::IntOctagon(tmp, p_d->ly, p_d->rx, tmp2, c->lrx, p_d->lrx, p_d->llx, p_d->urx)));
    (java::fr_assign(tmp, (c->urx - c->rx)));
    (java::fr_assign(result[4], new geometry::planar::IntOctagon(c->rx, tmp2, p_d->rx, tmp, p_d->ulx, p_d->lrx, p_d->llx, p_d->urx)));
    (java::fr_assign(tmp2, (c->urx - c->uy)));
    (java::fr_assign(result[5], new geometry::planar::IntOctagon(tmp2, tmp, p_d->rx, p_d->uy, p_d->ulx, p_d->lrx, c->urx, p_d->urx)));
    (java::fr_assign(tmp, (c->ulx + c->uy)));
    (java::fr_assign(result[6], new geometry::planar::IntOctagon(tmp, c->uy, tmp2, p_d->uy, p_d->ulx, p_d->lrx, p_d->llx, p_d->urx)));
    (java::fr_assign(tmp2, (c->lx - c->ulx)));
    (java::fr_assign(result[7], new geometry::planar::IntOctagon(p_d->lx, tmp2, tmp, p_d->uy, p_d->ulx, c->ulx, p_d->llx, p_d->urx)));
    for (int32_t i = 0; (java::fr_cmp(i, 8) < 0); ++i) {
        (java::fr_assign(result[i], normalized(result[i])));
    }
    delete c;
    auto replace_result = [&](int32_t p_no, geometry::planar::IntOctagon* p_raw) {
        geometry::planar::IntOctagon* old = result[p_no];
        (java::fr_assign(result[p_no], normalized(p_raw)));
        if (old != geometry::planar::IntOctagon::EMPTY)
            delete old;
    };
    geometry::planar::IntOctagon* curr_1 = java::narrow<geometry::planar::IntOctagon*>(result[0]);
    geometry::planar::IntOctagon* curr_2 = java::narrow<geometry::planar::IntOctagon*>(result[7]);
    if ((!(curr_1->is_empty() || curr_2->is_empty()) && (java::fr_cmp((curr_1->rx - curr_1->left_x_value(java::fr_num(curr_1->uy))), (curr_2->upper_y_value(java::fr_num(curr_1->rx)) - curr_2->ly)) > 0))) {
        (java::fr_assign(curr_1, new geometry::planar::IntOctagon(java::lang::Math::min(curr_1->lx, curr_2->lx), curr_1->ly, curr_1->rx, curr_2->uy, curr_2->ulx, curr_1->lrx, curr_1->llx, curr_2->urx)));
        (java::fr_assign(curr_2, new geometry::planar::IntOctagon(curr_1->rx, curr_2->ly, curr_2->rx, curr_2->uy, curr_2->ulx, curr_2->lrx, curr_2->llx, curr_2->urx)));
        replace_result(0, curr_1);
        replace_result(7, curr_2);
    }
    (java::fr_assign(curr_1, result[7]));
    (java::fr_assign(curr_2, result[6]));
    if ((!(curr_1->is_empty() || curr_2->is_empty()) && (java::fr_cmp((curr_2->upper_y_value(java::fr_num(curr_1->rx)) - curr_2->ly), (curr_1->rx - curr_1->left_x_value(java::fr_num(curr_2->ly)))) > 0))) {
        (java::fr_assign(curr_2, new geometry::planar::IntOctagon(curr_1->lx, curr_2->ly, curr_2->rx, java::lang::Math::max(curr_2->uy, curr_1->uy), curr_1->ulx, curr_2->lrx, curr_1->llx, curr_2->urx)));
        (java::fr_assign(curr_1, new geometry::planar::IntOctagon(curr_1->lx, curr_1->ly, curr_1->rx, curr_2->ly, curr_1->ulx, curr_1->lrx, curr_1->llx, curr_1->urx)));
        replace_result(7, curr_1);
        replace_result(6, curr_2);
    }
    (java::fr_assign(curr_1, result[6]));
    (java::fr_assign(curr_2, result[5]));
    if ((!(curr_1->is_empty() || curr_2->is_empty()) && (java::fr_cmp((curr_2->upper_y_value(java::fr_num(curr_1->rx)) - curr_1->ly), (curr_2->right_x_value(java::fr_num(curr_1->ly)) - curr_2->lx)) > 0))) {
        (java::fr_assign(curr_1, new geometry::planar::IntOctagon(curr_1->lx, curr_1->ly, curr_2->rx, java::lang::Math::max(curr_2->uy, curr_1->uy), curr_1->ulx, curr_2->lrx, curr_1->llx, curr_2->urx)));
        (java::fr_assign(curr_2, new geometry::planar::IntOctagon(curr_2->lx, curr_2->ly, curr_2->rx, curr_1->ly, curr_2->ulx, curr_2->lrx, curr_2->llx, curr_2->urx)));
        replace_result(6, curr_1);
        replace_result(5, curr_2);
    }
    (java::fr_assign(curr_1, result[5]));
    (java::fr_assign(curr_2, result[4]));
    if ((!(curr_1->is_empty() || curr_2->is_empty()) && (java::fr_cmp((curr_2->right_x_value(java::fr_num(curr_2->uy)) - curr_2->lx), (curr_1->upper_y_value(java::fr_num(curr_2->lx)) - curr_2->uy)) > 0))) {
        (java::fr_assign(curr_2, new geometry::planar::IntOctagon(curr_2->lx, curr_2->ly, java::lang::Math::max(curr_2->rx, curr_1->rx), curr_1->uy, curr_1->ulx, curr_2->lrx, curr_2->llx, curr_1->urx)));
        (java::fr_assign(curr_1, new geometry::planar::IntOctagon(curr_1->lx, curr_1->ly, curr_2->lx, curr_1->uy, curr_1->ulx, curr_1->lrx, curr_1->llx, curr_1->urx)));
        replace_result(5, curr_1);
        replace_result(4, curr_2);
    }
    (java::fr_assign(curr_1, result[4]));
    (java::fr_assign(curr_2, result[3]));
    if ((!(curr_1->is_empty() || curr_2->is_empty()) && (java::fr_cmp((curr_1->right_x_value(java::fr_num(curr_1->ly)) - curr_1->lx), (curr_1->ly - curr_2->lower_y_value(java::fr_num(curr_1->lx)))) > 0))) {
        (java::fr_assign(curr_1, new geometry::planar::IntOctagon(curr_1->lx, curr_2->ly, java::lang::Math::max(curr_2->rx, curr_1->rx), curr_1->uy, curr_1->ulx, curr_2->lrx, curr_2->llx, curr_1->urx)));
        (java::fr_assign(curr_2, new geometry::planar::IntOctagon(curr_2->lx, curr_2->ly, curr_1->lx, curr_2->uy, curr_2->ulx, curr_2->lrx, curr_2->llx, curr_2->urx)));
        replace_result(4, curr_1);
        replace_result(3, curr_2);
    }
    (java::fr_assign(curr_1, result[3]));
    (java::fr_assign(curr_2, result[2]));
    if ((!(curr_1->is_empty() || curr_2->is_empty()) && (java::fr_cmp((curr_2->uy - curr_2->lower_y_value(java::fr_num(curr_2->rx))), (curr_1->right_x_value(java::fr_num(curr_2->uy)) - curr_2->rx)) > 0))) {
        (java::fr_assign(curr_2, new geometry::planar::IntOctagon(curr_2->lx, java::lang::Math::min(curr_1->ly, curr_2->ly), curr_1->rx, curr_2->uy, curr_2->ulx, curr_1->lrx, curr_2->llx, curr_1->urx)));
        (java::fr_assign(curr_1, new geometry::planar::IntOctagon(curr_1->lx, curr_2->uy, curr_1->rx, curr_1->uy, curr_1->ulx, curr_1->lrx, curr_1->llx, curr_1->urx)));
        replace_result(3, curr_1);
        replace_result(2, curr_2);
    }
    (java::fr_assign(curr_1, result[2]));
    (java::fr_assign(curr_2, result[1]));
    if ((!(curr_1->is_empty() || curr_2->is_empty()) && (java::fr_cmp((curr_1->uy - curr_1->lower_y_value(java::fr_num(curr_1->lx))), (curr_1->lx - curr_2->left_x_value(java::fr_num(curr_1->uy)))) > 0))) {
        (java::fr_assign(curr_1, new geometry::planar::IntOctagon(curr_2->lx, java::lang::Math::min(curr_1->ly, curr_2->ly), curr_1->rx, curr_1->uy, curr_2->ulx, curr_1->lrx, curr_2->llx, curr_1->urx)));
        (java::fr_assign(curr_2, new geometry::planar::IntOctagon(curr_2->lx, curr_1->uy, curr_2->rx, curr_2->uy, curr_2->ulx, curr_2->lrx, curr_2->llx, curr_2->urx)));
        replace_result(2, curr_1);
        replace_result(1, curr_2);
    }
    (java::fr_assign(curr_1, result[1]));
    (java::fr_assign(curr_2, result[0]));
    if ((!(curr_1->is_empty() || curr_2->is_empty()) && (java::fr_cmp((curr_2->rx - curr_2->left_x_value(java::fr_num(curr_2->ly))), (curr_2->ly - curr_1->lower_y_value(java::fr_num(curr_2->rx)))) > 0))) {
        (java::fr_assign(curr_2, new geometry::planar::IntOctagon(java::lang::Math::min(curr_2->lx, curr_1->lx), curr_1->ly, curr_2->rx, curr_2->uy, curr_2->ulx, curr_1->lrx, curr_1->llx, curr_2->urx)));
        (java::fr_assign(curr_1, new geometry::planar::IntOctagon(curr_2->rx, curr_1->ly, curr_1->rx, curr_1->uy, curr_1->ulx, curr_1->lrx, curr_1->llx, curr_1->urx)));
        replace_result(1, curr_1);
        replace_result(0, curr_2);
    }
    return result;
}

java::Array<geometry::planar::TileShape*> IntOctagon::cutout_from(geometry::planar::Simplex* p_simplex) {
    return this->to_Simplex()->cutout_from(p_simplex);
}
}}
