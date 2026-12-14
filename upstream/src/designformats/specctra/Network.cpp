#include "designformats/specctra/Network.h"

#include <iostream>
#include "designformats/specctra/fr_package.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/Point.h"
#include "geometry/planar/Vector.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"
#include "rules/BoardRules.h"
#include "rules/DefaultItemClearanceClasses.h"
#include "board/RoutingBoard.h"
#include "board/FixedState.h"
#include "board/BasicBoard.h"
#include "board/Component.h"
#include "board/Pin.h"
#include "board/RoutingBoard.h"
#include "rules/DefaultItemClearanceClasses.h"
#include "rules/DefaultItemClearanceClasses.h"
#include "rules/NetClass.h"
#include "rules/Net.h"
#include "rules/ViaRule.h"
#include "rules/ViaInfo.h"
#include "rules/ClearanceMatrix.h"
#include "rules/BoardRules.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"
#include "library/LogicalPart.h"
#include "library/LogicalPart.h"
#include "library/Package.h"
#include "library/Package.h"
#include "library/Package.h"
#include "library/Padstack.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/Vector.h"
#include "geometry/planar/Point.h"
#include "rules/BoardRules.h"
#include "rules/ClearanceMatrix.h"
#include "rules/Nets.h"
#include "rules/Net.h"
#include "rules/NetClass.h"
#include "board/BoardObservers.h"
#include "board/ItemSelectionFilter.h"
#include "library/Padstack.h"
#include "rules/ViaInfos.h"
#include "rules/NetClasses.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/FloatPoint.h"
#include "board/Layer.h"
#include "board/BasicBoard.h"
#include "board/LayerStructure.h"
#include "board/Components.h"
#include "board/Communication.h"
#include "library/BoardLibrary.h"
#include "library/Padstacks.h"
#include "library/Packages.h"
#include "library/Package.h"
#include "library/LogicalParts.h"
#include "library/LogicalPart.h"
#include "board/RoutingBoard.h"
#include "board/FixedState.h"
#include "board/SearchTreeManager.h"
#include "board/ShapeSearchTree.h"
#include "board/ConductionArea.h"
#include "board/Item.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Direction.h"
#include "geometry/planar/IntPoint.h"
#include "rules/ViaInfo.h"
#include "rules/ViaRule.h"
#include "interactive/BoardHandling.h"
#include "interactive/Settings.h"
#include "interactive/AutorouteSettings.h"
#include "interactive/ScreenMessages.h"
#include "interactive/RatsNest.h"
#include "board/CoordinateTransform.h"
#include "boardgraphics/GraphicsContext.h"
#include "gui/BoardPanel.h"
#include "gui/BoardFrame.h"
#include "boardgraphics/CoordinateTransform.h"
#include "designformats/specctra/CoordinateTransform.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"

namespace designformats { namespace specctra {
Network::Network() : designformats::specctra::ScopeKeyword(QString::fromUtf8("\x6e\x65\x74\x77\x6f\x72\x6b", 7)) {

}

bool Network::read_scope(designformats::specctra::ReadScopeParameter* p_par) {
    java::util::Collection<designformats::specctra::NetClass*>* classes = java::narrow<java::util::Collection<designformats::specctra::NetClass*>*>(new java::util::LinkedList<designformats::specctra::NetClass*>());
    java::util::Collection<designformats::specctra::NetClass_ClassClass*>* class_class_list = java::narrow<java::util::Collection<designformats::specctra::NetClass_ClassClass*>*>(new java::util::LinkedList<designformats::specctra::NetClass_ClassClass*>());
    java::util::Collection<rules::ViaInfo*>* via_infos = java::narrow<java::util::Collection<rules::ViaInfo*>*>(new java::util::LinkedList<rules::ViaInfo*>());
    java::util::Collection<java::util::Collection<QString>*>* via_rules = java::narrow<java::util::Collection<java::util::Collection<QString>*>*>(new java::util::LinkedList<java::util::Collection<QString>*>());
    java::lang::Object* next_token = nullptr;
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        try {
        (java::fr_assign(next_token, p_par->scanner->next_token()));
        } catch (java::io::IOException* e) {
        java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 42));
        java::lang::System::out.println(e);
        return java::fr_num(false);
        }
        if (java::fr_eq(next_token, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x65\x6e\x64\x20\x6f\x66\x20\x66\x69\x6c\x65", 42));
            return java::fr_num(false);
        }
        if (java::fr_eq(next_token, CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(prev_token, OPEN_BRACKET)) {
            if (java::fr_eq(next_token, designformats::specctra::Keyword::NET)) {
                this->read_net_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner), java::narrow<designformats::specctra::NetList*>(p_par->netlist), java::narrow<board::RoutingBoard*>(p_par->board_handling->get_routing_board()), java::narrow<designformats::specctra::CoordinateTransform*>(p_par->coordinate_transform), java::narrow<designformats::specctra::LayerStructure*>(p_par->layer_structure), java::fr_deref(p_par->board_handling->get_locale()), java::narrow<designformats::specctra::ReadScopeParameter*>(p_par));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::VIA)) {
                rules::ViaInfo* curr_via_info = java::narrow<rules::ViaInfo*>(this->read_via_info(java::narrow<designformats::specctra::Scanner*>(p_par->scanner), java::narrow<board::BasicBoard*>(p_par->board_handling->get_routing_board())));
                if (java::fr_eq(curr_via_info, nullptr)) {
                    return java::fr_num(false);
                }
                via_infos->add(curr_via_info);
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::VIA_RULE)) {
                java::util::Collection<QString>* curr_via_rule = java::narrow<java::util::Collection<QString>*>(this->read_via_rule(java::narrow<designformats::specctra::Scanner*>(p_par->scanner), java::narrow<board::BasicBoard*>(p_par->board_handling->get_routing_board())));
                if (java::fr_eq(curr_via_rule, nullptr)) {
                    return java::fr_num(false);
                }
                via_rules->add(curr_via_rule);
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::CLASS)) {
                designformats::specctra::NetClass* curr_class = java::narrow<designformats::specctra::NetClass*>(designformats::specctra::NetClass::read_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner)));
                if (java::fr_eq(curr_class, nullptr)) {
                    return java::fr_num(false);
                }
                classes->add(curr_class);
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::CLASS_CLASS)) {
                designformats::specctra::NetClass_ClassClass* curr_class_class = java::narrow<designformats::specctra::NetClass_ClassClass*>(designformats::specctra::NetClass::read_class_class_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner)));
                if (java::fr_eq(curr_class_class, nullptr)) {
                    return java::fr_num(false);
                }
                class_class_list->add(curr_class_class);
            } else {
                this->skip_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner));
            }
        }
    }
    std::cerr << "network: scope read, inserting via infos\n";
    this->insert_via_infos(via_infos, java::narrow<board::RoutingBoard*>(p_par->board_handling->get_routing_board()), java::fr_num(p_par->via_at_smd_allowed));
    std::cerr << "network: inserting via rules\n";
    this->insert_via_rules(via_rules, java::narrow<board::BasicBoard*>(p_par->board_handling->get_routing_board()));
    std::cerr << "network: inserting net classes\n";
    this->insert_net_classes(classes, java::narrow<designformats::specctra::ReadScopeParameter*>(p_par));
    {
        // Per-net width rules win over the class default, so they land after the
        // (class ...) scopes have been inserted and the default class exists.
        for (int32_t i = 0; i < p_par->deferred_width_net_names.size(); ++i) {
            const QString& net_name = p_par->deferred_width_net_names[i];
            int32_t trace_halfwidth = p_par->deferred_width_net_values[i];
            board::RoutingBoard* board = java::narrow<board::RoutingBoard*>(p_par->board_handling->get_routing_board());
            rules::NetClass* default_net_rule = java::narrow<rules::NetClass*>(board->rules->get_default_net_class());
            if (default_net_rule == nullptr) {
                std::cerr << "network: no default class while applying width rules, skipped\n";
                continue;
            }
            rules::NetClass* net_rule = java::narrow<rules::NetClass*>(board->rules->net_classes->find(trace_halfwidth, java::fr_num(default_net_rule->get_trace_clearance_class()), java::narrow<rules::ViaRule*>(default_net_rule->get_via_rule())));
            if (java::fr_eq(net_rule, nullptr)) {
                net_rule = java::narrow<rules::NetClass*>(board->rules->get_new_net_class(java::fr_deref(p_par->board_handling->get_locale())));
            }
            if (net_rule == nullptr) {
                std::cerr << "network: could not create a class for width " << trace_halfwidth << "\n";
                continue;
            }
            net_rule->set_trace_half_width(java::fr_num(trace_halfwidth));
            java::util::Collection<rules::Net*>* board_nets = java::narrow<java::util::Collection<rules::Net*>*>(board->rules->nets->get(net_name));
            int32_t applied = 0;
            for (auto* fr_fe_net : java::iterate(board_nets)) {
                rules::Net* board_net = java::narrow<rules::Net*>(fr_fe_net);
                board_net->set_class(java::narrow<rules::NetClass*>(net_rule));
                applied = applied + 1;
            }
            std::cerr << "network: net [" << net_name.toStdString() << "] half width "
                      << trace_halfwidth << " applied to " << applied << " subnet(s)\n";
        }
    }
    std::cerr << "network: inserting class pairs\n";
    this->insert_class_pairs(class_class_list, java::narrow<designformats::specctra::ReadScopeParameter*>(p_par));
    std::cerr << "network: insert stages done\n";
    if (p_par->board_handling->get_routing_board()->library->packages == nullptr) {
        // (library can appear after (network; the packages are created there.
        // Insert the placements once the whole file has been read instead of
        // dereferencing a null package list here.
        std::cerr << "network: package library not read yet, deferring components\n";
        p_par->components_deferred = true;
    } else {
        this->insert_compoments(java::narrow<designformats::specctra::ReadScopeParameter*>(p_par));
    }
    this->insert_logical_parts(java::narrow<designformats::specctra::ReadScopeParameter*>(p_par));
    return java::fr_num(true);
}

void Network::write_scope(designformats::specctra::WriteScopeParameter* p_par) {
    p_par->file->start_scope();
    p_par->file->write(QString::fromUtf8("\x6e\x65\x74\x77\x6f\x72\x6b", 7));
    java::util::Collection<board::Pin*>* board_pins = java::narrow<java::util::Collection<board::Pin*>*>(p_par->board->get_pins());
    for (int32_t i = 1; (java::fr_cmp(i, p_par->board->rules->nets->max_net_no()) <= 0); ++i) {
        designformats::specctra::Net::write_scope(java::narrow<designformats::specctra::WriteScopeParameter*>(p_par), java::narrow<rules::Net*>(p_par->board->rules->nets->get(i)), board_pins);
    }
    Network::write_via_infos(java::narrow<rules::BoardRules*>(p_par->board->rules), java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<datastructures::IdentifierType*>(p_par->identifier_type));
    Network::write_via_rules(java::narrow<rules::BoardRules*>(p_par->board->rules), java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<datastructures::IdentifierType*>(p_par->identifier_type));
    Network::write_net_classes(java::narrow<designformats::specctra::WriteScopeParameter*>(p_par));
    p_par->file->end_scope();
}

