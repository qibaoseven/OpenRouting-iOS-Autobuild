#include "interactive/ClearanceViolations.h"
#include "interactive/fr_package.h"
#include "boardgraphics/GraphicsContext.h"
#include "board/Item.h"
#include "board/ClearanceViolation.h"
#include "boardgraphics/GraphicsContext.h"
#include "board/ClearanceViolation.h"
#include "board/Item.h"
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

namespace interactive {
ClearanceViolations::ClearanceViolations(java::util::Collection<board::Item*>* p_item_list) {
    (java::fr_assign(this->list, new java::util::LinkedList<board::ClearanceViolation*>()));
    java::util::Iterator<board::Item*>* it = java::narrow<java::util::Iterator<board::Item*>*>(p_item_list->iterator());
    while (it->hasNext()) {
            board::Item* curr_item = java::narrow<board::Item*>(java::narrow<board::Item*>(it->next()));
            this->list->addAll(curr_item->clearance_violations());
        }
}

void ClearanceViolations::draw(java::awt::Graphics* p_graphics, boardgraphics::GraphicsContext* p_graphics_context) {
    java::awt::Color draw_color = p_graphics_context->get_violations_color();
    java::util::Iterator<board::ClearanceViolation*>* it = java::narrow<java::util::Iterator<board::ClearanceViolation*>*>(list->iterator());
    while (it->hasNext()) {
            board::ClearanceViolation* curr_violation = java::narrow<board::ClearanceViolation*>(java::narrow<board::ClearanceViolation*>(it->next()));
            double intensity = java::fr_num(p_graphics_context->get_layer_visibility(java::fr_num(curr_violation->layer)));
            p_graphics_context->fill_area(curr_violation->shape, java::narrow<java::awt::Graphics*>(p_graphics), java::fr_deref(draw_color), java::fr_num(intensity));
            double draw_radius = java::fr_num((curr_violation->first_item->board->rules->get_min_trace_half_width() * 5));
            p_graphics_context->draw_circle(java::narrow<geometry::planar::FloatPoint*>(curr_violation->shape->centre_of_gravity()), java::fr_num(draw_radius), java::fr_num((0.1 * draw_radius)), java::fr_deref(draw_color), java::narrow<java::awt::Graphics*>(p_graphics), java::fr_num(intensity));
        }
}
}
