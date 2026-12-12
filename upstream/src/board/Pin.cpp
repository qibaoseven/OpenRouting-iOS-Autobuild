#include "board/Pin.h"
#include "board/fr_package.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/ConvexShape.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Direction.h"
#include "geometry/planar/Line.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/FloatPoint.h"
#include "library/Package.h"
#include "library/Padstack.h"
#include "boardgraphics/GraphicsContext.h"
#include "library/LogicalPart.h"
#include "library/LogicalPart.h"
#include "library/Package.h"
#include "library/Padstack.h"
#include "geometry/planar/Shape.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Direction.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Line.h"
#include "geometry/planar/TileShape.h"
#include "geometry/planar/ConvexShape.h"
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
namespace {
bool is_static_direction(geometry::planar::Direction* p_dir)
{
    using geometry::planar::Direction;
    return p_dir == Direction::RIGHT || p_dir == Direction::RIGHT45 || p_dir == Direction::UP || p_dir == Direction::UP45
        || p_dir == Direction::LEFT || p_dir == Direction::LEFT45 || p_dir == Direction::DOWN || p_dir == Direction::DOWN45;
}

// get_trace_exit_restrictions builds a new list with new directions on every call.
void drop_exit_restrictions(java::util::Collection<board::Pin_TraceExitRestriction*>* p_restrictions)
{
    for (auto* restriction : java::iterate(p_restrictions)) {
        if (!is_static_direction(restriction->direction))
            delete restriction->direction;
        delete restriction;
    }
    delete p_restrictions;
}

// IntBox and IntOctagon build a new border line with new end points per call.
void drop_border_line(geometry::planar::TileShape* p_shape, geometry::planar::Line* p_line)
{
    if (java::narrow<geometry::planar::RegularTileShape*>(p_shape) == nullptr)
        return;
    delete p_line->a;
    delete p_line->b;
    delete p_line->dir;
    delete p_line;
}

void drop_offset_pin_shape(geometry::planar::TileShape* p_offset_shape, geometry::planar::Shape* p_pin_shape)
{
    if (p_offset_shape == p_pin_shape || p_offset_shape == geometry::planar::IntOctagon::EMPTY
            || p_offset_shape == geometry::planar::IntBox::EMPTY || p_offset_shape == geometry::planar::Simplex::EMPTY)
        return;
    if (geometry::planar::IntBox* box = java::narrow<geometry::planar::IntBox*>(p_offset_shape)) {
        delete box->ll;
        delete box->ur;
    } else if (java::narrow<geometry::planar::IntOctagon*>(p_offset_shape) == nullptr) {
        return;
    }
    delete p_offset_shape;
}
}

Pin::Pin(int32_t p_component_no, int32_t p_pin_no, java::Array<int32_t> p_net_no_arr, int32_t p_clearance_type, int32_t p_id_no, board::FixedState* p_fixed_state, board::BasicBoard* p_board) : board::DrillItem(nullptr, p_net_no_arr, p_clearance_type, p_id_no, p_component_no, p_fixed_state, p_board) {
    this->changed_to = this;
    this->precalculated_shapes = nullptr;
    (java::fr_assign(this->pin_no, p_pin_no));
}

Pin::Pin() {
    this->changed_to = this;
    this->precalculated_shapes = nullptr;
}

geometry::planar::Vector* Pin::relative_location() {
    board::Component* component = java::narrow<board::Component*>(this->board->components->get(this->get_component_no()));
    library::Package* lib_package = java::narrow<library::Package*>(component->get_package());
    library::Package_Pin* package_pin = java::narrow<library::Package_Pin*>(lib_package->get_pin(java::fr_num(this->pin_no)));
    geometry::planar::Vector* rel_location = java::narrow<geometry::planar::Vector*>(package_pin->relative_location);
    double component_rotation = java::fr_num(component->get_rotation_in_degree());
    if ((!component->placed_on_front() && !this->board->components->get_flip_style_rotate_first())) {
        (java::fr_assign(rel_location, package_pin->relative_location->mirror_at_y_axis()));
    }
    if (java::fr_eq(java::fr_mod(component_rotation, 90), 0)) {
        int32_t component_ninety_degree_factor = java::fr_num((static_cast<int32_t>(component_rotation) / 90));
        if ((!java::fr_eq(component_ninety_degree_factor, 0))) {
            (java::fr_assign(rel_location, rel_location->turn_90_degree(java::fr_num(component_ninety_degree_factor))));
        }
    } else {
        geometry::planar::FloatPoint* location_approx = java::narrow<geometry::planar::FloatPoint*>(rel_location->to_float());
        (java::fr_assign(location_approx, location_approx->rotate(java::fr_num(java::lang::Math::toRadians(component_rotation)), java::narrow<geometry::planar::FloatPoint*>(geometry::planar::FloatPoint::ZERO))));
        (java::fr_assign(rel_location, location_approx->round()->difference_by(geometry::planar::Point::ZERO)));
    }
    if ((!component->placed_on_front() && this->board->components->get_flip_style_rotate_first())) {
        (java::fr_assign(rel_location, rel_location->mirror_at_y_axis()));
    }
    return java::narrow<geometry::planar::Vector*>(rel_location);
}

