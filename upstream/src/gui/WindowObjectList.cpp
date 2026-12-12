#include "gui/WindowObjectList.h"
#include "gui/fr_package.h"
#include "board/CoordinateTransform.h"

namespace gui {

WindowObjectList::WindowObjectList(gui::BoardFrame* p_board_frame)
{
    list_scroll_pane = nullptr;
    list = nullptr;
    subwindows = new java::util::LinkedList<gui::WindowObjectInfo*>();
    board_frame = p_board_frame;
    resources = bundle("gui.resources.WindowObjectList", p_board_frame->get_locale());
    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(8, 8, 8, 8);
    main_panel = new QWidget();
    auto* main_lay = new QVBoxLayout(main_panel);
    main_lay->setContentsMargins(0, 0, 0, 0);
    lay->addWidget(main_panel);
    list_empty_message = new QLabel(resources.getString(QStringLiteral("list_empty")));
    list_empty_message->setContentsMargins(10, 10, 10, 10);
    south_panel = new QWidget();
    auto* south_lay = new QVBoxLayout(south_panel);
    south_lay->setContentsMargins(0, 0, 0, 0);
    extra_button_row = new QWidget();
    extra_button_row->setLayout(new QHBoxLayout());
    extra_button_row->layout()->setContentsMargins(0, 0, 0, 0);
    south_lay->addWidget(extra_button_row);
    auto* button_panel = new QWidget();
    auto* button_lay = new QVBoxLayout(button_panel);
    button_lay->setContentsMargins(0, 0, 0, 0);
    auto* north_button_panel = new QWidget();
    auto* north_lay = new QHBoxLayout(north_button_panel);
    auto* show_button = new QPushButton(resources.getString(QStringLiteral("info")));
    show_button->setToolTip(resources.getString(QStringLiteral("info_tooltip")));
    auto* show_listener = new WindowObjectList_ShowListener(this);
    QObject::connect(show_button, &QPushButton::clicked, this, [show_listener](bool) {
        java::awt::event::ActionEvent ev;
        show_listener->actionPerformed(ev);
    });
    north_lay->addWidget(show_button);
    auto* instance_button = new QPushButton(resources.getString(QStringLiteral("select")));
    instance_button->setToolTip(resources.getString(QStringLiteral("select_tooltip")));
    auto* instance_listener = new WindowObjectList_SelectListener(this);
    QObject::connect(instance_button, &QPushButton::clicked, this, [instance_listener](bool) {
        java::awt::event::ActionEvent ev;
        instance_listener->actionPerformed(ev);
    });
    north_lay->addWidget(instance_button);
    button_lay->addWidget(north_button_panel);
    auto* south_button_panel = new QWidget();
    auto* south_btn_lay = new QHBoxLayout(south_button_panel);
    auto* invert_button = new QPushButton(resources.getString(QStringLiteral("invert")));
    invert_button->setToolTip(resources.getString(QStringLiteral("invert_tooltip")));
    auto* invert_listener = new WindowObjectList_InvertListener(this);
    QObject::connect(invert_button, &QPushButton::clicked, this, [invert_listener](bool) {
        java::awt::event::ActionEvent ev;
        invert_listener->actionPerformed(ev);
    });
    south_btn_lay->addWidget(invert_button);
    auto* recalculate_button = new QPushButton(resources.getString(QStringLiteral("recalculate")));
    recalculate_button->setToolTip(resources.getString(QStringLiteral("recalculate_tooltip")));
    auto* recalculate_listener = new WindowObjectList_RecalculateListener(this);
    QObject::connect(recalculate_button, &QPushButton::clicked, this, [recalculate_listener](bool) {
        java::awt::event::ActionEvent ev;
        recalculate_listener->actionPerformed(ev);
    });
    south_btn_lay->addWidget(recalculate_button);
    button_lay->addWidget(south_button_panel);
    south_lay->addWidget(button_panel);
    main_lay->addWidget(south_panel);
    addWindowListener([this](java::awt::event::WindowEvent) { dispose(); });
}

WindowObjectList::WindowObjectList()
{
    list_scroll_pane = nullptr;
    list = nullptr;
    subwindows = new java::util::LinkedList<gui::WindowObjectInfo*>();
}

void WindowObjectList::setVisible(bool p_value)
{
    if (p_value)
        recalculate();
    QWidget::setVisible(p_value);
}

void WindowObjectList::recalculate()
{
    if (!java::awt::fr_gui_thread()) {
        java::awt::fr_gui_sync(this, [this]() { recalculate(); });
        return;
    }
    if (board_frame != nullptr && board_frame->routing_blocks_gui())
        return;
    auto* main_lay = qobject_cast<QVBoxLayout*>(main_panel->layout());
    if (list_scroll_pane) {
        main_lay->removeWidget(list_scroll_pane);
        list_scroll_pane->hide();
    }
    main_lay->removeWidget(list_empty_message);
    list_empty_message->hide();
    if (!list) {
        list = new FrList();
        QObject::connect(list, &QListWidget::itemDoubleClicked, this, [this](QListWidgetItem*) {
            if (board_frame != nullptr && board_frame->routing_blocks_gui())
                return;
            select_instances();
        });
        list_scroll_pane = new QScrollArea();
        list_scroll_pane->setWidget(list);
        list_scroll_pane->setWidgetResizable(true);
    }
    list->clear();
    fill_list();
    if (list->count() > 0) {
        list_scroll_pane->show();
        main_lay->insertWidget(0, list_scroll_pane);
    } else {
        list_empty_message->show();
        main_lay->insertWidget(0, list_empty_message);
    }
    pack();
}

void WindowObjectList::dispose()
{
    for (auto* fr_fe_curr_subwindow : java::iterate(subwindows)) {
        gui::WindowObjectInfo* curr_subwindow = java::narrow<gui::WindowObjectInfo*>(fr_fe_curr_subwindow);
        if (curr_subwindow)
            curr_subwindow->dispose();
    }
    gui::BoardSavableSubWindow::dispose();
}

void WindowObjectList::add_to_list(java::lang::Object* p_object)
{
    if (list)
        list->addElement(p_object);
}

void WindowObjectList::save(java::io::ObjectOutputStream* p_object_stream)
{
    java::Array<int32_t> selected_indices;
    if (list)
        selected_indices = list->getSelectedIndices();
    else
        selected_indices = java::Array<int32_t>(0);
    try {
        p_object_stream->writeObject(selected_indices);
    } catch (java::io::IOException*) {
        java::lang::System::out.println(QStringLiteral("WindowObjectList.save: save failed"));
    }
    gui::BoardSavableSubWindow::save(p_object_stream);
}

bool WindowObjectList::read(java::io::ObjectInputStream* p_object_stream)
{
    java::Array<int32_t> saved_selected_indices = nullptr;
    try {
        saved_selected_indices = java::array_cast<int32_t>(p_object_stream->readObject());
    } catch (java::lang::Exception*) {
        java::lang::System::out.println(QStringLiteral("WindowObjectListWithFilter.read: read failed"));
        return false;
    }
    bool result = gui::BoardSavableSubWindow::read(p_object_stream);
    if (list && saved_selected_indices.length > 0)
        list->setSelectedIndices(saved_selected_indices);
    return result;
}

WindowObjectList_ShowListener::WindowObjectList_ShowListener(gui::WindowObjectList* p_this$0) : this$0(p_this$0) {}

void WindowObjectList_ShowListener::actionPerformed(java::awt::event::ActionEvent)
{
    if (this$0->board_frame != nullptr && this$0->board_frame->routing_blocks_gui())
        return;
    if (!this$0->list)
        return;
    java::util::LinkedList<java::lang::Object*>* selected_objects = this$0->list->getSelectedValuesList();
    if (selected_objects->size() <= 0)
        return;
    java::util::Collection<board::ObjectInfoPanel_Printable*>* object_list = new java::util::LinkedList<board::ObjectInfoPanel_Printable*>();
    for (int32_t i = 0; i < selected_objects->size(); ++i)
        object_list->add(java::narrow<board::ObjectInfoPanel_Printable*>(selected_objects->get(i)));
    board::CoordinateTransform* coordinate_transform = this$0->board_frame->board_panel->board_handling->coordinate_transform;
    gui::WindowObjectInfo* new_window = gui::WindowObjectInfo::display(this$0->resources.getString(QStringLiteral("window_title")), object_list, this$0->board_frame, coordinate_transform);
    QPoint loc = this$0->getLocation();
    new_window->setLocation(loc.x() + WINDOW_OFFSET, loc.y() + WINDOW_OFFSET);
    this$0->subwindows->add(new_window);
}

WindowObjectList_SelectListener::WindowObjectList_SelectListener(gui::WindowObjectList* p_this$0) : this$0(p_this$0) {}

void WindowObjectList_SelectListener::actionPerformed(java::awt::event::ActionEvent)
{
    if (this$0->board_frame != nullptr && this$0->board_frame->routing_blocks_gui())
        return;
    this$0->select_instances();
}

WindowObjectList_InvertListener::WindowObjectList_InvertListener(gui::WindowObjectList* p_this$0) : this$0(p_this$0) {}

void WindowObjectList_InvertListener::actionPerformed(java::awt::event::ActionEvent)
{
    if (!this$0->list)
        return;
    java::Array<int32_t> new_selected_indices(this$0->list->count() - this$0->list->getSelectedIndices().length);
    int32_t curr_index = 0;
    for (int32_t i = 0; i < this$0->list->count(); ++i) {
        if (!this$0->list->isSelectedIndex(i))
            new_selected_indices[curr_index++] = i;
    }
    this$0->list->setSelectedIndices(new_selected_indices);
}

WindowObjectList_RecalculateListener::WindowObjectList_RecalculateListener(gui::WindowObjectList* p_this$0) : this$0(p_this$0) {}

void WindowObjectList_RecalculateListener::actionPerformed(java::awt::event::ActionEvent)
{
    this$0->recalculate();
}

}
