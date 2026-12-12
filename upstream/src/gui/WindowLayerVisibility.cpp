#include "gui/WindowLayerVisibility.h"
#include "gui/fr_package.h"
#include "boardgraphics/GraphicsContext.h"
#include "board/Layer.h"
#include "board/LayerStructure.h"

namespace gui {
WindowLayerVisibility::WindowLayerVisibility(gui::BoardFrame* p_board_frame, QString p_title, QString p_header_message, java::Array<QString> p_message_arr) : gui::WindowVisibility(p_board_frame, p_title, p_header_message, p_message_arr) {

}

gui::WindowLayerVisibility* WindowLayerVisibility::get_instance(gui::BoardFrame* p_board_frame) {
    gui::BoardPanel* board_panel = java::narrow<gui::BoardPanel*>(p_board_frame->board_panel);
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x67\x75\x69\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x44\x65\x66\x61\x75\x6c\x74", 21), p_board_frame->get_locale());
    QString title = resources.getString(QString::fromUtf8("\x6c\x61\x79\x65\x72\x5f\x76\x69\x73\x69\x62\x69\x6c\x69\x74\x79", 16));
    QString header_message = resources.getString(QString::fromUtf8("\x6c\x61\x79\x65\x72\x5f\x76\x69\x73\x69\x62\x69\x6c\x69\x74\x79\x5f\x68\x65\x61\x64\x65\x72", 23));
    board::LayerStructure* layer_structure = java::narrow<board::LayerStructure*>(board_panel->board_handling->get_routing_board()->layer_structure);
    java::Array<QString> message_arr = java::Array<QString>(layer_structure->arr.length);
    for (int32_t i = 0; (java::fr_cmp(i, message_arr.length) < 0); ++i) {
        (java::fr_assign(message_arr[i], layer_structure->arr[i]->name));
    }
    gui::WindowLayerVisibility* result = java::narrow<gui::WindowLayerVisibility*>(new gui::WindowLayerVisibility(p_board_frame, title, header_message, message_arr));
    for (int32_t i = 0; (java::fr_cmp(i, message_arr.length) < 0); ++i) {
        result->set_slider_value(java::fr_num(i), java::fr_num(board_panel->board_handling->graphics_context->get_raw_layer_visibility(java::fr_num(i))));
    }
    p_board_frame->set_context_sensitive_help(result, QString::fromUtf8("\x57\x69\x6e\x64\x6f\x77\x44\x69\x73\x70\x6c\x61\x79\x5f\x4c\x61\x79\x65\x72\x56\x69\x73\x69\x62\x69\x6c\x69\x74\x79", 29));
    return java::narrow<gui::WindowLayerVisibility*>(result);
}

void WindowLayerVisibility::set_changed_value(int32_t p_index, double p_value) {
    this->get_board_handling()->set_layer_visibility(p_index, p_value);
}

void WindowLayerVisibility::set_all_minimum() {
    int32_t layer_count = java::fr_num(this->get_board_handling()->graphics_context->layer_count());
    for (int32_t i = 0; (java::fr_cmp(i, layer_count) < 0); ++i) {
        if ((!java::fr_eq(i, this->get_board_handling()->settings->get_layer()))) {
            this->set_slider_value(java::fr_num(i), java::fr_num(0));
            this->set_changed_value(java::fr_num(i), java::fr_num(0));
        }
    }
}

void WindowLayerVisibility::refresh() {
    boardgraphics::GraphicsContext* graphics_context = java::narrow<boardgraphics::GraphicsContext*>(this->get_board_handling()->graphics_context);
    for (int32_t i = 0; (java::fr_cmp(i, graphics_context->layer_count()) < 0); ++i) {
        this->set_slider_value(java::fr_num(i), java::fr_num(graphics_context->get_raw_layer_visibility(java::fr_num(i))));
    }
}
}
