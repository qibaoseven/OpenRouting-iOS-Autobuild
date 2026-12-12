#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "designformats/specctra/ScopeKeyword.h"
namespace designformats { namespace specctra {
class Component : public designformats::specctra::ScopeKeyword {
public:
    Component();
    virtual bool read_scope(designformats::specctra::ReadScopeParameter* p_par);
    static designformats::specctra::ComponentPlacement* read_scope(designformats::specctra::Scanner* p_scanner);
    static void write_scope(designformats::specctra::WriteScopeParameter* p_par, board::Component* p_component);
    static void write_pin_info(designformats::specctra::WriteScopeParameter* p_par, board::Component* p_component, int32_t p_pin_no);
    static void write_keepout_infos(designformats::specctra::WriteScopeParameter* p_par, board::Component* p_component);
    static board::ObstacleArea* get_keepout(board::BasicBoard* p_board, int32_t p_component_no, QString p_name);
    static designformats::specctra::ComponentPlacement_ComponentLocation* read_place_scope(designformats::specctra::Scanner* p_scanner);
    static designformats::specctra::ComponentPlacement_ItemClearanceInfo* read_item_clearance_info(designformats::specctra::Scanner* p_scanner);
    static bool read_lock_type(designformats::specctra::Scanner* p_scanner);
    using designformats::specctra::ScopeKeyword::read_scope;
    virtual ~Component() = default;
};
}}
