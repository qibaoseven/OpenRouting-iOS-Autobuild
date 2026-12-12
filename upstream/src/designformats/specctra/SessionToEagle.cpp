#include "designformats/specctra/SessionToEagle.h"
#include "designformats/specctra/fr_package.h"
#include "board/BasicBoard.h"
#include "board/Unit.h"
#include "board/Pin.h"
#include "library/Padstack.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/Circle.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/ConvexShape.h"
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
SessionToEagle::SessionToEagle(designformats::specctra::Scanner* p_scanner, java::io::OutputStreamWriter* p_out_file, board::BasicBoard* p_board, board::Unit* p_unit, double p_session_file_scale_dominator, double p_board_scale_factor) {
    (java::fr_assign(this->scanner, p_scanner));
    (java::fr_assign(this->out_file, p_out_file));
    (java::fr_assign(this->board, p_board));
    (java::fr_assign(this->specctra_layer_structure, new designformats::specctra::LayerStructure(p_board->layer_structure)));
    (java::fr_assign(this->unit, p_unit));
    (java::fr_assign(this->session_file_scale_denominator, p_session_file_scale_dominator));
    (java::fr_assign(this->board_scale_factor, p_board_scale_factor));
}

bool SessionToEagle::get_instance(java::io::InputStream* p_session, java::io::OutputStream* p_output_stream, board::BasicBoard* p_board) {
    if (java::fr_eq(p_output_stream, nullptr)) {
        return java::fr_num(false);
    }
    designformats::specctra::Scanner* scanner = java::narrow<designformats::specctra::Scanner*>(new designformats::specctra::SpecctraFileScanner(p_session));
    java::io::OutputStreamWriter* file_writer = java::narrow<java::io::OutputStreamWriter*>(new java::io::OutputStreamWriter(p_output_stream));
    bool result = java::fr_num(true);
    double board_scale_factor = java::fr_num(p_board->communication->coordinate_transform->board_to_dsn(1));
    designformats::specctra::SessionToEagle* new_instance = java::narrow<designformats::specctra::SessionToEagle*>(new designformats::specctra::SessionToEagle(scanner, file_writer, p_board, p_board->communication->unit, p_board->communication->resolution, board_scale_factor));
    try {
    (java::fr_assign(result, new_instance->process_session_scope()));
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x70\x72\x6f\x63\x65\x73\x73\x20\x73\x65\x73\x73\x69\x6f\x6e\x20\x73\x63\x6f\x70\x65", 31));
    (java::fr_assign(result, false));
    }
    try {
    p_session->close();
    file_writer->close();
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x63\x6c\x6f\x73\x65\x20\x66\x69\x6c\x65\x73", 21));
    }
    return java::fr_num(result);
}