void Network::write_via_infos(rules::BoardRules* p_rules, datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier_type) {
    for (int32_t i = 0; (java::fr_cmp(i, p_rules->via_infos->count()) < 0); ++i) {
        rules::ViaInfo* curr_via = java::narrow<rules::ViaInfo*>(p_rules->via_infos->get(i));
        p_file->start_scope();
        p_file->write(QString::fromUtf8("\x76\x69\x61\x20", 4));
        p_file->new_line();
        p_identifier_type->write(curr_via->get_name(), java::narrow<java::io::OutputStreamWriter*>(p_file));
        p_file->write(QString::fromUtf8("\x20", 1));
        p_identifier_type->write(curr_via->get_padstack()->name, java::narrow<java::io::OutputStreamWriter*>(p_file));
        p_file->write(QString::fromUtf8("\x20", 1));
        p_identifier_type->write(p_rules->clearance_matrix->get_name(java::fr_num(curr_via->get_clearance_class())), java::narrow<java::io::OutputStreamWriter*>(p_file));
        if (curr_via->attach_smd_allowed()) {
            p_file->write(QString::fromUtf8("\x20\x61\x74\x74\x61\x63\x68", 7));
        }
        p_file->end_scope();
    }
}

void Network::write_via_rules(rules::BoardRules* p_rules, datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier_type) {
    for (auto* fr_fe_curr_rule : java::iterate(p_rules->via_rules)) {
        rules::ViaRule* curr_rule = java::narrow<rules::ViaRule*>(fr_fe_curr_rule);
{
        p_file->start_scope();
        p_file->write(QString::fromUtf8("\x76\x69\x61\x5f\x72\x75\x6c\x65", 8));
        p_file->new_line();
        p_identifier_type->write(curr_rule->name, java::narrow<java::io::OutputStreamWriter*>(p_file));
        for (int32_t i = 0; (java::fr_cmp(i, curr_rule->via_count()) < 0); ++i) {
            p_file->write(QString::fromUtf8("\x20", 1));
            p_identifier_type->write(curr_rule->get_via(java::fr_num(i))->get_name(), java::narrow<java::io::OutputStreamWriter*>(p_file));
        }
        p_file->end_scope();
    }
    }
}

void Network::write_net_classes(designformats::specctra::WriteScopeParameter* p_par) {
    for (int32_t i = 0; (java::fr_cmp(i, p_par->board->rules->net_classes->count()) < 0); ++i) {
        Network::write_net_class(java::narrow<rules::NetClass*>(p_par->board->rules->net_classes->get(i)), java::narrow<designformats::specctra::WriteScopeParameter*>(p_par));
    }
}

void Network::write_net_class(rules::NetClass* p_net_class, designformats::specctra::WriteScopeParameter* p_par) {
    p_par->file->start_scope();
    p_par->file->write(QString::fromUtf8("\x63\x6c\x61\x73\x73\x20", 6));
    p_par->identifier_type->write(p_net_class->get_name(), java::narrow<java::io::OutputStreamWriter*>(p_par->file));
    int32_t nets_per_row = java::fr_num(8);
    int32_t net_counter = java::fr_num(0);
    for (int32_t i = 1; (java::fr_cmp(i, p_par->board->rules->nets->max_net_no()) <= 0); ++i) {
        if (java::fr_eq(p_par->board->rules->nets->get(i)->get_class(), p_net_class)) {
            if (java::fr_eq(java::fr_mod(net_counter, nets_per_row), 0)) {
                p_par->file->new_line();
            } else {
                p_par->file->write(QString::fromUtf8("\x20", 1));
            }
            p_par->identifier_type->write(p_par->board->rules->nets->get(i)->name, java::narrow<java::io::OutputStreamWriter*>(p_par->file));
            ++net_counter;
        }
    }
    designformats::specctra::Rule::write_item_clearance_class(p_par->board->rules->clearance_matrix->get_name(java::fr_num(p_net_class->get_trace_clearance_class())), java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<datastructures::IdentifierType*>(p_par->identifier_type));
    p_par->file->new_line();
    p_par->file->write(QString::fromUtf8("\x28\x76\x69\x61\x5f\x72\x75\x6c\x65\x20", 10));
    p_par->file->write(p_net_class->get_via_rule()->name);
    p_par->file->write(QString::fromUtf8("\x29", 1));
    designformats::specctra::Rule::write_scope(java::narrow<rules::NetClass*>(p_net_class), java::narrow<designformats::specctra::WriteScopeParameter*>(p_par));
    Network::write_circuit(java::narrow<rules::NetClass*>(p_net_class), java::narrow<designformats::specctra::WriteScopeParameter*>(p_par));
    if (!p_net_class->get_pull_tight()) {
        p_par->file->new_line();
        p_par->file->write(QString::fromUtf8("\x28\x70\x75\x6c\x6c\x5f\x74\x69\x67\x68\x74\x20\x6f\x66\x66\x29", 16));
    }
    if (p_net_class->is_shove_fixed()) {
        p_par->file->new_line();
        p_par->file->write(QString::fromUtf8("\x28\x73\x68\x6f\x76\x65\x5f\x66\x69\x78\x65\x64\x20\x6f\x6e\x29", 16));
    }
    p_par->file->end_scope();
}

void Network::write_circuit(rules::NetClass* p_net_class, designformats::specctra::WriteScopeParameter* p_par) {
    double min_trace_length = java::fr_num(p_net_class->get_minimum_trace_length());
    double max_trace_length = java::fr_num(p_net_class->get_maximum_trace_length());
    p_par->file->start_scope();
    p_par->file->write(QString::fromUtf8("\x63\x69\x72\x63\x75\x69\x74\x20", 8));
    p_par->file->new_line();
    p_par->file->write(QString::fromUtf8("\x28\x75\x73\x65\x5f\x6c\x61\x79\x65\x72", 10));
    int32_t layer_count = java::fr_num(p_net_class->layer_count());
    for (int32_t i = 0; (java::fr_cmp(i, layer_count) < 0); ++i) {
        if (p_net_class->is_active_routing_layer(java::fr_num(i))) {
            p_par->file->write(QString::fromUtf8("\x20", 1));
            p_par->file->write(p_par->board->layer_structure->arr[i]->name);
        }
    }
    p_par->file->write(QString::fromUtf8("\x29", 1));
    if (((java::fr_cmp(min_trace_length, 0) > 0) || (java::fr_cmp(max_trace_length, 0) > 0))) {
        p_par->file->new_line();
        p_par->file->write(QString::fromUtf8("\x28\x6c\x65\x6e\x67\x74\x68\x20", 8));
        java::lang::Double* transformed_max_length = nullptr;
        if ((java::fr_cmp(max_trace_length, 0) <= 0)) {
            (java::fr_assign(transformed_max_length, static_cast<double>(-1)));
        } else {
            (java::fr_assign(transformed_max_length, p_par->coordinate_transform->board_to_dsn(max_trace_length)));
        }
        p_par->file->write(transformed_max_length->toString());
        p_par->file->write(QString::fromUtf8("\x20", 1));
        java::lang::Double* transformed_min_length = nullptr;
        if ((java::fr_cmp(min_trace_length, 0) <= 0)) {
            (java::fr_assign(transformed_min_length, static_cast<double>(0)));
        } else {
            (java::fr_assign(transformed_min_length, p_par->coordinate_transform->board_to_dsn(min_trace_length)));
        }
        p_par->file->write(transformed_min_length->toString());
        p_par->file->write(QString::fromUtf8("\x29", 1));
    }
    p_par->file->end_scope();
}

bool Network::read_net_scope(designformats::specctra::Scanner* p_scanner, designformats::specctra::NetList* p_net_list, board::RoutingBoard* p_board, designformats::specctra::CoordinateTransform* p_coordinate_transform, designformats::specctra::LayerStructure* p_layer_structure, java::util::Locale p_locale, designformats::specctra::ReadScopeParameter* p_par) {
    java::lang::Object* next_token = nullptr;
    try {
    (java::fr_assign(next_token, p_scanner->next_token()));
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x72\x65\x61\x64\x5f\x6e\x65\x74\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x77\x68\x69\x6c\x65\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 52));
    return java::fr_num(false);
    }
    if (!java::is_string(next_token)) {
        java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x72\x65\x61\x64\x5f\x6e\x65\x74\x5f\x73\x63\x6f\x70\x65\x3a\x20\x53\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 39));
        return java::fr_num(false);
    }
    QString net_name = java::as_string(next_token);
    std::cerr << "network: net [" << net_name.toStdString() << "]\n";
    int32_t subnet_number = java::fr_num(1);
    try {
    (java::fr_assign(next_token, p_scanner->next_token()));
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x72\x65\x61\x64\x5f\x6e\x65\x74\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x77\x68\x69\x6c\x65\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 52));
    return java::fr_num(false);
    }
    bool scope_is_empty = java::fr_num(java::fr_eq(next_token, CLOSED_BRACKET));
    if ((java::narrow<java::lang::Integer*>(next_token) != nullptr)) {
        (java::fr_assign(subnet_number, java::narrow<java::lang::Integer*>(next_token)->intValue()));
    }
    bool pin_order_found = java::fr_num(false);
    java::util::Collection<designformats::specctra::Net_Pin*>* pin_list = java::narrow<java::util::Collection<designformats::specctra::Net_Pin*>*>(new java::util::LinkedList<designformats::specctra::Net_Pin*>());
    java::util::Collection<designformats::specctra::Rule*>* net_rules = java::narrow<java::util::Collection<designformats::specctra::Rule*>*>(new java::util::LinkedList<designformats::specctra::Rule*>());
    java::util::Collection<java::util::Collection<designformats::specctra::Net_Pin*>*>* subnet_pin_lists = java::narrow<java::util::Collection<java::util::Collection<designformats::specctra::Net_Pin*>*>*>(new java::util::LinkedList<java::util::Collection<designformats::specctra::Net_Pin*>*>());
    if (!scope_is_empty) {
        for (; ; ) {
            java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
            try {
            (java::fr_assign(next_token, p_scanner->next_token()));
            } catch (java::io::IOException* e) {
            java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x72\x65\x61\x64\x5f\x6e\x65\x74\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 46));
            return java::fr_num(false);
            }
            if (java::fr_eq(next_token, nullptr)) {
                java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x72\x65\x61\x64\x5f\x6e\x65\x74\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x65\x6e\x64\x20\x6f\x66\x20\x66\x69\x6c\x65", 46));
                return java::fr_num(false);
            }
            if (java::fr_eq(next_token, CLOSED_BRACKET)) {
                break;
            }
            if (java::fr_eq(prev_token, OPEN_BRACKET)) {
                if (java::fr_eq(next_token, designformats::specctra::Keyword::PINS)) {
                    if (!this->read_net_pins(java::narrow<designformats::specctra::Scanner*>(p_scanner), pin_list)) {
                        return java::fr_num(false);
                    }
                } else                 if (java::fr_eq(next_token, designformats::specctra::Keyword::ORDER)) {
                    (java::fr_assign(pin_order_found, true));
                    if (!this->read_net_pins(java::narrow<designformats::specctra::Scanner*>(p_scanner), pin_list)) {
                        return java::fr_num(false);
                    }
                } else                 if (java::fr_eq(next_token, designformats::specctra::Keyword::FROMTO)) {
                    java::util::TreeSet<designformats::specctra::Net_Pin*>* curr_subnet_pin_list = java::narrow<java::util::TreeSet<designformats::specctra::Net_Pin*>*>(new java::util::TreeSet<designformats::specctra::Net_Pin*>());
                    if (!this->read_net_pins(java::narrow<designformats::specctra::Scanner*>(p_scanner), curr_subnet_pin_list)) {
                        return java::fr_num(false);
                    }
                    subnet_pin_lists->add(curr_subnet_pin_list);
                } else                 if (java::fr_eq(next_token, designformats::specctra::Keyword::RULE)) {
                    net_rules->addAll(designformats::specctra::Rule::read_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner)));
                } else                 if (java::fr_eq(next_token, designformats::specctra::Keyword::LAYER_RULE)) {
                    java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x61\x72\x6b\x2e\x72\x65\x61\x64\x5f\x6e\x65\x74\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6c\x61\x79\x65\x72\x5f\x72\x75\x6c\x65\x20\x6e\x6f\x74\x20\x79\x65\x74\x20\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x64", 54));
                    this->skip_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner));
                } else {
                    this->skip_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner));
                }
            }
        }
    }
    if (subnet_pin_lists->isEmpty()) {
        if (pin_order_found) {
            (java::fr_assign(subnet_pin_lists, this->create_ordered_subnets(pin_list)));
        } else {
            subnet_pin_lists->add(pin_list);
        }
    }
    for (auto* fr_fe_curr_pin_list : java::iterate(subnet_pin_lists)) {
        java::util::Collection<designformats::specctra::Net_Pin*>* curr_pin_list = java::narrow<java::util::Collection<designformats::specctra::Net_Pin*>*>(fr_fe_curr_pin_list);
{
        designformats::specctra::Net_Id* net_id = java::narrow<designformats::specctra::Net_Id*>(new designformats::specctra::Net_Id(net_name, subnet_number));
        if (!p_net_list->contains(java::narrow<designformats::specctra::Net_Id*>(net_id))) {
            designformats::specctra::Net* new_net = java::narrow<designformats::specctra::Net*>(p_net_list->add_net(java::narrow<designformats::specctra::Net_Id*>(net_id)));
            bool contains_plane = java::fr_num(p_layer_structure->contains_plane(net_name));
            if ((!java::fr_eq(new_net, nullptr))) {
                p_board->rules->nets->add(new_net->id->name, java::fr_num(new_net->id->subnet_number), java::fr_num(contains_plane));
            }
        }
        designformats::specctra::Net* curr_subnet = java::narrow<designformats::specctra::Net*>(p_net_list->get_net(java::narrow<designformats::specctra::Net_Id*>(net_id)));
        if (java::fr_eq(curr_subnet, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x72\x65\x61\x64\x5f\x6e\x65\x74\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6e\x65\x74\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64\x20\x69\x6e\x20\x6e\x65\x74\x6c\x69\x73\x74", 48));
            return java::fr_num(false);
        }
        curr_subnet->set_pins(curr_pin_list);
        if (!net_rules->isEmpty()) {
            rules::Net* board_net = java::narrow<rules::Net*>(p_board->rules->nets->get(curr_subnet->id->name, java::fr_num(curr_subnet->id->subnet_number)));
            if (java::fr_eq(board_net, nullptr)) {
                java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x72\x65\x61\x64\x5f\x6e\x65\x74\x5f\x73\x63\x6f\x70\x65\x3a\x20\x62\x6f\x61\x72\x64\x20\x6e\x65\x74\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 43));
                return java::fr_num(false);
            }
            java::util::Iterator<designformats::specctra::Rule*>* it = java::narrow<java::util::Iterator<designformats::specctra::Rule*>*>(net_rules->iterator());
            while (it->hasNext()) {
                    designformats::specctra::Rule* curr_ob = java::narrow<designformats::specctra::Rule*>(java::narrow<designformats::specctra::Rule*>(it->next()));
                    if ((java::narrow<designformats::specctra::Rule_WidthRule*>(curr_ob) != nullptr)) {
                        double wire_width = java::fr_num(java::narrow<designformats::specctra::Rule_WidthRule*>(curr_ob)->value);
                        int32_t trace_halfwidth = java::fr_num(static_cast<int32_t>(java::lang::Math::round((p_coordinate_transform->dsn_to_board(wire_width) / 2))));
                        // Deferred: the net classes from (class ...) are not in
                        // the board yet, and creating the default one here would
                        // dereference a net class list that is still being built.
                        p_par->deferred_width_net_names.append(curr_subnet->id->name);
                        p_par->deferred_width_net_values.append(trace_halfwidth);
                        std::cerr << "network: net [" << curr_subnet->id->name.toStdString()
                                  << "] wants half width " << trace_halfwidth << ", deferred\n";
                    } else {
                        java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x72\x65\x61\x64\x5f\x6e\x65\x74\x5f\x73\x63\x6f\x70\x65\x3a\x20\x52\x75\x6c\x65\x20\x6e\x6f\x74\x20\x79\x65\x74\x20\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x64", 48));
                    }
                }
        }
        ++subnet_number;
    }
    }
    return java::fr_num(true);
}

