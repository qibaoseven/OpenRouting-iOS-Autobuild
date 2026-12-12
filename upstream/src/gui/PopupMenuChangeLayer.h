#pragma once
#include "gui/qt_helpers.h"
#include "fr_fwd.h"

namespace gui {
class PopupMenuChangeLayer_LayermenuItem;
class PopupMenuChangeLayer : public QMenu {
public:
    PopupMenuChangeLayer(gui::BoardFrame* p_board_frame, QWidget* parent = nullptr);
    virtual void disable_item(int32_t p_no);
    gui::BoardFrame* board_frame = nullptr;
    java::Array<gui::PopupMenuChangeLayer_LayermenuItem*> item_arr{};
    PopupMenuChangeLayer() = default;
    virtual ~PopupMenuChangeLayer() = default;
};
class PopupMenuChangeLayer_LayermenuItem : public QAction {
public:
    gui::PopupMenuChangeLayer* this$0 = nullptr;
    PopupMenuChangeLayer_LayermenuItem(gui::PopupMenuChangeLayer* p_this$0, int32_t p_layer_no);
    int32_t layer_no = 0;
    QString message1{};
    PopupMenuChangeLayer_LayermenuItem() = default;
    virtual ~PopupMenuChangeLayer_LayermenuItem() = default;
};
}
