#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "board/ObjectInfoPanel.h"
namespace rules {
class ViaRule : public virtual java::lang::Object, public virtual board::ObjectInfoPanel_Printable {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777186LL;
    static rules::ViaRule* EMPTY;
    ViaRule(QString p_name);
    virtual void append_via(rules::ViaInfo* p_via);
    virtual bool remove_via(rules::ViaInfo* p_via);
    virtual int32_t via_count();
    virtual rules::ViaInfo* get_via(int32_t p_index);
    QString toString() override;
    virtual bool contains(rules::ViaInfo* p_via_info);
    virtual bool contains_padstack(library::Padstack* p_padstack);
    virtual rules::ViaInfo* get_layer_range(int32_t p_from_layer, int32_t p_to_layer);
    virtual bool swap(rules::ViaInfo* p_1, rules::ViaInfo* p_2);
    virtual void print_info(board::ObjectInfoPanel* p_window, java::util::Locale p_locale);
    QString name{};
    java::util::LinkedList<rules::ViaInfo*>* list = nullptr;
    ViaRule();
    virtual ~ViaRule() = default;
};
}