java::util::Collection<java::util::Collection<designformats::specctra::Net_Pin*>*>* Network::create_ordered_subnets(java::util::Collection<designformats::specctra::Net_Pin*>* p_pin_list) {
    java::util::Collection<java::util::Collection<designformats::specctra::Net_Pin*>*>* result = java::narrow<java::util::Collection<java::util::Collection<designformats::specctra::Net_Pin*>*>*>(new java::util::LinkedList<java::util::Collection<designformats::specctra::Net_Pin*>*>());
    if (p_pin_list->isEmpty()) {
        return java::narrow<java::util::Collection<java::util::Collection<designformats::specctra::Net_Pin*>*>*>(result);
    }
    java::util::Iterator<designformats::specctra::Net_Pin*>* it = java::narrow<java::util::Iterator<designformats::specctra::Net_Pin*>*>(p_pin_list->iterator());
    designformats::specctra::Net_Pin* prev_pin = java::narrow<designformats::specctra::Net_Pin*>(java::narrow<designformats::specctra::Net_Pin*>(it->next()));
    while (it->hasNext()) {
            designformats::specctra::Net_Pin* next_pin = java::narrow<designformats::specctra::Net_Pin*>(java::narrow<designformats::specctra::Net_Pin*>(it->next()));
            java::util::TreeSet<designformats::specctra::Net_Pin*>* curr_subnet_pin_list = java::narrow<java::util::TreeSet<designformats::specctra::Net_Pin*>*>(new java::util::TreeSet<designformats::specctra::Net_Pin*>());
            curr_subnet_pin_list->add(prev_pin);
            curr_subnet_pin_list->add(next_pin);
            result->add(curr_subnet_pin_list);
            (java::fr_assign(prev_pin, next_pin));
        }
    return java::narrow<java::util::Collection<java::util::Collection<designformats::specctra::Net_Pin*>*>*>(result);
}

bool Network::read_net_pins(designformats::specctra::Scanner* p_scanner, java::util::Collection<designformats::specctra::Net_Pin*>* p_pin_list) {
    java::lang::Object* next_token = nullptr;
    for (; ; ) {
        try {
        p_scanner->yybegin(java::fr_num(designformats::specctra::SpecctraFileScanner::COMPONENT_NAME));
        (java::fr_assign(next_token, p_scanner->next_token()));
        } catch (java::io::IOException* e) {
        java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x72\x65\x61\x64\x5f\x6e\x65\x74\x5f\x70\x69\x6e\x73\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x77\x68\x69\x6c\x65\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 51));
        return java::fr_num(false);
        }
        if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            break;
        }
        if (!java::is_string(next_token)) {
            java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x72\x65\x61\x64\x5f\x6e\x65\x74\x5f\x70\x69\x6e\x73\x3a\x20\x53\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 38));
            return java::fr_num(false);
        }
        QString component_name = java::as_string(next_token);
        try {
        p_scanner->yybegin(java::fr_num(designformats::specctra::SpecctraFileScanner::SPEC_CHAR));
        (java::fr_assign(next_token, p_scanner->next_token()));
        p_scanner->yybegin(java::fr_num(designformats::specctra::SpecctraFileScanner::NAME));
        (java::fr_assign(next_token, p_scanner->next_token()));
        } catch (java::io::IOException* e) {
        java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x72\x65\x61\x64\x5f\x6e\x65\x74\x5f\x70\x69\x6e\x73\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x77\x68\x69\x6c\x65\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 51));
        return java::fr_num(false);
        }
        if (!java::is_string(next_token)) {
            java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x72\x65\x61\x64\x5f\x6e\x65\x74\x5f\x70\x69\x6e\x73\x3a\x20\x53\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 38));
            return java::fr_num(false);
        }
        QString pin_name = java::as_string(next_token);
        designformats::specctra::Net_Pin* curr_entry = java::narrow<designformats::specctra::Net_Pin*>(new designformats::specctra::Net_Pin(component_name, pin_name));
        p_pin_list->add(curr_entry);
    }
    return java::fr_num(true);
}

rules::ViaInfo* Network::read_via_info(designformats::specctra::Scanner* p_scanner, board::BasicBoard* p_board) {
    try {
    p_scanner->yybegin(java::fr_num(designformats::specctra::SpecctraFileScanner::NAME));
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    if (!java::is_string(next_token)) {
        java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x72\x65\x61\x64\x5f\x76\x69\x61\x5f\x69\x6e\x66\x6f\x3a\x20\x73\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 38));
        return nullptr;
    }
    QString name = java::as_string(next_token);
    p_scanner->yybegin(java::fr_num(designformats::specctra::SpecctraFileScanner::NAME));
    (java::fr_assign(next_token, p_scanner->next_token()));
    if (!java::is_string(next_token)) {
        java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x72\x65\x61\x64\x5f\x76\x69\x61\x5f\x69\x6e\x66\x6f\x3a\x20\x73\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 38));
        return nullptr;
    }
    QString padstack_name = java::as_string(next_token);
    library::Padstack* via_padstack = java::narrow<library::Padstack*>(p_board->library->get_via_padstack(padstack_name));
    if (java::fr_eq(via_padstack, nullptr)) {
        (java::fr_assign(via_padstack, p_board->library->padstacks->get(padstack_name)));
        if (java::fr_eq(via_padstack, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x72\x65\x61\x64\x5f\x76\x69\x61\x5f\x69\x6e\x66\x6f\x3a\x20\x70\x61\x64\x73\x74\x61\x63\x6b\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 41));
            return nullptr;
        }
        p_board->library->add_via_padstack(java::narrow<library::Padstack*>(via_padstack));
    }
    p_scanner->yybegin(java::fr_num(designformats::specctra::SpecctraFileScanner::NAME));
    (java::fr_assign(next_token, p_scanner->next_token()));
    if (!java::is_string(next_token)) {
        java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x72\x65\x61\x64\x5f\x76\x69\x61\x5f\x69\x6e\x66\x6f\x3a\x20\x73\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 38));
        return nullptr;
    }
    int32_t clearance_class = java::fr_num(p_board->rules->clearance_matrix->get_no(java::as_string(next_token)));
    if ((java::fr_cmp(clearance_class, 0) < 0)) {
        (java::fr_assign(clearance_class, rules::BoardRules::default_clearance_class()));
    }
    bool attach_allowed = java::fr_num(false);
    (java::fr_assign(next_token, p_scanner->next_token()));
    if ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
        if ((!java::fr_eq(next_token, designformats::specctra::Keyword::ATTACH))) {
            java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x72\x65\x61\x64\x5f\x76\x69\x61\x5f\x69\x6e\x66\x6f\x3a\x20\x4b\x65\x79\x77\x6f\x72\x64\x2e\x41\x54\x54\x41\x43\x48\x20\x65\x78\x70\x65\x63\x74\x65\x64", 46));
            return nullptr;
        }
        (java::fr_assign(attach_allowed, true));
        (java::fr_assign(next_token, p_scanner->next_token()));
        if ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
            java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x72\x65\x61\x64\x5f\x76\x69\x61\x5f\x69\x6e\x66\x6f\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 47));
            return nullptr;
        }
    }
    return java::narrow<rules::ViaInfo*>(new rules::ViaInfo(name, via_padstack, clearance_class, attach_allowed, p_board->rules));
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x72\x65\x61\x64\x5f\x76\x69\x61\x5f\x69\x6e\x66\x6f\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x77\x68\x69\x6c\x65\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 51));
    return nullptr;
    }
}

