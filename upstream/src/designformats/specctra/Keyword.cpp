#include "designformats/specctra/Keyword.h"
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
designformats::specctra::Keyword* Keyword::ABSOLUTE = new designformats::specctra::Keyword(QString::fromUtf8("\x61\x62\x73\x6f\x6c\x75\x74\x65", 8));

designformats::specctra::Keyword* Keyword::ACTIVE = new designformats::specctra::Keyword(QString::fromUtf8("\x61\x63\x74\x69\x76\x65", 6));

designformats::specctra::Keyword* Keyword::AGAINST_PREFERRED_DIRECTION_TRACE_COSTS = new designformats::specctra::Keyword(QString::fromUtf8("\x61\x67\x61\x69\x6e\x73\x74\x5f\x70\x72\x65\x66\x65\x72\x72\x65\x64\x5f\x64\x69\x72\x65\x63\x74\x69\x6f\x6e\x5f\x74\x72\x61\x63\x65\x5f\x63\x6f\x73\x74\x73", 39));

designformats::specctra::Keyword* Keyword::ATTACH = new designformats::specctra::Keyword(QString::fromUtf8("\x61\x74\x74\x61\x63\x68", 6));

designformats::specctra::Keyword* Keyword::AUTOROUTE = new designformats::specctra::Keyword(QString::fromUtf8("\x61\x75\x74\x6f\x72\x6f\x75\x74\x65", 9));

designformats::specctra::Keyword* Keyword::AUTOROUTE_SETTINGS = new designformats::specctra::Keyword(QString::fromUtf8("\x61\x75\x74\x6f\x72\x6f\x75\x74\x65\x5f\x73\x65\x74\x74\x69\x6e\x67\x73", 18));

designformats::specctra::Keyword* Keyword::BACK = new designformats::specctra::Keyword(QString::fromUtf8("\x62\x61\x63\x6b", 4));

designformats::specctra::Keyword* Keyword::BOUNDARY = new designformats::specctra::Keyword(QString::fromUtf8("\x62\x6f\x75\x6e\x64\x61\x72\x79", 8));

designformats::specctra::Keyword* Keyword::CIRCUIT = new designformats::specctra::Keyword(QString::fromUtf8("\x63\x69\x72\x63\x75\x69\x74", 7));

designformats::specctra::Keyword* Keyword::CIRCLE = new designformats::specctra::Keyword(QString::fromUtf8("\x63\x69\x72\x63\x6c\x65", 6));

designformats::specctra::Keyword* Keyword::CLASS = new designformats::specctra::Keyword(QString::fromUtf8("\x63\x6c\x61\x73\x73", 5));

designformats::specctra::Keyword* Keyword::CLASS_CLASS = new designformats::specctra::Keyword(QString::fromUtf8("\x63\x6c\x61\x73\x73\x5f\x63\x6c\x61\x73\x73", 11));

designformats::specctra::Keyword* Keyword::CLASSES = new designformats::specctra::Keyword(QString::fromUtf8("\x63\x6c\x61\x73\x73\x65\x73", 7));

designformats::specctra::ScopeKeyword* Keyword::COMPONENT_SCOPE = new designformats::specctra::Component();

designformats::specctra::Keyword* Keyword::CONSTANT = new designformats::specctra::Keyword(QString::fromUtf8("\x63\x6f\x6e\x73\x74\x61\x6e\x74", 8));

designformats::specctra::Keyword* Keyword::CONTROL = new designformats::specctra::Keyword(QString::fromUtf8("\x63\x6f\x6e\x74\x72\x6f\x6c", 7));

designformats::specctra::Keyword* Keyword::CLEARANCE = new designformats::specctra::Keyword(QString::fromUtf8("\x63\x6c\x65\x61\x72\x61\x6e\x63\x65", 9));

designformats::specctra::Keyword* Keyword::CLEARANCE_CLASS = new designformats::specctra::Keyword(QString::fromUtf8("\x63\x6c\x65\x61\x72\x61\x6e\x63\x65\x5f\x63\x6c\x61\x73\x73", 15));

designformats::specctra::Keyword* Keyword::CLOSED_BRACKET = new designformats::specctra::Keyword(QString::fromUtf8("\x29", 1));