bool SessionToEagle::process_session_scope() {
    java::lang::Object* next_token = nullptr;
    for (int32_t i = 0; (java::fr_cmp(i, 3) < 0); ++i) {
        (java::fr_assign(next_token, this->scanner->next_token()));
        bool keyword_ok = java::fr_num(true);
        if (java::fr_eq(i, 0)) {
            (java::fr_assign(keyword_ok, java::fr_eq(next_token, designformats::specctra::Keyword::OPEN_BRACKET)));
        } else         if (java::fr_eq(i, 1)) {
            (java::fr_assign(keyword_ok, java::fr_eq(next_token, designformats::specctra::Keyword::SESSION)));
            this->scanner->yybegin(java::fr_num(designformats::specctra::SpecctraFileScanner::NAME));
        }
        if (!keyword_ok) {
            java::lang::System::out.println(QString::fromUtf8("\x53\x65\x73\x73\x69\x6f\x6e\x54\x6f\x45\x61\x67\x6c\x65\x2e\x70\x72\x6f\x63\x65\x73\x73\x5f\x73\x65\x73\x73\x69\x6f\x6e\x5f\x73\x63\x6f\x70\x65\x20\x73\x70\x65\x63\x63\x74\x72\x61\x20\x73\x65\x73\x73\x69\x6f\x6e\x20\x66\x69\x6c\x65\x20\x66\x6f\x72\x6d\x61\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 74));
            return java::fr_num(false);
        }
    }
    this->out_file->write(QString::fromUtf8("\x47\x52\x49\x44\x20", 5));
    this->out_file->write(this->unit->toString());
    this->out_file->write(QString::fromUtf8("\x0a", 1));
    this->out_file->write(QString::fromUtf8("\x53\x45\x54\x20\x57\x49\x52\x45\x5f\x42\x45\x4e\x44\x20\x32\x0a", 16));
    this->out_file->write(QString::fromUtf8("\x53\x45\x54\x20\x4f\x50\x54\x49\x4d\x49\x5a\x49\x4e\x47\x20\x4f\x46\x46\x0a", 19));
    for (int32_t i = 0; (java::fr_cmp(i, this->board->layer_structure->arr.length) < 0); ++i) {
        this->out_file->write(((QString::fromUtf8("\x4c\x41\x59\x45\x52\x20", 6) + this->get_eagle_layer_string(java::fr_num(i))) + QString::fromUtf8("\x3b\x0a", 2)));
    }
    this->out_file->write(QString::fromUtf8("\x4c\x41\x59\x45\x52\x20\x31\x37\x3b\x0a", 10));
    this->out_file->write(QString::fromUtf8("\x4c\x41\x59\x45\x52\x20\x31\x38\x3b\x0a", 10));
    this->out_file->write(QString::fromUtf8("\x4c\x41\x59\x45\x52\x20\x31\x39\x3b\x0a", 10));
    this->out_file->write(QString::fromUtf8("\x4c\x41\x59\x45\x52\x20\x32\x30\x3b\x0a", 10));
    this->out_file->write(QString::fromUtf8("\x4c\x41\x59\x45\x52\x20\x32\x33\x3b\x0a", 10));
    this->out_file->write(QString::fromUtf8("\x4c\x41\x59\x45\x52\x20\x32\x34\x3b\x0a", 10));
    geometry::planar::IntBox* board_bounding_box = java::narrow<geometry::planar::IntBox*>(this->board->get_bounding_box());
    java::lang::Float* min_x = java::lang::Float::valueOf(java::fr_num((static_cast<float>(this->board_scale_factor) * (board_bounding_box->ll->x - 1))));
    java::lang::Float* min_y = java::lang::Float::valueOf(java::fr_num((static_cast<float>(this->board_scale_factor) * (board_bounding_box->ll->y - 1))));
    java::lang::Float* max_x = java::lang::Float::valueOf(java::fr_num((static_cast<float>(this->board_scale_factor) * (board_bounding_box->ur->x + 1))));
    java::lang::Float* max_y = java::lang::Float::valueOf(java::fr_num((static_cast<float>(this->board_scale_factor) * (board_bounding_box->ur->y + 1))));
    this->out_file->write(QString::fromUtf8("\x47\x52\x4f\x55\x50\x20\x28", 7));
    this->out_file->write(min_x->toString());
    this->out_file->write(QString::fromUtf8("\x20", 1));
    this->out_file->write(min_y->toString());
    this->out_file->write(QString::fromUtf8("\x29\x20\x28", 3));
    this->out_file->write(max_x->toString());
    this->out_file->write(QString::fromUtf8("\x20", 1));
    this->out_file->write(max_y->toString());
    this->out_file->write(QString::fromUtf8("\x29\x3b\x0a", 3));
    this->out_file->write(QString::fromUtf8("\x52\x49\x50\x55\x50\x3b\x0a", 7));
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        (java::fr_assign(next_token, this->scanner->next_token()));
        if (java::fr_eq(next_token, nullptr)) {
            return java::fr_num(true);
        }
        if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(prev_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
            if (java::fr_eq(next_token, designformats::specctra::Keyword::ROUTES)) {
                if (!this->process_routes_scope()) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::PLACEMENT_SCOPE)) {
                if (!this->process_placement_scope()) {
                    return java::fr_num(false);
                }
            } else {
                designformats::specctra::ScopeKeyword::skip_scope(java::narrow<designformats::specctra::Scanner*>(this->scanner));
            }
        }
    }
    this->out_file->write(QString::fromUtf8("\x52\x41\x54\x53\x4e\x45\x53\x54\x0a", 9));
    return java::fr_num(true);
}

