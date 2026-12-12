#include "designformats/specctra/Rule.h"
#include "designformats/specctra/fr_package.h"
#include "board/Layer.h"
#include "rules/NetClass.h"
#include "rules/Net.h"
#include "rules/ClearanceMatrix.h"
#include "rules/BoardRules.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"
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
java::util::Collection<designformats::specctra::Rule*>* Rule::read_scope(designformats::specctra::Scanner* p_scanner) {
    java::util::Collection<designformats::specctra::Rule*>* result = java::narrow<java::util::Collection<designformats::specctra::Rule*>*>(new java::util::LinkedList<designformats::specctra::Rule*>());
    java::lang::Object* next_token = nullptr;
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        try {
        (java::fr_assign(next_token, p_scanner->next_token()));
        } catch (java::io::IOException* e) {
        java::lang::System::out.println(QString::fromUtf8("\x52\x75\x6c\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 39));
        java::lang::System::out.println(e);
        return nullptr;
        }
        if (java::fr_eq(next_token, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x52\x75\x6c\x65\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x65\x6e\x64\x20\x6f\x66\x20\x66\x69\x6c\x65", 39));
            return nullptr;
        }
        if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(prev_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
            designformats::specctra::Rule* curr_rule = nullptr;
            if (java::fr_eq(next_token, designformats::specctra::Keyword::WIDTH)) {
                (java::fr_assign(curr_rule, Rule::read_width_rule(java::narrow<designformats::specctra::Scanner*>(p_scanner))));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::CLEARANCE)) {
                (java::fr_assign(curr_rule, Rule::read_clearance_rule(java::narrow<designformats::specctra::Scanner*>(p_scanner))));
            } else {
                designformats::specctra::ScopeKeyword::skip_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner));
            }
            if ((!java::fr_eq(curr_rule, nullptr))) {
                result->add(curr_rule);
            }
        }
    }
    return java::narrow<java::util::Collection<designformats::specctra::Rule*>*>(result);
}

designformats::specctra::Rule_LayerRule* Rule::read_layer_rule_scope(designformats::specctra::Scanner* p_scanner) {
    try {
    java::util::Collection<QString>* layer_names = java::narrow<java::util::Collection<QString>*>(new java::util::LinkedList<QString>());
    java::util::Collection<designformats::specctra::Rule*>* rule_list = java::narrow<java::util::Collection<designformats::specctra::Rule*>*>(new java::util::LinkedList<designformats::specctra::Rule*>());
    for (; ; ) {
        p_scanner->yybegin(java::fr_num(designformats::specctra::SpecctraFileScanner::LAYER_NAME));
        java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
        if (java::fr_eq(next_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
            break;
        }
        if (!java::is_string(next_token)) {
            java::lang::System::out.println(QString::fromUtf8("\x52\x75\x6c\x65\x2e\x72\x65\x61\x64\x5f\x6c\x61\x79\x65\x72\x5f\x72\x75\x6c\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x73\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 43));
            return nullptr;
        }
        layer_names->add(java::as_string(next_token));
    }
    for (; ; ) {
        java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
        if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            break;
        }
        if ((!java::fr_eq(next_token, designformats::specctra::Keyword::RULE))) {
            java::lang::System::out.println(QString::fromUtf8("\x52\x75\x6c\x65\x2e\x72\x65\x61\x64\x5f\x6c\x61\x79\x65\x72\x5f\x72\x75\x6c\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x72\x75\x6c\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 41));
            return nullptr;
        }
        rule_list->addAll(Rule::read_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner)));
    }
    return java::narrow<designformats::specctra::Rule_LayerRule*>(new designformats::specctra::Rule_LayerRule(layer_names, rule_list));
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x52\x75\x6c\x65\x2e\x72\x65\x61\x64\x5f\x6c\x61\x79\x65\x72\x5f\x72\x75\x6c\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 50));
    return nullptr;
    }
}