designformats::specctra::Keyword* Keyword::FANOUT = new designformats::specctra::Keyword(QString::fromUtf8("\x66\x61\x6e\x6f\x75\x74", 6));

designformats::specctra::Keyword* Keyword::FLIP_STYLE = new designformats::specctra::Keyword(QString::fromUtf8("\x66\x6c\x69\x70\x5f\x73\x74\x79\x6c\x65", 10));

designformats::specctra::Keyword* Keyword::FIX = new designformats::specctra::Keyword(QString::fromUtf8("\x66\x69\x78", 3));

designformats::specctra::Keyword* Keyword::FORTYFIVE_DEGREE = new designformats::specctra::Keyword(QString::fromUtf8("\x66\x6f\x72\x74\x79\x66\x69\x76\x65\x5f\x64\x65\x67\x72\x65\x65", 16));

designformats::specctra::Keyword* Keyword::FROMTO = new designformats::specctra::Keyword(QString::fromUtf8("\x66\x72\x6f\x6d\x74\x6f", 6));

designformats::specctra::Keyword* Keyword::FRONT = new designformats::specctra::Keyword(QString::fromUtf8("\x66\x72\x6f\x6e\x74", 5));

designformats::specctra::Keyword* Keyword::GENERATED_BY_FREEROUTE = new designformats::specctra::Keyword(QString::fromUtf8("\x67\x65\x6e\x65\x72\x61\x74\x65\x64\x5f\x62\x79\x5f\x66\x72\x65\x65\x72\x6f\x75\x74\x65", 22));

designformats::specctra::Keyword* Keyword::HORIZONTAL = new designformats::specctra::Keyword(QString::fromUtf8("\x68\x6f\x72\x69\x7a\x6f\x6e\x74\x61\x6c", 10));

designformats::specctra::Keyword* Keyword::HOST_CAD = new designformats::specctra::Keyword(QString::fromUtf8("\x68\x6f\x73\x74\x5f\x63\x61\x64", 8));

designformats::specctra::Keyword* Keyword::HOST_VERSION = new designformats::specctra::Keyword(QString::fromUtf8("\x68\x6f\x73\x74\x5f\x76\x65\x72\x73\x69\x6f\x6e", 12));

designformats::specctra::Keyword* Keyword::IMAGE = new designformats::specctra::Keyword(QString::fromUtf8("\x69\x6d\x61\x67\x65", 5));

designformats::specctra::Keyword* Keyword::KEEPOUT = new designformats::specctra::Keyword(QString::fromUtf8("\x6b\x65\x65\x70\x6f\x75\x74", 7));

designformats::specctra::Keyword* Keyword::LAYER = new designformats::specctra::Keyword(QString::fromUtf8("\x6c\x61\x79\x65\x72", 5));

designformats::specctra::Keyword* Keyword::LAYER_RULE = new designformats::specctra::Keyword(QString::fromUtf8("\x6c\x61\x79\x65\x72\x5f\x72\x75\x6c\x65", 10));

designformats::specctra::Keyword* Keyword::LENGTH = new designformats::specctra::Keyword(QString::fromUtf8("\x6c\x65\x6e\x67\x74\x68", 6));

designformats::specctra::ScopeKeyword* Keyword::LIBRARY_SCOPE = new designformats::specctra::Library();

designformats::specctra::Keyword* Keyword::LOCK_TYPE = new designformats::specctra::Keyword(QString::fromUtf8("\x6c\x6f\x63\x6b\x5f\x74\x79\x70\x65", 9));

designformats::specctra::Keyword* Keyword::LOGICAL_PART = new designformats::specctra::Keyword(QString::fromUtf8("\x6c\x6f\x67\x69\x63\x61\x6c\x5f\x70\x61\x72\x74", 12));

designformats::specctra::Keyword* Keyword::LOGICAL_PART_MAPPING = new designformats::specctra::Keyword(QString::fromUtf8("\x6c\x6f\x67\x69\x63\x61\x6c\x5f\x70\x61\x72\x74\x5f\x6d\x61\x70\x70\x69\x6e\x67", 20));

designformats::specctra::Keyword* Keyword::NET = new designformats::specctra::Keyword(QString::fromUtf8("\x6e\x65\x74", 3));

