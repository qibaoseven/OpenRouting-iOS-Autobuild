#include "designformats/specctra/Layer.h"
#include "designformats/specctra/fr_package.h"
#include "board/Layer.h"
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
designformats::specctra::Layer* Layer::PCB = new designformats::specctra::Layer(QString::fromUtf8("\x70\x63\x62", 3), -1, false);

designformats::specctra::Layer* Layer::SIGNAL = new designformats::specctra::Layer(QString::fromUtf8("\x73\x69\x67\x6e\x61\x6c", 6), -1, true);

Layer::Layer(QString p_name, int32_t p_no, bool p_is_signal, java::util::Collection<QString>* p_net_names) {
    (java::fr_assign(this->name, p_name));
    (java::fr_assign(this->no, p_no));
    (java::fr_assign(this->is_signal, p_is_signal));
    (java::fr_assign(this->net_names, p_net_names));
}

Layer::Layer(QString p_name, int32_t p_no, bool p_is_signal) {
    (java::fr_assign(this->name, p_name));
    (java::fr_assign(this->no, p_no));
    (java::fr_assign(this->is_signal, p_is_signal));
    (java::fr_assign(this->net_names, new java::util::LinkedList<QString>()));
}

void Layer::write_scope(designformats::specctra::WriteScopeParameter* p_par, int32_t p_layer_no, bool p_write_rule) {
    p_par->file->start_scope();
    p_par->file->write(QString::fromUtf8("\x6c\x61\x79\x65\x72\x20", 6));
    board::Layer* board_layer = java::narrow<board::Layer*>(p_par->board->layer_structure->arr[p_layer_no]);
    p_par->identifier_type->write(board_layer->name, java::narrow<java::io::OutputStreamWriter*>(p_par->file));
    p_par->file->new_line();
    p_par->file->write(QString::fromUtf8("\x28\x74\x79\x70\x65\x20", 6));
    if (board_layer->is_signal) {
        p_par->file->write(QString::fromUtf8("\x73\x69\x67\x6e\x61\x6c\x29", 7));
    } else {
        p_par->file->write(QString::fromUtf8("\x70\x6f\x77\x65\x72\x29", 6));
    }
    if (p_write_rule) {
        designformats::specctra::Rule::write_default_rule(java::narrow<designformats::specctra::WriteScopeParameter*>(p_par), java::fr_num(p_layer_no));
    }
    p_par->file->end_scope();
}
}}
