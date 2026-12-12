#include "designformats/specctra/PartLibrary.h"
#include "designformats/specctra/fr_package.h"
#include "board/Component.h"
#include "library/LogicalParts.h"
#include "library/LogicalPart.h"
#include "library/LogicalPart.h"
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
PartLibrary::PartLibrary() : designformats::specctra::ScopeKeyword(QString::fromUtf8("\x70\x61\x72\x74\x5f\x6c\x69\x62\x72\x61\x72\x79", 12)) {

}

bool PartLibrary::read_scope(designformats::specctra::ReadScopeParameter* p_par) {
    java::lang::Object* next_token = nullptr;
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        try {
        (java::fr_assign(next_token, p_par->scanner->next_token()));
        } catch (java::io::IOException* e) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x74\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 46));
        java::lang::System::out.println(e);
        return java::fr_num(false);
        }
        if (java::fr_eq(next_token, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x74\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x65\x6e\x64\x20\x6f\x66\x20\x66\x69\x6c\x65", 46));
            return java::fr_num(false);
        }
        if (java::fr_eq(next_token, CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(prev_token, OPEN_BRACKET)) {
            if (java::fr_eq(next_token, designformats::specctra::Keyword::LOGICAL_PART_MAPPING)) {
                designformats::specctra::PartLibrary_LogicalPartMapping* next_mapping = java::narrow<designformats::specctra::PartLibrary_LogicalPartMapping*>(this->read_logical_part_mapping(java::narrow<designformats::specctra::Scanner*>(p_par->scanner)));
                if (java::fr_eq(next_mapping, nullptr)) {
                    return java::fr_num(false);
                }
                p_par->logical_part_mappings->add(next_mapping);
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::LOGICAL_PART)) {
                designformats::specctra::PartLibrary_LogicalPart* next_part = java::narrow<designformats::specctra::PartLibrary_LogicalPart*>(this->read_logical_part(java::narrow<designformats::specctra::Scanner*>(p_par->scanner)));
                if (java::fr_eq(next_part, nullptr)) {
                    return java::fr_num(false);
                }
                p_par->logical_parts->add(next_part);
            } else {
                this->skip_scope(java::narrow<designformats::specctra::Scanner*>(p_par->scanner));
            }
        }
    }
    return java::fr_num(true);
}