designformats::specctra::Rule_WidthRule* Rule::read_width_rule(designformats::specctra::Scanner* p_scanner) {
    try {
    double value;
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    if ((java::narrow<java::lang::Double*>(next_token) != nullptr)) {
        (java::fr_assign(value, java::narrow<java::lang::Double*>(next_token)->doubleValue()));
    } else     if ((java::narrow<java::lang::Integer*>(next_token) != nullptr)) {
        (java::fr_assign(value, java::narrow<java::lang::Integer*>(next_token)->intValue()));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x52\x75\x6c\x65\x2e\x72\x65\x61\x64\x5f\x77\x69\x64\x74\x68\x5f\x72\x75\x6c\x65\x3a\x20\x6e\x75\x6d\x62\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64", 37));
        return nullptr;
    }
    (java::fr_assign(next_token, p_scanner->next_token()));
    if ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x52\x75\x6c\x65\x2e\x72\x65\x61\x64\x5f\x77\x69\x64\x74\x68\x5f\x72\x75\x6c\x65\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 46));
        return nullptr;
    }
    return java::narrow<designformats::specctra::Rule_WidthRule*>(new designformats::specctra::Rule_WidthRule(value));
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x52\x75\x6c\x65\x2e\x72\x65\x61\x64\x5f\x77\x69\x64\x74\x68\x5f\x72\x75\x6c\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 44));
    return nullptr;
    }
}

void Rule::write_scope(rules::NetClass* p_net_class, designformats::specctra::WriteScopeParameter* p_par) {
    p_par->file->start_scope();
    p_par->file->write(QString::fromUtf8("\x72\x75\x6c\x65", 4));
    int32_t default_trace_half_width = java::fr_num(p_net_class->get_trace_half_width(java::fr_num(0)));
    double trace_width = java::fr_num((2 * p_par->coordinate_transform->board_to_dsn(default_trace_half_width)));
    p_par->file->new_line();
    p_par->file->write(QString::fromUtf8("\x28\x77\x69\x64\x74\x68\x20", 7));
    p_par->file->write(java::lang::Double::toString(trace_width));
    p_par->file->write(QString::fromUtf8("\x29", 1));
    p_par->file->end_scope();
    for (int32_t i = 1; (java::fr_cmp(i, p_par->board->layer_structure->arr.length) < 0); ++i) {
        if ((!java::fr_eq(p_net_class->get_trace_half_width(java::fr_num(i)), default_trace_half_width))) {
            Rule::write_layer_rule(java::narrow<rules::NetClass*>(p_net_class), java::fr_num(i), java::narrow<designformats::specctra::WriteScopeParameter*>(p_par));
        }
    }
}

void Rule::write_layer_rule(rules::NetClass* p_net_class, int32_t p_layer_no, designformats::specctra::WriteScopeParameter* p_par) {
    p_par->file->start_scope();
    p_par->file->write(QString::fromUtf8("\x6c\x61\x79\x65\x72\x5f\x72\x75\x6c\x65\x20", 11));
    board::Layer* curr_board_layer = java::narrow<board::Layer*>(p_par->board->layer_structure->arr[p_layer_no]);
    p_par->file->write(curr_board_layer->name);
    p_par->file->start_scope();
    p_par->file->write(QString::fromUtf8("\x72\x75\x6c\x65\x20", 5));
    int32_t curr_trace_half_width = java::fr_num(p_net_class->get_trace_half_width(java::fr_num(p_layer_no)));
    double trace_width = java::fr_num((2 * p_par->coordinate_transform->board_to_dsn(curr_trace_half_width)));
    p_par->file->new_line();
    p_par->file->write(QString::fromUtf8("\x28\x77\x69\x64\x74\x68\x20", 7));
    p_par->file->write(java::lang::Double::toString(trace_width));
    p_par->file->write(QString::fromUtf8("\x29\x20", 2));
    p_par->file->end_scope();
    p_par->file->end_scope();
}