java::util::Collection<QString>* Network::read_via_rule(designformats::specctra::Scanner* p_scanner, board::BasicBoard* p_board) {
    try {
    java::util::Collection<QString>* result = java::narrow<java::util::Collection<QString>*>(new java::util::LinkedList<QString>());
    for (; ; ) {
        p_scanner->yybegin(java::fr_num(designformats::specctra::SpecctraFileScanner::NAME));
        java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
        if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            break;
        }
        if (!java::is_string(next_token)) {
            java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x72\x65\x61\x64\x5f\x76\x69\x61\x5f\x72\x75\x6c\x65\x3a\x20\x73\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 38));
            return nullptr;
        }
        result->add(java::as_string(next_token));
    }
    return java::narrow<java::util::Collection<QString>*>(result);
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x72\x65\x61\x64\x5f\x76\x69\x61\x5f\x72\x75\x6c\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x77\x68\x69\x6c\x65\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 51));
    return nullptr;
    }
}

void Network::insert_via_infos(java::util::Collection<rules::ViaInfo*>* p_via_infos, board::RoutingBoard* p_board, bool p_attach_allowed) {
    if ((java::fr_cmp(p_via_infos->size(), 0) > 0)) {
        for (auto* fr_fe_curr_info : java::iterate(p_via_infos)) {
            rules::ViaInfo* curr_info = java::narrow<rules::ViaInfo*>(fr_fe_curr_info);
{
            p_board->rules->via_infos->add(java::narrow<rules::ViaInfo*>(curr_info));
        }
        }
    } else {
        Network::create_default_via_infos(java::narrow<board::BasicBoard*>(p_board), java::narrow<rules::NetClass*>(p_board->rules->get_default_net_class()), java::fr_num(p_attach_allowed));
    }
}

void Network::create_default_via_infos(board::BasicBoard* p_board, rules::NetClass* p_net_class, bool p_attach_allowed) {
    int32_t cl_class = java::fr_num(p_net_class->default_item_clearance_classes->get(java::narrow<rules::DefaultItemClearanceClasses_ItemClass*>(rules::DefaultItemClearanceClasses_ItemClass::VIA)));
    bool is_default_class = java::fr_num(java::fr_eq(p_net_class, p_board->rules->get_default_net_class()));
    for (int32_t i = 0; (java::fr_cmp(i, p_board->library->via_padstack_count()) < 0); ++i) {
        library::Padstack* curr_padstack = java::narrow<library::Padstack*>(p_board->library->get_via_padstack(i));
        bool attach_allowed = java::fr_num((p_attach_allowed && curr_padstack->attach_allowed));
        QString via_name;
        if (is_default_class) {
            (java::fr_assign(via_name, curr_padstack->name));
        } else {
            (java::fr_assign(via_name, ((curr_padstack->name + designformats::specctra::DsnFile::CLASS_CLEARANCE_SEPARATOR) + p_net_class->get_name())));
        }
        rules::ViaInfo* found_via_info = java::narrow<rules::ViaInfo*>(new rules::ViaInfo(via_name, curr_padstack, cl_class, attach_allowed, p_board->rules));
        p_board->rules->via_infos->add(java::narrow<rules::ViaInfo*>(found_via_info));
    }
}

void Network::insert_via_rules(java::util::Collection<java::util::Collection<QString>*>* p_via_rules, board::BasicBoard* p_board) {
    bool rule_found = java::fr_num(false);
    for (auto* fr_fe_curr_list : java::iterate(p_via_rules)) {
        java::util::Collection<QString>* curr_list = java::narrow<java::util::Collection<QString>*>(fr_fe_curr_list);
{
        if ((java::fr_cmp(curr_list->size(), 2) < 0)) {
            continue;
        }
        if (Network::add_via_rule(curr_list, java::narrow<board::BasicBoard*>(p_board))) {
            (java::fr_assign(rule_found, true));
        }
    }
    }
    if (!rule_found) {
        p_board->rules->create_default_via_rule(java::narrow<rules::NetClass*>(p_board->rules->get_default_net_class()), QString::fromUtf8("\x64\x65\x66\x61\x75\x6c\x74", 7));
    }
    for (int32_t i = 0; (java::fr_cmp(i, p_board->rules->net_classes->count()) < 0); ++i) {
        p_board->rules->net_classes->get(i)->set_via_rule(java::narrow<rules::ViaRule*>(p_board->rules->get_default_via_rule()));
    }
}

bool Network::add_via_rule(java::util::Collection<QString>* p_name_list, board::BasicBoard* p_board) {
    java::util::Iterator<QString>* it = java::narrow<java::util::Iterator<QString>*>(p_name_list->iterator());
    QString rule_name = it->next();
    rules::ViaRule* existing_rule = java::narrow<rules::ViaRule*>(p_board->rules->get_via_rule(rule_name));
    rules::ViaRule* curr_rule = java::narrow<rules::ViaRule*>(new rules::ViaRule(rule_name));
    bool rule_ok = java::fr_num(true);
    while (it->hasNext()) {
            rules::ViaInfo* curr_via = java::narrow<rules::ViaInfo*>(p_board->rules->via_infos->get(it->next()));
            if ((!java::fr_eq(curr_via, nullptr))) {
                curr_rule->append_via(java::narrow<rules::ViaInfo*>(curr_via));
            } else {
                java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x69\x6e\x73\x65\x72\x74\x5f\x76\x69\x61\x5f\x72\x75\x6c\x65\x73\x3a\x20\x76\x69\x61\x5f\x69\x6e\x66\x6f\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 44));
                (java::fr_assign(rule_ok, false));
            }
        }
    if (rule_ok) {
        if ((!java::fr_eq(existing_rule, nullptr))) {
            p_board->rules->via_rules->remove(existing_rule);
        }
        p_board->rules->via_rules->add(curr_rule);
    }
    return java::fr_num(rule_ok);
}

void Network::insert_net_classes(java::util::Collection<designformats::specctra::NetClass*>* p_net_classes, designformats::specctra::ReadScopeParameter* p_par) {
    board::BasicBoard* routing_board = java::narrow<board::BasicBoard*>(p_par->board_handling->get_routing_board());
    for (auto* fr_fe_curr_class : java::iterate(p_net_classes)) {
        designformats::specctra::NetClass* curr_class = java::narrow<designformats::specctra::NetClass*>(fr_fe_curr_class);
{
        std::cerr << "net class: [" << curr_class->name.toStdString() << "] begin\n";
        Network::insert_net_class(java::narrow<designformats::specctra::NetClass*>(curr_class), java::narrow<designformats::specctra::LayerStructure*>(p_par->layer_structure), java::narrow<board::BasicBoard*>(routing_board), java::narrow<designformats::specctra::CoordinateTransform*>(p_par->coordinate_transform), java::fr_num(p_par->via_at_smd_allowed));
    }
    }
}

void Network::insert_net_class(designformats::specctra::NetClass* p_class, designformats::specctra::LayerStructure* p_layer_structure, board::BasicBoard* p_board, designformats::specctra::CoordinateTransform* p_coordinate_transform, bool p_via_at_smd_allowed) {
    std::cerr << "net class: appending to board rules\n";
    rules::NetClass* board_net_class = java::narrow<rules::NetClass*>(p_board->rules->append_net_class(p_class->name));
    std::cerr << "net class: appended, board class=" << (board_net_class != nullptr ? "ok" : "null") << "\n";
    if (board_net_class == nullptr) {
        return;
    }
    if ((!java::fr_eq(p_class->trace_clearance_class, nullptr))) {
        int32_t trace_clearance_class = java::fr_num(p_board->rules->clearance_matrix->get_no(p_class->trace_clearance_class));
        if ((java::fr_cmp(trace_clearance_class, 0) >= 0)) {
            board_net_class->set_trace_clearance_class(java::fr_num(trace_clearance_class));
        } else {
            java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x69\x6e\x73\x65\x72\x74\x5f\x6e\x65\x74\x5f\x63\x6c\x61\x73\x73\x3a\x20\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x20\x63\x6c\x61\x73\x73\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 51));
        }
    }
    if ((!java::fr_eq(p_class->via_rule, nullptr))) {
        rules::ViaRule* via_rule = java::narrow<rules::ViaRule*>(p_board->rules->get_via_rule(p_class->via_rule));
        if ((!java::fr_eq(via_rule, nullptr))) {
            board_net_class->set_via_rule(java::narrow<rules::ViaRule*>(via_rule));
        } else {
            java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x69\x6e\x73\x65\x72\x74\x5f\x6e\x65\x74\x5f\x63\x6c\x61\x73\x73\x3a\x20\x76\x69\x61\x20\x72\x75\x6c\x65\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 44));
        }
    }
    if ((java::fr_cmp(p_class->max_trace_length, 0) > 0)) {
        board_net_class->set_maximum_trace_length(java::fr_num(p_coordinate_transform->dsn_to_board(p_class->max_trace_length)));
    }
    if ((java::fr_cmp(p_class->min_trace_length, 0) > 0)) {
        board_net_class->set_minimum_trace_length(java::fr_num(p_coordinate_transform->dsn_to_board(p_class->min_trace_length)));
    }
    for (auto fr_fe_curr_net_name : java::iterate(p_class->net_list)) {
        QString curr_net_name = java::narrow<QString>(fr_fe_curr_net_name);
{
        java::util::Collection<rules::Net*>* curr_net_list = java::narrow<java::util::Collection<rules::Net*>*>(p_board->rules->nets->get(curr_net_name));
        for (auto* fr_fe_curr_net : java::iterate(curr_net_list)) {
            rules::Net* curr_net = java::narrow<rules::Net*>(fr_fe_curr_net);
{
            curr_net->set_class(java::narrow<rules::NetClass*>(board_net_class));
        }
        }
    }
    }
    std::cerr << "net class: applying rules\n";
    bool clearance_rule_found = java::fr_num(false);
    for (auto* fr_fe_curr_rule : java::iterate(p_class->rules)) {
        designformats::specctra::Rule* curr_rule = java::narrow<designformats::specctra::Rule*>(fr_fe_curr_rule);
{
        if ((java::narrow<designformats::specctra::Rule_WidthRule*>(curr_rule) != nullptr)) {
            int32_t trace_halfwidth = java::fr_num(static_cast<int32_t>(java::lang::Math::round(p_coordinate_transform->dsn_to_board((java::narrow<designformats::specctra::Rule_WidthRule*>(curr_rule)->value / 2)))));
            board_net_class->set_trace_half_width(java::fr_num(trace_halfwidth));
        } else         if ((java::narrow<designformats::specctra::Rule_ClearanceRule*>(curr_rule) != nullptr)) {
            Network::add_clearance_rule(java::narrow<rules::ClearanceMatrix*>(p_board->rules->clearance_matrix), java::narrow<rules::NetClass*>(board_net_class), java::narrow<designformats::specctra::Rule_ClearanceRule*>(java::narrow<designformats::specctra::Rule_ClearanceRule*>(curr_rule)), java::fr_num(-1), java::narrow<designformats::specctra::CoordinateTransform*>(p_coordinate_transform));
            (java::fr_assign(clearance_rule_found, true));
        } else {
            java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x69\x6e\x73\x65\x72\x74\x5f\x6e\x65\x74\x5f\x63\x6c\x61\x73\x73\x3a\x20\x72\x75\x6c\x65\x20\x74\x79\x70\x65\x20\x6e\x6f\x74\x20\x79\x65\x74\x20\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x64", 55));
        }
    }
    }
    for (auto* fr_fe_curr_layer_rule : java::iterate(p_class->layer_rules)) {
        designformats::specctra::Rule_LayerRule* curr_layer_rule = java::narrow<designformats::specctra::Rule_LayerRule*>(fr_fe_curr_layer_rule);
{
        for (auto fr_fe_curr_layer_name : java::iterate(curr_layer_rule->layer_names)) {
            QString curr_layer_name = java::narrow<QString>(fr_fe_curr_layer_name);
{
            int32_t layer_no = java::fr_num(p_board->layer_structure->get_no(curr_layer_name));
            if ((java::fr_cmp(layer_no, 0) < 0)) {
                java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x69\x6e\x73\x65\x72\x74\x5f\x6e\x65\x74\x5f\x63\x6c\x61\x73\x73\x3a\x20\x6c\x61\x79\x65\x72\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 41));
                continue;
            }
            for (auto* fr_fe_curr_rule : java::iterate(curr_layer_rule->rules)) {
                designformats::specctra::Rule* curr_rule = java::narrow<designformats::specctra::Rule*>(fr_fe_curr_rule);
{
                if ((java::narrow<designformats::specctra::Rule_WidthRule*>(curr_rule) != nullptr)) {
                    int32_t trace_halfwidth = java::fr_num(static_cast<int32_t>(java::lang::Math::round(p_coordinate_transform->dsn_to_board((java::narrow<designformats::specctra::Rule_WidthRule*>(curr_rule)->value / 2)))));
                    board_net_class->set_trace_half_width(java::fr_num(layer_no), java::fr_num(trace_halfwidth));
                } else                 if ((java::narrow<designformats::specctra::Rule_ClearanceRule*>(curr_rule) != nullptr)) {
                    Network::add_clearance_rule(java::narrow<rules::ClearanceMatrix*>(p_board->rules->clearance_matrix), java::narrow<rules::NetClass*>(board_net_class), java::narrow<designformats::specctra::Rule_ClearanceRule*>(java::narrow<designformats::specctra::Rule_ClearanceRule*>(curr_rule)), java::fr_num(layer_no), java::narrow<designformats::specctra::CoordinateTransform*>(p_coordinate_transform));
                    (java::fr_assign(clearance_rule_found, true));
                } else {
                    java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x69\x6e\x73\x65\x72\x74\x5f\x6e\x65\x74\x5f\x63\x6c\x61\x73\x73\x3a\x20\x6c\x61\x79\x65\x72\x20\x72\x75\x6c\x65\x20\x74\x79\x70\x65\x20\x6e\x6f\x74\x20\x79\x65\x74\x20\x69\x6d\x70\x6c\x65\x6d\x65\x6e\x74\x65\x64", 61));
                }
            }
            }
        }
        }
    }
    }
    std::cerr << "net class: rules done\n";
    board_net_class->set_pull_tight(java::fr_num(p_class->pull_tight));
    board_net_class->set_shove_fixed(java::fr_num(p_class->shove_fixed));
    bool via_infos_created = java::fr_num(false);
    if ((clearance_rule_found && (!java::fr_eq(board_net_class, p_board->rules->get_default_net_class())))) {
        std::cerr << "net class: creating default via infos\n";
        Network::create_default_via_infos(java::narrow<board::BasicBoard*>(p_board), java::narrow<rules::NetClass*>(board_net_class), java::fr_num(p_via_at_smd_allowed));
        (java::fr_assign(via_infos_created, true));
    }
    if (!p_class->use_via->isEmpty()) {
        std::cerr << "net class: creating via rule\n";
        Network::create_via_rule(p_class->use_via, java::narrow<rules::NetClass*>(board_net_class), java::narrow<board::BasicBoard*>(p_board), java::fr_num(p_via_at_smd_allowed));
        std::cerr << "net class: via rule done\n";
    } else     if (via_infos_created) {
        p_board->rules->create_default_via_rule(java::narrow<rules::NetClass*>(board_net_class), board_net_class->get_name());
    }
    if (!p_class->use_layer->isEmpty()) {
        Network::create_active_trace_layers(p_class->use_layer, java::narrow<designformats::specctra::LayerStructure*>(p_layer_structure), java::narrow<rules::NetClass*>(board_net_class));
    }
    std::cerr << "net class: [" << p_class->name.toStdString() << "] done\n";
}