bool SessionToEagle::process_placement_scope() {
    java::lang::Object* next_token = nullptr;
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        (java::fr_assign(next_token, this->scanner->next_token()));
        if (java::fr_eq(next_token, nullptr)) {
            return java::fr_num(false);
        }
        if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(prev_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
            if (java::fr_eq(next_token, designformats::specctra::Keyword::COMPONENT_SCOPE)) {
                if (!this->process_component_placement()) {
                    return java::fr_num(false);
                }
            } else {
                designformats::specctra::ScopeKeyword::skip_scope(java::narrow<designformats::specctra::Scanner*>(this->scanner));
            }
        }
    }
    this->process_swapped_pins();
    return java::fr_num(true);
}

bool SessionToEagle::process_component_placement() {
    designformats::specctra::ComponentPlacement* component_placement = java::narrow<designformats::specctra::ComponentPlacement*>(designformats::specctra::Component::read_scope(this->scanner));
    if (java::fr_eq(component_placement, nullptr)) {
        return java::fr_num(false);
    }
    for (auto* fr_fe_curr_location : java::iterate(component_placement->locations)) {
        designformats::specctra::ComponentPlacement_ComponentLocation* curr_location = java::narrow<designformats::specctra::ComponentPlacement_ComponentLocation*>(fr_fe_curr_location);
{
        this->out_file->write(QString::fromUtf8("\x52\x4f\x54\x41\x54\x45\x20\x3d", 8));
        java::lang::Integer* rotation = java::lang::Integer::valueOf(java::fr_num(static_cast<int32_t>(java::lang::Math::round(curr_location->rotation))));
        QString rotation_string;
        if (curr_location->is_front) {
            (java::fr_assign(rotation_string, (QString::fromUtf8("\x52", 1) + rotation->toString())));
        } else {
            (java::fr_assign(rotation_string, (QString::fromUtf8("\x4d\x52", 2) + rotation->toString())));
        }
        this->out_file->write(rotation_string);
        this->out_file->write(QString::fromUtf8("\x20\x27", 2));
        this->out_file->write(curr_location->name);
        this->out_file->write(QString::fromUtf8("\x27\x3b\x0a", 3));
        this->out_file->write(QString::fromUtf8("\x6d\x6f\x76\x65\x20\x27", 6));
        this->out_file->write(curr_location->name);
        this->out_file->write(QString::fromUtf8("\x27\x20\x28", 3));
        java::lang::Double* x_coor = java::lang::Double::valueOf(java::fr_num((curr_location->coor[0] / this->session_file_scale_denominator)));
        this->out_file->write(x_coor->toString());
        this->out_file->write(QString::fromUtf8("\x20", 1));
        java::lang::Double* y_coor = java::lang::Double::valueOf(java::fr_num((curr_location->coor[1] / this->session_file_scale_denominator)));
        this->out_file->write(y_coor->toString());
        this->out_file->write(QString::fromUtf8("\x29\x3b\x0a", 3));
    }
    }
    return java::fr_num(true);
}

bool SessionToEagle::process_routes_scope() {
    bool result = java::fr_num(true);
    java::lang::Object* next_token = nullptr;
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        (java::fr_assign(next_token, this->scanner->next_token()));
        if (java::fr_eq(next_token, nullptr)) {
            return java::fr_num(false);
        }
        if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(prev_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
            if (java::fr_eq(next_token, designformats::specctra::Keyword::NETWORK_OUT)) {
                (java::fr_assign(result, this->process_network_scope()));
            } else {
                designformats::specctra::ScopeKeyword::skip_scope(java::narrow<designformats::specctra::Scanner*>(this->scanner));
            }
        }
    }
    return java::fr_num(result);
}

bool SessionToEagle::process_network_scope() {
    bool result = java::fr_num(true);
    java::lang::Object* next_token = nullptr;
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        (java::fr_assign(next_token, this->scanner->next_token()));
        if (java::fr_eq(next_token, nullptr)) {
            return java::fr_num(false);
        }
        if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(prev_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
            if (java::fr_eq(next_token, designformats::specctra::Keyword::NET)) {
                (java::fr_assign(result, this->process_net_scope()));
            } else {
                designformats::specctra::ScopeKeyword::skip_scope(java::narrow<designformats::specctra::Scanner*>(this->scanner));
            }
        }
    }
    return java::fr_num(result);
}