geometry::planar::Point* Pin::get_center() {
    geometry::planar::Point* pin_center = java::narrow<geometry::planar::Point*>(board::DrillItem::get_center());
    if (java::fr_eq(pin_center, nullptr)) {
        board::Component* component = java::narrow<board::Component*>(this->board->components->get(this->get_component_no()));
        (java::fr_assign(pin_center, component->get_location()->translate_by(this->relative_location())));
        library::Padstack* padstack = java::narrow<library::Padstack*>(this->get_padstack());
        int32_t from_layer = java::fr_num(padstack->from_layer());
        int32_t to_layer = java::fr_num(padstack->to_layer());
        geometry::planar::Shape* curr_shape = nullptr;
        for (int32_t i = 0; (java::fr_cmp(i, ((to_layer - from_layer) + 1)) < 0); ++i) {
            (java::fr_assign(curr_shape, this->get_shape(java::fr_num(i))));
            if ((!java::fr_eq(curr_shape, nullptr))) {
                break;
            }
        }
        if (java::fr_eq(curr_shape, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x50\x69\x6e\x3a\x20\x41\x74\x20\x6c\x65\x61\x73\x74\x20\x31\x20\x73\x68\x61\x70\x65\x20\x21\x3d\x20\x6e\x75\x6c\x6c\x20\x65\x78\x70\x65\x63\x74\x65\x64", 38));
        } else         if (!curr_shape->contains_inside(java::narrow<geometry::planar::Point*>(pin_center))) {
            (java::fr_assign(pin_center, curr_shape->centre_of_gravity()->round()));
        }
        this->set_center(java::narrow<geometry::planar::Point*>(pin_center));
    }
    return java::narrow<geometry::planar::Point*>(pin_center);
}

library::Padstack* Pin::get_padstack() {
    board::Component* component = java::narrow<board::Component*>(this->board->components->get(this->get_component_no()));
    if (java::fr_eq(component, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x69\x6e\x2e\x67\x65\x74\x5f\x70\x61\x64\x73\x74\x61\x63\x6b\x3b\x20\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 37));
        return nullptr;
    }
    int32_t padstack_no = java::fr_num(component->get_package()->get_pin(java::fr_num(this->pin_no))->padstack_no);
    return java::narrow<library::Padstack*>(this->board->library->padstacks->get(padstack_no));
}

board::Item* Pin::copy(int32_t p_id_no) {
    java::Array<int32_t> curr_net_no_arr = java::Array<int32_t>(this->net_count());
    for (int32_t i = 0; (java::fr_cmp(i, curr_net_no_arr.length) < 0); ++i) {
        (java::fr_assign(curr_net_no_arr[i], this->get_net_no(java::fr_num(i))));
    }
    return java::narrow<board::Item*>(new board::Pin(this->get_component_no(), this->pin_no, curr_net_no_arr, this->clearance_class_no(), p_id_no, this->get_fixed_state(), board));
}

QString Pin::name() {
    board::Component* component = java::narrow<board::Component*>(this->board->components->get(this->get_component_no()));
    if (java::fr_eq(component, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x69\x6e\x2e\x6e\x61\x6d\x65\x3a\x20\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 29));
        return QString();
    }
    return component->get_package()->get_pin(java::fr_num(this->pin_no))->name;
}

int32_t Pin::get_index_in_package() {
    return java::fr_num(this->pin_no);
}

