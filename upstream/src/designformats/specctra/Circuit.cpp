#include "designformats/specctra/Circuit.h"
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
designformats::specctra::Circuit_ReadScopeResult* Circuit::read_scope(designformats::specctra::Scanner* p_scanner) {
    java::lang::Object* next_token = nullptr;
    double min_trace_length = java::fr_num(0);
    double max_trace_length = java::fr_num(0);
    java::util::Collection<QString>* use_via = java::narrow<java::util::Collection<QString>*>(new java::util::LinkedList<QString>());
    java::util::Collection<QString>* use_layer = java::narrow<java::util::Collection<QString>*>(new java::util::LinkedList<QString>());
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        try {
        (java::fr_assign(next_token, p_scanner->next_token()));
        } catch (java::io::IOException* e) {
        java::lang::System::out.println(QString::fromUtf8("\x43\x69\x72\x63\x75\x69\x74\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 42));
        return nullptr;
        }
        if (java::fr_eq(next_token, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x43\x69\x72\x63\x75\x69\x74\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x65\x6e\x64\x20\x6f\x66\x20\x66\x69\x6c\x65", 42));
            return nullptr;
        }
        if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(prev_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
            if (java::fr_eq(next_token, designformats::specctra::Keyword::LENGTH)) {
                designformats::specctra::Circuit_LengthMatchingRule* length_rule = java::narrow<designformats::specctra::Circuit_LengthMatchingRule*>(Circuit::read_length_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner)));
                if ((!java::fr_eq(length_rule, nullptr))) {
                    (java::fr_assign(min_trace_length, length_rule->min_length));
                    (java::fr_assign(max_trace_length, length_rule->max_length));
                }
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::USE_VIA)) {
                use_via->addAll(designformats::specctra::Structure::read_via_padstacks(java::narrow<designformats::specctra::Scanner*>(p_scanner)));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::USE_LAYER)) {
                use_layer->addAll(designformats::specctra::DsnFile::read_string_list_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner)));
            } else {
                designformats::specctra::ScopeKeyword::skip_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner));
            }
        }
    }
    return java::narrow<designformats::specctra::Circuit_ReadScopeResult*>(new designformats::specctra::Circuit_ReadScopeResult(max_trace_length, min_trace_length, use_via, use_layer));
}

designformats::specctra::Circuit_LengthMatchingRule* Circuit::read_length_scope(designformats::specctra::Scanner* p_scanner) {
    designformats::specctra::Circuit_LengthMatchingRule* result = nullptr;
    java::Array<double> length_arr = java::Array<double>(2);
    java::lang::Object* next_token = nullptr;
    for (int32_t i = 0; (java::fr_cmp(i, 2) < 0); ++i) {
        try {
        (java::fr_assign(next_token, p_scanner->next_token()));
        } catch (java::io::IOException* e) {
        java::lang::System::out.println(QString::fromUtf8("\x43\x69\x72\x63\x75\x69\x74\x2e\x72\x65\x61\x64\x5f\x6c\x65\x6e\x67\x74\x68\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 49));
        return nullptr;
        }
        if ((java::narrow<java::lang::Double*>(next_token) != nullptr)) {
            (java::fr_assign(length_arr[i], java::narrow<java::lang::Double*>(next_token)->doubleValue()));
        } else         if ((java::narrow<java::lang::Integer*>(next_token) != nullptr)) {
            (java::fr_assign(length_arr[i], java::narrow<java::lang::Integer*>(next_token)->intValue()));
        } else {
            java::lang::System::out.println(QString::fromUtf8("\x43\x69\x72\x63\x75\x69\x74\x2e\x72\x65\x61\x64\x5f\x6c\x65\x6e\x67\x74\x68\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6e\x75\x6d\x62\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64", 42));
            return nullptr;
        }
    }
    (java::fr_assign(result, new designformats::specctra::Circuit_LengthMatchingRule(length_arr[0], length_arr[1])));
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        try {
        (java::fr_assign(next_token, p_scanner->next_token()));
        } catch (java::io::IOException* e) {
        java::lang::System::out.println(QString::fromUtf8("\x43\x69\x72\x63\x75\x69\x74\x2e\x72\x65\x61\x64\x5f\x6c\x65\x6e\x67\x74\x68\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 49));
        return nullptr;
        }
        if (java::fr_eq(next_token, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x43\x69\x72\x63\x75\x69\x74\x2e\x72\x65\x61\x64\x5f\x6c\x65\x6e\x67\x74\x68\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x65\x6e\x64\x20\x6f\x66\x20\x66\x69\x6c\x65", 49));
            return nullptr;
        }
        if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(prev_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
            designformats::specctra::ScopeKeyword::skip_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner));
        }
    }
    return java::narrow<designformats::specctra::Circuit_LengthMatchingRule*>(result);
}

Circuit_ReadScopeResult::Circuit_ReadScopeResult(double p_max_length, double p_min_length, java::util::Collection<QString>* p_use_via, java::util::Collection<QString>* p_use_layer) {
    (java::fr_assign(this->max_length, p_max_length));
    (java::fr_assign(this->min_length, p_min_length));
    (java::fr_assign(this->use_via, p_use_via));
    (java::fr_assign(this->use_layer, p_use_layer));
}

Circuit_LengthMatchingRule::Circuit_LengthMatchingRule(double p_max_length, double p_min_length) {
    (java::fr_assign(this->max_length, p_max_length));
    (java::fr_assign(this->min_length, p_min_length));
}
}}
