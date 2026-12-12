#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "designformats/specctra/ScopeKeyword.h"
namespace designformats { namespace specctra {
class Wiring : public designformats::specctra::ScopeKeyword {
public:
    Wiring();
    virtual bool read_scope(designformats::specctra::ReadScopeParameter* p_par);
    static void write_scope(designformats::specctra::WriteScopeParameter* p_par);
    static void write_via_scope(designformats::specctra::WriteScopeParameter* p_par, board::Via* p_via);
    static void write_wire_scope(designformats::specctra::WriteScopeParameter* p_par, board::Trace* p_wire);
    static void write_conduction_area_scope(designformats::specctra::WriteScopeParameter* p_par, board::ConductionArea* p_conduction_area);
    static void write_net(rules::Net* p_net, datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier_type);
    static void write_fixed_state(datastructures::IndentFileWriter* p_file, board::FixedState* p_fixed_state);
    virtual board::Item* read_wire_scope(designformats::specctra::ReadScopeParameter* p_par);
    virtual void try_correct_net(board::Item* p_item);
    static java::util::Collection<rules::Net*>* get_subnets(designformats::specctra::Net_Id* p_net_id, rules::BoardRules* p_rules);
    virtual bool read_via_scope(designformats::specctra::ReadScopeParameter* p_par);
    static bool via_exists(geometry::planar::IntPoint* p_location, library::Padstack* p_padstack, java::Array<int32_t> p_net_no_arr, board::BasicBoard* p_board);
    static board::FixedState* calc_fixed(designformats::specctra::Scanner* p_scanner);
    static designformats::specctra::Net_Id* read_net_id(designformats::specctra::Scanner* p_scanner);
    using designformats::specctra::ScopeKeyword::read_scope;
    virtual ~Wiring() = default;
};
}}