bool SessionToEagle::process_net_scope() {
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(this->scanner->next_token());
    if (!java::is_string(next_token)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x65\x73\x73\x69\x6f\x6e\x54\x6f\x45\x61\x67\x6c\x65\x2e\x70\x72\x6f\x63\x65\x73\x73\x6e\x65\x74\x5f\x73\x63\x6f\x70\x65\x3a\x20\x53\x74\x72\x69\x6e\x67\x20\x65\x78\x70\x65\x63\x74\x65\x64", 48));
        return java::fr_num(false);
    }
    QString net_name = java::as_string(next_token);
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        (java::fr_assign(next_token, this->scanner->next_token()));
        if (java::fr_eq(next_token, nullptr)) {
            return java::fr_num(true);
        }
        if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(prev_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
            if (java::fr_eq(next_token, designformats::specctra::Keyword::WIRE)) {
                if (!this->process_wire_scope(net_name)) {
                    return java::fr_num(false);
                }
            } else             if (java::fr_eq(next_token, designformats::specctra::Keyword::VIA)) {
                if (!this->process_via_scope(net_name)) {
                    return java::fr_num(false);
                }
            } else {
                designformats::specctra::ScopeKeyword::skip_scope(java::narrow<designformats::specctra::Scanner*>(this->scanner));
            }
        }
    }
    return java::fr_num(true);
}

bool SessionToEagle::process_wire_scope(QString p_net_name) {
    designformats::specctra::PolygonPath* wire_path = nullptr;
    java::lang::Object* next_token = nullptr;
    for (; ; ) {
        java::lang::Object* prev_token = java::narrow<java::lang::Object*>(next_token);
        (java::fr_assign(next_token, this->scanner->next_token()));
        if (java::fr_eq(next_token, nullptr)) {
            java::lang::System::out.println(QString::fromUtf8("\x53\x65\x73\x73\x69\x6f\x6e\x54\x6f\x45\x61\x67\x6c\x65\x2e\x70\x72\x6f\x63\x65\x73\x73\x5f\x77\x69\x72\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x75\x6e\x65\x78\x70\x65\x63\x74\x65\x64\x20\x65\x6e\x64\x20\x6f\x66\x20\x66\x69\x6c\x65", 57));
            return java::fr_num(false);
        }
        if (java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET)) {
            break;
        }
        if (java::fr_eq(prev_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
            if (java::fr_eq(next_token, designformats::specctra::Keyword::POLYGON_PATH)) {
                (java::fr_assign(wire_path, designformats::specctra::Shape::read_polygon_path_scope(java::narrow<designformats::specctra::Scanner*>(this->scanner), java::narrow<designformats::specctra::LayerStructure*>(this->specctra_layer_structure))));
            } else {
                designformats::specctra::ScopeKeyword::skip_scope(java::narrow<designformats::specctra::Scanner*>(this->scanner));
            }
        }
    }
    if (java::fr_eq(wire_path, nullptr)) {
        return java::fr_num(true);
    }
    this->out_file->write(QString::fromUtf8("\x43\x48\x41\x4e\x47\x45\x20\x4c\x41\x59\x45\x52\x20", 13));
    this->out_file->write(wire_path->layer->name);
    this->out_file->write(QString::fromUtf8("\x3b\x0a", 2));
    this->out_file->write(QString::fromUtf8("\x57\x49\x52\x45\x20\x27", 6));
    this->out_file->write(p_net_name);
    this->out_file->write(QString::fromUtf8("\x27\x20", 2));
    java::lang::Double* wire_width = java::lang::Double::valueOf(java::fr_num((wire_path->width / this->session_file_scale_denominator)));
    this->out_file->write(wire_width->toString());
    this->out_file->write(QString::fromUtf8("\x20\x28", 2));
    for (int32_t i = 0; (java::fr_cmp(i, wire_path->coordinate_arr.length) < 0); ++i) {
        java::lang::Double* wire_coor = java::lang::Double::valueOf(java::fr_num((wire_path->coordinate_arr[i] / this->session_file_scale_denominator)));
        this->out_file->write(wire_coor->toString());
        if (java::fr_eq(java::fr_mod(i, 2), 0)) {
            this->out_file->write(QString::fromUtf8("\x20", 1));
        } else {
            if (java::fr_eq(i, (wire_path->coordinate_arr.length - 1))) {
                this->out_file->write(QString::fromUtf8("\x29", 1));
            } else {
                this->out_file->write(QString::fromUtf8("\x29\x20\x28", 3));
            }
        }
    }
    this->out_file->write(QString::fromUtf8("\x3b\x0a", 2));
    return java::fr_num(true);
}

