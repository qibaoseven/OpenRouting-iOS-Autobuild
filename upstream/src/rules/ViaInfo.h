#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "board/ObjectInfoPanel.h"
namespace rules {
class ViaInfo : public virtual java::lang::Object, public virtual board::ObjectInfoPanel_Printable {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777187LL;
    ViaInfo(QString p_name, library::Padstack* p_padstack, int32_t p_clearance_class, bool p_drill_to_smd_allowed, rules::BoardRules* p_board_rules);
    virtual QString get_name();
    virtual void set_name(QString p_name);
    QString toString() override;
    virtual library::Padstack* get_padstack();
    virtual void set_padstack(library::Padstack* p_padstack);
    virtual int32_t get_clearance_class();
    virtual void set_clearance_class(int32_t p_clearance_class);
    virtual bool attach_smd_allowed();
    virtual void set_attach_smd_allowed(bool p_attach_smd_allowed);
    virtual int32_t compareTo(rules::ViaInfo* p_other);
    virtual void print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale);
    QString name{};
    library::Padstack* padstack = nullptr;
    int32_t clearance_class = 0;
    bool attach_smd_allowed_ = false;
    rules::BoardRules* board_rules = nullptr;
    ViaInfo() = default;
    virtual ~ViaInfo() = default;
};
}