designformats::specctra::Keyword* Keyword::NETWORK_OUT = new designformats::specctra::Keyword(QString::fromUtf8("\x6e\x65\x74\x77\x6f\x72\x6b\x5f\x6f\x75\x74", 11));

designformats::specctra::ScopeKeyword* Keyword::NETWORK_SCOPE = new designformats::specctra::Network();

designformats::specctra::Keyword* Keyword::NINETY_DEGREE = new designformats::specctra::Keyword(QString::fromUtf8("\x6e\x69\x6e\x65\x74\x79\x5f\x64\x65\x67\x72\x65\x65", 13));

designformats::specctra::Keyword* Keyword::NONE = new designformats::specctra::Keyword(QString::fromUtf8("\x6e\x6f\x6e\x65", 4));

designformats::specctra::Keyword* Keyword::NORMAL = new designformats::specctra::Keyword(QString::fromUtf8("\x6e\x6f\x72\x6d\x61\x6c", 6));

designformats::specctra::Keyword* Keyword::OFF = new designformats::specctra::Keyword(QString::fromUtf8("\x6f\x66\x66", 3));

designformats::specctra::Keyword* Keyword::ON = new designformats::specctra::Keyword(QString::fromUtf8("\x6f\x6e", 2));

designformats::specctra::Keyword* Keyword::OPEN_BRACKET = new designformats::specctra::Keyword(QString::fromUtf8("\x28", 1));

designformats::specctra::Keyword* Keyword::ORDER = new designformats::specctra::Keyword(QString::fromUtf8("\x6f\x72\x64\x65\x72", 5));

designformats::specctra::Keyword* Keyword::OUTLINE = new designformats::specctra::Keyword(QString::fromUtf8("\x6f\x75\x74\x6c\x69\x6e\x65", 7));

designformats::specctra::Keyword* Keyword::PADSTACK = new designformats::specctra::Keyword(QString::fromUtf8("\x70\x61\x64\x73\x74\x61\x63\x6b", 8));

designformats::specctra::ScopeKeyword* Keyword::PART_LIBRARY_SCOPE = new designformats::specctra::PartLibrary();

designformats::specctra::ScopeKeyword* Keyword::PARSER_SCOPE = new designformats::specctra::Parser();

designformats::specctra::ScopeKeyword* Keyword::PCB_SCOPE = new designformats::specctra::ScopeKeyword(QString::fromUtf8("\x70\x63\x62", 3));

designformats::specctra::Keyword* Keyword::PIN = new designformats::specctra::Keyword(QString::fromUtf8("\x70\x69\x6e", 3));

designformats::specctra::Keyword* Keyword::PINS = new designformats::specctra::Keyword(QString::fromUtf8("\x70\x69\x6e\x73", 4));

designformats::specctra::Keyword* Keyword::PLACE = new designformats::specctra::Keyword(QString::fromUtf8("\x70\x6c\x61\x63\x65", 5));

designformats::specctra::ScopeKeyword* Keyword::PLACE_CONTROL = new designformats::specctra::PlaceControl();

designformats::specctra::Keyword* Keyword::PLACE_KEEPOUT = new designformats::specctra::Keyword(QString::fromUtf8("\x70\x6c\x61\x63\x65\x5f\x6b\x65\x65\x70\x6f\x75\x74", 13));

designformats::specctra::ScopeKeyword* Keyword::PLACEMENT_SCOPE = new designformats::specctra::Placement();

designformats::specctra::ScopeKeyword* Keyword::PLANE_SCOPE = new designformats::specctra::Plane();

designformats::specctra::Keyword* Keyword::PLANE_VIA_COSTS = new designformats::specctra::Keyword(QString::fromUtf8("\x70\x6c\x61\x6e\x65\x5f\x76\x69\x61\x5f\x63\x6f\x73\x74\x73", 15));

designformats::specctra::Keyword* Keyword::PREFERRED_DIRECTION = new designformats::specctra::Keyword(QString::fromUtf8("\x70\x72\x65\x66\x65\x72\x72\x65\x64\x5f\x64\x69\x72\x65\x63\x74\x69\x6f\x6e", 19));