bool SessionToEagle::process_via_scope(QString p_net_name) {
    java::lang::Object* next_token = java::narrow<java::lang::Object*>(this->scanner->next_token());
    if (!java::is_string(next_token)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x65\x73\x73\x69\x6f\x6e\x54\x6f\x45\x61\x67\x6c\x65\x2e\x70\x72\x6f\x63\x65\x73\x73\x5f\x76\x69\x61\x5f\x73\x63\x6f\x70\x65\x3a\x20\x70\x61\x64\x73\x74\x61\x63\x6b\x20\x6e\x61\x6d\x65\x20\x65\x78\x70\x65\x63\x74\x65\x64", 56));
        return java::fr_num(false);
    }
    QString padstack_name = java::as_string(next_token);
    java::Array<double> location = java::Array<double>(2);
    for (int32_t i = 0; (java::fr_cmp(i, 2) < 0); ++i) {
        (java::fr_assign(next_token, this->scanner->next_token()));
        if ((java::narrow<java::lang::Double*>(next_token) != nullptr)) {
            (java::fr_assign(location[i], java::narrow<java::lang::Double*>(next_token)->doubleValue()));
        } else         if ((java::narrow<java::lang::Integer*>(next_token) != nullptr)) {
            (java::fr_assign(location[i], java::narrow<java::lang::Integer*>(next_token)->intValue()));
        } else {
            java::lang::System::out.println(QString::fromUtf8("\x53\x65\x73\x73\x69\x6f\x6e\x54\x6f\x45\x61\x67\x6c\x65\x2e\x70\x72\x6f\x63\x65\x73\x73\x5f\x76\x69\x61\x5f\x73\x63\x6f\x70\x65\x3a\x20\x6e\x75\x6d\x62\x65\x72\x20\x65\x78\x70\x65\x63\x74\x65\x64", 49));
            return java::fr_num(false);
        }
    }
    (java::fr_assign(next_token, this->scanner->next_token()));
    while (java::fr_eq(next_token, designformats::specctra::Keyword::OPEN_BRACKET)) {
            designformats::specctra::ScopeKeyword::skip_scope(java::narrow<designformats::specctra::Scanner*>(this->scanner));
            (java::fr_assign(next_token, this->scanner->next_token()));
        }
    if ((!java::fr_eq(next_token, designformats::specctra::Keyword::CLOSED_BRACKET))) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x65\x73\x73\x69\x6f\x6e\x54\x6f\x45\x61\x67\x6c\x65\x2e\x70\x72\x6f\x63\x65\x73\x73\x5f\x76\x69\x61\x5f\x73\x63\x6f\x70\x65\x3a\x20\x63\x6c\x6f\x73\x69\x6e\x67\x20\x62\x72\x61\x63\x6b\x65\x74\x20\x65\x78\x70\x65\x63\x74\x65\x64", 58));
        return java::fr_num(false);
    }
    if (java::fr_eq(padstack_name, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x65\x73\x73\x69\x6f\x6e\x54\x6f\x45\x61\x67\x6c\x65\x2e\x70\x72\x6f\x63\x65\x73\x73\x5f\x76\x69\x61\x5f\x73\x63\x6f\x70\x65\x3a\x20\x70\x61\x64\x73\x74\x61\x63\x6b\x5f\x6e\x61\x6d\x65\x20\x6d\x69\x73\x73\x69\x6e\x67", 55));
        return java::fr_num(false);
    }
    library::Padstack* via_padstack = java::narrow<library::Padstack*>(this->board->library->padstacks->get(padstack_name));
    if (java::fr_eq(via_padstack, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x53\x65\x73\x73\x69\x6f\x6e\x54\x6f\x45\x61\x67\x6c\x65\x2e\x70\x72\x6f\x63\x65\x73\x73\x5f\x76\x69\x61\x5f\x73\x63\x6f\x70\x65\x3a\x20\x76\x69\x61\x20\x70\x61\x64\x73\x74\x61\x63\x6b\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 56));
        return java::fr_num(false);
    }
    geometry::planar::ConvexShape* via_shape = java::narrow<geometry::planar::ConvexShape*>(via_padstack->get_shape(java::fr_num(via_padstack->from_layer())));
    java::lang::Double* via_diameter = java::lang::Double::valueOf(java::fr_num((via_shape->max_width() * this->board_scale_factor)));
    java::Array<QString> name_parts = java::lang::str_split(via_padstack->name, QString::fromUtf8("\x5c\x24", 2), 3);
    this->out_file->write(QString::fromUtf8("\x43\x48\x41\x4e\x47\x45\x20\x44\x52\x49\x4c\x4c\x20", 13));
    if ((java::fr_cmp(name_parts.length, 1) > 0)) {
        this->out_file->write(name_parts[1]);
    } else {
        this->out_file->write(QString::fromUtf8("\x30\x2e\x31", 3));
    }
    this->out_file->write(QString::fromUtf8("\x3b\x0a", 2));
    this->out_file->write(QString::fromUtf8("\x56\x49\x41\x20\x27", 5));
    this->out_file->write(p_net_name);
    this->out_file->write(QString::fromUtf8("\x27\x20", 2));
    this->out_file->write(via_diameter->toString());
    if ((java::narrow<geometry::planar::Circle*>(via_shape) != nullptr)) {
        this->out_file->write(QString::fromUtf8("\x20\x72\x6f\x75\x6e\x64\x20", 7));
    } else     if ((java::narrow<geometry::planar::IntOctagon*>(via_shape) != nullptr)) {
        this->out_file->write(QString::fromUtf8("\x20\x6f\x63\x74\x61\x67\x6f\x6e\x20", 9));
    } else {
        this->out_file->write(QString::fromUtf8("\x20\x73\x71\x75\x61\x72\x65\x20", 8));
    }
    this->out_file->write(this->get_eagle_layer_string(java::fr_num(via_padstack->from_layer())));
    this->out_file->write(QString::fromUtf8("\x2d", 1));
    this->out_file->write(this->get_eagle_layer_string(java::fr_num(via_padstack->to_layer())));
    this->out_file->write(QString::fromUtf8("\x20\x28", 2));
    java::lang::Double* x_coor = java::lang::Double::valueOf(java::fr_num((location[0] / this->session_file_scale_denominator)));
    this->out_file->write(x_coor->toString());
    this->out_file->write(QString::fromUtf8("\x20", 1));
    java::lang::Double* y_coor = java::lang::Double::valueOf(java::fr_num((location[1] / this->session_file_scale_denominator)));
    this->out_file->write(y_coor->toString());
    this->out_file->write(QString::fromUtf8("\x29\x3b\x0a", 3));
    return java::fr_num(true);
}

