#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "board/ObjectInfoPanel.h"
namespace rules {
class ViaInfos : public virtual java::lang::Object, public virtual board::ObjectInfoPanel_Printable {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777180LL;
    virtual bool add(rules::ViaInfo* p_via_info);
    virtual int32_t count();
    virtual rules::ViaInfo* get(int32_t p_no);
    virtual rules::ViaInfo* get(QString p_name);
    virtual bool name_exists(QString p_name);
    virtual bool remove(rules::ViaInfo* p_via_info);
    virtual void print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale);
    java::util::LinkedList<rules::ViaInfo*>* list = nullptr;
    ViaInfos();
    virtual ~ViaInfos() = default;
};
}
