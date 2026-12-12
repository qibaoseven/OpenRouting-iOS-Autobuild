#include "designformats/specctra/NetClass.h"
#include "designformats/specctra/fr_package.h"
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
NetClass::NetClass(QString p_name, QString p_trace_clearance_class, java::util::Collection<QString>* p_net_list, java::util::Collection<designformats::specctra::Rule*>* p_rules, java::util::Collection<designformats::specctra::Rule_LayerRule*>* p_layer_rules, java::util::Collection<QString>* p_use_via, java::util::Collection<QString>* p_use_layer, QString p_via_rule, bool p_shove_fixed, bool p_pull_tight, double p_min_trace_length, double p_max_trace_length) {
    (java::fr_assign(this->name, p_name));
    (java::fr_assign(this->trace_clearance_class, p_trace_clearance_class));
    (java::fr_assign(this->net_list, p_net_list));
    (java::fr_assign(this->rules, p_rules));
    (java::fr_assign(this->layer_rules, p_layer_rules));
    (java::fr_assign(this->use_via, p_use_via));
    (java::fr_assign(this->use_layer, p_use_layer));
    (java::fr_assign(this->via_rule, p_via_rule));
    (java::fr_assign(this->shove_fixed, p_shove_fixed));
    (java::fr_assign(this->pull_tight, p_pull_tight));
    (java::fr_assign(this->min_trace_length, p_min_trace_length));
    (java::fr_assign(this->max_trace_length, p_max_trace_length));
}

designformats::specctra::NetClass* NetClass::read_scope(designformats::specctra::Scanner* p_scanner) {
    try {
    p_scanner->yybegin(java::fr_num(designformats::specctra::SpecctraFileScanner::NAME));
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    if (!java::is_string(next_token)) {
        java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x43\x6c\x61\x73\x73\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x53\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 36));
        return nullptr;
    }
    QString class_name = java::as_string(next_token);
    java::util::Collection<QString>* net_list = java::narrow<java::util::Collection<QString>*>(new java::util::LinkedList<QString>());
    bool rules_missing = java::fr_num(false);
    for (; ; ) {
        p_scanner->yybegin(java::fr_num(designformats::specctra::SpecctraFileScanner::NAME));
        (java::fr_assign(next_token, p_scanner->next_token()));
        if (java::fr_eq(next_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
            break;
        }
        if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            (java::fr_assign(rules_missing, true));
            break;
        }
        if (!java::is_string(next_token)) {
            java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x43\x6c\x61\x73\x73\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x53\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 36));
            return nullptr;
        }
        net_list->add(java::as_string(next_token));
    }
    java::util::Collection<designformats::specctra::Rule*>* rules = java::narrow<java::util::Collection<designformats::specctra::Rule*>*>(new java::util::LinkedList<designformats::specctra::Rule*>());
    java::util::Collection<designformats::specctra::Rule_LayerRule*>* layer_rules = java::narrow<java::util::Collection<designformats::specctra::Rule_LayerRule*>*>(new java::util::LinkedList<designformats::specctra::Rule_LayerRule*>());
    java::util::Collection<QString>* use_via = java::narrow<java::util::Collection<QString>*>(new java::util::LinkedList<QString>());
    java::util::Collection<QString>* use_layer = java::narrow<java::util::Collection<QString>*>(new java::util::LinkedList<QString>());
    QString via_rule = nullptr;
    QString trace_clearance_class = nullptr;
    bool pull_tight = java::fr_num(true);
    bool shove_fixed = java::fr_num(false);
    double min_trace_length = java::fr_num(0);
    double max_trace_length = java::fr_num(0);
    if (!rules_missing) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        for (; ; ) {
            (java::fr_assign(next_token, p_scanner->next_token()));
            if (java::fr_eq(next_token, nullptr)) {
                java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x43\x6c\x61\x73\x73\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x65\x6e\x64\x20\x6f\x66\x20\x66\x69\x6c\x65", 43));
                return nullptr;
            }
            if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
                break;
            }
            if (java::fr_eq(prev_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
                if (java::fr_eq(next_token, designformats::specctra::Keyword::RULE)) {
                    rules->addAll(designformats::specctra::Rule::read_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner)));
                } else                 if (java::fr_eq(next_token, designformats::specctra::Keyword::LAYER_RULE)) {
                    layer_rules->add(designformats::specctra::Rule::read_layer_rule_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner)));
                } else                 if (java::fr_eq(next_token, designformats::specctra::Keyword::VIA_RULE)) {
                    (java::fr_assign(via_rule, designformats::specctra::DsnFile::read_string_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner))));
                } else                 if (java::fr_eq(next_token, designformats::specctra::Keyword::CIRCUIT)) {
                    designformats::specctra::Circuit_ReadScopeResult* curr_rule = java::narrow<designformats::specctra::Circuit_ReadScopeResult*>(designformats::specctra::Circuit::read_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner)));
                    if ((!java::fr_eq(curr_rule, nullptr))) {
                        (java::fr_assign(max_trace_length, curr_rule->max_length));
                        (java::fr_assign(min_trace_length, curr_rule->min_length));
                        use_via->addAll(curr_rule->use_via);
                        use_layer->addAll(curr_rule->use_layer);
                    }
                } else                 if (java::fr_eq(next_token, designformats::specctra::Keyword::CLEARANCE_CLASS)) {
                    (java::fr_assign(trace_clearance_class, designformats::specctra::DsnFile::read_string_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner))));
                    if (java::fr_eq(trace_clearance_class, nullptr)) {
                        return nullptr;
                    }
                } else                 if (java::fr_eq(next_token, designformats::specctra::Keyword::SHOVE_FIXED)) {
                    (java::fr_assign(shove_fixed, designformats::specctra::DsnFile::read_on_off_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner))));
                } else                 if (java::fr_eq(next_token, designformats::specctra::Keyword::PULL_TIGHT)) {
                    (java::fr_assign(pull_tight, designformats::specctra::DsnFile::read_on_off_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner))));
                } else {
                    designformats::specctra::ScopeKeyword::skip_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner));
                }
            }
            (java::fr_assign(prev_token, next_token));
        }
    }
    return java::narrow<designformats::specctra::NetClass*>(new designformats::specctra::NetClass(class_name, trace_clearance_class, net_list, rules, layer_rules, use_via, use_layer, via_rule, shove_fixed, pull_tight, min_trace_length, max_trace_length));
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x43\x6c\x61\x73\x73\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x77\x68\x69\x6c\x65\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 49));
    return nullptr;
    }
}