designformats::specctra::Keyword* Keyword::PREFERRED_DIRECTION_TRACE_COSTS = new designformats::specctra::Keyword(QString::fromUtf8("\x70\x72\x65\x66\x65\x72\x72\x65\x64\x5f\x64\x69\x72\x65\x63\x74\x69\x6f\x6e\x5f\x74\x72\x61\x63\x65\x5f\x63\x6f\x73\x74\x73", 31));

designformats::specctra::Keyword* Keyword::SNAP_ANGLE = new designformats::specctra::Keyword(QString::fromUtf8("\x73\x6e\x61\x70\x5f\x61\x6e\x67\x6c\x65", 10));

designformats::specctra::Keyword* Keyword::POLYGON = new designformats::specctra::Keyword(QString::fromUtf8("\x70\x6f\x6c\x79\x67\x6f\x6e", 7));

designformats::specctra::Keyword* Keyword::POLYGON_PATH = new designformats::specctra::Keyword(QString::fromUtf8("\x70\x6f\x6c\x79\x67\x6f\x6e\x5f\x70\x61\x74\x68", 12));

designformats::specctra::Keyword* Keyword::POLYLINE_PATH = new designformats::specctra::Keyword(QString::fromUtf8("\x70\x6f\x6c\x79\x6c\x69\x6e\x65\x5f\x70\x61\x74\x68", 13));

designformats::specctra::Keyword* Keyword::POSITION = new designformats::specctra::Keyword(QString::fromUtf8("\x70\x6f\x73\x69\x74\x69\x6f\x6e", 8));

designformats::specctra::Keyword* Keyword::POSTROUTE = new designformats::specctra::Keyword(QString::fromUtf8("\x70\x6f\x73\x74\x72\x6f\x75\x74\x65", 9));

designformats::specctra::Keyword* Keyword::POWER = new designformats::specctra::Keyword(QString::fromUtf8("\x70\x6f\x77\x65\x72", 5));

designformats::specctra::Keyword* Keyword::PULL_TIGHT = new designformats::specctra::Keyword(QString::fromUtf8("\x70\x75\x6c\x6c\x5f\x74\x69\x67\x68\x74", 10));

designformats::specctra::Keyword* Keyword::RECTANGLE = new designformats::specctra::Keyword(QString::fromUtf8("\x72\x65\x63\x74\x61\x6e\x67\x6c\x65", 9));

designformats::specctra::Keyword* Keyword::RESOLUTION_SCOPE = new designformats::specctra::Resolution();

designformats::specctra::Keyword* Keyword::ROTATE = new designformats::specctra::Keyword(QString::fromUtf8("\x72\x6f\x74\x61\x74\x65", 6));

designformats::specctra::Keyword* Keyword::ROTATE_FIRST = new designformats::specctra::Keyword(QString::fromUtf8("\x72\x6f\x74\x61\x74\x65\x5f\x66\x69\x72\x73\x74", 12));

designformats::specctra::Keyword* Keyword::ROUTES = new designformats::specctra::Keyword(QString::fromUtf8("\x72\x6f\x75\x74\x65\x73", 6));

designformats::specctra::Keyword* Keyword::RULE = new designformats::specctra::Keyword(QString::fromUtf8("\x72\x75\x6c\x65", 4));

designformats::specctra::Keyword* Keyword::RULES = new designformats::specctra::Keyword(QString::fromUtf8("\x72\x75\x6c\x65\x73", 5));

designformats::specctra::Keyword* Keyword::SESSION = new designformats::specctra::Keyword(QString::fromUtf8("\x73\x65\x73\x73\x69\x6f\x6e", 7));

designformats::specctra::Keyword* Keyword::SHAPE = new designformats::specctra::Keyword(QString::fromUtf8("\x73\x68\x61\x70\x65", 5));

designformats::specctra::Keyword* Keyword::SHOVE_FIXED = new designformats::specctra::Keyword(QString::fromUtf8("\x73\x68\x6f\x76\x65\x5f\x66\x69\x78\x65\x64", 11));

designformats::specctra::Keyword* Keyword::SIDE = new designformats::specctra::Keyword(QString::fromUtf8("\x73\x69\x64\x65", 4));

designformats::specctra::Keyword* Keyword::SIGNAL = new designformats::specctra::Keyword(QString::fromUtf8("\x73\x69\x67\x6e\x61\x6c", 6));

