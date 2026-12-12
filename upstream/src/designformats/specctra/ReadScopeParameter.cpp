#include "designformats/specctra/ReadScopeParameter.h"
#include "designformats/specctra/fr_package.h"
#include "board/Communication.h"
#include "board/Communication.h"
#include "board/Communication.h"
#include "board/AngleRestriction.h"
#include "board/Unit.h"
#include "board/BoardObservers.h"
#include "board/TestLevel.h"
#include "datastructures/IdNoGenerator.h"
#include "interactive/BoardHandling.h"
#include "interactive/AutorouteSettings.h"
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
ReadScopeParameter::ReadScopeParameter(designformats::specctra::Scanner* p_scanner, interactive::BoardHandling* p_board_handling, board::BoardObservers* p_observers, datastructures::IdNoGenerator* p_item_id_no_generator, board::TestLevel* p_test_level) {
    this->netlist = new designformats::specctra::NetList();
    this->plane_list = new java::util::LinkedList<designformats::specctra::ReadScopeParameter_PlaneInfo*>();
    this->placement_list = new java::util::LinkedList<designformats::specctra::ComponentPlacement*>();
    this->via_padstack_names = nullptr;
    this->via_at_smd_allowed = false;
    this->snap_angle = board::AngleRestriction::FORTYFIVE_DEGREE;
    this->logical_part_mappings = new java::util::LinkedList<designformats::specctra::PartLibrary_LogicalPartMapping*>();
    this->logical_parts = new java::util::LinkedList<designformats::specctra::PartLibrary_LogicalPart*>();
    this->string_quote = QString::fromUtf8("\x22", 1);
    this->host_cad = nullptr;
    this->host_version = nullptr;
    this->dsn_file_generated_by_host = true;
    this->board_outline_ok = true;
    this->constants = new java::util::LinkedList<java::Array<QString>>();
    this->write_resolution = nullptr;
    this->coordinate_transform = nullptr;
    this->layer_structure = nullptr;
    this->autoroute_settings = nullptr;
    this->unit = board::Unit::MIL;
    this->resolution = 100;
    (java::fr_assign(this->scanner, p_scanner));
    (java::fr_assign(this->board_handling, p_board_handling));
    (java::fr_assign(this->observers, p_observers));
    (java::fr_assign(this->item_id_no_generator, p_item_id_no_generator));
    (java::fr_assign(this->test_level, p_test_level));
}

ReadScopeParameter::ReadScopeParameter() {
    this->netlist = new designformats::specctra::NetList();
    this->plane_list = new java::util::LinkedList<designformats::specctra::ReadScopeParameter_PlaneInfo*>();
    this->placement_list = new java::util::LinkedList<designformats::specctra::ComponentPlacement*>();
    this->via_padstack_names = nullptr;
    this->via_at_smd_allowed = false;
    this->snap_angle = board::AngleRestriction::FORTYFIVE_DEGREE;
    this->logical_part_mappings = new java::util::LinkedList<designformats::specctra::PartLibrary_LogicalPartMapping*>();
    this->logical_parts = new java::util::LinkedList<designformats::specctra::PartLibrary_LogicalPart*>();
    this->string_quote = QString::fromUtf8("\x22", 1);
    this->host_cad = nullptr;
    this->host_version = nullptr;
    this->dsn_file_generated_by_host = true;
    this->board_outline_ok = true;
    this->constants = new java::util::LinkedList<java::Array<QString>>();
    this->write_resolution = nullptr;
    this->coordinate_transform = nullptr;
    this->layer_structure = nullptr;
    this->autoroute_settings = nullptr;
    this->unit = board::Unit::MIL;
    this->resolution = 100;
}

ReadScopeParameter_PlaneInfo::ReadScopeParameter_PlaneInfo(designformats::specctra::Shape_ReadAreaScopeResult* p_area, QString p_net_name) {
    (java::fr_assign(this->area, p_area));
    (java::fr_assign(this->net_name, p_net_name));
}
}}