designformats::specctra::NetClass_ClassClass* NetClass::read_class_class_scope(designformats::specctra::Scanner* p_scanner) {
    try {
    java::util::Collection<QString>* classes = java::narrow<java::util::Collection<QString>*>(new java::util::LinkedList<QString>());
    java::util::Collection<designformats::specctra::Rule*>* rules = java::narrow<java::util::Collection<designformats::specctra::Rule*>*>(new java::util::LinkedList<designformats::specctra::Rule*>());
    java::util::Collection<designformats::specctra::Rule_LayerRule*>* layer_rules = java::narrow<java::util::Collection<designformats::specctra::Rule_LayerRule*>*>(new java::util::LinkedList<designformats::specctra::Rule_LayerRule*>());
    java::lang::Object* prev_token = nullptr;
    for (; ; ) {
        java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
        if (java::fr_eq(next_token, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x43\x6c\x61\x73\x73\x43\x6c\x61\x73\x73\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x65\x6e\x64\x20\x6f\x66\x20\x66\x69\x6c\x65", 45));
            return nullptr;
        }
        if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(prev_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
            if (java::fr_eq(next_token, designformats::specctra::Keyword::CLASSES)) {
                classes->addAll(designformats::specctra::DsnFile::read_string_list_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner)));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::RULE)) {
                rules->addAll(designformats::specctra::Rule::read_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner)));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::LAYER_RULE)) {
                layer_rules->add(designformats::specctra::Rule::read_layer_rule_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner)));
            }
        }
        (java::fr_assign(prev_token, next_token));
    }
    return java::narrow<designformats::specctra::NetClass_ClassClass*>(new designformats::specctra::NetClass_ClassClass(classes, rules, layer_rules));
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x43\x6c\x61\x73\x73\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x77\x68\x69\x6c\x65\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 49));
    return nullptr;
    }
}

NetClass_ClassClass::NetClass_ClassClass(java::util::Collection<QString>* p_class_names, java::util::Collection<designformats::specctra::Rule*>* p_rules, java::util::Collection<designformats::specctra::Rule_LayerRule*>* p_layer_rules) {
    (java::fr_assign(this->class_names, p_class_names));
    (java::fr_assign(this->rules, p_rules));
    (java::fr_assign(this->layer_rules, p_layer_rules));
}
}}
