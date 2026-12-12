#include "designformats/specctra/ComponentPlacement.h"
#include "designformats/specctra/fr_package.h"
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
ComponentPlacement::ComponentPlacement(QString p_lib_name) {
    (java::fr_assign(this->lib_name, p_lib_name));
    (java::fr_assign(this->locations, new java::util::LinkedList<designformats::specctra::ComponentPlacement_ComponentLocation*>()));
}

ComponentPlacement_ComponentLocation::ComponentPlacement_ComponentLocation(QString p_name, java::Array<double> p_coor, bool p_is_front, double p_rotation, bool p_position_fixed, java::util::TreeMap<QString, designformats::specctra::ComponentPlacement_ItemClearanceInfo*>* p_pin_infos, java::util::TreeMap<QString, designformats::specctra::ComponentPlacement_ItemClearanceInfo*>* p_keepout_infos, java::util::TreeMap<QString, designformats::specctra::ComponentPlacement_ItemClearanceInfo*>* p_via_keepout_infos, java::util::TreeMap<QString, designformats::specctra::ComponentPlacement_ItemClearanceInfo*>* p_place_keepout_infos) {
    (java::fr_assign(this->name, p_name));
    (java::fr_assign(this->coor, p_coor));
    (java::fr_assign(this->is_front, p_is_front));
    (java::fr_assign(this->rotation, p_rotation));
    (java::fr_assign(this->position_fixed, p_position_fixed));
    (java::fr_assign(this->pin_infos, p_pin_infos));
    (java::fr_assign(this->keepout_infos, p_keepout_infos));
    (java::fr_assign(this->via_keepout_infos, p_via_keepout_infos));
    (java::fr_assign(this->place_keepout_infos, p_place_keepout_infos));
}

ComponentPlacement_ItemClearanceInfo::ComponentPlacement_ItemClearanceInfo(QString p_name, QString p_clearance_class) {
    (java::fr_assign(this->name, p_name));
    (java::fr_assign(this->clearance_class, p_clearance_class));
}
}}