void Network::insert_class_pairs(java::util::Collection<designformats::specctra::NetClass_ClassClass*>* p_class_classes, designformats::specctra::ReadScopeParameter* p_par) {
    for (auto* fr_fe_curr_class_class : java::iterate(p_class_classes)) {
        designformats::specctra::NetClass_ClassClass* curr_class_class = java::narrow<designformats::specctra::NetClass_ClassClass*>(fr_fe_curr_class_class);
{
        java::util::Iterator<QString>* it1 = java::narrow<java::util::Iterator<QString>*>(curr_class_class->class_names->iterator());
        board::BasicBoard* routing_board = java::narrow<board::BasicBoard*>(p_par->board_handling->get_routing_board());
        while (it1->hasNext()) {
                QString first_name = it1->next();
                rules::NetClass* first_class = java::narrow<rules::NetClass*>(routing_board->rules->net_classes->get(first_name));
                if (java::fr_eq(first_class, nullptr)) {
                    java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x69\x6e\x73\x65\x72\x74\x5f\x63\x6c\x61\x73\x73\x5f\x70\x61\x69\x72\x73\x3a\x20\x66\x69\x72\x73\x74\x20\x63\x6c\x61\x73\x73\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 49));
                } else {
                    java::util::Iterator<QString>* it2 = java::narrow<java::util::Iterator<QString>*>(it1);
                    while (it2->hasNext()) {
                            QString second_name = it2->next();
                            rules::NetClass* second_class = java::narrow<rules::NetClass*>(routing_board->rules->net_classes->get(second_name));
                            if (java::fr_eq(second_class, nullptr)) {
                                java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x69\x6e\x73\x65\x72\x74\x5f\x63\x6c\x61\x73\x73\x5f\x70\x61\x69\x72\x73\x3a\x20\x73\x65\x63\x6f\x6e\x64\x20\x63\x6c\x61\x73\x73\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 50));
                            } else {
                                Network::insert_class_pair_info(java::narrow<designformats::specctra::NetClass_ClassClass*>(curr_class_class), java::narrow<rules::NetClass*>(first_class), java::narrow<rules::NetClass*>(second_class), java::narrow<board::BasicBoard*>(routing_board), java::narrow<designformats::specctra::CoordinateTransform*>(p_par->coordinate_transform));
                            }
                        }
                }
            }
    }
    }
}

void Network::insert_class_pair_info(designformats::specctra::NetClass_ClassClass* p_class_class, rules::NetClass* p_first_class, rules::NetClass* p_second_class, board::BasicBoard* p_board, designformats::specctra::CoordinateTransform* p_coordinate_transform) {
    for (auto* fr_fe_curr_rule : java::iterate(p_class_class->rules)) {
        designformats::specctra::Rule* curr_rule = java::narrow<designformats::specctra::Rule*>(fr_fe_curr_rule);
{
        if ((java::narrow<designformats::specctra::Rule_ClearanceRule*>(curr_rule) != nullptr)) {
            designformats::specctra::Rule_ClearanceRule* curr_clearance_rule = java::narrow<designformats::specctra::Rule_ClearanceRule*>(java::narrow<designformats::specctra::Rule_ClearanceRule*>(curr_rule));
            Network::add_mixed_clearance_rule(java::narrow<rules::ClearanceMatrix*>(p_board->rules->clearance_matrix), java::narrow<rules::NetClass*>(p_first_class), java::narrow<rules::NetClass*>(p_second_class), java::narrow<designformats::specctra::Rule_ClearanceRule*>(curr_clearance_rule), java::fr_num(-1), java::narrow<designformats::specctra::CoordinateTransform*>(p_coordinate_transform));
        } else {
            java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x69\x6e\x73\x65\x72\x74\x5f\x63\x6c\x61\x73\x73\x5f\x70\x61\x69\x72\x5f\x69\x6e\x66\x6f\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x72\x75\x6c\x65", 47));
        }
    }
    }
    for (auto* fr_fe_curr_layer_rule : java::iterate(p_class_class->layer_rules)) {
        designformats::specctra::Rule_LayerRule* curr_layer_rule = java::narrow<designformats::specctra::Rule_LayerRule*>(fr_fe_curr_layer_rule);
{
        for (auto fr_fe_curr_layer_name : java::iterate(curr_layer_rule->layer_names)) {
            QString curr_layer_name = java::narrow<QString>(fr_fe_curr_layer_name);
{
            int32_t layer_no = java::fr_num(p_board->layer_structure->get_no(curr_layer_name));
            if ((java::fr_cmp(layer_no, 0) < 0)) {
                java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x69\x6e\x73\x65\x72\x74\x5f\x63\x6c\x61\x73\x73\x5f\x70\x61\x69\x72\x5f\x69\x6e\x66\x6f\x3a\x20\x6c\x61\x79\x65\x72\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 47));
                continue;
            }
            for (auto* fr_fe_curr_rule : java::iterate(curr_layer_rule->rules)) {
                designformats::specctra::Rule* curr_rule = java::narrow<designformats::specctra::Rule*>(fr_fe_curr_rule);
{
                if ((java::narrow<designformats::specctra::Rule_ClearanceRule*>(curr_rule) != nullptr)) {
                    Network::add_mixed_clearance_rule(java::narrow<rules::ClearanceMatrix*>(p_board->rules->clearance_matrix), java::narrow<rules::NetClass*>(p_first_class), java::narrow<rules::NetClass*>(p_second_class), java::narrow<designformats::specctra::Rule_ClearanceRule*>(java::narrow<designformats::specctra::Rule_ClearanceRule*>(curr_rule)), java::fr_num(layer_no), java::narrow<designformats::specctra::CoordinateTransform*>(p_coordinate_transform));
                } else {
                    java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x69\x6e\x73\x65\x72\x74\x5f\x63\x6c\x61\x73\x73\x5f\x70\x61\x69\x72\x5f\x69\x6e\x66\x6f\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x6c\x61\x79\x65\x72\x20\x72\x75\x6c\x65\x20\x74\x79\x70\x65", 58));
                }
            }
            }
        }
        }
    }
    }
}

