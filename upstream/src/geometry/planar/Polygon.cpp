#include "geometry/planar/Polygon.h"
#include "geometry/planar/fr_package.h"

#include <memory>

namespace geometry { namespace planar {
void Polygon::trace(debugMemoryLeak::Mark& mark)
{
    if (corners == nullptr)
        return;
    for (auto* corner : java::iterate(corners))
        debugMemoryLeak_trace_ptr(mark, corner);
}
const char* Polygon::type_name() const { return "Polygon"; }
Polygon::Polygon(java::Array<geometry::planar::Point*> p_point_arr) {
    (java::fr_assign(this->corners, new java::util::LinkedList<geometry::planar::Point*>()));
    if (java::fr_eq(p_point_arr.length, 0)) {
        return;
    }
    for (int32_t i = 0; (java::fr_cmp(i, p_point_arr.length) < 0); ++i) {
        corners->add(p_point_arr[i]);
    }
    bool corner_removed = java::fr_num(true);
    while (corner_removed) {
            (java::fr_assign(corner_removed, false));
            if (corners->isEmpty()) {
                return;
            }
            java::util::Iterator<geometry::planar::Point*>* i = java::narrow<java::util::Iterator<geometry::planar::Point*>*>(corners->iterator());
            geometry::planar::Point* curr_ob = java::narrow<geometry::planar::Point*>(java::narrow<geometry::planar::Point*>(i->next()));
            while (i->hasNext()) {
                    geometry::planar::Point* next_ob = java::narrow<geometry::planar::Point*>(java::narrow<geometry::planar::Point*>(i->next()));
                    if (next_ob->equals(curr_ob)) {
                        i->remove();
                        (java::fr_assign(corner_removed, true));
                    } else {
                        (java::fr_assign(curr_ob, next_ob));
                    }
                }
            delete i;
            (java::fr_assign(i, corners->iterator()));
            geometry::planar::Point* prev = java::narrow<geometry::planar::Point*>(java::narrow<geometry::planar::Point*>(i->next()));
            java::util::Iterator<geometry::planar::Point*>* prev_i = java::narrow<java::util::Iterator<geometry::planar::Point*>*>(corners->iterator());
            std::unique_ptr<java::util::Iterator<geometry::planar::Point*>> own_i(i);
            std::unique_ptr<java::util::Iterator<geometry::planar::Point*>> own_prev_i(prev_i);
            if (!i->hasNext()) {
                continue;
            }
            geometry::planar::Point* curr = java::narrow<geometry::planar::Point*>(java::narrow<geometry::planar::Point*>(i->next()));
            java::narrow<geometry::planar::Point*>(prev_i->next());
            while (i->hasNext()) {
                    geometry::planar::Point* next = java::narrow<geometry::planar::Point*>(java::narrow<geometry::planar::Point*>(i->next()));
                    java::narrow<geometry::planar::Point*>(prev_i->next());
                    if (java::fr_eq(curr->side_of(java::narrow<geometry::planar::Point*>(prev), java::narrow<geometry::planar::Point*>(next)), geometry::planar::Side::COLLINEAR)) {
                        prev_i->remove();
                        (java::fr_assign(corner_removed, true));
                        break;
                    }
                    (java::fr_assign(prev, curr));
                    (java::fr_assign(curr, next));
                }
        }
}

java::Array<geometry::planar::Point*> Polygon::corner_array() {
    int32_t corner_count = java::fr_num(corners->size());
    java::Array<geometry::planar::Point*> result = java::Array<geometry::planar::Point*>(corner_count);
    java::util::Iterator<geometry::planar::Point*>* it = java::narrow<java::util::Iterator<geometry::planar::Point*>*>(corners->iterator());
    for (int32_t i = 0; (java::fr_cmp(i, corner_count) < 0); ++i) {
        (java::fr_assign(result[i], java::narrow<geometry::planar::Point*>(it->next())));
    }
    delete it;
    return result;
}

geometry::planar::Polygon* Polygon::revert_corners() {
    java::Array<geometry::planar::Point*> corner_arr = this->corner_array();
    java::Array<geometry::planar::Point*> reverse_corner_arr = java::Array<geometry::planar::Point*>(corner_arr.length);
    for (int32_t i = 0; (java::fr_cmp(i, corner_arr.length) < 0); ++i) {
        (java::fr_assign(reverse_corner_arr[i], corner_arr[((corner_arr.length - i) - 1)]));
    }
    return java::narrow<geometry::planar::Polygon*>(new geometry::planar::Polygon(reverse_corner_arr));
}

int32_t Polygon::winding_number_after_closing() {
    java::Array<geometry::planar::Point*> corner_arr = this->corner_array();
    if ((java::fr_cmp(corner_arr.length, 2) < 0)) {
        return java::fr_num(0);
    }
    geometry::planar::Vector* first_side_vector = java::narrow<geometry::planar::Vector*>(corner_arr[1]->difference_by(corner_arr[0]));
    geometry::planar::Vector* prev_side_vector = java::narrow<geometry::planar::Vector*>(first_side_vector);
    int32_t corner_count = java::fr_num(corner_arr.length);
    if (corner_arr[0]->equals(corner_arr[(corner_count - 1)])) {
        --corner_count;
    }
    double angle_sum = java::fr_num(0);
    for (int32_t i = 1; (java::fr_cmp(i, corner_count) <= 0); ++i) {
        geometry::planar::Vector* next_side_vector = nullptr;
        if (java::fr_eq(i, (corner_count - 1))) {
            (java::fr_assign(next_side_vector, corner_arr[0]->difference_by(corner_arr[i])));
        } else         if (java::fr_eq(i, corner_count)) {
            (java::fr_assign(next_side_vector, first_side_vector));
        } else {
            (java::fr_assign(next_side_vector, corner_arr[(i + 1)]->difference_by(corner_arr[i])));
        }
        (angle_sum += prev_side_vector->angle_approx(java::narrow<geometry::planar::Vector*>(next_side_vector)));
        (java::fr_assign(prev_side_vector, next_side_vector));
    }
    (angle_sum /= (2.0 * java::lang::Math::PI));
    if ((java::fr_cmp(java::lang::Math::abs(angle_sum), 0.5) < 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x6f\x6c\x79\x67\x6f\x6e\x2e\x77\x69\x6e\x64\x69\x6e\x67\x5f\x6e\x75\x6d\x62\x65\x72\x5f\x61\x66\x74\x65\x72\x5f\x63\x6c\x6f\x73\x69\x6e\x67\x3a\x20\x77\x69\x6e\x64\x69\x6e\x67\x20\x6e\x75\x6d\x62\x65\x72\x20\x21\x3d\x20\x30\x20\x65\x78\x70\x65\x63\x74\x65\x64", 66));
    }
    return java::fr_num(static_cast<int32_t>(java::lang::Math::round(angle_sum)));
}
}}
