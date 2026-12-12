#include "designformats/specctra/Net.h"
#include "designformats/specctra/fr_package.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"
#include "board/Component.h"
#include "board/Pin.h"
#include "rules/Net.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"
#include "library/Package.h"
#include "library/Package.h"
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
Net::Net(designformats::specctra::Net_Id* p_net_id) {
    this->pin_list = nullptr;
    (java::fr_assign(this->id, p_net_id));
}

Net::Net() {
    this->pin_list = nullptr;
}

void Net::write_scope(designformats::specctra::WriteScopeParameter* p_par, rules::Net* p_net, java::util::Collection<board::Pin*>* p_pin_list) {
    p_par->file->start_scope();
    Net::write_net_id(java::narrow<rules::Net*>(p_net), java::narrow<datastructures::IndentFileWriter*>(p_par->file), java::narrow<datastructures::IdentifierType*>(p_par->identifier_type));
    p_par->file->start_scope();
    p_par->file->write(QString::fromUtf8("\x70\x69\x6e\x73", 4));
    java::util::Iterator<board::Pin*>* it = java::narrow<java::util::Iterator<board::Pin*>*>(p_pin_list->iterator());
    while (it->hasNext()) {
            board::Pin* curr_pin = java::narrow<board::Pin*>(java::narrow<board::Pin*>(it->next()));
            if (curr_pin->contains_net(p_net->net_number)) {
                Net::write_pin(java::narrow<designformats::specctra::WriteScopeParameter*>(p_par), java::narrow<board::Pin*>(curr_pin));
            }
        }
    p_par->file->end_scope();
    p_par->file->end_scope();
}

void Net::write_net_id(rules::Net* p_net, datastructures::IndentFileWriter* p_file, datastructures::IdentifierType* p_identifier_type) {
    p_file->write(QString::fromUtf8("\x6e\x65\x74\x20", 4));
    p_identifier_type->write(p_net->name, java::narrow<java::io::OutputStreamWriter*>(p_file));
    p_file->write(QString::fromUtf8("\x20", 1));
    java::lang::Integer* subnet_number = java::lang::Integer::valueOf(java::fr_num(p_net->subnet_number));
    p_file->write(subnet_number->toString());
}

void Net::write_pin(designformats::specctra::WriteScopeParameter* p_par, board::Pin* p_pin) {
    board::Component* curr_component = java::narrow<board::Component*>(p_par->board->components->get(p_pin->get_component_no()));
    if (java::fr_eq(curr_component, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x2e\x77\x72\x69\x74\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x20\x6e\x6f\x74\x20\x66\x6f\x75\x6e\x64", 36));
        return;
    }
    library::Package_Pin* lib_pin = java::narrow<library::Package_Pin*>(curr_component->get_package()->get_pin(java::fr_num(p_pin->get_index_in_package())));
    if (java::fr_eq(lib_pin, nullptr)) {
        java::lang::System::out.println(QString::fromUtf8("\x4e\x65\x74\x2e\x77\x72\x69\x74\x65\x5f\x73\x63\x6f\x70\x65\x3a\x20\x20\x70\x69\x6e\x20\x6e\x75\x6d\x62\x65\x72\x20\x6f\x75\x74\x20\x6f\x66\x20\x72\x61\x6e\x67\x65", 41));
        return;
    }
    p_par->file->new_line();
    p_par->identifier_type->write(curr_component->name, java::narrow<java::io::OutputStreamWriter*>(p_par->file));
    p_par->file->write(QString::fromUtf8("\x2d", 1));
    p_par->identifier_type->write(lib_pin->name, java::narrow<java::io::OutputStreamWriter*>(p_par->file));
}

void Net::set_pins(java::util::Collection<designformats::specctra::Net_Pin*>* p_pin_list) {
    (java::fr_assign(this->pin_list, new java::util::TreeSet<designformats::specctra::Net_Pin*>()));
    for (auto* fr_fe_curr_pin : java::iterate(p_pin_list)) {
        designformats::specctra::Net_Pin* curr_pin = java::narrow<designformats::specctra::Net_Pin*>(fr_fe_curr_pin);
{
        pin_list->add(curr_pin);
    }
    }
}

java::util::TreeSet<designformats::specctra::Net_Pin*>* Net::get_pins() {
    return java::narrow<java::util::TreeSet<designformats::specctra::Net_Pin*>*>(this->pin_list);
}

Net_Id::Net_Id(QString p_name, int32_t p_subnet_number) {
    (java::fr_assign(this->name, p_name));
    (java::fr_assign(this->subnet_number, p_subnet_number));
}

int32_t Net_Id::compareTo(designformats::specctra::Net_Id* p_other) {
    int32_t result = java::fr_num(this->name.compare(p_other->name));
    if (java::fr_eq(result, 0)) {
        (java::fr_assign(result, (this->subnet_number - p_other->subnet_number)));
    }
    return java::fr_num(result);
}

Net_Pin::Net_Pin(QString p_component_name, QString p_pin_name) {
    (java::fr_assign(this->component_name, p_component_name));
    (java::fr_assign(this->pin_name, p_pin_name));
}

int32_t Net_Pin::compareTo(designformats::specctra::Net_Pin* p_other) {
    int32_t result = java::fr_num(this->component_name.compare(p_other->component_name));
    if (java::fr_eq(result, 0)) {
        (java::fr_assign(result, this->pin_name.compare(p_other->pin_name)));
    }
    return java::fr_num(result);
}
}}
