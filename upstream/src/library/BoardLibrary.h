#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace library {
class BoardLibrary : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777195LL;
    BoardLibrary(library::Padstacks* p_padstacks, library::Packages* p_packages);
    BoardLibrary();
    virtual void set_via_padstacks(java::Array<library::Padstack*> p_padstacks);
    virtual int32_t via_padstack_count();
    virtual library::Padstack* get_via_padstack(int32_t p_no);
    virtual library::Padstack* get_via_padstack(QString p_name);
    virtual java::Array<library::Padstack*> get_via_padstacks();
    virtual bool add_via_padstack(library::Padstack* p_padstack);
    virtual bool remove_via_padstack(library::Padstack* p_padstack, board::BasicBoard* p_board);
    virtual library::Padstack* get_mirrored_via_padstack(library::Padstack* p_via_padstack);
    virtual bool is_used(library::Padstack* p_padstack, board::BasicBoard* p_board);
    library::Padstacks* padstacks = nullptr;
    library::Packages* packages = nullptr;
    library::LogicalParts* logical_parts = nullptr;
    java::util::LinkedList<library::Padstack*>* via_padstacks = nullptr;
    virtual ~BoardLibrary() = default;
};
}