void Network::add_mixed_clearance_rule(rules::ClearanceMatrix* p_clearance_matrix, rules::NetClass* p_first_class, rules::NetClass* p_second_class, designformats::specctra::Rule_ClearanceRule* p_clearance_rule, int32_t p_layer_no, designformats::specctra::CoordinateTransform* p_coordinate_transform) {
    int32_t curr_clearance = java::fr_num(static_cast<int32_t>(java::lang::Math::round(p_coordinate_transform->dsn_to_board(p_clearance_rule->value))));
    QString first_class_name = p_first_class->get_name();
    int32_t first_class_no = java::fr_num(p_clearance_matrix->get_no(first_class_name));
    if ((java::fr_cmp(first_class_no, 0) < 0)) {
        p_clearance_matrix->append_class(first_class_name);
        (java::fr_assign(first_class_no, p_clearance_matrix->get_no(first_class_name)));
    }
    QString second_class_name = p_second_class->get_name();
    int32_t second_class_no = java::fr_num(p_clearance_matrix->get_no(second_class_name));
    if ((java::fr_cmp(second_class_no, 0) < 0)) {
        p_clearance_matrix->append_class(second_class_name);
        (java::fr_assign(second_class_no, p_clearance_matrix->get_no(second_class_name)));
    }
    if (p_clearance_rule->clearance_class_pairs->isEmpty()) {
        if ((java::fr_cmp(p_layer_no, 0) < 0)) {
            p_clearance_matrix->set_value(java::fr_num(first_class_no), java::fr_num(second_class_no), java::fr_num(curr_clearance));
            p_clearance_matrix->set_value(java::fr_num(second_class_no), java::fr_num(first_class_no), java::fr_num(curr_clearance));
        } else {
            p_clearance_matrix->set_value(java::fr_num(first_class_no), java::fr_num(second_class_no), java::fr_num(p_layer_no), java::fr_num(curr_clearance));
            p_clearance_matrix->set_value(java::fr_num(second_class_no), java::fr_num(first_class_no), java::fr_num(p_layer_no), java::fr_num(curr_clearance));
        }
    } else {
        java::util::Iterator<QString>* it = java::narrow<java::util::Iterator<QString>*>(p_clearance_rule->clearance_class_pairs->iterator());
        while (it->hasNext()) {
                QString curr_string = it->next();
                java::Array<QString> curr_pair = java::lang::str_split(curr_string, QString::fromUtf8("\x5f", 1));
                if ((!java::fr_eq(curr_pair.length, 2))) {
                    continue;
                }
                int32_t curr_first_class_no;
                int32_t curr_second_class_no;
                for (int32_t i = 0; (java::fr_cmp(i, 2) < 0); ++i) {
                    if (java::fr_eq(i, 0)) {
                        (java::fr_assign(curr_first_class_no, Network::get_clearance_class(java::narrow<rules::ClearanceMatrix*>(p_clearance_matrix), java::narrow<rules::NetClass*>(p_first_class), curr_pair[0])));
                        (java::fr_assign(curr_second_class_no, Network::get_clearance_class(java::narrow<rules::ClearanceMatrix*>(p_clearance_matrix), java::narrow<rules::NetClass*>(p_second_class), curr_pair[1])));
                    } else {
                        (java::fr_assign(curr_first_class_no, Network::get_clearance_class(java::narrow<rules::ClearanceMatrix*>(p_clearance_matrix), java::narrow<rules::NetClass*>(p_second_class), curr_pair[0])));
                        (java::fr_assign(curr_second_class_no, Network::get_clearance_class(java::narrow<rules::ClearanceMatrix*>(p_clearance_matrix), java::narrow<rules::NetClass*>(p_first_class), curr_pair[1])));
                    }
                    if ((java::fr_cmp(p_layer_no, 0) < 0)) {
                        p_clearance_matrix->set_value(java::fr_num(curr_first_class_no), java::fr_num(curr_second_class_no), java::fr_num(curr_clearance));
                        p_clearance_matrix->set_value(java::fr_num(curr_second_class_no), java::fr_num(curr_first_class_no), java::fr_num(curr_clearance));
                    } else {
                        p_clearance_matrix->set_value(java::fr_num(curr_first_class_no), java::fr_num(curr_second_class_no), java::fr_num(p_layer_no), java::fr_num(curr_clearance));
                        p_clearance_matrix->set_value(java::fr_num(curr_second_class_no), java::fr_num(curr_first_class_no), java::fr_num(p_layer_no), java::fr_num(curr_clearance));
                    }
                }
            }
    }
}

void Network::create_default_clearance_classes(rules::NetClass* p_net_class, rules::ClearanceMatrix* p_clearance_matrix) {
    Network::get_clearance_class(java::narrow<rules::ClearanceMatrix*>(p_clearance_matrix), java::narrow<rules::NetClass*>(p_net_class), QString::fromUtf8("\x76\x69\x61", 3));
    Network::get_clearance_class(java::narrow<rules::ClearanceMatrix*>(p_clearance_matrix), java::narrow<rules::NetClass*>(p_net_class), QString::fromUtf8("\x73\x6d\x64", 3));
    Network::get_clearance_class(java::narrow<rules::ClearanceMatrix*>(p_clearance_matrix), java::narrow<rules::NetClass*>(p_net_class), QString::fromUtf8("\x70\x69\x6e", 3));
    Network::get_clearance_class(java::narrow<rules::ClearanceMatrix*>(p_clearance_matrix), java::narrow<rules::NetClass*>(p_net_class), QString::fromUtf8("\x61\x72\x65\x61", 4));
}

void Network::create_via_rule(java::util::Collection<QString>* p_use_via, rules::NetClass* p_net_class, board::BasicBoard* p_board, bool p_attach_allowed) {
    rules::ViaRule* new_via_rule = java::narrow<rules::ViaRule*>(new rules::ViaRule(p_net_class->get_name()));
    int32_t default_via_cl_class = java::fr_num(p_net_class->default_item_clearance_classes->get(java::narrow<rules::DefaultItemClearanceClasses_ItemClass*>(rules::DefaultItemClearanceClasses_ItemClass::VIA)));
    for (auto fr_fe_curr_via_name : java::iterate(p_use_via)) {
        QString curr_via_name = java::narrow<QString>(fr_fe_curr_via_name);
{
        for (int32_t i = 0; (java::fr_cmp(i, p_board->rules->via_infos->count()) < 0); ++i) {
            rules::ViaInfo* curr_via_info = java::narrow<rules::ViaInfo*>(p_board->rules->via_infos->get(i));
            if (java::fr_eq(curr_via_info->get_clearance_class(), default_via_cl_class)) {
                if (((curr_via_info->get_padstack()->name) == (curr_via_name))) {
                    new_via_rule->append_via(java::narrow<rules::ViaInfo*>(curr_via_info));
                }
            }
        }
    }
    }
    p_board->rules->via_rules->add(new_via_rule);
    p_net_class->set_via_rule(java::narrow<rules::ViaRule*>(new_via_rule));
}

void Network::create_active_trace_layers(java::util::Collection<QString>* p_use_layer, designformats::specctra::LayerStructure* p_layer_structure, rules::NetClass* p_net_class) {
    for (int32_t i = 0; (java::fr_cmp(i, p_layer_structure->arr.length) < 0); ++i) {
        p_net_class->set_active_routing_layer(java::fr_num(i), java::fr_num(false));
    }
    for (auto fr_fe_cur_layer_name : java::iterate(p_use_layer)) {
        QString cur_layer_name = java::narrow<QString>(fr_fe_cur_layer_name);
{
        int32_t curr_no = java::fr_num(p_layer_structure->get_no(cur_layer_name));
        p_net_class->set_active_routing_layer(java::fr_num(curr_no), java::fr_num(true));
    }
    }
    for (int32_t i = 0; (java::fr_cmp(i, p_layer_structure->arr.length) < 0); ++i) {
        if (!p_net_class->is_active_routing_layer(java::fr_num(i))) {
            p_net_class->set_trace_half_width(java::fr_num(i), java::fr_num(0));
        }
    }
}

void Network::add_clearance_rule(rules::ClearanceMatrix* p_clearance_matrix, rules::NetClass* p_net_class, designformats::specctra::Rule_ClearanceRule* p_rule, int32_t p_layer_no, designformats::specctra::CoordinateTransform* p_coordinate_transform) {
    int32_t curr_clearance = java::fr_num(static_cast<int32_t>(java::lang::Math::round(p_coordinate_transform->dsn_to_board(p_rule->value))));
    QString class_name = p_net_class->get_name();
    int32_t class_no = java::fr_num(p_clearance_matrix->get_no(class_name));
    if ((java::fr_cmp(class_no, 0) < 0)) {
        p_clearance_matrix->append_class(class_name);
        (java::fr_assign(class_no, p_clearance_matrix->get_no(class_name)));
        for (int32_t i = 1; (java::fr_cmp(i, p_clearance_matrix->get_class_count()) < 0); ++i) {
            for (int32_t j = 0; (java::fr_cmp(j, p_clearance_matrix->get_layer_count()) < 0); ++j) {
                int32_t curr_value = java::fr_num(java::lang::Math::max(p_clearance_matrix->value(java::fr_num(class_no), java::fr_num(i), java::fr_num(j)), curr_clearance));
                p_clearance_matrix->set_value(java::fr_num(class_no), java::fr_num(i), java::fr_num(j), java::fr_num(curr_value));
                p_clearance_matrix->set_value(java::fr_num(i), java::fr_num(class_no), java::fr_num(j), java::fr_num(curr_value));
            }
        }
        p_net_class->default_item_clearance_classes->set_all(java::fr_num(class_no));
    }
    p_net_class->set_trace_clearance_class(java::fr_num(class_no));
    if (p_rule->clearance_class_pairs->isEmpty()) {
        if ((java::fr_cmp(p_layer_no, 0) < 0)) {
            p_clearance_matrix->set_value(java::fr_num(class_no), java::fr_num(class_no), java::fr_num(curr_clearance));
        } else {
            p_clearance_matrix->set_value(java::fr_num(class_no), java::fr_num(class_no), java::fr_num(p_layer_no), java::fr_num(curr_clearance));
        }
        return;
    }
    if (designformats::specctra::Structure::contains_wire_clearance_pair(p_rule->clearance_class_pairs)) {
        Network::create_default_clearance_classes(java::narrow<rules::NetClass*>(p_net_class), java::narrow<rules::ClearanceMatrix*>(p_clearance_matrix));
    }
    java::util::Iterator<QString>* it = java::narrow<java::util::Iterator<QString>*>(p_rule->clearance_class_pairs->iterator());
    while (it->hasNext()) {
            QString curr_string = it->next();
            java::Array<QString> curr_pair = java::lang::str_split(curr_string, QString::fromUtf8("\x5f", 1));
            if ((!java::fr_eq(curr_pair.length, 2))) {
                continue;
            }
            int32_t first_class_no = java::fr_num(Network::get_clearance_class(java::narrow<rules::ClearanceMatrix*>(p_clearance_matrix), java::narrow<rules::NetClass*>(p_net_class), curr_pair[0]));
            int32_t second_class_no = java::fr_num(Network::get_clearance_class(java::narrow<rules::ClearanceMatrix*>(p_clearance_matrix), java::narrow<rules::NetClass*>(p_net_class), curr_pair[1]));
            if ((java::fr_cmp(p_layer_no, 0) < 0)) {
                p_clearance_matrix->set_value(java::fr_num(first_class_no), java::fr_num(second_class_no), java::fr_num(curr_clearance));
                p_clearance_matrix->set_value(java::fr_num(second_class_no), java::fr_num(first_class_no), java::fr_num(curr_clearance));
            } else {
                p_clearance_matrix->set_value(java::fr_num(first_class_no), java::fr_num(second_class_no), java::fr_num(p_layer_no), java::fr_num(curr_clearance));
                p_clearance_matrix->set_value(java::fr_num(second_class_no), java::fr_num(first_class_no), java::fr_num(p_layer_no), java::fr_num(curr_clearance));
            }
        }
}

