#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "board/ObjectInfoPanel.h"
namespace library {
class Padstack : public virtual java::lang::Object, public virtual board::ObjectInfoPanel_Printable {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777183LL;
    Padstack(QString p_name, int32_t p_no, java::Array<geometry::planar::ConvexShape*> p_shapes, bool p_is_drilllable, bool p_placed_absolute, library::Padstacks* p_padstack_list);
    virtual int32_t compareTo(library::Padstack* p_other);
    virtual geometry::planar::ConvexShape* get_shape(int32_t p_layer);
    virtual int32_t from_layer();
    virtual int32_t to_layer();
    virtual int32_t board_layer_count();
    QString toString() override;
    virtual java::util::Collection<geometry::planar::Direction*>* get_trace_exit_directions(int32_t p_layer, double p_factor);
    virtual void print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale);
    java::Array<geometry::planar::ConvexShape*> shapes{};
    QString name{};
    int32_t no = 0;
    bool attach_allowed = false;
    bool placed_absolute = false;
    library::Padstacks* padstack_list = nullptr;
    Padstack() = default;
    virtual ~Padstack() = default;
};
}