geometry::planar::Shape* Pin::get_shape(int32_t p_index) {
    library::Padstack* padstack = java::narrow<library::Padstack*>(this->get_padstack());
    if (java::fr_eq(this->precalculated_shapes, nullptr)) {
        (java::fr_assign(this->precalculated_shapes, java::Array<geometry::planar::Shape*>(((padstack->to_layer() - padstack->from_layer()) + 1))));
        board::Component* component = java::narrow<board::Component*>(this->board->components->get(this->get_component_no()));
        if (java::fr_eq(component, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x50\x69\x6e\x2e\x67\x65\x74\x5f\x73\x68\x61\x70\x65\x3a\x20\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 34));
            return nullptr;
        }
        library::Package* lib_package = java::narrow<library::Package*>(component->get_package());
        if (java::fr_eq(lib_package, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x50\x69\x6e\x2e\x67\x65\x74\x5f\x73\x68\x61\x70\x65\x3a\x20\x70\x61\x63\x6b\x61\x67\x65\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 32));
            return nullptr;
        }
        library::Package_Pin* package_pin = java::narrow<library::Package_Pin*>(lib_package->get_pin(java::fr_num(this->pin_no)));
        if (java::fr_eq(package_pin, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x50\x69\x6e\x2e\x67\x65\x74\x5f\x73\x68\x61\x70\x65\x3a\x20\x70\x69\x6e\x5f\x6e\x6f\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 34));
            return nullptr;
        }
        geometry::planar::Vector* rel_location = java::narrow<geometry::planar::Vector*>(package_pin->relative_location);
        double component_rotation = java::fr_num(component->get_rotation_in_degree());
        bool mirror_at_y_axis = java::fr_num((!component->placed_on_front() && !this->board->components->get_flip_style_rotate_first()));
        if (mirror_at_y_axis) {
            (java::fr_assign(rel_location, package_pin->relative_location->mirror_at_y_axis()));
        }
        geometry::planar::Vector* component_translation = java::narrow<geometry::planar::Vector*>(component->get_location()->difference_by(geometry::planar::Point::ZERO));
        for (int32_t index = 0; (java::fr_cmp(index, this->precalculated_shapes.length) < 0); ++index) {
            int32_t padstack_layer = java::fr_num(this->get_padstack_layer(java::fr_num(index)));
            geometry::planar::ConvexShape* curr_shape = java::narrow<geometry::planar::ConvexShape*>(padstack->get_shape(java::fr_num(padstack_layer)));
            if (java::fr_eq(curr_shape, nullptr)) {
                continue;
            }
            double pin_rotation = java::fr_num(package_pin->rotation_in_degree);
            if (java::fr_eq(java::fr_mod(pin_rotation, 90), 0)) {
                int32_t pin_ninety_degree_factor = java::fr_num((static_cast<int32_t>(pin_rotation) / 90));
                if ((!java::fr_eq(pin_ninety_degree_factor, 0))) {
                    (java::fr_assign(curr_shape, java::narrow<geometry::planar::ConvexShape*>(curr_shape->turn_90_degree(pin_ninety_degree_factor, geometry::planar::Point::ZERO))));
                }
            } else {
                (java::fr_assign(curr_shape, java::narrow<geometry::planar::ConvexShape*>(curr_shape->rotate_approx(java::lang::Math::toRadians(pin_rotation), geometry::planar::FloatPoint::ZERO))));
            }
            if (mirror_at_y_axis) {
                (java::fr_assign(curr_shape, java::narrow<geometry::planar::ConvexShape*>(curr_shape->mirror_vertical(geometry::planar::Point::ZERO))));
            }
            geometry::planar::ConvexShape* translated_shape = java::narrow<geometry::planar::ConvexShape*>(java::narrow<geometry::planar::ConvexShape*>(curr_shape->translate_by(rel_location)));
            if (java::fr_eq(java::fr_mod(component_rotation, 90), 0)) {
                int32_t component_ninety_degree_factor = java::fr_num((static_cast<int32_t>(component_rotation) / 90));
                if ((!java::fr_eq(component_ninety_degree_factor, 0))) {
                    (java::fr_assign(translated_shape, java::narrow<geometry::planar::ConvexShape*>(translated_shape->turn_90_degree(component_ninety_degree_factor, geometry::planar::Point::ZERO))));
                }
            } else {
                (java::fr_assign(translated_shape, java::narrow<geometry::planar::ConvexShape*>(translated_shape->rotate_approx(java::lang::Math::toRadians(component_rotation), geometry::planar::FloatPoint::ZERO))));
            }
            if ((!component->placed_on_front() && this->board->components->get_flip_style_rotate_first())) {
                (java::fr_assign(translated_shape, java::narrow<geometry::planar::ConvexShape*>(translated_shape->mirror_vertical(geometry::planar::Point::ZERO))));
            }
            (java::fr_assign(this->precalculated_shapes[index], java::narrow<geometry::planar::ConvexShape*>(translated_shape->translate_by(component_translation))));
        }
    }
    return java::narrow<geometry::planar::Shape*>(this->precalculated_shapes[p_index]);
}

int32_t Pin::get_padstack_layer(int32_t p_index) {
    library::Padstack* padstack = java::narrow<library::Padstack*>(this->get_padstack());
    board::Component* component = java::narrow<board::Component*>(this->board->components->get(this->get_component_no()));
    int32_t padstack_layer;
    if ((component->placed_on_front() || padstack->placed_absolute)) {
        (java::fr_assign(padstack_layer, (p_index + this->first_layer())));
    } else {
        (java::fr_assign(padstack_layer, (((padstack->board_layer_count() - p_index) - this->first_layer()) - 1)));
    }
    return java::fr_num(padstack_layer);
}