QString SessionToEagle::get_eagle_layer_string(int32_t p_layer_no) {
    if (((java::fr_cmp(p_layer_no, 0) < 0) || (java::fr_cmp(p_layer_no, this->specctra_layer_structure->arr.length) >= 0))) {
        return QString::fromUtf8("\x30", 1);
    }
    java::Array<QString> name_pieces = java::lang::str_split(this->specctra_layer_structure->arr[p_layer_no]->name, QString::fromUtf8("\x23", 1), 2);
    return name_pieces[0];
}

bool SessionToEagle::process_swapped_pins() {
    for (int32_t i = 1; (java::fr_cmp(i, this->board->components->count()) <= 0); ++i) {
        if (!this->process_swapped_pins(java::fr_num(i))) {
            return java::fr_num(false);
        }
    }
    return java::fr_num(true);
}

bool SessionToEagle::process_swapped_pins(int32_t p_component_no) {
    java::util::Collection<board::Pin*>* component_pins = java::narrow<java::util::Collection<board::Pin*>*>(this->board->get_component_pins(java::fr_num(p_component_no)));
    bool component_has_swapped_pins = java::fr_num(false);
    for (auto* fr_fe_curr_pin : java::iterate(component_pins)) {
        board::Pin* curr_pin = java::narrow<board::Pin*>(fr_fe_curr_pin);
{
        if ((!java::fr_eq(curr_pin->get_changed_to(), curr_pin))) {
            (java::fr_assign(component_has_swapped_pins, true));
            break;
        }
    }
    }
    if (!component_has_swapped_pins) {
        return java::fr_num(true);
    }
    java::Array<designformats::specctra::SessionToEagle_PinInfo*> pin_info_arr = java::Array<designformats::specctra::SessionToEagle_PinInfo*>(component_pins->size());
    int32_t i = java::fr_num(0);
    for (auto* fr_fe_curr_pin : java::iterate(component_pins)) {
        board::Pin* curr_pin = java::narrow<board::Pin*>(fr_fe_curr_pin);
{
        (java::fr_assign(pin_info_arr[i], new designformats::specctra::SessionToEagle_PinInfo(curr_pin)));
        ++i;
    }
    }
    for ((java::fr_assign(i, 0)); (java::fr_cmp(i, pin_info_arr.length) < 0); ++i) {
        designformats::specctra::SessionToEagle_PinInfo* curr_pin_info = java::narrow<designformats::specctra::SessionToEagle_PinInfo*>(pin_info_arr[i]);
        if ((!java::fr_eq(curr_pin_info->curr_changed_to, curr_pin_info->pin->get_changed_to()))) {
            designformats::specctra::SessionToEagle_PinInfo* other_pin_info = nullptr;
            for (int32_t j = (i + 1); (java::fr_cmp(j, pin_info_arr.length) < 0); ++j) {
                if (java::fr_eq(pin_info_arr[j]->pin->get_changed_to(), curr_pin_info->pin)) {
                    (java::fr_assign(other_pin_info, pin_info_arr[j]));
                }
            }
            if (java::fr_eq(other_pin_info, nullptr)) {
                java::lang::System::out.println(QString::fromUtf8("\x53\x65\x73\x73\x75\x69\x6e\x54\x6f\x45\x61\x67\x6c\x65\x2e\x70\x72\x6f\x63\x65\x73\x73\x5f\x73\x77\x61\x70\x70\x65\x64\x5f\x70\x69\x6e\x73\x3a\x20\x6f\x74\x68\x65\x72\x5f\x70\x69\x6e\x5f\x69\x6e\x66\x6f\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 61));
                return java::fr_num(false);
            }
            this->write_pin_swap(java::narrow<board::Pin*>(curr_pin_info->pin), java::narrow<board::Pin*>(other_pin_info->pin));
            (java::fr_assign(curr_pin_info->curr_changed_to, other_pin_info->pin));
            (java::fr_assign(other_pin_info->curr_changed_to, curr_pin_info->pin));
        }
    }
    return java::fr_num(true);
}

void SessionToEagle::write_pin_swap(board::Pin* p_pin_1, board::Pin* p_pin_2) {
    int32_t layer_no = java::fr_num(java::lang::Math::max(p_pin_1->first_layer(), p_pin_2->first_layer()));
    QString layer_name = this->board->layer_structure->arr[layer_no]->name;
    this->out_file->write(QString::fromUtf8("\x43\x48\x41\x4e\x47\x45\x20\x4c\x41\x59\x45\x52\x20", 13));
    this->out_file->write(layer_name);
    this->out_file->write(QString::fromUtf8("\x3b\x0a", 2));
    java::Array<double> location_1 = this->board->communication->coordinate_transform->board_to_dsn(p_pin_1->get_center()->to_float());
    java::Array<double> location_2 = this->board->communication->coordinate_transform->board_to_dsn(p_pin_2->get_center()->to_float());
    this->out_file->write(QString::fromUtf8("\x50\x49\x4e\x53\x57\x41\x50\x20", 8));
    this->out_file->write(QString::fromUtf8("\x20\x28", 2));
    java::lang::Double* curr_coor = java::lang::Double::valueOf(java::fr_num(location_1[0]));
    this->out_file->write(curr_coor->toString());
    this->out_file->write(QString::fromUtf8("\x20", 1));
    (java::fr_assign(curr_coor, location_1[1]));
    this->out_file->write(curr_coor->toString());
    this->out_file->write(QString::fromUtf8("\x29\x20\x28", 3));
    (java::fr_assign(curr_coor, location_2[0]));
    this->out_file->write(curr_coor->toString());
    this->out_file->write(QString::fromUtf8("\x20", 1));
    (java::fr_assign(curr_coor, location_2[1]));
    this->out_file->write(curr_coor->toString());
    this->out_file->write(QString::fromUtf8("\x29\x3b\x0a", 3));
}

SessionToEagle_PinInfo::SessionToEagle_PinInfo(board::Pin* p_pin) {
    (java::fr_assign(this->pin, p_pin));
    (java::fr_assign(this->curr_changed_to, p_pin));
}
}}