void Rule::write_default_rule(designformats::specctra::WriteScopeParameter* p_par, int32_t p_layer) {
    p_par->file->start_scope();
    p_par->file->write(QString::fromUtf8("\x72\x75\x6c\x65", 4));
    double trace_width = java::fr_num((2 * p_par->coordinate_transform->board_to_dsn(p_par->board->rules->get_default_net_class()->get_trace_half_width(java::fr_num(0)))));
    p_par->file->new_line();
    p_par->file->write(QString::fromUtf8("\x28\x77\x69\x64\x74\x68\x20", 7));
    p_par->file->write(java::lang::Double::toString(trace_width));
    p_par->file->write(QString::fromUtf8("\x29", 1));
    int32_t default_cl_no = java::fr_num(rules::BoardRules::default_clearance_class());
    int32_t default_board_clearance = java::fr_num(p_par->board->rules->clearance_matrix->value(java::fr_num(default_cl_no), java::fr_num(default_cl_no), java::fr_num(p_layer)));
    double default_clearance = java::fr_num(p_par->coordinate_transform->board_to_dsn(default_board_clearance));
    p_par->file->new_line();
    p_par->file->write(QString::fromUtf8("\x28\x63\x6c\x65\x61\x72\x20", 7));
    p_par->file->write(java::lang::Double::toString(default_clearance));
    p_par->file->write(QString::fromUtf8("\x29", 1));
    java::lang::Double* smd_to_turn_dist = java::lang::Double::valueOf(java::fr_num(p_par->coordinate_transform->board_to_dsn(p_par->board->rules->get_pin_edge_to_turn_dist())));
    p_par->file->new_line();
    p_par->file->write(QString::fromUtf8("\x28\x63\x6c\x65\x61\x72\x20", 7));
    p_par->file->write(smd_to_turn_dist->toString());
    p_par->file->write(QString::fromUtf8("\x20\x28\x74\x79\x70\x65\x20\x73\x6d\x64\x5f\x74\x6f\x5f\x74\x75\x72\x6e\x5f\x67\x61\x70\x29\x29", 24));
    int32_t cl_count = java::fr_num(p_par->board->rules->clearance_matrix->get_class_count());
    for (int32_t i = 1; (java::fr_cmp(i, cl_count) <= 0); ++i) {
        Rule::write_clearance_rules(java::narrow<designformats::specctra::WriteScopeParameter*>(p_par), java::fr_num(p_layer), java::fr_num(i), java::fr_num(cl_count), java::fr_num(default_board_clearance));
    }
    p_par->file->end_scope();
}

void Rule::write_clearance_rules(designformats::specctra::WriteScopeParameter* p_par, int32_t p_layer, int32_t p_cl_class, int32_t p_max_cl_class, int32_t p_default_clearance) {
    rules::ClearanceMatrix* cl_matrix = java::narrow<rules::ClearanceMatrix*>(p_par->board->rules->clearance_matrix);
    for (int32_t i = p_cl_class; (java::fr_cmp(i, p_max_cl_class) < 0); ++i) {
        int32_t curr_board_clearance = java::fr_num(cl_matrix->value(java::fr_num(p_cl_class), java::fr_num(i), java::fr_num(p_layer)));
        if (java::fr_eq(curr_board_clearance, p_default_clearance)) {
            continue;
        }
        double curr_clearance = java::fr_num(p_par->coordinate_transform->board_to_dsn(curr_board_clearance));
        p_par->file->new_line();
        p_par->file->write(QString::fromUtf8("\x28\x63\x6c\x65\x61\x72\x20", 7));
        p_par->file->write(java::lang::Double::toString(curr_clearance));
        p_par->file->write(QString::fromUtf8("\x20\x28\x74\x79\x70\x65\x20", 7));
        p_par->identifier_type->write(cl_matrix->get_name(java::fr_num(p_cl_class)), java::narrow<java::io::OutputStreamWriter*>(p_par->file));
        p_par->file->write(QString::fromUtf8("\x5f", 1));
        p_par->identifier_type->write(cl_matrix->get_name(java::fr_num(i)), java::narrow<java::io::OutputStreamWriter*>(p_par->file));
        p_par->file->write(QString::fromUtf8("\x29\x29", 2));
    }
}

