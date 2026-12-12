#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace interactive {
class Logfile : public virtual java::lang::Object {
public:
    virtual bool start_read(java::io::InputStream* p_input_stream);
    virtual geometry::planar::FloatPoint* read_corner();
    virtual void close_output();
    virtual bool start_write(java::io::File* p_file);
    virtual void start_scope(interactive::LogfileScope* p_logfile_scope);
    virtual void start_scope(interactive::LogfileScope* p_logfile_scope, int32_t p_int_value);
    virtual void start_scope(interactive::LogfileScope* p_logfile_scope, bool p_boolean_value);
    virtual void start_scope(interactive::LogfileScope* p_logfile_scope, geometry::planar::FloatPoint* p_start_corner);
    virtual interactive::LogfileScope* start_read_scope();
    virtual void add_int(int32_t p_int);
    virtual int32_t read_int();
    virtual void add_corner(geometry::planar::FloatPoint* p_corner);
    virtual java::lang::Object* next_token();
    interactive::LogfileScanner* scanner = nullptr;
    java::io::FileWriter* file_writer = nullptr;
    bool write_enabled = false;
    java::lang::Object* pending_token = nullptr;
    Logfile();
    virtual ~Logfile() = default;
};
}
