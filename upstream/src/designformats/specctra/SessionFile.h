#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace designformats { namespace specctra {
class SessionFile : public virtual java::lang::Object {
public:
    static bool write(board::BasicBoard* p_board, java::io::OutputStream* p_output_stream, QString p_design_name);
    static void write_session_scope(board::BasicBoard* p_board, datastructures::IdentifierType* p_identifier_type, datastructures::IndentFileWriter* p_file, QString p_session_name, QString p_design_name);
    static void write_placement(board::BasicBoard* p_board, datastructures::IdentifierType* p_identifier_type, designformats::specctra::CoordinateTransform* p_coordinate_transform, datastructures::IndentFileWriter* p_file);
    static void write_components(board::BasicBoard* p_board, datastructures::IdentifierType* p_identifier_type, designformats::specctra::CoordinateTransform* p_coordinate_transform, datastructures::IndentFileWriter* p_file, library::Package* p_package);
    static void write_component(board::BasicBoard* p_board, datastructures::IdentifierType* p_identifier_type, designformats::specctra::CoordinateTransform* p_coordinate_transform, datastructures::IndentFileWriter* p_file, board::Component* p_component);
    static void write_was_is(board::BasicBoard* p_board, datastructures::IdentifierType* p_identifier_type, datastructures::IndentFileWriter* p_file);
    static void write_routes(board::BasicBoard* p_board, datastructures::IdentifierType* p_identifier_type, designformats::specctra::CoordinateTransform* p_coordinate_transform, datastructures::IndentFileWriter* p_file);
    static void write_library(board::BasicBoard* p_board, datastructures::IdentifierType* p_identifier_type, designformats::specctra::CoordinateTransform* p_coordinate_transform, datastructures::IndentFileWriter* p_file);
    static void write_padstack(library::Padstack* p_padstack, board::BasicBoard* p_board, datastructures::IdentifierType* p_identifier_type, designformats::specctra::CoordinateTransform* p_coordinate_transform, datastructures::IndentFileWriter* p_file);
    static void write_network(board::BasicBoard* p_board, datastructures::IdentifierType* p_identifier_type, designformats::specctra::CoordinateTransform* p_coordinate_transform, datastructures::IndentFileWriter* p_file);
    static void write_net(int32_t p_net_no, board::BasicBoard* p_board, datastructures::IdentifierType* p_identifier_type, designformats::specctra::CoordinateTransform* p_coordinate_transform, datastructures::IndentFileWriter* p_file);
    static void write_wire(board::PolylineTrace* p_wire, board::BasicBoard* p_board, datastructures::IdentifierType* p_identifier_type, designformats::specctra::CoordinateTransform* p_coordinate_transform, datastructures::IndentFileWriter* p_file);
    static void write_via(board::Via* p_via, board::BasicBoard* p_board, datastructures::IdentifierType* p_identifier_type, designformats::specctra::CoordinateTransform* p_coordinate_transform, datastructures::IndentFileWriter* p_file);
    static void write_fixed_state(datastructures::IndentFileWriter* p_file, board::FixedState* p_fixed_state);
    static void write_path(QString p_layer_name, int32_t p_width, java::Array<int32_t> p_coors, datastructures::IdentifierType* p_identifier_type, datastructures::IndentFileWriter* p_file);
    static void write_conduction_area(board::ConductionArea* p_conduction_area, board::BasicBoard* p_board, datastructures::IdentifierType* p_identifier_type, designformats::specctra::CoordinateTransform* p_coordinate_transform, datastructures::IndentFileWriter* p_file);
    SessionFile() = default;
    virtual ~SessionFile() = default;
};
}}
