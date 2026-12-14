#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "designformats/specctra/ScopeKeyword.h"
namespace designformats { namespace specctra {
class Network : public designformats::specctra::ScopeKeyword {
public:
    Network();
    virtual bool read_scope(designformats::specctra::ReadScopeParameter* p_par);
    static void write_scope(designformats::specctra::WriteScopeParameter* p_par);
    static void write_via_infos(rules::BoardRules* p_rules, datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier_type);
    static void write_via_rules(rules::BoardRules* p_rules, datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier_type);
    static void write_net_classes(designformats::specctra::WriteScopeParameter* p_par);
    static void write_net_class(rules::NetClass* p_net_class, designformats::specctra::WriteScopeParameter* p_par);
    static void write_circuit(rules::NetClass* p_net_class, designformats::specctra::WriteScopeParameter* p_par);
    virtual bool read_net_scope(designformats::specctra::Scanner* p_scanner, designformats::specctra::NetList* p_net_list, board::RoutingBoard* p_board, designformats::specctra::CoordinateTransform* p_coordinate_transform, designformats::specctra::LayerStructure* p_layer_structure, java::util::Locale p_locale, designformats::specctra::ReadScopeParameter* p_par);
    static java::util::Collection<java::util::Collection<designformats::specctra::Net_Pin*>*>* create_ordered_subnets(java::util::Collection<designformats::specctra::Net_Pin*>* p_pin_list);
    static bool read_net_pins(designformats::specctra::Scanner* p_scanner, java::util::Collection<designformats::specctra::Net_Pin*>* p_pin_list);
    static rules::ViaInfo* read_via_info(designformats::specctra::Scanner* p_scanner, board::BasicBoard* p_board);
    static java::util::Collection<QString>* read_via_rule(designformats::specctra::Scanner* p_scanner, board::BasicBoard* p_board);
    static void insert_via_infos(java::util::Collection<rules::ViaInfo*>* p_via_infos, board::RoutingBoard* p_board, bool p_attach_allowed);
    static void create_default_via_infos(board::BasicBoard* p_board, rules::NetClass* p_net_class, bool p_attach_allowed);
    static void insert_via_rules(java::util::Collection<java::util::Collection<QString>*>* p_via_rules, board::BasicBoard* p_board);
    static bool add_via_rule(java::util::Collection<QString>* p_name_list, board::BasicBoard* p_board);
    static void insert_net_classes(java::util::Collection<designformats::specctra::NetClass*>* p_net_classes, designformats::specctra::ReadScopeParameter* p_par);
    static void insert_net_class(designformats::specctra::NetClass* p_class, designformats::specctra::LayerStructure* p_layer_structure, board::BasicBoard* p_board, designformats::specctra::CoordinateTransform* p_coordinate_transform, bool p_via_at_smd_allowed);
    static void insert_class_pairs(java::util::Collection<designformats::specctra::NetClass_ClassClass*>* p_class_classes, designformats::specctra::ReadScopeParameter* p_par);
    static void insert_class_pair_info(designformats::specctra::NetClass_ClassClass* p_class_class, rules::NetClass* p_first_class, rules::NetClass* p_second_class, board::BasicBoard* p_board, designformats::specctra::CoordinateTransform* p_coordinate_transform);
    static void add_mixed_clearance_rule(rules::ClearanceMatrix* p_clearance_matrix, rules::NetClass* p_first_class, rules::NetClass* p_second_class, designformats::specctra::Rule_ClearanceRule* p_clearance_rule, int32_t p_layer_no, designformats::specctra::CoordinateTransform* p_coordinate_transform);
    static void create_default_clearance_classes(rules::NetClass* p_net_class, rules::ClearanceMatrix* p_clearance_matrix);
    static void create_via_rule(java::util::Collection<QString>* p_use_via, rules::NetClass* p_net_class, board::BasicBoard* p_board, bool p_attach_allowed);
    static void create_active_trace_layers(java::util::Collection<QString>* p_use_layer, designformats::specctra::LayerStructure* p_layer_structure, rules::NetClass* p_net_class);
    static void add_clearance_rule(rules::ClearanceMatrix* p_clearance_matrix, rules::NetClass* p_net_class, designformats::specctra::Rule_ClearanceRule* p_rule, int32_t p_layer_no, designformats::specctra::CoordinateTransform* p_coordinate_transform);
    static int32_t get_clearance_class(rules::ClearanceMatrix* p_clearance_matrix, rules::NetClass* p_net_class, QString p_item_class_name);
    static void insert_compoments(designformats::specctra::ReadScopeParameter* p_par);
    static bool insert_logical_parts(designformats::specctra::ReadScopeParameter* p_par);
    static library::Package* search_lib_package(QString p_part_name, java::util::Collection<designformats::specctra::PartLibrary_LogicalPartMapping*>* p_logical_part_mappings, board::BasicBoard* p_board);
    static void insert_component(designformats::specctra::ComponentPlacement_ComponentLocation* p_location, QString p_lib_key, designformats::specctra::ReadScopeParameter* p_par);
    using designformats::specctra::ScopeKeyword::read_scope;
    virtual ~Network() = default;
};
}}
