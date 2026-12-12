#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace designformats { namespace specctra {
class WriteScopeParameter : public virtual java::lang::Object {
public:
    WriteScopeParameter(board::BasicBoard* p_board, interactive::AutorouteSettings* p_autoroute_settings, datastructures::IndentFileWriter* p_file, QString p_string_quote, designformats::specctra::CoordinateTransform* p_coordinate_transform, bool p_compat_mode);
    board::BasicBoard* board = nullptr;
    interactive::AutorouteSettings* autoroute_settings = nullptr;
    datastructures::IndentFileWriter* file = nullptr;
    designformats::specctra::CoordinateTransform* coordinate_transform = nullptr;
    bool compat_mode = false;
    datastructures::IdentifierType* identifier_type = nullptr;
    WriteScopeParameter() = default;
    virtual ~WriteScopeParameter() = default;
};
}}