designformats::specctra::Rule_ClearanceRule* Rule::read_clearance_rule(designformats::specctra::Scanner* p_scanner) {
    try {
    double value;
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    if ((java::narrow<java::lang::Double*>(next_token) != nullptr)) {
        (java::fr_assign(value, java::narrow<java::lang::Double*>(next_token)->doubleValue()));
    } else     if ((java::narrow<java::lang::Integer*>(next_token) != nullptr)) {
        (java::fr_assign(value, java::narrow<java::lang::Integer*>(next_token)->intValue()));
    } else {
        java::lang::System::out.println(QString::fromUtf8("\x52\x75\x6c\x65\x2e\x72\x65\x61\x64\x5f\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x72\x75\x6c\x65\x3a\x20\x6e\x75\x6d\x62\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64", 41));
        return nullptr;
    }
    java::util::Collection<QString>* class_pairs = java::narrow<java::util::Collection<QString>*>(new java::util::LinkedList<QString>());
    (java::fr_assign(next_token, p_scanner->next_token()));
    if ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
        if ((!java::fr_eq(next_token, designformats::specctra::Keyword::OPEN_BRACKET))) {
            java::lang::System::out.println(QString::fromUtf8("\x52\x75\x6c\x65\x2e\x72\x65\x61\x64\x5f\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x72\x75\x6c\x65\x3a\x20\x28\x20\x65\x78\x70\x65\x63\x74\x65\x64", 36));
            return nullptr;
        }
        (java::fr_assign(next_token, p_scanner->next_token()));
        if ((!java::fr_eq(next_token, designformats::specctra::Keyword::TYPE))) {
            java::lang::System::out.println(QString::fromUtf8("\x52\x75\x6c\x65\x2e\x72\x65\x61\x64\x5f\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x72\x75\x6c\x65\x3a\x20\x74\x79\x70\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 39));
            return nullptr;
        }
        for (; ; ) {
            p_scanner->yybegin(java::fr_num(designformats::specctra::SpecctraFileScanner::IGNORE_QUOTE));
            (java::fr_assign(next_token, p_scanner->next_token()));
            if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
                break;
            }
            if (!java::is_string(next_token)) {
                java::lang::System::out.println(QString::fromUtf8("\x52\x75\x6c\x65\x2e\x72\x65\x61\x64\x5f\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x72\x75\x6c\x65\x3a\x20\x73\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 41));
                return nullptr;
            }
            class_pairs->add(java::as_string(next_token));
        }
        (java::fr_assign(next_token, p_scanner->next_token()));
        if ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
            java::lang::System::out.println(QString::fromUtf8("\x52\x75\x6c\x65\x2e\x72\x65\x61\x64\x5f\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x72\x75\x6c\x65\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 50));
            return nullptr;
        }
    }
    return java::narrow<designformats::specctra::Rule_ClearanceRule*>(new designformats::specctra::Rule_ClearanceRule(value, class_pairs));
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x52\x75\x6c\x65\x2e\x72\x65\x61\x64\x5f\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x72\x75\x6c\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 48));
    return nullptr;
    }
}

void Rule::write_item_clearance_class(QString p_name, datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier_type) {
    p_file->new_line();
    p_file->write(QString::fromUtf8("\x28\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x63\x6c\x61\x73\x73\x20", 17));
    p_identifier_type->write(p_name, java::narrow<java::io::OutputStreamWriter*>(p_file));
    p_file->write(QString::fromUtf8("\x29", 1));
}

Rule_WidthRule::Rule_WidthRule(double p_value) {
    (java::fr_assign(this->value, p_value));
}

Rule_ClearanceRule::Rule_ClearanceRule(double p_value, java::util::Collection<QString>* p_class_pairs) {
    (java::fr_assign(this->value, p_value));
    (java::fr_assign(this->clearance_class_pairs, p_class_pairs));
}

Rule_LayerRule::Rule_LayerRule(java::util::Collection<QString>* p_layer_names, java::util::Collection<designformats::specctra::Rule*>* p_rules) {
    (java::fr_assign(this->layer_names, p_layer_names));
    (java::fr_assign(this->rules, p_rules));
}
}}