int32_t Network::get_clearance_class(rules::ClearanceMatrix* p_clearance_matrix, rules::NetClass* p_net_class, QString p_item_class_name) {
    QString net_class_name = p_net_class->get_name();
    QString new_class_name = net_class_name;
    if (!((p_item_class_name) == (QString::fromUtf8("\x77\x69\x72\x65", 4)))) {
        (java::fr_assign(new_class_name, ((new_class_name + designformats::specctra::DsnFile::CLASS_CLEARANCE_SEPARATOR) + p_item_class_name)));
    }
    int32_t found_class_no = java::fr_num(p_clearance_matrix->get_no(new_class_name));
    if ((java::fr_cmp(found_class_no, 0) >= 0)) {
        return java::fr_num(found_class_no);
    }
    p_clearance_matrix->append_class(new_class_name);
    int32_t result = java::fr_num(p_clearance_matrix->get_no(new_class_name));
    int32_t net_class_no = java::fr_num(p_clearance_matrix->get_no(net_class_name));
    if (((java::fr_cmp(net_class_no, 0) < 0) || (java::fr_cmp(result, 0) < 0))) {
        java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x67\x65\x74\x5f\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x63\x6c\x61\x73\x73\x3a\x20\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x20\x63\x6c\x61\x73\x73\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 54));
        return java::fr_num(result);
    }
    for (int32_t i = 1; (java::fr_cmp(i, p_clearance_matrix->get_class_count()) < 0); ++i) {
        for (int32_t j = 0; (java::fr_cmp(j, p_clearance_matrix->get_layer_count()) < 0); ++j) {
            int32_t curr_value = java::fr_num(p_clearance_matrix->value(java::fr_num(net_class_no), java::fr_num(i), java::fr_num(j)));
            p_clearance_matrix->set_value(java::fr_num(result), java::fr_num(i), java::fr_num(j), java::fr_num(curr_value));
            p_clearance_matrix->set_value(java::fr_num(i), java::fr_num(result), java::fr_num(j), java::fr_num(curr_value));
        }
    }
    if (((p_item_class_name) == (QString::fromUtf8("\x76\x69\x61", 3)))) {
        p_net_class->default_item_clearance_classes->set(java::narrow<rules::DefaultItemClearanceClasses_ItemClass*>(rules::DefaultItemClearanceClasses_ItemClass::VIA), java::fr_num(result));
    } else     if (((p_item_class_name) == (QString::fromUtf8("\x70\x69\x6e", 3)))) {
        p_net_class->default_item_clearance_classes->set(java::narrow<rules::DefaultItemClearanceClasses_ItemClass*>(rules::DefaultItemClearanceClasses_ItemClass::PIN), java::fr_num(result));
    } else     if (((p_item_class_name) == (QString::fromUtf8("\x73\x6d\x64", 3)))) {
        p_net_class->default_item_clearance_classes->set(java::narrow<rules::DefaultItemClearanceClasses_ItemClass*>(rules::DefaultItemClearanceClasses_ItemClass::SMD), java::fr_num(result));
    } else     if (((p_item_class_name) == (QString::fromUtf8("\x61\x72\x65\x61", 4)))) {
        p_net_class->default_item_clearance_classes->set(java::narrow<rules::DefaultItemClearanceClasses_ItemClass*>(rules::DefaultItemClearanceClasses_ItemClass::AREA), java::fr_num(result));
    }
    return java::fr_num(result);
}

void Network::insert_compoments(designformats::specctra::ReadScopeParameter* p_par) {
    java::util::Iterator<designformats::specctra::ComponentPlacement*>* it = java::narrow<java::util::Iterator<designformats::specctra::ComponentPlacement*>*>(p_par->placement_list->iterator());
    while (it->hasNext()) {
            designformats::specctra::ComponentPlacement* next_lib_component = java::narrow<designformats::specctra::ComponentPlacement*>(java::narrow<designformats::specctra::ComponentPlacement*>(it->next()));
            // KiCad emits (component "") for parts that never got a footprint.
            // There is no package to look up and nothing that can be routed, so
            // skip them instead of walking into the library with an empty key.
            if (next_lib_component->lib_name.trimmed().isEmpty()) {
                java::util::Iterator<designformats::specctra::ComponentPlacement_ComponentLocation*>* it_skip = java::narrow<java::util::Iterator<designformats::specctra::ComponentPlacement_ComponentLocation*>*>(next_lib_component->locations->iterator());
                while (it_skip->hasNext()) {
                    designformats::specctra::ComponentPlacement_ComponentLocation* next_skip = java::narrow<designformats::specctra::ComponentPlacement_ComponentLocation*>(it_skip->next());
                    std::cerr << "insert_compoments: " << next_skip->name.toStdString()
                              << " has no footprint (empty package name), skipped\n";
                }
                continue;
            }
            java::util::Iterator<designformats::specctra::ComponentPlacement_ComponentLocation*>* it2 = java::narrow<java::util::Iterator<designformats::specctra::ComponentPlacement_ComponentLocation*>*>(next_lib_component->locations->iterator());
            while (it2->hasNext()) {
                    designformats::specctra::ComponentPlacement_ComponentLocation* next_component = java::narrow<designformats::specctra::ComponentPlacement_ComponentLocation*>(java::narrow<designformats::specctra::ComponentPlacement_ComponentLocation*>(it2->next()));
                    Network::insert_component(java::narrow<designformats::specctra::ComponentPlacement_ComponentLocation*>(next_component), next_lib_component->lib_name, java::narrow<designformats::specctra::ReadScopeParameter*>(p_par));
                }
        }
}

bool Network::insert_logical_parts(designformats::specctra::ReadScopeParameter* p_par) {
    board::BasicBoard* routing_board = java::narrow<board::BasicBoard*>(p_par->board_handling->get_routing_board());
    for (auto* fr_fe_next_part : java::iterate(p_par->logical_parts)) {
        designformats::specctra::PartLibrary_LogicalPart* next_part = java::narrow<designformats::specctra::PartLibrary_LogicalPart*>(fr_fe_next_part);
{
        library::Package* lib_package = java::narrow<library::Package*>(Network::search_lib_package(next_part->name, p_par->logical_part_mappings, java::narrow<board::BasicBoard*>(routing_board)));
        if (java::fr_eq(lib_package, nullptr)) {
            return java::fr_num(false);
        }
        java::Array<library::LogicalPart_PartPin*> board_part_pins = java::Array<library::LogicalPart_PartPin*>(next_part->part_pins->size());
        int32_t curr_index = java::fr_num(0);
        for (auto* fr_fe_curr_part_pin : java::iterate(next_part->part_pins)) {
            designformats::specctra::PartLibrary_PartPin* curr_part_pin = java::narrow<designformats::specctra::PartLibrary_PartPin*>(fr_fe_curr_part_pin);
{
            int32_t pin_no = java::fr_num(lib_package->get_pin_no(curr_part_pin->pin_name));
            if ((java::fr_cmp(pin_no, 0) < 0)) {
                java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x69\x6e\x73\x65\x72\x74\x5f\x6c\x6f\x67\x69\x63\x61\x6c\x5f\x70\x61\x72\x74\x73\x3a\x20\x70\x61\x63\x6b\x61\x67\x65\x20\x70\x69\x6e\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 51));
                return java::fr_num(false);
            }
            (java::fr_assign(board_part_pins[curr_index], new library::LogicalPart_PartPin(pin_no, curr_part_pin->pin_name, curr_part_pin->gate_name, curr_part_pin->gate_swap_code, curr_part_pin->gate_pin_name, curr_part_pin->gate_pin_swap_code)));
            ++curr_index;
        }
        }
        routing_board->library->logical_parts->add(next_part->name, board_part_pins);
    }
    }
    for (auto* fr_fe_next_mapping : java::iterate(p_par->logical_part_mappings)) {
        designformats::specctra::PartLibrary_LogicalPartMapping* next_mapping = java::narrow<designformats::specctra::PartLibrary_LogicalPartMapping*>(fr_fe_next_mapping);
{
        library::LogicalPart* curr_logical_part = java::narrow<library::LogicalPart*>(routing_board->library->logical_parts->get(next_mapping->name));
{
            if (java::fr_eq(curr_logical_part, nullptr)) {
                java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x69\x6e\x73\x65\x72\x74\x5f\x6c\x6f\x67\x69\x63\x61\x6c\x5f\x70\x61\x72\x74\x73\x3a\x20\x6c\x6f\x67\x69\x63\x61\x6c\x20\x70\x61\x72\x74\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 52));
            }
        }
        for (auto fr_fe_curr_cmp_name : java::iterate(next_mapping->components)) {
            QString curr_cmp_name = java::narrow<QString>(fr_fe_curr_cmp_name);
{
            board::Component* curr_component = java::narrow<board::Component*>(routing_board->components->get(curr_cmp_name));
            if ((!java::fr_eq(curr_component, nullptr))) {
                curr_component->set_logical_part(java::narrow<library::LogicalPart*>(curr_logical_part));
            } else {
                java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x69\x6e\x73\x65\x72\x74\x5f\x6c\x6f\x67\x69\x63\x61\x6c\x5f\x70\x61\x72\x74\x73\x3a\x20\x62\x6f\x61\x72\x64\x20\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 55));
            }
        }
        }
    }
    }
    return java::fr_num(true);
}

