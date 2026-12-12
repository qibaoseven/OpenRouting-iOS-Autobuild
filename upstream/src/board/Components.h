#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace board {
class Components : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777246LL;
    virtual board::Component* add(QString p_name, geometry::planar::Point* p_location, double p_rotation_in_degree, bool p_on_front, library::Package* p_package_front, library::Package* p_package_back, bool p_position_fixed);
    virtual board::Component* add(geometry::planar::Point* p_location, double p_rotation, bool p_on_front, library::Package* p_package);
    virtual board::Component* get(QString p_name);
    virtual board::Component* get(int32_t p_component_no);
    virtual int32_t count();
    virtual void generate_snapshot();
    virtual bool undo(board::BoardObservers* p_observers);
    virtual bool redo(board::BoardObservers* p_observers);
    virtual void restore_component_arr_from_undo_list(board::BoardObservers* p_observers);
    virtual void move(int32_t p_component_no, geometry::planar::Vector* p_vector);
    virtual void turn_90_degree(int32_t p_component_no, int32_t p_factor, geometry::planar::IntPoint* p_pole);
    virtual void rotate(int32_t p_component_no, double p_rotation_in_degree, geometry::planar::IntPoint* p_pole);
    virtual void change_side(int32_t p_component_no, geometry::planar::IntPoint* p_pole);
    virtual void set_flip_style_rotate_first(bool p_value);
    virtual bool get_flip_style_rotate_first();
    datastructures::UndoableObjects* undo_list = nullptr;
    java::util::Vector<board::Component*>* component_arr = nullptr;
    bool flip_style_rotate_first = false;
    Components();
    virtual ~Components() = default;
};
}
