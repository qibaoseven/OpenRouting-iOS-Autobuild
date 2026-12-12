#include "designformats/specctra/LayerStructure.h"
#include "designformats/specctra/fr_package.h"
#include "board/Layer.h"
#include "board/LayerStructure.h"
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
LayerStructure::LayerStructure(java::util::Collection<designformats::specctra::Layer*>* p_layer_list) {
    (java::fr_assign(this->arr, java::Array<designformats::specctra::Layer*>(p_layer_list->size())));
    java::util::Iterator<designformats::specctra::Layer*>* it = java::narrow<java::util::Iterator<designformats::specctra::Layer*>*>(p_layer_list->iterator());
    for (int32_t i = 0; (java::fr_cmp(i, arr.length) < 0); ++i) {
        (java::fr_assign(this->arr[i], java::narrow<designformats::specctra::Layer*>(it->next())));
    }
}

LayerStructure::LayerStructure(board::LayerStructure* p_board_layer_structure) {
    (java::fr_assign(this->arr, java::Array<designformats::specctra::Layer*>(p_board_layer_structure->arr.length)));
    for (int32_t i = 0; (java::fr_cmp(i, arr.length) < 0); ++i) {
        board::Layer* board_layer = java::narrow<board::Layer*>(p_board_layer_structure->arr[i]);
        (java::fr_assign(this->arr[i], new designformats::specctra::Layer(board_layer->name, i, board_layer->is_signal)));
    }
}

int32_t LayerStructure::get_no(QString p_name) {
    for (int32_t i = 0; (java::fr_cmp(i, arr.length) < 0); ++i) {
        if (((p_name) == (this->arr[i]->name))) {
            return java::fr_num(i);
        }
    }
    if (p_name.contains(QString::fromUtf8("\x54\x6f\x70", 3))) {
        return java::fr_num(0);
    }
    if (p_name.contains(QString::fromUtf8("\x42\x6f\x74\x74\x6f\x6d", 6))) {
        return java::fr_num((arr.length - 1));
    }
    return java::fr_num(-1);
}

int32_t LayerStructure::signal_layer_count() {
    int32_t result = java::fr_num(0);
    for (auto* fr_fe_curr_layer : java::iterate(this->arr)) {
        designformats::specctra::Layer* curr_layer = java::narrow<designformats::specctra::Layer*>(fr_fe_curr_layer);
{
        if (curr_layer->is_signal) {
            ++result;
        }
    }
    }
    return java::fr_num(result);
}

bool LayerStructure::contains_plane(QString p_net_name) {
    for (auto* fr_fe_curr_layer : java::iterate(this->arr)) {
        designformats::specctra::Layer* curr_layer = java::narrow<designformats::specctra::Layer*>(fr_fe_curr_layer);
{
        if (!curr_layer->is_signal) {
            if (curr_layer->net_names->contains(p_net_name)) {
                return java::fr_num(true);
            }
        }
    }
    }
    return java::fr_num(false);
}
}}
