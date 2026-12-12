#include "designformats/specctra/AutorouteSettings.h"
#include "designformats/specctra/fr_package.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"
#include "board/Layer.h"
#include "board/LayerStructure.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"
#include "interactive/AutorouteSettings.h"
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
interactive::AutorouteSettings* AutorouteSettings::read_scope(designformats::specctra::Scanner* p_scanner, designformats::specctra::LayerStructure* p_layer_structure) {
    interactive::AutorouteSettings* result = java::narrow<interactive::AutorouteSettings*>(new interactive::AutorouteSettings(p_layer_structure->arr.length));
    bool with_fanout = java::fr_num(false);
    bool with_autoroute = java::fr_num(true);
    bool with_postroute = java::fr_num(true);
    java::lang::Object* next_token = nullptr;
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        try {
        (java::fr_assign(next_token, p_scanner->next_token()));
        } catch (java::io::IOException* e) {
        java::lang::System::out.println(QString::fromUtf8("\x41\x75\x74\x6f\x72\x6f\x75\x74\x65\x53\x65\x74\x74\x69\x6e\x67\x73\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 52));
        return nullptr;
        }
        if (java::fr_eq(next_token, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x41\x75\x74\x6f\x72\x6f\x75\x74\x65\x53\x65\x74\x74\x69\x6e\x67\x73\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x65\x6e\x64\x20\x6f\x66\x20\x66\x69\x6c\x65", 52));
            return nullptr;
        }
        if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(prev_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
            if (java::fr_eq(next_token, designformats::specctra::Keyword::FANOUT)) {
                (java::fr_assign(with_fanout, designformats::specctra::DsnFile::read_on_off_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner))));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::AUTOROUTE)) {
                (java::fr_assign(with_autoroute, designformats::specctra::DsnFile::read_on_off_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner))));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::POSTROUTE)) {
                (java::fr_assign(with_postroute, designformats::specctra::DsnFile::read_on_off_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner))));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::VIAS)) {
                result->set_vias_allowed(java::fr_num(designformats::specctra::DsnFile::read_on_off_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner))));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::VIA_COSTS)) {
                result->set_via_costs(java::fr_num(designformats::specctra::DsnFile::read_integer_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner))));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::PLANE_VIA_COSTS)) {
                result->set_plane_via_costs(java::fr_num(designformats::specctra::DsnFile::read_integer_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner))));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::START_RIPUP_COSTS)) {
                result->set_start_ripup_costs(java::fr_num(designformats::specctra::DsnFile::read_integer_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner))));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::START_PASS_NO)) {
                result->set_pass_no(java::fr_num(designformats::specctra::DsnFile::read_integer_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner))));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::LAYER_RULE)) {
                (java::fr_assign(result, AutorouteSettings::read_layer_rule(java::narrow<designformats::specctra::Scanner*>(p_scanner), java::narrow<designformats::specctra::LayerStructure*>(p_layer_structure), java::narrow<interactive::AutorouteSettings*>(result))));
                if (java::fr_eq(result, nullptr)) {
                    return nullptr;
                }
            } else {
                designformats::specctra::ScopeKeyword::skip_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner));
            }
        }
    }
    result->set_with_fanout(java::fr_num(with_fanout));
    result->set_with_autoroute(java::fr_num(with_autoroute));
    result->set_with_postroute(java::fr_num(with_postroute));
    return java::narrow<interactive::AutorouteSettings*>(result);
}

