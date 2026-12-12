#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "board/ObjectInfoPanel.h"
#include "datastructures/UndoableObjects.h"
namespace board {
class Component : public virtual java::lang::Object, public virtual datastructures::UndoableObjects_Storable, public virtual board::ObjectInfoPanel_Printable {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777249LL;
    Component(QString p_name, geometry::planar::Point* p_location, double p_rotation_in_degree, bool p_on_front, library::Package* p_package_front, library::Package* p_package_back, int32_t p_no, bool p_position_fixed);
    virtual geometry::planar::Point* get_location();
    virtual double get_rotation_in_degree();
    virtual bool is_placed();
    virtual bool placed_on_front();
    virtual void translate_by(geometry::planar::Vector* p_vector);
    virtual void turn_90_degree(int32_t p_factor, geometry::planar::IntPoint* p_pole);
    virtual void rotate(double p_angle_in_degree, geometry::planar::IntPoint* p_pole, bool p_flip_style_rotate_first);
    virtual void change_side(geometry::planar::IntPoint* p_pole);
    virtual int32_t compareTo(java::lang::Object* p_other);
    virtual board::Component* clone();
    QString toString() override;
    virtual library::LogicalPart* get_logical_part();
    virtual void set_logical_part(library::LogicalPart* p_logical_part);
    virtual void print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale);
    virtual library::Package* get_package();
    QString name{};
    geometry::planar::Point* location = nullptr;
    double rotation_in_degree = 0;
    library::LogicalPart* logical_part = nullptr;
    bool on_front = false;
    library::Package* lib_package_front = nullptr;
    library::Package* lib_package_back = nullptr;
    int32_t no = 0;
    bool position_fixed = false;
    Component();
    virtual ~Component() = default;
};
}
