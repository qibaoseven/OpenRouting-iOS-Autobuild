#include "board/Communication.h"
#include "board/fr_package.h"
#include "datastructures/IdNoGenerator.h"
#include "designformats/specctra/CoordinateTransform.h"
#include "designformats/specctra/CoordinateTransform.h"
#include "datastructures/IdNoGenerator.h"
#include "rules/Nets.h"
#include "rules/ClearanceMatrix.h"
#include "rules/BoardRules.h"
#include "rules/NetClass.h"
#include "board/Layer.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/IntOctagon.h"
#include "geometry/planar/FloatPoint.h"
#include "geometry/planar/Circle.h"
#include "geometry/planar/Simplex.h"
#include "geometry/planar/Polygon.h"
#include "datastructures/ArrayStack.h"
#include "library/BoardLibrary.h"
#include "library/Padstacks.h"
#include "library/Packages.h"
#include "library/Package.h"
#include "interactive/AutorouteSettings.h"

namespace board {
Communication::Communication(board::Unit* p_unit, int32_t p_resolution, board::Communication_SpecctraParserInfo* p_specctra_parser_info, designformats::specctra::CoordinateTransform* p_coordinate_transform, datastructures::IdNoGenerator* p_id_no_generator, board::BoardObservers* p_observers) {
    (java::fr_assign(this->coordinate_transform, p_coordinate_transform));
    (java::fr_assign(this->unit, p_unit));
    (java::fr_assign(this->resolution, p_resolution));
    (java::fr_assign(this->specctra_parser_info, p_specctra_parser_info));
    (java::fr_assign(this->id_no_generator, p_id_no_generator));
    (java::fr_assign(this->observers, p_observers));
}

Communication::Communication() : Communication(board::Unit::MIL, 1, new board::Communication_SpecctraParserInfo(QString::fromUtf8("\x22", 1), nullptr, nullptr, nullptr, nullptr, false), new designformats::specctra::CoordinateTransform(1, 0, 0), new board::ItemIdNoGenerator(), new board::BoardObserverAdaptor()) {

}

bool Communication::host_cad_is_eagle() {
    return java::fr_num((((!java::fr_eq(this->specctra_parser_info, nullptr)) && (!java::fr_eq(specctra_parser_info->host_cad, nullptr))) && (this->specctra_parser_info->host_cad.compare(QString::fromUtf8("\x43\x61\x64\x53\x6f\x66\x74", 7), Qt::CaseInsensitive) == 0)));
}

bool Communication::host_cad_exists() {
    return java::fr_num(((!java::fr_eq(this->specctra_parser_info, nullptr)) && (!java::fr_eq(specctra_parser_info->host_cad, nullptr))));
}

double Communication::get_resolution(board::Unit* p_unit) {
    return java::fr_num(board::Unit::scale(java::fr_num(this->resolution), java::narrow<board::Unit*>(p_unit), java::narrow<board::Unit*>(this->unit)));
}

void Communication::readObject(java::io::ObjectInputStream* p_stream) {
    p_stream->defaultReadObject();
    (java::fr_assign(this->observers, new board::BoardObserverAdaptor()));
}

Communication_SpecctraParserInfo::Communication_SpecctraParserInfo(QString p_string_quote, QString p_host_cad, QString p_host_version, java::util::Collection<java::Array<QString>>* p_constants, board::Communication_SpecctraParserInfo_WriteResolution* p_write_resolution, bool p_dsn_file_generated_by_host) {
    (java::fr_assign(this->string_quote, p_string_quote));
    (java::fr_assign(this->host_cad, p_host_cad));
    (java::fr_assign(this->host_version, p_host_version));
    (java::fr_assign(this->constants, p_constants));
    (java::fr_assign(this->write_resolution, p_write_resolution));
    (java::fr_assign(this->dsn_file_generated_by_host, p_dsn_file_generated_by_host));
}

Communication_SpecctraParserInfo_WriteResolution::Communication_SpecctraParserInfo_WriteResolution(QString p_char_name, int32_t p_positive_int) {
    (java::fr_assign(this->char_name, p_char_name));
    (java::fr_assign(this->positive_int, p_positive_int));
}
}