interactive::AutorouteSettings* AutorouteSettings::read_layer_rule(designformats::specctra::Scanner* p_scanner, designformats::specctra::LayerStructure* p_layer_structure, interactive::AutorouteSettings* p_settings) {
    p_scanner->yybegin(java::fr_num(designformats::specctra::SpecctraFileScanner::NAME));
    java::lang::Object* next_token = nullptr;
    try {
    (java::fr_assign(next_token, p_scanner->next_token()));
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x41\x75\x74\x6f\x72\x6f\x75\x74\x65\x53\x65\x74\x74\x69\x6e\x67\x73\x2e\x72\x65\x61\x64\x5f\x6c\x61\x79\x65\x72\x5f\x72\x75\x6c\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 57));
    return nullptr;
    }
    if (!java::is_string(next_token)) {
        java::lang::System::out.println(QString::fromUtf8("\x41\x75\x74\x6f\x72\x6f\x75\x74\x65\x53\x65\x74\x74\x69\x6e\x67\x73\x2e\x72\x65\x61\x64\x5f\x6c\x61\x79\x65\x72\x5f\x72\x75\x6c\x65\x3a\x20\x53\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 50));
        return nullptr;
    }
    int32_t layer_no = java::fr_num(p_layer_structure->get_no(java::as_string(next_token)));
    if ((java::fr_cmp(layer_no, 0) < 0)) {
        java::lang::System::out.println(QString::fromUtf8("\x41\x75\x74\x6f\x72\x6f\x75\x74\x65\x53\x65\x74\x74\x69\x6e\x67\x73\x2e\x72\x65\x61\x64\x5f\x6c\x61\x79\x65\x72\x5f\x72\x75\x6c\x65\x3a\x20\x6c\x61\x79\x65\x72\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 50));
        return nullptr;
    }
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        try {
        (java::fr_assign(next_token, p_scanner->next_token()));
        } catch (java::io::IOException* e) {
        java::lang::System::out.println(QString::fromUtf8("\x41\x75\x74\x6f\x72\x6f\x75\x74\x65\x53\x65\x74\x74\x69\x6e\x67\x73\x2e\x72\x65\x61\x64\x5f\x6c\x61\x79\x65\x72\x5f\x72\x75\x6c\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 57));
        return nullptr;
        }
        if (java::fr_eq(next_token, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x41\x75\x74\x6f\x72\x6f\x75\x74\x65\x53\x65\x74\x74\x69\x6e\x67\x73\x2e\x72\x65\x61\x64\x5f\x6c\x61\x79\x65\x72\x5f\x72\x75\x6c\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x65\x6e\x64\x20\x6f\x66\x20\x66\x69\x6c\x65", 57));
            return nullptr;
        }
        if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(prev_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
            if (java::fr_eq(next_token, designformats::specctra::Keyword::ACTIVE)) {
                p_settings->set_layer_active(java::fr_num(layer_no), java::fr_num(designformats::specctra::DsnFile::read_on_off_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner))));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::PREFERRED_DIRECTION)) {
                try {
                bool pref_dir_is_horizontal = java::fr_num(true);
                (java::fr_assign(next_token, p_scanner->next_token()));
                if (java::fr_eq(next_token, designformats::specctra::Keyword::VERTICAL)) {
                    (java::fr_assign(pref_dir_is_horizontal, false));
                } else                 if ((!java::fr_eq(next_token, designformats::specctra::Keyword::HORIZONTAL))) {
                    java::lang::System::out.println(QString::fromUtf8("\x41\x75\x74\x6f\x72\x6f\x75\x74\x65\x53\x65\x74\x74\x69\x6e\x67\x73\x2e\x72\x65\x61\x64\x5f\x6c\x61\x79\x65\x72\x5f\x72\x75\x6c\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x6b\x65\x79\x20\x77\x6f\x72\x64", 54));
                    return nullptr;
                }
                p_settings->set_preferred_direction_is_horizontal(java::fr_num(layer_no), java::fr_num(pref_dir_is_horizontal));
                (java::fr_assign(next_token, p_scanner->next_token()));
                if ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
                    java::lang::System::out.println(QString::fromUtf8("\x41\x75\x74\x6f\x72\x6f\x75\x74\x65\x53\x65\x74\x74\x69\x6e\x67\x73\x2e\x72\x65\x61\x64\x5f\x6c\x61\x79\x65\x72\x5f\x72\x75\x6c\x65\x3a\x20\x75\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 60));
                    return nullptr;
                }
                } catch (java::io::IOException* e) {
                java::lang::System::out.println(QString::fromUtf8("\x41\x75\x74\x6f\x72\x6f\x75\x74\x65\x53\x65\x74\x74\x69\x6e\x67\x73\x2e\x72\x65\x61\x64\x5f\x6c\x61\x79\x65\x72\x5f\x72\x75\x6c\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 57));
                return nullptr;
                }
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::PREFERRED_DIRECTION_TRACE_COSTS)) {
                p_settings->set_preferred_direction_trace_costs(java::fr_num(layer_no), java::fr_num(designformats::specctra::DsnFile::read_float_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner))));
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::AGAINST_PREFERRED_DIRECTION_TRACE_COSTS)) {
                p_settings->set_against_preferred_direction_trace_costs(java::fr_num(layer_no), java::fr_num(designformats::specctra::DsnFile::read_float_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner))));
            } else {
                designformats::specctra::ScopeKeyword::skip_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner));
            }
        }
    }
    return java::narrow<interactive::AutorouteSettings*>(p_settings);
}

