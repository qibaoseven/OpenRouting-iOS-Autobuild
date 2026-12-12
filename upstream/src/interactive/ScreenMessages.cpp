#include "interactive/ScreenMessages.h"
#include "interactive/fr_package.h"
#include "geometry/planar/FloatPoint.h"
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
#include "jcompat/java_awt.h"

namespace interactive {
namespace {
void set_label(QLabel* lab, const QString& text)
{
    if (!lab)
        return;
    java::awt::fr_gui_async(lab, [lab, text]() { lab->setText(text); });
}
}
QString ScreenMessages::empty_string = QString::fromUtf8("\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20", 12);

ScreenMessages::ScreenMessages(QLabel* p_status_field, QLabel* p_add_field, QLabel* p_layer_field, QLabel* p_mouse_position, java::util::Locale p_locale) {
    this->prev_target_layer_name = this->empty_string;
    this->write_protected = false;
    (java::fr_assign(this->resources, java::util::ResourceBundle::getBundle(QString::fromUtf8("\x69\x6e\x74\x65\x72\x61\x63\x74\x69\x76\x65\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x53\x63\x72\x65\x65\x6e\x4d\x65\x73\x73\x61\x67\x65\x73", 36), p_locale)));
    (java::fr_assign(this->locale, p_locale));
    (java::fr_assign(this->active_layer_string, (resources.getString(QString::fromUtf8("\x63\x75\x72\x72\x65\x6e\x74\x5f\x6c\x61\x79\x65\x72", 13)) + QString::fromUtf8("\x20", 1))));
    (java::fr_assign(this->target_layer_string, (resources.getString(QString::fromUtf8("\x74\x61\x72\x67\x65\x74\x5f\x6c\x61\x79\x65\x72", 12)) + QString::fromUtf8("\x20", 1))));
    (java::fr_assign(this->status_field, p_status_field));
    (java::fr_assign(this->add_field, p_add_field));
    (java::fr_assign(this->layer_field, p_layer_field));
    (java::fr_assign(this->mouse_position, p_mouse_position));
    add_field->setText(this->empty_string);
    (java::fr_assign(this->number_format, java::text::NumberFormat::getInstance(p_locale)));
    this->number_format->setMaximumFractionDigits(4);
}

ScreenMessages::ScreenMessages() {
    this->prev_target_layer_name = this->empty_string;
    this->write_protected = false;
}

void ScreenMessages::set_status_message(QString p_message) {
    if (!this->write_protected) {
        set_label(status_field, p_message);
    }
}

void ScreenMessages::set_add_message(QString p_message) {
    if (!this->write_protected) {
        set_label(add_field, p_message);
    }
}

void ScreenMessages::set_layer(QString p_layer_name) {
    if (!this->write_protected) {
        set_label(layer_field, this->active_layer_string + p_layer_name);
    }
}

void ScreenMessages::set_interactive_autoroute_info(int32_t p_found, int32_t p_not_found, int32_t p_items_to_go) {
    java::lang::Integer* found = java::lang::Integer::valueOf(java::fr_num(p_found));
    java::lang::Integer* failed = java::lang::Integer::valueOf(java::fr_num(p_not_found));
    java::lang::Integer* items_to_go = java::lang::Integer::valueOf(java::fr_num(p_items_to_go));
    set_label(add_field, ((resources.getString(QString::fromUtf8("\x74\x6f\x5f\x72\x6f\x75\x74\x65", 8)) + QString::fromUtf8("\x20", 1)) + items_to_go->toString()));
    set_label(layer_field, ((((((resources.getString(QString::fromUtf8("\x66\x6f\x75\x6e\x64", 5)) + QString::fromUtf8("\x20", 1)) + found->toString()) + QString::fromUtf8("\x2c\x20", 2)) + resources.getString(QString::fromUtf8("\x66\x61\x69\x6c\x65\x64", 6))) + QString::fromUtf8("\x20", 1)) + failed->toString()));
}

void ScreenMessages::set_batch_autoroute_info(int32_t p_items_to_go, int32_t p_routed, int32_t p_ripped, int32_t p_failed) {
    java::lang::Integer* ripped = java::lang::Integer::valueOf(java::fr_num(p_ripped));
    java::lang::Integer* routed = java::lang::Integer::valueOf(java::fr_num(p_routed));
    java::lang::Integer* items_to_go = java::lang::Integer::valueOf(java::fr_num(p_items_to_go));
    java::lang::Integer* failed = java::lang::Integer::valueOf(java::fr_num(p_failed));
    set_label(add_field, (((((((resources.getString(QString::fromUtf8("\x74\x6f\x5f\x72\x6f\x75\x74\x65", 8)) + QString::fromUtf8("\x20", 1)) + items_to_go->toString()) + QString::fromUtf8("\x2c\x20", 2)) + resources.getString(QString::fromUtf8("\x72\x6f\x75\x74\x65\x64", 6))) + QString::fromUtf8("\x20", 1)) + routed->toString()) + QString::fromUtf8("\x2c\x20", 2)));
    set_label(layer_field, ((((((resources.getString(QString::fromUtf8("\x72\x69\x70\x70\x65\x64", 6)) + QString::fromUtf8("\x20", 1)) + ripped->toString()) + QString::fromUtf8("\x2c\x20", 2)) + resources.getString(QString::fromUtf8("\x66\x61\x69\x6c\x65\x64", 6))) + QString::fromUtf8("\x20", 1)) + failed->toString()));
}

void ScreenMessages::set_batch_fanout_info(int32_t p_pass_no, int32_t p_components_to_go) {
    java::lang::Integer* components_to_go = java::lang::Integer::valueOf(java::fr_num(p_components_to_go));
    java::lang::Integer* pass_no = java::lang::Integer::valueOf(java::fr_num(java::lang::Integer::valueOf(p_pass_no)));
    set_label(add_field, (((resources.getString(QString::fromUtf8("\x66\x61\x6e\x6f\x75\x74\x5f\x70\x61\x73\x73", 11)) + QString::fromUtf8("\x20", 1)) + pass_no->toString()) + QString::fromUtf8("\x3a\x20", 2)));
    set_label(layer_field, ((((resources.getString(QString::fromUtf8("\x73\x74\x69\x6c\x6c", 5)) + QString::fromUtf8("\x20", 1)) + components_to_go->toString()) + QString::fromUtf8("\x20", 1)) + resources.getString(QString::fromUtf8("\x63\x6f\x6d\x70\x6f\x6e\x65\x6e\x74\x73", 10))));
}

void ScreenMessages::set_post_route_info(int32_t p_via_count, double p_trace_length) {
    java::lang::Integer* via_count = java::lang::Integer::valueOf(java::fr_num(p_via_count));
    set_label(add_field, ((resources.getString(QString::fromUtf8("\x76\x69\x61\x5f\x63\x6f\x75\x6e\x74", 9)) + QString::fromUtf8("\x20", 1)) + via_count->toString()));
    set_label(layer_field, ((resources.getString(QString::fromUtf8("\x74\x72\x61\x63\x65\x5f\x6c\x65\x6e\x67\x74\x68", 12)) + QString::fromUtf8("\x20", 1)) + this->number_format->format(p_trace_length)));
}

void ScreenMessages::set_target_layer(QString p_layer_name) {
    if (!(((p_layer_name) == (this->prev_target_layer_name)) || this->write_protected)) {
        set_label(add_field, this->target_layer_string + p_layer_name);
        (java::fr_assign(this->prev_target_layer_name, p_layer_name));
    }
}

void ScreenMessages::set_mouse_position(geometry::planar::FloatPoint* p_pos) {
    if (((java::fr_eq(p_pos, nullptr) || java::fr_eq(this->mouse_position, nullptr)) || this->write_protected)) {
        return;
    }
    set_label(this->mouse_position, p_pos->to_stringShort(java::fr_deref(this->locale)));
}

void ScreenMessages::clear_add_field() {
    if (!this->write_protected) {
        set_label(add_field, this->empty_string);
        (java::fr_assign(this->prev_target_layer_name, this->empty_string));
    }
}

void ScreenMessages::clear() {
    if (!this->write_protected) {
        set_label(status_field, this->empty_string);
        this->clear_add_field();
        set_label(layer_field, this->empty_string);
    }
}

void ScreenMessages::set_write_protected(bool p_value) {
    (java::fr_assign(this->write_protected, p_value));
}
}
