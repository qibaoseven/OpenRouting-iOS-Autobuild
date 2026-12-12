#include "gui/WindowObjectVisibility.h"
#include "gui/fr_package.h"
#include "boardgraphics/ColorIntensityTable.h"
#include "boardgraphics/ColorIntensityTable.h"
#include "boardgraphics/ColorIntensityTable.h"

namespace gui {
WindowObjectVisibility::WindowObjectVisibility(gui::BoardFrame* p_board_frame, QString p_title, QString p_header_message, java::Array<QString> p_message_arr) : gui::WindowVisibility(p_board_frame, p_title, p_header_message, p_message_arr) {

}

gui::WindowObjectVisibility* WindowObjectVisibility::get_instance(gui::BoardFrame* p_board_frame) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x67\x75\x69\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x57\x69\x6e\x64\x6f\x77\x4f\x62\x6a\x65\x63\x74\x56\x69\x73\x69\x62\x69\x6c\x69\x74\x79", 36), p_board_frame->get_locale());
    QString title = resources.getString(QString::fromUtf8("\x74\x69\x74\x6c\x65", 5));
    QString header_message = resources.getString(QString::fromUtf8("\x68\x65\x61\x64\x65\x72\x5f\x6d\x65\x73\x73\x61\x67\x65", 14));
    java::Array<QString> message_arr = java::Array<QString>(boardgraphics::ColorIntensityTable_ObjectNames::values()->length);
    for (int32_t i = 0; (java::fr_cmp(i, message_arr.length) < 0); ++i) {
        (java::fr_assign(message_arr[i], resources.getString(boardgraphics::ColorIntensityTable_ObjectNames::values()[i]->toString())));
    }
    gui::WindowObjectVisibility* result = java::narrow<gui::WindowObjectVisibility*>(new gui::WindowObjectVisibility(p_board_frame, title, header_message, message_arr));
    p_board_frame->set_context_sensitive_help(result, QString::fromUtf8("\x57\x69\x6e\x64\x6f\x77\x44\x69\x73\x70\x6c\x61\x79\x5f\x4f\x62\x6a\x65\x63\x74\x56\x69\x73\x69\x62\x69\x6c\x69\x74\x79", 30));
    result->refresh();
    return java::narrow<gui::WindowObjectVisibility*>(result);
}

void WindowObjectVisibility::refresh() {
    boardgraphics::ColorIntensityTable* color_intensity_table = java::narrow<boardgraphics::ColorIntensityTable*>(this->get_board_handling()->graphics_context->color_intensity_table);
    for (int32_t i = 0; (java::fr_cmp(i, boardgraphics::ColorIntensityTable_ObjectNames::values()->length) < 0); ++i) {
        this->set_slider_value(java::fr_num(i), java::fr_num(color_intensity_table->get_value(java::fr_num(i))));
    }
}

void WindowObjectVisibility::set_changed_value(int32_t p_index, double p_value) {
    this->get_board_handling()->graphics_context->color_intensity_table->set_value(p_index, p_value);
}
}
