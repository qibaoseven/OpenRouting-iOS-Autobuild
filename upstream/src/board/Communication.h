#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace board {
class Communication : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777165LL;
    Communication(board::Unit* p_unit, int32_t p_resolution, board::Communication_SpecctraParserInfo* p_specctra_parser_info, designformats::specctra::CoordinateTransform* p_coordinate_transform, datastructures::IdNoGenerator* p_id_no_generator, board::BoardObservers* p_observers);
    Communication();
    virtual bool host_cad_is_eagle();
    virtual bool host_cad_exists();
    virtual double get_resolution(board::Unit* p_unit);
    virtual void readObject(java::io::ObjectInputStream* p_stream);
    designformats::specctra::CoordinateTransform* coordinate_transform = nullptr;
    board::Unit* unit = nullptr;
    int32_t resolution = 0;
    board::Communication_SpecctraParserInfo* specctra_parser_info = nullptr;
    datastructures::IdNoGenerator* id_no_generator = nullptr;
    board::BoardObservers* observers = nullptr;
    virtual ~Communication() = default;
};
class Communication_SpecctraParserInfo : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777250LL;
    Communication_SpecctraParserInfo(QString p_string_quote, QString p_host_cad, QString p_host_version, java::util::Collection<java::Array<QString>>* p_constants, board::Communication_SpecctraParserInfo_WriteResolution* p_write_resolution, bool p_dsn_file_generated_by_host);
    QString string_quote{};
    QString host_cad{};
    QString host_version{};
    java::util::Collection<java::Array<QString>>* constants = nullptr;
    board::Communication_SpecctraParserInfo_WriteResolution* write_resolution = nullptr;
    bool dsn_file_generated_by_host = false;
    Communication_SpecctraParserInfo() = default;
    virtual ~Communication_SpecctraParserInfo() = default;
};
class Communication_SpecctraParserInfo_WriteResolution : public virtual java::lang::Object {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777166LL;
    Communication_SpecctraParserInfo_WriteResolution(QString p_char_name, int32_t p_positive_int);
    QString char_name{};
    int32_t positive_int = 0;
    Communication_SpecctraParserInfo_WriteResolution() = default;
    virtual ~Communication_SpecctraParserInfo_WriteResolution() = default;
};
}