library::Package* Network::search_lib_package(QString p_part_name, java::util::Collection<designformats::specctra::PartLibrary_LogicalPartMapping*>* p_logical_part_mappings, board::BasicBoard* p_board) {
    for (auto* fr_fe_curr_mapping : java::iterate(p_logical_part_mappings)) {
        designformats::specctra::PartLibrary_LogicalPartMapping* curr_mapping = java::narrow<designformats::specctra::PartLibrary_LogicalPartMapping*>(fr_fe_curr_mapping);
{
        if (((curr_mapping->name) == (p_part_name))) {
            if (curr_mapping->components->isEmpty()) {
                java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x73\x65\x61\x72\x63\x68\x5f\x6c\x69\x62\x5f\x70\x61\x63\x6b\x61\x67\x65\x3a\x20\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x20\x6c\x69\x73\x74\x20\x65\x6d\x70\x74\x79", 48));
                return nullptr;
            }
            QString component_name = curr_mapping->components->first();
            if (java::fr_eq(component_name, nullptr)) {
                java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x73\x65\x61\x72\x63\x68\x5f\x6c\x69\x62\x5f\x70\x61\x63\x6b\x61\x67\x65\x3a\x20\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x20\x6c\x69\x73\x74\x20\x65\x6d\x70\x74\x79", 48));
                return nullptr;
            }
            board::Component* curr_component = java::narrow<board::Component*>(p_board->components->get(component_name));
            if (java::fr_eq(curr_component, nullptr)) {
                java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x73\x65\x61\x72\x63\x68\x5f\x6c\x69\x62\x5f\x70\x61\x63\x6b\x61\x67\x65\x3a\x20\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 47));
                return nullptr;
            }
            return java::narrow<library::Package*>(curr_component->get_package());
        }
    }
    }
    java::lang::System::out.print(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x73\x65\x61\x72\x63\x68\x5f\x6c\x69\x62\x5f\x70\x61\x63\x6b\x61\x67\x65\x3a\x20\x6c\x69\x62\x72\x61\x72\x79\x20\x70\x61\x63\x6b\x61\x67\x65\x20", 44));
    java::lang::System::out.print(p_part_name);
    java::lang::System::out.println(QString::fromUtf8("\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 10));
    return nullptr;
}

void Network::insert_component(designformats::specctra::ComponentPlacement_ComponentLocation* p_location, QString p_lib_key, designformats::specctra::ReadScopeParameter* p_par) {
    // A malformed or unusual placement entry used to walk straight into a null
    // dereference and take the whole import down with a SIGSEGV, which is
    // indistinguishable from a hang on a device. Bail out loudly instead.
    if (p_location == nullptr || p_par == nullptr || p_par->board_handling == nullptr)
    {
        std::cerr << "insert_component: no location or no board handling, skipped\n";
        return;
    }
    std::cerr << "insert_component: " << p_location->name.toStdString()
              << " lib=" << p_lib_key.toStdString()
              << " pins=" << (p_location->pin_infos != nullptr ? p_location->pin_infos->size() : -1) << "\n";
    board::RoutingBoard* routing_board = java::narrow<board::RoutingBoard*>(p_par->board_handling->get_routing_board());
    if (routing_board == nullptr)
    {
        std::cerr << "insert_component: board is null, skipped\n";
        return;
    }
    if (routing_board->library == nullptr || routing_board->library->packages == nullptr) {
        std::cerr << "insert_component: no package library, " << p_location->name.toStdString() << " skipped\n";
        return;
    }
    library::Package* curr_front_package = java::narrow<library::Package*>(routing_board->library->packages->get(p_lib_key, java::fr_num(true)));
    library::Package* curr_back_package = java::narrow<library::Package*>(routing_board->library->packages->get(p_lib_key, java::fr_num(false)));
    if ((java::fr_eq(curr_front_package, nullptr) || java::fr_eq(curr_back_package, nullptr))) {
        std::cerr << "insert_component: package [" << p_lib_key.toStdString() << "] not in the library, " << p_location->name.toStdString() << " skipped\n";
        return;
    }
    geometry::planar::IntPoint* component_location = nullptr;
    if ((!java::fr_eq(p_location->coor, nullptr)) && (!java::fr_eq(p_par->coordinate_transform, nullptr))) {
        (java::fr_assign(component_location, p_par->coordinate_transform->dsn_to_board(p_location->coor)->round()));
    } else {
        (java::fr_assign(component_location, nullptr));
    }
    double rotation_in_degree = java::fr_num(p_location->rotation);
    board::Component* new_component = java::narrow<board::Component*>(routing_board->components->add(p_location->name, java::narrow<geometry::planar::Point*>(component_location), java::fr_num(rotation_in_degree), java::fr_num(p_location->is_front), java::narrow<library::Package*>(curr_front_package), java::narrow<library::Package*>(curr_back_package), java::fr_num(p_location->position_fixed)));
    if (java::fr_eq(component_location, nullptr)) {
        return;
    }
    geometry::planar::Vector* component_translation = java::narrow<geometry::planar::Vector*>(component_location->difference_by(geometry::planar::Point::ZERO));
    board::FixedState* fixed_state = nullptr;
    if (p_location->position_fixed) {
        (java::fr_assign(fixed_state, board::FixedState::SYSTEM_FIXED));
    } else {
        (java::fr_assign(fixed_state, board::FixedState::UNFIXED));
    }
    library::Package* curr_package = new_component != nullptr
        ? java::narrow<library::Package*>(new_component->get_package()) : nullptr;
    if (curr_package == nullptr) {
        std::cerr << "insert_component: " << p_location->name.toStdString()
                  << " has no package, pins skipped\n";
        return;
    }
    for (int32_t i = 0; (java::fr_cmp(i, curr_package->pin_count()) < 0); ++i) {
        library::Package_Pin* curr_pin = java::narrow<library::Package_Pin*>(curr_package->get_pin(java::fr_num(i)));
        if (curr_pin == nullptr) {
            continue;
        }
        library::Padstack* curr_padstack = java::narrow<library::Padstack*>(routing_board->library->padstacks->get(curr_pin->padstack_no));
        if (java::fr_eq(curr_padstack, nullptr)) {
            std::cerr << "insert_component: pin padstack not found on " << p_location->name.toStdString() << ", skipped\n";
            return;
        }
        java::util::Collection<designformats::specctra::Net*>* pin_nets = java::narrow<java::util::Collection<designformats::specctra::Net*>*>(p_par->netlist->get_nets(p_location->name, curr_pin->name));
        java::util::Collection<java::lang::Integer*>* net_numbers = java::narrow<java::util::Collection<java::lang::Integer*>*>(new java::util::LinkedList<java::lang::Integer*>());
        for (auto* fr_fe_curr_pin_net : java::iterate(pin_nets)) {
            designformats::specctra::Net* curr_pin_net = java::narrow<designformats::specctra::Net*>(fr_fe_curr_pin_net);
            if (curr_pin_net == nullptr || curr_pin_net->id == nullptr) {
                std::cerr << "insert_component: net without an id on "
                          << p_location->name.toStdString() << "." << curr_pin->name.toStdString() << ", skipped\n";
                continue;
            }
{
            rules::Net* curr_board_net = java::narrow<rules::Net*>(routing_board->rules->nets->get(curr_pin_net->id->name, java::fr_num(curr_pin_net->id->subnet_number)));
            if (java::fr_eq(curr_board_net, nullptr)) {
                java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x69\x6e\x73\x65\x72\x74\x5f\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x3a\x20\x62\x6f\x61\x72\x64\x20\x6e\x65\x74\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 45));
            } else {
                net_numbers->add(curr_board_net->net_number);
            }
        }
        }
        java::Array<int32_t> net_no_arr = java::Array<int32_t>(net_numbers->size());
        int32_t net_index = java::fr_num(0);
        for (auto* fr_fe_curr_net_no : java::iterate(net_numbers)) {
            java::lang::Integer* curr_net_no = java::narrow<java::lang::Integer*>(fr_fe_curr_net_no);
{
            (java::fr_assign(net_no_arr[net_index], curr_net_no));
            ++net_index;
        }
        }
        rules::NetClass* net_class = nullptr;
        rules::Net* board_net = nullptr;
        if ((java::fr_cmp(net_no_arr.length, 0) > 0)) {
            (java::fr_assign(board_net, routing_board->rules->nets->get(net_no_arr[0])));
        } else {
            (java::fr_assign(board_net, nullptr));
        }
        if ((!java::fr_eq(board_net, nullptr))) {
            (java::fr_assign(net_class, board_net->get_class()));
        } else {
            (java::fr_assign(net_class, routing_board->rules->get_default_net_class()));
        }
        int32_t clearance_class = java::fr_num(-1);
        designformats::specctra::ComponentPlacement_ItemClearanceInfo* pin_info = p_location->pin_infos != nullptr
            ? java::narrow<designformats::specctra::ComponentPlacement_ItemClearanceInfo*>(p_location->pin_infos->get(curr_pin->name))
            : nullptr;
        if ((!java::fr_eq(pin_info, nullptr))) {
            (java::fr_assign(clearance_class, routing_board->rules->clearance_matrix->get_no(pin_info->clearance_class)));
        }
        if ((java::fr_cmp(clearance_class, 0) < 0)) {
            if (java::fr_eq(curr_padstack->from_layer(), curr_padstack->to_layer())) {
                (java::fr_assign(clearance_class, net_class->default_item_clearance_classes->get(java::narrow<rules::DefaultItemClearanceClasses_ItemClass*>(rules::DefaultItemClearanceClasses_ItemClass::SMD))));
            } else {
                (java::fr_assign(clearance_class, net_class->default_item_clearance_classes->get(java::narrow<rules::DefaultItemClearanceClasses_ItemClass*>(rules::DefaultItemClearanceClasses_ItemClass::PIN))));
            }
        }
        routing_board->insert_pin(new_component->no, i, net_no_arr, clearance_class, fixed_state);
    }
    for (int32_t k = 0; (java::fr_cmp(k, 2) <= 0); ++k) {
        java::Array<library::Package_Keepout*> keepout_arr;
        java::util::TreeMap<QString, designformats::specctra::ComponentPlacement_ItemClearanceInfo*>* curr_keepout_infos = nullptr;
        if (java::fr_eq(k, 0)) {
            (java::fr_assign(keepout_arr, curr_package->keepout_arr));
            (java::fr_assign(curr_keepout_infos, p_location->keepout_infos));
        } else         if (java::fr_eq(k, 1)) {
            (java::fr_assign(keepout_arr, curr_package->via_keepout_arr));
            (java::fr_assign(curr_keepout_infos, p_location->via_keepout_infos));
        } else {
            (java::fr_assign(keepout_arr, curr_package->place_keepout_arr));
            (java::fr_assign(curr_keepout_infos, p_location->place_keepout_infos));
        }
        for (int32_t i = 0; (java::fr_cmp(i, keepout_arr.length) < 0); ++i) {
            library::Package_Keepout* curr_keepout = java::narrow<library::Package_Keepout*>(keepout_arr[i]);
            int32_t layer = java::fr_num(curr_keepout->layer);
            if ((java::fr_cmp(layer, routing_board->get_layer_count()) >= 0)) {
                java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x77\x6f\x72\x6b\x2e\x69\x6e\x73\x65\x72\x74\x5f\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x3a\x20\x6b\x65\x65\x70\x6f\x75\x74\x20\x6c\x61\x79\x65\x72\x20\x69\x73\x20\x74\x6f\x20\x62\x69\x67", 49));
                continue;
            }
            if (((java::fr_cmp(layer, 0) >= 0) && !p_location->is_front)) {
                (java::fr_assign(layer, ((routing_board->get_layer_count() - curr_keepout->layer) - 1)));
            }
            int32_t clearance_class = java::fr_num(routing_board->rules->get_default_net_class()->default_item_clearance_classes->get(java::narrow<rules::DefaultItemClearanceClasses_ItemClass*>(rules::DefaultItemClearanceClasses_ItemClass::AREA)));
            designformats::specctra::ComponentPlacement_ItemClearanceInfo* keepout_info = java::narrow<designformats::specctra::ComponentPlacement_ItemClearanceInfo*>(curr_keepout_infos->get(curr_keepout->name));
            if ((!java::fr_eq(keepout_info, nullptr))) {
                int32_t curr_clearance_class = java::fr_num(routing_board->rules->clearance_matrix->get_no(keepout_info->clearance_class));
                if ((java::fr_cmp(curr_clearance_class, 0) > 0)) {
                    (java::fr_assign(clearance_class, curr_clearance_class));
                }
            }
            if ((java::fr_cmp(layer, 0) >= 0)) {
                if (java::fr_eq(k, 0)) {
                    routing_board->insert_obstacle(curr_keepout->area, layer, component_translation, rotation_in_degree, !p_location->is_front, clearance_class, new_component->no, curr_keepout->name, fixed_state);
                } else                 if (java::fr_eq(k, 1)) {
                    routing_board->insert_via_obstacle(curr_keepout->area, layer, component_translation, rotation_in_degree, !p_location->is_front, clearance_class, new_component->no, curr_keepout->name, fixed_state);
                } else {
                    routing_board->insert_component_obstacle(curr_keepout->area, layer, component_translation, rotation_in_degree, !p_location->is_front, clearance_class, new_component->no, curr_keepout->name, fixed_state);
                }
            } else {
                for (int32_t j = 0; (java::fr_cmp(j, routing_board->layer_structure->arr.length) < 0); ++j) {
                    if (routing_board->layer_structure->arr[j]->is_signal) {
                        if (java::fr_eq(k, 0)) {
                            routing_board->insert_obstacle(curr_keepout->area, j, component_translation, rotation_in_degree, !p_location->is_front, clearance_class, new_component->no, curr_keepout->name, fixed_state);
                        } else                         if (java::fr_eq(k, 1)) {
                            routing_board->insert_via_obstacle(curr_keepout->area, j, component_translation, rotation_in_degree, !p_location->is_front, clearance_class, new_component->no, curr_keepout->name, fixed_state);
                        } else {
                            routing_board->insert_component_obstacle(curr_keepout->area, j, component_translation, rotation_in_degree, !p_location->is_front, clearance_class, new_component->no, curr_keepout->name, fixed_state);
                        }
                    }
                }
            }
        }
    }
    for (int32_t i = 0; (java::fr_cmp(i, curr_package->outline.length) < 0); ++i) {
        routing_board->insert_component_outline(curr_package->outline[i], p_location->is_front, component_translation, rotation_in_degree, new_component->no, fixed_state);
    }
}
}}