void PartLibrary::write_scope(designformats::specctra::WriteScopeParameter* p_par) {
    library::LogicalParts* logical_parts = java::narrow<library::LogicalParts*>(p_par->board->library->logical_parts);
    if ((java::fr_cmp(logical_parts->count(), 0) <= 0)) {
        return;
    }
    p_par->file->start_scope();
    p_par->file->write(QString::fromUtf8("\x70\x61\x72\x74\x5f\x6c\x69\x62\x72\x61\x72\x79", 12));
    for (int32_t i = 1; (java::fr_cmp(i, logical_parts->count()) <= 0); ++i) {
        library::LogicalPart* curr_part = java::narrow<library::LogicalPart*>(logical_parts->get(i));
        p_par->file->start_scope();
        p_par->file->write(QString::fromUtf8("\x6c\x6f\x67\x69\x63\x61\x6c\x5f\x70\x61\x72\x74\x5f\x6d\x61\x70\x70\x69\x6e\x67\x20", 21));
        p_par->identifier_type->write(curr_part->name, java::narrow<java::io::OutputStreamWriter*>(p_par->file));
        p_par->file->new_line();
        p_par->file->write(QString::fromUtf8("\x28\x63\x6f\x6d\x70", 5));
        for (int32_t j = 1; (java::fr_cmp(j, p_par->board->components->count()) <= 0); ++j) {
            board::Component* curr_compomnent = java::narrow<board::Component*>(p_par->board->components->get(j));
            if (java::fr_eq(curr_compomnent->get_logical_part(), curr_part)) {
                p_par->file->write(QString::fromUtf8("\x20", 1));
                p_par->file->write(curr_compomnent->name);
            }
        }
        p_par->file->write(QString::fromUtf8("\x29", 1));
        p_par->file->end_scope();
    }
    for (int32_t i = 1; (java::fr_cmp(i, logical_parts->count()) <= 0); ++i) {
        library::LogicalPart* curr_part = java::narrow<library::LogicalPart*>(logical_parts->get(i));
        p_par->file->start_scope();
        p_par->file->write(QString::fromUtf8("\x6c\x6f\x67\x69\x63\x61\x6c\x5f\x70\x61\x72\x74\x20", 13));
        p_par->identifier_type->write(curr_part->name, java::narrow<java::io::OutputStreamWriter*>(p_par->file));
        p_par->file->new_line();
        for (int32_t j = 0; (java::fr_cmp(j, curr_part->pin_count()) < 0); ++j) {
            p_par->file->new_line();
            library::LogicalPart_PartPin* curr_pin = java::narrow<library::LogicalPart_PartPin*>(curr_part->get_pin(java::fr_num(j)));
            p_par->file->write(QString::fromUtf8("\x28\x70\x69\x6e\x20", 5));
            p_par->identifier_type->write(curr_pin->pin_name, java::narrow<java::io::OutputStreamWriter*>(p_par->file));
            p_par->file->write(QString::fromUtf8("\x20\x30\x20", 3));
            p_par->identifier_type->write(curr_pin->gate_name, java::narrow<java::io::OutputStreamWriter*>(p_par->file));
            p_par->file->write(QString::fromUtf8("\x20", 1));
            java::lang::Integer* gate_swap_code = java::lang::Integer::valueOf(java::fr_num(curr_pin->gate_swap_code));
            p_par->file->write(gate_swap_code->toString());
            p_par->file->write(QString::fromUtf8("\x20", 1));
            p_par->identifier_type->write(curr_pin->gate_pin_name, java::narrow<java::io::OutputStreamWriter*>(p_par->file));
            p_par->file->write(QString::fromUtf8("\x20", 1));
            java::lang::Integer* gate_pin_swap_code = java::lang::Integer::valueOf(java::fr_num(curr_pin->gate_pin_swap_code));
            p_par->file->write(gate_pin_swap_code->toString());
            p_par->file->write(QString::fromUtf8("\x29", 1));
        }
        p_par->file->end_scope();
    }
    p_par->file->end_scope();
}

designformats::specctra::PartLibrary_LogicalPartMapping* PartLibrary::read_logical_part_mapping(designformats::specctra::Scanner* p_scanner) {
    try {
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    if (!java::is_string(next_token)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x74\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x6c\x6f\x67\x69\x63\x61\x6c\x5f\x70\x61\x72\x74\x5f\x6d\x61\x70\x70\x69\x6e\x67\x3a\x20\x73\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 54));
        return nullptr;
    }
    QString name = java::as_string(next_token);
    (java::fr_assign(next_token, p_scanner->next_token()));
    if ((!java::fr_eq(next_token, designformats::specctra::Keyword::OPEN_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x74\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x6c\x6f\x67\x69\x63\x61\x6c\x5f\x70\x61\x72\x74\x5f\x6d\x61\x70\x70\x69\x6e\x67\x3a\x20\x6f\x70\x65\x6e\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 60));
        return nullptr;
    }
    (java::fr_assign(next_token, p_scanner->next_token()));
    if ((!java::fr_eq(next_token, designformats::specctra::Keyword::COMPONENT_SCOPE))) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x74\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x6c\x6f\x67\x69\x63\x61\x6c\x5f\x70\x61\x72\x74\x5f\x6d\x61\x70\x70\x69\x6e\x67\x3a\x20\x4b\x65\x79\x77\x6f\x72\x64\x2e\x43\x4f\x4d\x50\x4f\x4e\x45\x4e\x54\x5f\x53\x43\x4f\x50\x45\x20\x65\x78\x70\x65\x63\x74\x65\x64", 71));
        return nullptr;
    }
    java::util::TreeSet<QString>* result = java::narrow<java::util::TreeSet<QString>*>(new java::util::TreeSet<QString>());
    for (; ; ) {
        p_scanner->yybegin(java::fr_num(designformats::specctra::SpecctraFileScanner::NAME));
        (java::fr_assign(next_token, p_scanner->next_token()));
        if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            break;
        }
        if (!java::is_string(next_token)) {
            java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x74\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x6c\x6f\x67\x69\x63\x61\x6c\x5f\x70\x61\x72\x74\x5f\x6d\x61\x70\x70\x69\x6e\x67\x3a\x20\x73\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 54));
            return nullptr;
        }
        result->add(java::as_string(next_token));
    }
    (java::fr_assign(next_token, p_scanner->next_token()));
    if ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x74\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x6c\x6f\x67\x69\x63\x61\x6c\x5f\x70\x61\x72\x74\x5f\x6d\x61\x70\x70\x69\x6e\x67\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 63));
        return nullptr;
    }
    return java::narrow<designformats::specctra::PartLibrary_LogicalPartMapping*>(new designformats::specctra::PartLibrary_LogicalPartMapping(name, result));
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x74\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x6c\x6f\x67\x69\x63\x61\x6c\x5f\x70\x61\x72\x74\x5f\x6d\x61\x70\x70\x69\x6e\x67\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 61));
    return nullptr;
    }
}