void AutorouteSettings::write_scope(datastructures::IndentFileWriter* p_file, interactive::AutorouteSettings* p_settings, board::LayerStructure* p_layer_structure, datastructures::IdentifierType* p_identifier_type) {
    p_file->start_scope();
    p_file->write(QString::fromUtf8("\x61\x75\x74\x6f\x72\x6f\x75\x74\x65\x5f\x73\x65\x74\x74\x69\x6e\x67\x73", 18));
    p_file->new_line();
    p_file->write(QString::fromUtf8("\x28\x66\x61\x6e\x6f\x75\x74\x20", 8));
    if (p_settings->get_with_fanout()) {
        p_file->write(QString::fromUtf8("\x6f\x6e\x29", 3));
    } else {
        p_file->write(QString::fromUtf8("\x6f\x66\x66\x29", 4));
    }
    p_file->new_line();
    p_file->write(QString::fromUtf8("\x28\x61\x75\x74\x6f\x72\x6f\x75\x74\x65\x20", 11));
    if (p_settings->get_with_autoroute()) {
        p_file->write(QString::fromUtf8("\x6f\x6e\x29", 3));
    } else {
        p_file->write(QString::fromUtf8("\x6f\x66\x66\x29", 4));
    }
    p_file->new_line();
    p_file->write(QString::fromUtf8("\x28\x70\x6f\x73\x74\x72\x6f\x75\x74\x65\x20", 11));
    if (p_settings->get_with_postroute()) {
        p_file->write(QString::fromUtf8("\x6f\x6e\x29", 3));
    } else {
        p_file->write(QString::fromUtf8("\x6f\x66\x66\x29", 4));
    }
    p_file->new_line();
    p_file->write(QString::fromUtf8("\x28\x76\x69\x61\x73\x20", 6));
    if (p_settings->get_vias_allowed()) {
        p_file->write(QString::fromUtf8("\x6f\x6e\x29", 3));
    } else {
        p_file->write(QString::fromUtf8("\x6f\x66\x66\x29", 4));
    }
    p_file->new_line();
    p_file->write(QString::fromUtf8("\x28\x76\x69\x61\x5f\x63\x6f\x73\x74\x73\x20", 11));
{
        java::lang::Integer* via_costs = java::lang::Integer::valueOf(java::fr_num(p_settings->get_via_costs()));
        p_file->write(via_costs->toString());
    }
    p_file->write(QString::fromUtf8("\x29", 1));
    p_file->new_line();
    p_file->write(QString::fromUtf8("\x28\x70\x6c\x61\x6e\x65\x5f\x76\x69\x61\x5f\x63\x6f\x73\x74\x73\x20", 17));
{
        java::lang::Integer* via_costs = java::lang::Integer::valueOf(java::fr_num(p_settings->get_plane_via_costs()));
        p_file->write(via_costs->toString());
    }
    p_file->write(QString::fromUtf8("\x29", 1));
    p_file->new_line();
    p_file->write(QString::fromUtf8("\x28\x73\x74\x61\x72\x74\x5f\x72\x69\x70\x75\x70\x5f\x63\x6f\x73\x74\x73\x20", 19));
{
        java::lang::Integer* ripup_costs = java::lang::Integer::valueOf(java::fr_num(p_settings->get_start_ripup_costs()));
        p_file->write(ripup_costs->toString());
    }
    p_file->write(QString::fromUtf8("\x29", 1));
    p_file->new_line();
    p_file->write(QString::fromUtf8("\x28\x73\x74\x61\x72\x74\x5f\x70\x61\x73\x73\x5f\x6e\x6f\x20", 15));
{
        java::lang::Integer* pass_no = java::lang::Integer::valueOf(java::fr_num(p_settings->get_pass_no()));
        p_file->write(pass_no->toString());
    }
    p_file->write(QString::fromUtf8("\x29", 1));
    for (int32_t i = 0; (java::fr_cmp(i, p_layer_structure->arr.length) < 0); ++i) {
        board::Layer* curr_layer = java::narrow<board::Layer*>(p_layer_structure->arr[i]);
        p_file->start_scope();
        p_file->write(QString::fromUtf8("\x6c\x61\x79\x65\x72\x5f\x72\x75\x6c\x65\x20", 11));
        p_identifier_type->write(curr_layer->name, java::narrow<java::io::OutputStreamWriter*>(p_file));
        p_file->new_line();
        p_file->write(QString::fromUtf8("\x28\x61\x63\x74\x69\x76\x65\x20", 8));
        if (p_settings->get_layer_active(java::fr_num(i))) {
            p_file->write(QString::fromUtf8("\x6f\x6e\x29", 3));
        } else {
            p_file->write(QString::fromUtf8("\x6f\x66\x66\x29", 4));
        }
        p_file->new_line();
        p_file->write(QString::fromUtf8("\x28\x70\x72\x65\x66\x65\x72\x72\x65\x64\x5f\x64\x69\x72\x65\x63\x74\x69\x6f\x6e\x20", 21));
        if (p_settings->get_preferred_direction_is_horizontal(java::fr_num(i))) {
            p_file->write(QString::fromUtf8("\x68\x6f\x72\x69\x7a\x6f\x6e\x74\x61\x6c\x29", 11));
        } else {
            p_file->write(QString::fromUtf8("\x76\x65\x72\x74\x69\x63\x61\x6c\x29", 9));
        }
        p_file->new_line();
        p_file->write(QString::fromUtf8("\x28\x70\x72\x65\x66\x65\x72\x72\x65\x64\x5f\x64\x69\x72\x65\x63\x74\x69\x6f\x6e\x5f\x74\x72\x61\x63\x65\x5f\x63\x6f\x73\x74\x73\x20", 33));
        java::lang::Float* trace_costs = java::lang::Float::valueOf(java::fr_num(static_cast<float>(p_settings->get_preferred_direction_trace_costs(java::fr_num(i)))));
        p_file->write(trace_costs->toString());
        p_file->write(QString::fromUtf8("\x29", 1));
        p_file->new_line();
        p_file->write(QString::fromUtf8("\x28\x61\x67\x61\x69\x6e\x73\x74\x5f\x70\x72\x65\x66\x65\x72\x72\x65\x64\x5f\x64\x69\x72\x65\x63\x74\x69\x6f\x6e\x5f\x74\x72\x61\x63\x65\x5f\x63\x6f\x73\x74\x73\x20", 41));
        (java::fr_assign(trace_costs, static_cast<float>(p_settings->get_against_preferred_direction_trace_costs(java::fr_num(i)))));
        p_file->write(trace_costs->toString());
        p_file->write(QString::fromUtf8("\x29", 1));
        p_file->end_scope();
    }
    p_file->end_scope();
}
}}
