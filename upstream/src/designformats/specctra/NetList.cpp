#include "designformats/specctra/NetList.h"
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
NetList::NetList() {
    this->nets = new java::util::TreeMap<designformats::specctra::Net_Id*, designformats::specctra::Net*>();
}

bool NetList::contains(designformats::specctra::Net_Id* p_net_id) {
    return java::fr_num(nets->containsKey(p_net_id));
}

designformats::specctra::Net* NetList::add_net(designformats::specctra::Net_Id* p_net_id) {
    designformats::specctra::Net* result = nullptr;
    if (nets->containsKey(p_net_id)) {
        (java::fr_assign(result, nullptr));
    } else {
        (java::fr_assign(result, new designformats::specctra::Net(p_net_id)));
        nets->put(p_net_id, result);
    }
    return java::narrow<designformats::specctra::Net*>(result);
}

designformats::specctra::Net* NetList::get_net(designformats::specctra::Net_Id* p_net_id) {
    java::lang::Object* value = java::narrow<java::lang::Object*>(nets->get(p_net_id));
    return java::narrow<designformats::specctra::Net*>(java::narrow<designformats::specctra::Net*>(value));
}

java::util::Collection<designformats::specctra::Net*>* NetList::get_nets(QString p_component_name, QString p_pin_name) {
    java::util::Collection<designformats::specctra::Net*>* result = java::narrow<java::util::Collection<designformats::specctra::Net*>*>(new java::util::LinkedList<designformats::specctra::Net*>());
    designformats::specctra::Net_Pin* search_pin = java::narrow<designformats::specctra::Net_Pin*>(new designformats::specctra::Net_Pin(p_component_name, p_pin_name));
    java::util::Collection<designformats::specctra::Net*>* net_list = java::narrow<java::util::Collection<designformats::specctra::Net*>*>(nets->values());
    java::util::Iterator<designformats::specctra::Net*>* it = java::narrow<java::util::Iterator<designformats::specctra::Net*>*>(net_list->iterator());
    while (it->hasNext()) {
            designformats::specctra::Net* curr_net = java::narrow<designformats::specctra::Net*>(java::narrow<designformats::specctra::Net*>(it->next()));
            java::util::TreeSet<designformats::specctra::Net_Pin*>* net_pins = java::narrow<java::util::TreeSet<designformats::specctra::Net_Pin*>*>(curr_net->get_pins());
            if (((!java::fr_eq(net_pins, nullptr)) && net_pins->contains(search_pin))) {
                result->add(curr_net);
            }
        }
    return java::narrow<java::util::Collection<designformats::specctra::Net*>*>(result);
}
}}