designformats::specctra::PartLibrary_LogicalPart* PartLibrary::read_logical_part(designformats::specctra::Scanner* p_scanner) {
    java::util::Collection<designformats::specctra::PartLibrary_PartPin*>* part_pins = java::narrow<java::util::Collection<designformats::specctra::PartLibrary_PartPin*>*>(new java::util::LinkedList<designformats::specctra::PartLibrary_PartPin*>());
    java::lang::Object* next_token = nullptr;
    try {
    (java::fr_assign(next_token, p_scanner->next_token()));
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x74\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x6c\x6f\x67\x69\x63\x61\x6c\x5f\x70\x61\x72\x74\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 53));
    return nullptr;
    }
    if (!java::is_string(next_token)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x74\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x6c\x6f\x67\x69\x63\x61\x6c\x5f\x70\x61\x72\x74\x3a\x20\x73\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 46));
        return nullptr;
    }
    QString part_name = java::as_string(next_token);
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        try {
        (java::fr_assign(next_token, p_scanner->next_token()));
        } catch (java::io::IOException* e) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x74\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x6c\x6f\x67\x69\x63\x61\x6c\x5f\x70\x61\x72\x74\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 53));
        return nullptr;
        }
        if (java::fr_eq(next_token, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x74\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x6c\x6f\x67\x69\x63\x61\x6c\x5f\x70\x61\x72\x74\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x65\x6e\x64\x20\x6f\x66\x20\x66\x69\x6c\x65", 53));
            return nullptr;
        }
        if (java::fr_eq(next_token, CLOSED_BRACKET)) {
            break;
        }
        bool read_ok = java::fr_num(true);
        if (java::fr_eq(prev_token, OPEN_BRACKET)) {
            if (java::fr_eq(next_token, designformats::specctra::Keyword::PIN)) {
                designformats::specctra::PartLibrary_PartPin* curr_part_pin = java::narrow<designformats::specctra::PartLibrary_PartPin*>(this->read_part_pin(java::narrow<designformats::specctra::Scanner*>(p_scanner)));
                if (java::fr_eq(curr_part_pin, nullptr)) {
                    return nullptr;
                }
                part_pins->add(curr_part_pin);
            } else {
                this->skip_scope(java::narrow<designformats::specctra::Scanner*>(p_scanner));
            }
        }
        if (!read_ok) {
            return nullptr;
        }
    }
    return java::narrow<designformats::specctra::PartLibrary_LogicalPart*>(new designformats::specctra::PartLibrary_LogicalPart(part_name, part_pins));
}