designformats::specctra::Keyword* Keyword::SPARE = new designformats::specctra::Keyword(QString::fromUtf8("\x73\x70\x61\x72\x65", 5));

designformats::specctra::Keyword* Keyword::START_PASS_NO = new designformats::specctra::Keyword(QString::fromUtf8("\x73\x74\x61\x72\x74\x5f\x70\x61\x73\x73\x5f\x6e\x6f", 13));

designformats::specctra::Keyword* Keyword::START_RIPUP_COSTS = new designformats::specctra::Keyword(QString::fromUtf8("\x73\x74\x61\x72\x74\x5f\x72\x69\x70\x75\x70\x5f\x63\x6f\x73\x74\x73", 17));

designformats::specctra::Keyword* Keyword::STRING_QUOTE = new designformats::specctra::Keyword(QString::fromUtf8("\x73\x74\x72\x69\x6e\x67\x5f\x71\x75\x6f\x74\x65", 12));

designformats::specctra::ScopeKeyword* Keyword::STRUCTURE_SCOPE = new designformats::specctra::Structure();

designformats::specctra::Keyword* Keyword::TYPE = new designformats::specctra::Keyword(QString::fromUtf8("\x74\x79\x70\x65", 4));

designformats::specctra::Keyword* Keyword::USE_LAYER = new designformats::specctra::Keyword(QString::fromUtf8("\x75\x73\x65\x5f\x6c\x61\x79\x65\x72", 9));

designformats::specctra::Keyword* Keyword::USE_NET = new designformats::specctra::Keyword(QString::fromUtf8("\x75\x73\x65\x5f\x6e\x65\x74", 7));

designformats::specctra::Keyword* Keyword::USE_VIA = new designformats::specctra::Keyword(QString::fromUtf8("\x75\x73\x65\x5f\x76\x69\x61", 7));

designformats::specctra::Keyword* Keyword::VERTICAL = new designformats::specctra::Keyword(QString::fromUtf8("\x76\x65\x72\x74\x69\x63\x61\x6c", 8));

designformats::specctra::Keyword* Keyword::VIA = new designformats::specctra::Keyword(QString::fromUtf8("\x76\x69\x61", 3));

designformats::specctra::Keyword* Keyword::VIAS = new designformats::specctra::Keyword(QString::fromUtf8("\x76\x69\x61\x73", 4));

designformats::specctra::Keyword* Keyword::VIA_AT_SMD = new designformats::specctra::Keyword(QString::fromUtf8("\x76\x69\x61\x5f\x61\x74\x5f\x73\x6d\x64", 10));

designformats::specctra::Keyword* Keyword::VIA_COSTS = new designformats::specctra::Keyword(QString::fromUtf8("\x76\x69\x61\x5f\x63\x6f\x73\x74\x73", 9));

designformats::specctra::Keyword* Keyword::VIA_KEEPOUT = new designformats::specctra::Keyword(QString::fromUtf8("\x76\x69\x61\x5f\x6b\x65\x65\x70\x6f\x75\x74", 11));

designformats::specctra::Keyword* Keyword::VIA_RULE = new designformats::specctra::Keyword(QString::fromUtf8("\x76\x69\x61\x5f\x72\x75\x6c\x65", 8));

designformats::specctra::Keyword* Keyword::WIDTH = new designformats::specctra::Keyword(QString::fromUtf8("\x77\x69\x64\x74\x68", 5));

designformats::specctra::Keyword* Keyword::WINDOW = new designformats::specctra::Keyword(QString::fromUtf8("\x77\x69\x6e\x64\x6f\x77", 6));

designformats::specctra::Keyword* Keyword::WIRE = new designformats::specctra::Keyword(QString::fromUtf8("\x77\x69\x72\x65", 4));

designformats::specctra::ScopeKeyword* Keyword::WIRING_SCOPE = new designformats::specctra::Wiring();

designformats::specctra::Keyword* Keyword::WRITE_RESOLUTION = new designformats::specctra::Keyword(QString::fromUtf8("\x77\x72\x69\x74\x65\x5f\x72\x65\x73\x6f\x6c\x75\x74\x69\x6f\x6e", 16));

Keyword::Keyword(QString p_name) {
    (java::fr_assign(this->name, p_name));
}

QString Keyword::get_name() {
    return this->name;
}
}}
