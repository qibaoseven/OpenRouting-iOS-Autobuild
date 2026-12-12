#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "designformats/specctra/ScopeKeyword.h"
namespace designformats { namespace specctra {
class Parser : public designformats::specctra::ScopeKeyword {
public:
    Parser();
    virtual bool read_scope(designformats::specctra::ReadScopeParameter* p_par);
    static board::Communication_SpecctraParserInfo_WriteResolution* read_write_solution(designformats::specctra::ReadScopeParameter* p_par);
    static java::Array<QString> read_constant(designformats::specctra::ReadScopeParameter* p_par);
    static void write_scope(datastructures::IndentFileWriter* p_file, board::Communication_SpecctraParserInfo* p_parser_info, datastructures::IdentifierType* p_identifier_type, bool p_reduced);
    static QString read_quote_char(designformats::specctra::Scanner* p_scanner);
    using designformats::specctra::ScopeKeyword::read_scope;
    virtual ~Parser() = default;
};
}}
