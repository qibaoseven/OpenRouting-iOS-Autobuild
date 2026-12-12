#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace designformats { namespace specctra {
class DsnFile : public virtual java::lang::Object {
public:
    static designformats::specctra::DsnFile_ReadResult* read(java::io::InputStream* p_input_stream, interactive::BoardHandling* p_board_handling, board::BoardObservers* p_observers, datastructures::IdNoGenerator* p_item_id_no_generator, board::TestLevel* p_test_level);
    static bool adjust_plane_autoroute_settings(interactive::BoardHandling* p_board_handling);
    static bool write(interactive::BoardHandling* p_board_handling, java::io::OutputStream* p_file, QString p_design_name, bool p_compat_mode);
    static void write_pcb_scope(interactive::BoardHandling* p_board_handling, datastructures::IndentFileWriter* p_file, QString p_design_name, bool p_compat_mode);
    static bool read_on_off_scope(designformats::specctra::Scanner* p_scanner);
    static int32_t read_integer_scope(designformats::specctra::Scanner* p_scanner);
    static double read_float_scope(designformats::specctra::Scanner* p_scanner);
    static QString read_string_scope(designformats::specctra::Scanner* p_scanner);
    static java::util::Collection<QString>* read_string_list_scope(designformats::specctra::Scanner* p_scanner);
    static QString CLASS_CLEARANCE_SEPARATOR;
    DsnFile() = default;
    virtual ~DsnFile() = default;
};
class DsnFile_ReadResult : public java::lang::Enum {
public:
    static designformats::specctra::DsnFile_ReadResult* OK;
    static designformats::specctra::DsnFile_ReadResult* OUTLINE_MISSING;
    static designformats::specctra::DsnFile_ReadResult* ERROR_;
    static java::Array<designformats::specctra::DsnFile_ReadResult*> values();
    DsnFile_ReadResult(QString p_name, int32_t p_ord = 0);
    virtual ~DsnFile_ReadResult() = default;
};
}}
