#pragma once
#include <QVector>
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace designformats { namespace specctra {
class ReadScopeParameter : public virtual java::lang::Object {
public:
    ReadScopeParameter(designformats::specctra::Scanner* p_scanner, interactive::BoardHandling* p_board_handling, board::BoardObservers* p_observers, datastructures::IdNoGenerator* p_item_id_no_generator, board::TestLevel* p_test_level);
    designformats::specctra::Scanner* scanner = nullptr;
    interactive::BoardHandling* board_handling = nullptr;
    designformats::specctra::NetList* netlist = nullptr;
    board::BoardObservers* observers = nullptr;
    datastructures::IdNoGenerator* item_id_no_generator = nullptr;
    board::TestLevel* test_level = nullptr;
    java::util::Collection<designformats::specctra::ReadScopeParameter_PlaneInfo*>* plane_list = nullptr;
    java::util::Collection<designformats::specctra::ComponentPlacement*>* placement_list = nullptr;
    java::util::Collection<QString>* via_padstack_names = nullptr;
    bool via_at_smd_allowed = false;
    board::AngleRestriction* snap_angle = nullptr;
    java::util::Collection<designformats::specctra::PartLibrary_LogicalPartMapping*>* logical_part_mappings = nullptr;
    java::util::Collection<designformats::specctra::PartLibrary_LogicalPart*>* logical_parts = nullptr;
    QString string_quote{};
    QString host_cad{};
    QString host_version{};
    bool dsn_file_generated_by_host = false;
    bool board_outline_ok = false;
    // Set when the (network scope is read before (library, which happens in some
    // KiCad exports. Component placement needs the package library, so the insert
    // is postponed until the whole file has been read.
    bool components_deferred = false;
    // A net may carry its own (rule (width ...)). Applying it while the net is
    // being read needs the default net class, but the (class ...) scopes are
    // only inserted after the whole (network block is parsed, so the width is
    // recorded here and applied at the end of the scope instead.
    QVector<QString> deferred_width_net_names;
    QVector<int32_t> deferred_width_net_values;
    java::util::Collection<java::Array<QString>>* constants = nullptr;
    board::Communication_SpecctraParserInfo_WriteResolution* write_resolution = nullptr;
    designformats::specctra::CoordinateTransform* coordinate_transform = nullptr;
    designformats::specctra::LayerStructure* layer_structure = nullptr;
    interactive::AutorouteSettings* autoroute_settings = nullptr;
    board::Unit* unit = nullptr;
    int32_t resolution = 0;
    ReadScopeParameter();
    virtual ~ReadScopeParameter() = default;
};
class ReadScopeParameter_PlaneInfo : public virtual java::lang::Object {
public:
    ReadScopeParameter_PlaneInfo(designformats::specctra::Shape_ReadAreaScopeResult* p_area, QString p_net_name);
    designformats::specctra::Shape_ReadAreaScopeResult* area = nullptr;
    QString net_name{};
    ReadScopeParameter_PlaneInfo() = default;
    virtual ~ReadScopeParameter_PlaneInfo() = default;
};
}}