designformats::specctra::PartLibrary_PartPin* PartLibrary::read_part_pin(designformats::specctra::Scanner* p_scanner) {
    try {
    p_scanner->yybegin(java::fr_num(designformats::specctra::SpecctraFileScanner::NAME));
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(p_scanner->next_token());
    if (!java::is_string(next_token)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x74\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x70\x61\x72\x74\x5f\x70\x69\x6e\x3a\x20\x73\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 42));
        return nullptr;
    }
    QString pin_name = java::as_string(next_token);
    (java::fr_assign(next_token, p_scanner->next_token()));
    if (!(java::narrow<java::lang::Integer*>(next_token) != nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x74\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x70\x61\x72\x74\x5f\x70\x69\x6e\x3a\x20\x69\x6e\x74\x65\x67\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64", 43));
        return nullptr;
    }
    p_scanner->yybegin(java::fr_num(designformats::specctra::SpecctraFileScanner::NAME));
    (java::fr_assign(next_token, p_scanner->next_token()));
    if (!java::is_string(next_token)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x74\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x70\x61\x72\x74\x5f\x70\x69\x6e\x3a\x20\x73\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 42));
        return nullptr;
    }
    QString gate_name = java::as_string(next_token);
    (java::fr_assign(next_token, p_scanner->next_token()));
    if (!(java::narrow<java::lang::Integer*>(next_token) != nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x74\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x70\x61\x72\x74\x5f\x70\x69\x6e\x3a\x20\x69\x6e\x74\x65\x67\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64", 43));
        return nullptr;
    }
    int32_t gate_swap_code = java::fr_num(java::narrow<java::lang::Integer*>(next_token));
    p_scanner->yybegin(java::fr_num(designformats::specctra::SpecctraFileScanner::NAME));
    (java::fr_assign(next_token, p_scanner->next_token()));
    if (!java::is_string(next_token)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x74\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x70\x61\x72\x74\x5f\x70\x69\x6e\x3a\x20\x73\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 42));
        return nullptr;
    }
    QString gate_pin_name = java::as_string(next_token);
    (java::fr_assign(next_token, p_scanner->next_token()));
    if (!(java::narrow<java::lang::Integer*>(next_token) != nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x74\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x70\x61\x72\x74\x5f\x70\x69\x6e\x3a\x20\x69\x6e\x74\x65\x67\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64", 43));
        return nullptr;
    }
    int32_t gate_pin_swap_code = java::fr_num(java::narrow<java::lang::Integer*>(next_token));
    for (; ; ) {
        (java::fr_assign(next_token, p_scanner->next_token()));
        if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            break;
        }
    }
    return java::narrow<designformats::specctra::PartLibrary_PartPin*>(new designformats::specctra::PartLibrary_PartPin(pin_name, gate_name, gate_swap_code, gate_pin_name, gate_pin_swap_code));
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x50\x61\x72\x74\x4c\x69\x62\x72\x61\x72\x79\x2e\x72\x65\x61\x64\x5f\x70\x61\x72\x74\x5f\x70\x69\x6e\x3a\x20\x49\x4f\x20\x65\x72\x72\x6f\x72\x20\x73\x63\x61\x6e\x6e\x69\x6e\x67\x20\x66\x69\x6c\x65", 49));
    return nullptr;
    }
}

PartLibrary_LogicalPartMapping::PartLibrary_LogicalPartMapping(QString p_name, java::util::TreeSet<QString>* p_components) {
    (java::fr_assign(this->name, p_name));
    (java::fr_assign(this->components, p_components));
}

PartLibrary_PartPin::PartLibrary_PartPin(QString p_pin_name, QString p_gate_name, int32_t p_gate_swap_code, QString p_gate_pin_name, int32_t p_gate_pin_swap_code) {
    (java::fr_assign(this->pin_name, p_pin_name));
    (java::fr_assign(this->gate_name, p_gate_name));
    (java::fr_assign(this->gate_swap_code, p_gate_swap_code));
    (java::fr_assign(this->gate_pin_name, p_gate_pin_name));
    (java::fr_assign(this->gate_pin_swap_code, p_gate_pin_swap_code));
}

PartLibrary_LogicalPart::PartLibrary_LogicalPart(QString p_name, java::util::Collection<designformats::specctra::PartLibrary_PartPin*>* p_part_pins) {
    (java::fr_assign(this->name, p_name));
    (java::fr_assign(this->part_pins, p_part_pins));
}
}}