java::util::Collection<board::Pin_TraceExitRestriction*>* Pin::get_trace_exit_restrictions(int32_t p_layer) {
    java::util::Collection<board::Pin_TraceExitRestriction*>* result = java::narrow<java::util::Collection<board::Pin_TraceExitRestriction*>*>(new java::util::LinkedList<board::Pin_TraceExitRestriction*>());
    int32_t padstack_layer = java::fr_num(this->get_padstack_layer(java::fr_num((p_layer - this->first_layer()))));
    double pad_xy_factor = java::fr_num(1.5);
    board::Component* component = java::narrow<board::Component*>(this->board->components->get(this->get_component_no()));
    if ((!java::fr_eq(component, nullptr))) {
        if ((java::fr_cmp(component->get_package()->pin_count(), 3) <= 0)) {
            (pad_xy_factor *= 2);
        }
    }
    java::util::Collection<geometry::planar::Direction*>* padstack_exit_directions = java::narrow<java::util::Collection<geometry::planar::Direction*>*>(this->get_padstack()->get_trace_exit_directions(java::fr_num(padstack_layer), java::fr_num(pad_xy_factor)));
    if (padstack_exit_directions->isEmpty()) {
        delete padstack_exit_directions;
        return java::narrow<java::util::Collection<board::Pin_TraceExitRestriction*>*>(result);
    }
    if (java::fr_eq(component, nullptr)) {
        delete padstack_exit_directions;
        return java::narrow<java::util::Collection<board::Pin_TraceExitRestriction*>*>(result);
    }
    geometry::planar::Shape* curr_shape = java::narrow<geometry::planar::Shape*>(this->get_shape(java::fr_num((p_layer - this->first_layer()))));
    if ((java::fr_eq(curr_shape, nullptr) || !(java::narrow<geometry::planar::TileShape*>(curr_shape) != nullptr))) {
        delete padstack_exit_directions;
        return java::narrow<java::util::Collection<board::Pin_TraceExitRestriction*>*>(result);
    }
    geometry::planar::TileShape* pad_shape = java::narrow<geometry::planar::TileShape*>(java::narrow<geometry::planar::TileShape*>(curr_shape));
    double component_rotation = java::fr_num(component->get_rotation_in_degree());
    geometry::planar::Point* pin_center = java::narrow<geometry::planar::Point*>(this->get_center());
    geometry::planar::FloatPoint* center_approx = java::narrow<geometry::planar::FloatPoint*>(pin_center->to_float());
    for (auto* fr_fe_curr_padstack_exit_direction : java::iterate(padstack_exit_directions)) {
        geometry::planar::Direction* curr_padstack_exit_direction = java::narrow<geometry::planar::Direction*>(fr_fe_curr_padstack_exit_direction);
{
        library::Package* lib_package = java::narrow<library::Package*>(component->get_package());
        if (java::fr_eq(lib_package, nullptr)) {
            continue;
        }
        library::Package_Pin* package_pin = java::narrow<library::Package_Pin*>(lib_package->get_pin(java::fr_num(this->pin_no)));
        if (java::fr_eq(package_pin, nullptr)) {
            continue;
        }
        double curr_rotation_in_degree = java::fr_num((component_rotation + package_pin->rotation_in_degree));
        geometry::planar::Direction* curr_exit_direction = nullptr;
        if (java::fr_eq(java::fr_mod(curr_rotation_in_degree, 45), 0)) {
            int32_t fortyfive_degree_factor = java::fr_num((static_cast<int32_t>(curr_rotation_in_degree) / 45));
            (java::fr_assign(curr_exit_direction, curr_padstack_exit_direction->turn_45_degree(java::fr_num(fortyfive_degree_factor))));
        } else {
            double curr_angle_in_radian = java::fr_num((java::lang::Math::toRadians(curr_rotation_in_degree) + curr_padstack_exit_direction->angle_approx()));
            (java::fr_assign(curr_exit_direction, geometry::planar::Direction::get_instance_approx(java::fr_num(curr_angle_in_radian))));
        }
        int32_t intersecting_border_line_no = java::fr_num(pad_shape->intersecting_border_line_no(java::narrow<geometry::planar::Point*>(pin_center), java::narrow<geometry::planar::Direction*>(curr_exit_direction)));
        if ((java::fr_cmp(intersecting_border_line_no, 0) < 0)) {
            java::lang::System::out.println(QString::fromUtf8("\x50\x69\x6e\x2e\x67\x65\x74\x5f\x74\x72\x61\x63\x65\x5f\x65\x78\x69\x74\x5f\x72\x65\x73\x74\x72\x69\x63\x74\x69\x6f\x6e\x73\x3a\x20\x62\x6f\x72\x64\x65\x72\x20\x6c\x69\x6e\x65\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 54));
            if (!is_static_direction(curr_exit_direction) && curr_exit_direction != curr_padstack_exit_direction)
                delete curr_exit_direction;
            continue;
        }
        geometry::planar::Line* curr_exit_line = java::narrow<geometry::planar::Line*>(new geometry::planar::Line(pin_center, curr_exit_direction));
        geometry::planar::Line* curr_border_line = pad_shape->border_line(java::fr_num(intersecting_border_line_no));
        geometry::planar::FloatPoint* nearest_border_point = java::narrow<geometry::planar::FloatPoint*>(curr_exit_line->intersection_approx(curr_border_line));
        drop_border_line(pad_shape, curr_border_line);
        delete curr_exit_line->b;
        delete curr_exit_line;
        board::Pin_TraceExitRestriction* curr_exit_restriction = java::narrow<board::Pin_TraceExitRestriction*>(new board::Pin_TraceExitRestriction(curr_exit_direction, center_approx->distance(java::narrow<geometry::planar::FloatPoint*>(nearest_border_point))));
        delete nearest_border_point;
        result->add(curr_exit_restriction);
    }
    }
    delete center_approx;
    delete padstack_exit_directions;
    return java::narrow<java::util::Collection<board::Pin_TraceExitRestriction*>*>(result);
}

bool Pin::has_trace_exit_restrictions() {
    for (int32_t i = this->first_layer(); (java::fr_cmp(i, this->last_layer()) <= 0); ++i) {
        java::util::Collection<board::Pin_TraceExitRestriction*>* curr_exit_restrictions = java::narrow<java::util::Collection<board::Pin_TraceExitRestriction*>*>(this->get_trace_exit_restrictions(java::fr_num(i)));
        const bool found = java::fr_cmp(curr_exit_restrictions->size(), 0) > 0;
        drop_exit_restrictions(curr_exit_restrictions);
        if (found) {
            return java::fr_num(true);
        }
    }
    return java::fr_num(false);
}

bool Pin::drill_allowed() {
    return java::fr_num(java::fr_eq(this->first_layer(), this->last_layer()));
}

bool Pin::is_obstacle(board::Item* p_other) {
    if ((java::fr_eq(p_other, this) || (java::narrow<board::ObstacleArea*>(p_other) != nullptr))) {
        return java::fr_num(false);
    }
    if (!p_other->shares_net(java::narrow<board::Item*>(this))) {
        return java::fr_num(true);
    }
    if ((java::narrow<board::Trace*>(p_other) != nullptr)) {
        return java::fr_num(false);
    }
    if (((this->drill_allowed() && (java::narrow<board::Via*>(p_other) != nullptr)) && java::narrow<board::Via*>(p_other)->attach_allowed)) {
        return java::fr_num(false);
    }
    return java::fr_num(true);
}

void Pin::turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole) {
    this->set_center(java::narrow<geometry::planar::Point*>(nullptr));
    this->clear_derived_data();
}

void Pin::rotate_approx(double p_angle_in_degree, geometry::planar::FloatPoint* p_pole) {
    this->set_center(java::narrow<geometry::planar::Point*>(nullptr));
    this->clear_derived_data();
}

void Pin::change_placement_side(geometry::planar::IntPoint* p_pole) {
    this->set_center(java::narrow<geometry::planar::Point*>(nullptr));
    this->clear_derived_data();
}

void Pin::clear_derived_data() {
    board::DrillItem::clear_derived_data();
    (java::fr_assign(this->precalculated_shapes, nullptr));
}

java::util::TreeSet<board::Pin*>* Pin::get_swappable_pins() {
    java::util::TreeSet<board::Pin*>* result = java::narrow<java::util::TreeSet<board::Pin*>*>(new java::util::TreeSet<board::Pin*>());
    board::Component* component = java::narrow<board::Component*>(this->board->components->get(this->get_component_no()));
    if (java::fr_eq(component, nullptr)) {
        return java::narrow<java::util::TreeSet<board::Pin*>*>(result);
    }
    library::LogicalPart* logical_part = java::narrow<library::LogicalPart*>(component->get_logical_part());
    if (java::fr_eq(logical_part, nullptr)) {
        return java::narrow<java::util::TreeSet<board::Pin*>*>(result);
    }
    library::LogicalPart_PartPin* this_part_pin = java::narrow<library::LogicalPart_PartPin*>(logical_part->get_pin(java::fr_num(this->pin_no)));
    if (java::fr_eq(this_part_pin, nullptr)) {
        return java::narrow<java::util::TreeSet<board::Pin*>*>(result);
    }
    if ((java::fr_cmp(this_part_pin->gate_pin_swap_code, 0) <= 0)) {
        return java::narrow<java::util::TreeSet<board::Pin*>*>(result);
    }
    for (int32_t i = 0; (java::fr_cmp(i, logical_part->pin_count()) < 0); ++i) {
        if (java::fr_eq(i, this->pin_no)) {
            continue;
        }
        library::LogicalPart_PartPin* curr_part_pin = java::narrow<library::LogicalPart_PartPin*>(logical_part->get_pin(java::fr_num(i)));
        if ((((!java::fr_eq(curr_part_pin, nullptr)) && java::fr_eq(curr_part_pin->gate_pin_swap_code, this_part_pin->gate_pin_swap_code)) && ((curr_part_pin->gate_name) == (this_part_pin->gate_name)))) {
            board::Pin* curr_swappeble_pin = java::narrow<board::Pin*>(this->board->get_pin(java::fr_num(this->get_component_no()), java::fr_num(curr_part_pin->pin_no)));
            if ((!java::fr_eq(curr_swappeble_pin, nullptr))) {
                result->add(curr_swappeble_pin);
            } else {
                java::lang::System::out.println(QString::fromUtf8("\x50\x69\x6e\x2e\x67\x65\x74\x5f\x73\x77\x61\x70\x70\x61\x62\x6c\x65\x5f\x70\x69\x6e\x73\x3a\x20\x73\x77\x61\x70\x70\x61\x62\x6c\x65\x20\x70\x69\x6e\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 47));
            }
        }
    }
    return java::narrow<java::util::TreeSet<board::Pin*>*>(result);
}

bool Pin::is_selected_by_filter(board::ItemSelectionFilter* p_filter) {
    if (!this->is_selected_by_fixed_filter(java::narrow<board::ItemSelectionFilter*>(p_filter))) {
        return java::fr_num(false);
    }
    return java::fr_num(p_filter->is_selected(java::narrow<board::ItemSelectionFilter_SelectableChoices*>(board::ItemSelectionFilter_SelectableChoices::PINS)));
}

java::Array<java::awt::Color> Pin::get_draw_colors(boardgraphics::GraphicsContext* p_graphics_context) {
    java::Array<java::awt::Color> result;
    if ((java::fr_cmp(this->net_count(), 0) > 0)) {
        (java::fr_assign(result, p_graphics_context->get_pin_colors()));
    } else {
        (java::fr_assign(result, p_graphics_context->get_obstacle_colors()));
    }
    return result;
}

double Pin::get_draw_intensity(boardgraphics::GraphicsContext* p_graphics_context) {
    return java::fr_num(p_graphics_context->get_pin_color_intensity());
}

bool Pin::swap(board::Pin* p_other) {
    if (((java::fr_cmp(this->net_count(), 1) > 0) || (java::fr_cmp(p_other->net_count(), 1) > 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x69\x6e\x2e\x73\x77\x61\x70\x20\x6e\x6f\x74\x20\x79\x65\x74\x20\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x64\x20\x66\x6f\x72\x20\x70\x69\x6e\x73\x20\x62\x65\x6c\x6f\x6e\x67\x69\x6e\x67\x20\x74\x6f\x20\x6d\x6f\x72\x65\x20\x74\x68\x61\x6e\x20\x31\x20\x6e\x65\x74\x20", 67));
        return java::fr_num(false);
    }
    int32_t this_net_no;
    if ((java::fr_cmp(this->net_count(), 0) > 0)) {
        (java::fr_assign(this_net_no, this->get_net_no(java::fr_num(0))));
    } else {
        (java::fr_assign(this_net_no, 0));
    }
    int32_t other_net_no;
    if ((java::fr_cmp(p_other->net_count(), 0) > 0)) {
        (java::fr_assign(other_net_no, p_other->get_net_no(java::fr_num(0))));
    } else {
        (java::fr_assign(other_net_no, 0));
    }
    this->assign_net_no(java::fr_num(other_net_no));
    p_other->assign_net_no(java::fr_num(this_net_no));
    board::Pin* tmp = java::narrow<board::Pin*>(this->changed_to);
    (java::fr_assign(this->changed_to, p_other->changed_to));
    (java::fr_assign(p_other->changed_to, tmp));
    return java::fr_num(true);
}

board::Pin* Pin::get_changed_to() {
    return java::narrow<board::Pin*>(this->changed_to);
}

bool Pin::write(java::io::ObjectOutputStream* p_stream) {
    try {
    p_stream->writeObject(this);
    } catch (java::io::IOException* e) {
    return java::fr_num(false);
    }
    return java::fr_num(true);
}

bool Pin::is_placed_on_front() {
    bool result = java::fr_num(true);
    board::Component* component = java::narrow<board::Component*>(this->board->components->get(this->get_component_no()));
    if ((!java::fr_eq(component, nullptr))) {
        (java::fr_assign(result, component->placed_on_front()));
    }
    return java::fr_num(result);
}

double Pin::get_min_width(int32_t p_layer) {
    int32_t padstack_layer = java::fr_num(this->get_padstack_layer(java::fr_num((p_layer - this->first_layer()))));
    geometry::planar::Shape* padstack_shape = java::narrow<geometry::planar::Shape*>(this->get_padstack()->get_shape(java::fr_num(padstack_layer)));
    if (java::fr_eq(padstack_shape, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x69\x6e\x2e\x67\x65\x74\x5f\x6d\x69\x6e\x5f\x77\x69\x64\x74\x68\x3a\x20\x70\x61\x64\x73\x74\x61\x63\x6b\x5f\x73\x68\x61\x70\x65\x20\x69\x73\x20\x6e\x75\x6c\x6c", 41));
        return java::fr_num(0);
    }
    geometry::planar::IntBox* padstack_bounding_box = java::narrow<geometry::planar::IntBox*>(padstack_shape->bounding_box());
    if (java::fr_eq(padstack_bounding_box, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x69\x6e\x2e\x67\x65\x74\x5f\x6d\x69\x6e\x5f\x77\x69\x64\x74\x68\x3a\x20\x70\x61\x64\x73\x74\x61\x63\x6b\x5f\x62\x6f\x75\x6e\x64\x69\x6e\x67\x5f\x62\x6f\x78\x20\x69\x73\x20\x6e\x75\x6c\x6c", 48));
        return java::fr_num(0);
    }
    return java::fr_num(padstack_bounding_box->min_width());
}

int32_t Pin::get_trace_neckdown_halfwidth(int32_t p_layer) {
    double result = java::fr_num(java::lang::Math::max(((0.5 * this->get_min_width(java::fr_num(p_layer))) - 1), 1));
    return java::fr_num(static_cast<int32_t>(result));
}

double Pin::get_max_width(int32_t p_layer) {
    int32_t padstack_layer = java::fr_num(this->get_padstack_layer(java::fr_num((p_layer - this->first_layer()))));
    geometry::planar::Shape* padstack_shape = java::narrow<geometry::planar::Shape*>(this->get_padstack()->get_shape(java::fr_num(padstack_layer)));
    if (java::fr_eq(padstack_shape, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x69\x6e\x2e\x67\x65\x74\x5f\x6d\x61\x78\x5f\x77\x69\x64\x74\x68\x3a\x20\x70\x61\x64\x73\x74\x61\x63\x6b\x5f\x73\x68\x61\x70\x65\x20\x69\x73\x20\x6e\x75\x6c\x6c", 41));
        return java::fr_num(0);
    }
    geometry::planar::IntBox* padstack_bounding_box = java::narrow<geometry::planar::IntBox*>(padstack_shape->bounding_box());
    if (java::fr_eq(padstack_bounding_box, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x69\x6e\x2e\x67\x65\x74\x5f\x6d\x61\x78\x5f\x77\x69\x64\x74\x68\x3a\x20\x70\x61\x64\x73\x74\x61\x63\x6b\x5f\x62\x6f\x75\x6e\x64\x69\x6e\x67\x5f\x62\x6f\x78\x20\x69\x73\x20\x6e\x75\x6c\x6c", 48));
        return java::fr_num(0);
    }
    return java::fr_num(padstack_bounding_box->max_width());
}

void Pin::print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x62\x6f\x61\x72\x64\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x4f\x62\x6a\x65\x63\x74\x49\x6e\x66\x6f\x50\x61\x6e\x65\x6c", 31), p_locale);
    p_window->append_bold((resources.getString(QString::fromUtf8("\x70\x69\x6e", 3)) + QString::fromUtf8("\x3a\x20", 2)));
    p_window->append((resources.getString(QString::fromUtf8("\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x5f\x32", 11)) + QString::fromUtf8("\x20", 1)));
    board::Component* component = java::narrow<board::Component*>(this->board->components->get(this->get_component_no()));
    p_window->append(component->name, resources.getString(QString::fromUtf8("\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x5f\x69\x6e\x66\x6f", 14)), java::narrow<board::ObjectInfoPanel_Printable*>(component));
    p_window->append(((QString::fromUtf8("\x2c\x20", 2) + resources.getString(QString::fromUtf8("\x70\x69\x6e\x5f\x32", 5))) + QString::fromUtf8("\x20", 1)));
    p_window->append(component->get_package()->get_pin(java::fr_num(this->pin_no))->name);
    p_window->append(((QString::fromUtf8("\x2c\x20", 2) + resources.getString(QString::fromUtf8("\x70\x61\x64\x73\x74\x61\x63\x6b", 8))) + QString::fromUtf8("\x20", 1)));
    library::Padstack* padstack = java::narrow<library::Padstack*>(this->get_padstack());
    p_window->append(padstack->name, resources.getString(QString::fromUtf8("\x70\x61\x64\x73\x74\x61\x63\x6b\x5f\x69\x6e\x66\x6f", 13)), java::narrow<board::ObjectInfoPanel_Printable*>(padstack));
    p_window->append(((QString::fromUtf8("\x20", 1) + resources.getString(QString::fromUtf8("\x61\x74", 2))) + QString::fromUtf8("\x20", 1)));
    p_window->append(this->get_center()->to_float());
    this->print_connectable_item_info(java::narrow<board::ObjectInfoPanel*>(p_window), java::fr_deref(p_locale));
    p_window->newline();
}

geometry::planar::Direction* Pin::calc_nearest_exit_restriction_direction(geometry::planar::Polyline* p_trace_polyline, int32_t p_trace_half_width, int32_t p_layer) {
    java::util::Collection<board::Pin_TraceExitRestriction*>* trace_exit_restrictions = java::narrow<java::util::Collection<board::Pin_TraceExitRestriction*>*>(this->get_trace_exit_restrictions(java::fr_num(p_layer)));
    if (trace_exit_restrictions->isEmpty()) {
        return nullptr;
    }
    geometry::planar::Shape* pin_shape = java::narrow<geometry::planar::Shape*>(this->get_shape(java::fr_num((p_layer - this->first_layer()))));
    geometry::planar::Point* pin_center = java::narrow<geometry::planar::Point*>(this->get_center());
    if (!(java::narrow<geometry::planar::TileShape*>(pin_shape) != nullptr)) {
        return nullptr;
    }
    double edge_to_turn_dist = java::fr_num(this->board->rules->get_pin_edge_to_turn_dist());
    if ((java::fr_cmp(edge_to_turn_dist, 0) < 0)) {
        return nullptr;
    }
    geometry::planar::TileShape* offset_pin_shape = java::narrow<geometry::planar::TileShape*>(java::narrow<geometry::planar::TileShape*>(java::narrow<geometry::planar::TileShape*>(pin_shape)->offset((edge_to_turn_dist + p_trace_half_width))));
    java::Array<java::Array<int32_t>> entries = offset_pin_shape->entrance_points(java::narrow<geometry::planar::Polyline*>(p_trace_polyline));
    if (java::fr_eq(entries.length, 0)) {
        return nullptr;
    }
    java::Array<int32_t> latest_entry_tuple = entries[(entries.length - 1)];
    geometry::planar::FloatPoint* trace_entry_location_approx = java::narrow<geometry::planar::FloatPoint*>(p_trace_polyline->arr[latest_entry_tuple[0]]->intersection_approx(java::narrow<geometry::planar::Line*>(offset_pin_shape->border_line(java::fr_num(latest_entry_tuple[1])))));
    double min_exit_corner_distance = java::fr_num(java::lang::Double::MAX_VALUE);
    geometry::planar::FloatPoint* nearest_exit_corner = nullptr;
    geometry::planar::Direction* pin_exit_direction = nullptr;
    double TOLERANCE = java::fr_num(1);
    for (auto* fr_fe_curr_exit_restriction : java::iterate(trace_exit_restrictions)) {
        board::Pin_TraceExitRestriction* curr_exit_restriction = java::narrow<board::Pin_TraceExitRestriction*>(fr_fe_curr_exit_restriction);
{
        int32_t curr_intersecting_border_line_no = java::fr_num(offset_pin_shape->intersecting_border_line_no(java::narrow<geometry::planar::Point*>(pin_center), java::narrow<geometry::planar::Direction*>(curr_exit_restriction->direction)));
        geometry::planar::Line* curr_pin_exit_ray = java::narrow<geometry::planar::Line*>(new geometry::planar::Line(pin_center, curr_exit_restriction->direction));
        geometry::planar::FloatPoint* curr_exit_corner = java::narrow<geometry::planar::FloatPoint*>(curr_pin_exit_ray->intersection_approx(java::narrow<geometry::planar::Line*>(offset_pin_shape->border_line(java::fr_num(curr_intersecting_border_line_no)))));
        double curr_exit_corner_distance = java::fr_num(curr_exit_corner->distance_square(java::narrow<geometry::planar::FloatPoint*>(trace_entry_location_approx)));
        bool new_nearest_corner_found = java::fr_num(false);
        if ((java::fr_cmp((curr_exit_corner_distance + TOLERANCE), min_exit_corner_distance) < 0)) {
            (java::fr_assign(new_nearest_corner_found, true));
        } else         if ((java::fr_cmp(curr_exit_corner_distance, (min_exit_corner_distance + TOLERANCE)) < 0)) {
            for (int32_t i = 1; (java::fr_cmp(i, p_trace_polyline->corner_count()) < 0); ++i) {
                geometry::planar::FloatPoint* curr_trace_corner = java::narrow<geometry::planar::FloatPoint*>(p_trace_polyline->corner_approx(java::fr_num(i)));
                double curr_trace_corner_distance = java::fr_num(curr_trace_corner->distance_square(java::narrow<geometry::planar::FloatPoint*>(curr_exit_corner)));
                double old_trace_corner_distance = java::fr_num(curr_trace_corner->distance_square(java::narrow<geometry::planar::FloatPoint*>(nearest_exit_corner)));
                if ((java::fr_cmp((curr_trace_corner_distance + TOLERANCE), old_trace_corner_distance) < 0)) {
                    (java::fr_assign(new_nearest_corner_found, true));
                    break;
                } else                 if ((java::fr_cmp(curr_trace_corner_distance, (old_trace_corner_distance + TOLERANCE)) > 0)) {
                    break;
                }
            }
        }
        if (new_nearest_corner_found) {
            (java::fr_assign(min_exit_corner_distance, curr_exit_corner_distance));
            (java::fr_assign(pin_exit_direction, curr_exit_restriction->direction));
            (java::fr_assign(nearest_exit_corner, curr_exit_corner));
        }
    }
    }
    return java::narrow<geometry::planar::Direction*>(pin_exit_direction);
}

geometry::planar::FloatPoint* Pin::nearest_trace_exit_corner(geometry::planar::FloatPoint* p_from_point, int32_t p_trace_half_width, int32_t p_layer) {
    java::util::Collection<board::Pin_TraceExitRestriction*>* trace_exit_restrictions = java::narrow<java::util::Collection<board::Pin_TraceExitRestriction*>*>(this->get_trace_exit_restrictions(java::fr_num(p_layer)));
    if (trace_exit_restrictions->isEmpty()) {
        drop_exit_restrictions(trace_exit_restrictions);
        return nullptr;
    }
    geometry::planar::Shape* pin_shape = java::narrow<geometry::planar::Shape*>(this->get_shape(java::fr_num((p_layer - this->first_layer()))));
    geometry::planar::Point* pin_center = java::narrow<geometry::planar::Point*>(this->get_center());
    if (!(java::narrow<geometry::planar::TileShape*>(pin_shape) != nullptr)) {
        drop_exit_restrictions(trace_exit_restrictions);
        return nullptr;
    }
    double edge_to_turn_dist = java::fr_num(this->board->rules->get_pin_edge_to_turn_dist());
    if ((java::fr_cmp(edge_to_turn_dist, 0) < 0)) {
        drop_exit_restrictions(trace_exit_restrictions);
        return nullptr;
    }
    geometry::planar::TileShape* offset_pin_shape = java::narrow<geometry::planar::TileShape*>(java::narrow<geometry::planar::TileShape*>(java::narrow<geometry::planar::TileShape*>(pin_shape)->offset((edge_to_turn_dist + p_trace_half_width))));
    double min_exit_corner_distance = java::fr_num(java::lang::Double::MAX_VALUE);
    geometry::planar::FloatPoint* nearest_exit_corner = nullptr;
    for (auto* fr_fe_curr_exit_restriction : java::iterate(trace_exit_restrictions)) {
        board::Pin_TraceExitRestriction* curr_exit_restriction = java::narrow<board::Pin_TraceExitRestriction*>(fr_fe_curr_exit_restriction);
{
        int32_t curr_intersecting_border_line_no = java::fr_num(offset_pin_shape->intersecting_border_line_no(java::narrow<geometry::planar::Point*>(pin_center), java::narrow<geometry::planar::Direction*>(curr_exit_restriction->direction)));
        geometry::planar::Line* curr_pin_exit_ray = java::narrow<geometry::planar::Line*>(new geometry::planar::Line(pin_center, curr_exit_restriction->direction));
        geometry::planar::Line* curr_border_line = offset_pin_shape->border_line(java::fr_num(curr_intersecting_border_line_no));
        geometry::planar::FloatPoint* curr_exit_corner = java::narrow<geometry::planar::FloatPoint*>(curr_pin_exit_ray->intersection_approx(curr_border_line));
        drop_border_line(offset_pin_shape, curr_border_line);
        delete curr_pin_exit_ray->b;
        delete curr_pin_exit_ray;
        double curr_exit_corner_distance = java::fr_num(curr_exit_corner->distance_square(java::narrow<geometry::planar::FloatPoint*>(p_from_point)));
        if ((java::fr_cmp(curr_exit_corner_distance, min_exit_corner_distance) < 0)) {
            (java::fr_assign(min_exit_corner_distance, curr_exit_corner_distance));
            delete nearest_exit_corner;
            (java::fr_assign(nearest_exit_corner, curr_exit_corner));
        } else {
            delete curr_exit_corner;
        }
    }
    }
    drop_offset_pin_shape(offset_pin_shape, pin_shape);
    drop_exit_restrictions(trace_exit_restrictions);
    return java::narrow<geometry::planar::FloatPoint*>(nearest_exit_corner);
}

Pin_TraceExitRestriction::Pin_TraceExitRestriction(geometry::planar::Direction* p_direction, double p_min_length) {
    (java::fr_assign(this->direction, p_direction));
    (java::fr_assign(this->min_length, p_min_length));
}
}
