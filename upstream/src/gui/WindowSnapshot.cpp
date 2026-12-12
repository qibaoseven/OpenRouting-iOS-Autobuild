#include "gui/WindowSnapshot.h"
#include "gui/fr_package.h"
#include "boardgraphics/OtherColorTableModel.h"
#include "boardgraphics/CoordinateTransform.h"
#include "boardgraphics/ItemColorTableModel.h"
#include "interactive/BoardHandling.h"
#include "interactive/SnapShot.h"

namespace gui {
WindowSnapshot::WindowSnapshot(gui::BoardFrame* p_board_frame) {
    this->list_model = new javax::swing::DefaultListModel();
    this->snapshot_count = 0;
    (java::fr_assign(this->board_frame, p_board_frame));
    (java::fr_assign(this->settings_window, new gui::WindowSnapshotSettings(p_board_frame)));
    (java::fr_assign(this->resources, java::util::ResourceBundle::getBundle(QString::fromUtf8("\x67\x75\x69\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x57\x69\x6e\x64\x6f\x77\x53\x6e\x61\x70\x73\x68\x6f\x74", 28), p_board_frame->get_locale())));
    this->setTitle(resources.getString(QString::fromUtf8("\x74\x69\x74\x6c\x65", 5)));
    this->setDefaultCloseOperation(DISPOSE_ON_CLOSE);
    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(10, 8, 10, 8);
    auto* goto_button = new QPushButton(resources.getString(QStringLiteral("goto_snapshot")));
    goto_button->setToolTip(resources.getString(QStringLiteral("goto_tooltip")));
    QObject::connect(goto_button, &QPushButton::clicked, this, [this](bool) {
        WindowSnapshot_GotoListener lis(this);
        java::awt::event::ActionEvent ev;
        lis.actionPerformed(ev);
    });
    lay->addWidget(goto_button);
    list = new FrList();
    list->setSelectionModeSingle();
    list->setModel(list_model);
    list->setMinimumHeight(100);
    QObject::connect(list, &QListWidget::itemDoubleClicked, this, [this](QListWidgetItem*) {
        goto_selected();
    });
    lay->addWidget(list);
    auto* add_row = new QWidget();
    auto* add_lay = new QHBoxLayout(add_row);
    add_lay->setContentsMargins(0, 0, 0, 0);
    auto* add_button = new QPushButton(resources.getString(QStringLiteral("create")));
    QObject::connect(add_button, &QPushButton::clicked, this, [this](bool) {
        WindowSnapshot_AddListener lis(this);
        java::awt::event::ActionEvent ev;
        lis.actionPerformed(ev);
    });
    add_lay->addWidget(add_button);
    name_field = new QLineEdit();
    name_field->setText(resources.getString(QStringLiteral("snapshot")) + QStringLiteral(" 1"));
    add_lay->addWidget(name_field);
    lay->addWidget(add_row);
    auto* delete_button = new QPushButton(resources.getString(QStringLiteral("remove")));
    QObject::connect(delete_button, &QPushButton::clicked, this, [this](bool) {
        WindowSnapshot_DeleteListener lis(this);
        java::awt::event::ActionEvent ev;
        lis.actionPerformed(ev);
    });
    lay->addWidget(delete_button);
    auto* delete_all_button = new QPushButton(resources.getString(QStringLiteral("remove_all")));
    QObject::connect(delete_all_button, &QPushButton::clicked, this, [this](bool) {
        WindowSnapshot_DeleteAllListener lis(this);
        java::awt::event::ActionEvent ev;
        lis.actionPerformed(ev);
    });
    lay->addWidget(delete_all_button);
    auto* settings_button = new QPushButton(resources.getString(QStringLiteral("settings")));
    settings_button->setToolTip(resources.getString(QStringLiteral("settings_tooltip")));
    QObject::connect(settings_button, &QPushButton::clicked, this, [this](bool) {
        WindowSnapshot_SettingsListener lis(this);
        java::awt::event::ActionEvent ev;
        lis.actionPerformed(ev);
    });
    lay->addWidget(settings_button);
    p_board_frame->set_context_sensitive_help(this, QString::fromUtf8("\x57\x69\x6e\x64\x6f\x77\x53\x6e\x61\x70\x73\x68\x6f\x74\x73", 15));
    this->pack();
}

WindowSnapshot::WindowSnapshot() {
    this->list_model = new javax::swing::DefaultListModel();
    this->snapshot_count = 0;
}

void WindowSnapshot::dispose() {
    settings_window->dispose();
    gui::BoardSavableSubWindow::dispose();
}

void WindowSnapshot::parent_iconified() {
    settings_window->parent_iconified();
    gui::BoardSavableSubWindow::parent_iconified();
}

void WindowSnapshot::parent_deiconified() {
    settings_window->parent_deiconified();
    gui::BoardSavableSubWindow::parent_deiconified();
}

bool WindowSnapshot::read(java::io::ObjectInputStream* p_object_stream) {
    try {
    gui::WindowSnapshot_SavedAttributes* saved_attributes = java::narrow<gui::WindowSnapshot_SavedAttributes*>(java::narrow<gui::WindowSnapshot_SavedAttributes*>(p_object_stream->readObject()));
    if (saved_attributes) {
        (java::fr_assign(this->snapshot_count, saved_attributes->snapshot_count));
        if (saved_attributes->list_model)
            (java::fr_assign(this->list_model, saved_attributes->list_model));
        this->list->setModel(this->list_model);
        QString next_default_name = (QString::fromUtf8("\x73\x6e\x61\x70\x73\x68\x6f\x74\x20", 9) + java::lang::Integer::toString((this->snapshot_count + 1)));
        this->name_field->setText(next_default_name);
        this->setLocation(saved_attributes->location);
        this->setVisible(saved_attributes->is_visible);
    }
    this->settings_window->read(java::narrow<java::io::ObjectInputStream*>(p_object_stream));
    return java::fr_num(saved_attributes != nullptr);
    } catch (java::lang::Exception* e) {
    java::lang::System::out.println(QString::fromUtf8("\x56\x69\x73\x69\x62\x69\x6c\x69\x74\x79\x46\x72\x61\x6d\x65\x2e\x72\x65\x61\x64\x5f\x61\x74\x74\x72\x69\x75\x74\x65\x73\x3a\x20\x72\x65\x61\x64\x20\x66\x61\x69\x6c\x65\x64", 43));
    return java::fr_num(false);
    }
}

void WindowSnapshot::save(java::io::ObjectOutputStream* p_object_stream) {
    gui::WindowSnapshot_SavedAttributes* saved_attributes = java::narrow<gui::WindowSnapshot_SavedAttributes*>(new gui::WindowSnapshot_SavedAttributes(this->list_model, this->snapshot_count, this->getLocation(), this->isVisible()));
    try {
    p_object_stream->writeObject(saved_attributes);
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x56\x69\x73\x69\x62\x69\x6c\x69\x74\x79\x46\x72\x61\x6d\x65\x2e\x73\x61\x76\x65\x5f\x61\x74\x74\x72\x69\x75\x74\x65\x73\x3a\x20\x73\x61\x76\x65\x20\x66\x61\x69\x6c\x65\x64", 43));
    }
    this->settings_window->save(java::narrow<java::io::ObjectOutputStream*>(p_object_stream));
}

void WindowSnapshot::goto_selected() {
    if (board_frame != nullptr && board_frame->routing_blocks_gui())
        return;
    int32_t index = java::fr_num(list->getSelectedIndex());
    if (((java::fr_cmp(index, 0) >= 0) && (java::fr_cmp(list_model->getSize(), index) > 0))) {
        interactive::BoardHandling* board_handling = java::narrow<interactive::BoardHandling*>(this->board_frame->board_panel->board_handling);
        interactive::SnapShot* curr_snapshot = java::narrow<interactive::SnapShot*>(java::narrow<interactive::SnapShot*>(list_model->elementAt(index)));
        curr_snapshot->go_to(java::narrow<interactive::BoardHandling*>(board_handling));
        if (curr_snapshot->settings->get_snapshot_attributes()->object_colors) {
            (java::fr_assign(board_handling->graphics_context->item_color_table, new boardgraphics::ItemColorTableModel(curr_snapshot->graphics_context->item_color_table)));
            (java::fr_assign(board_handling->graphics_context->other_color_table, new boardgraphics::OtherColorTableModel(curr_snapshot->graphics_context->other_color_table)));
            this->board_frame->color_manager->set_table_models(java::narrow<boardgraphics::GraphicsContext*>(board_handling->graphics_context));
        }
        if (curr_snapshot->settings->get_snapshot_attributes()->display_region) {
            java::awt::Point viewport_position = curr_snapshot->copy_viewport_position();
            if ((!java::fr_eq(viewport_position, nullptr))) {
                (java::fr_assign(board_handling->graphics_context->coordinate_transform, new boardgraphics::CoordinateTransform(curr_snapshot->graphics_context->coordinate_transform)));
                java::awt::Dimension panel_size = board_handling->graphics_context->get_panel_size();
                this->board_frame->board_panel->setSize(panel_size);
                this->board_frame->board_panel->setPreferredSize(panel_size);
                this->board_frame->board_panel->set_viewport_position(java::fr_deref(viewport_position));
            }
        }
        board_frame->refresh_windows();
        board_frame->highlight_selected_button();
        board_frame->setVisible(true);
        board_frame->repaint();
    }
}

void WindowSnapshot::refresh() {
    this->settings_window->refresh();
}

void WindowSnapshot::select_previous_item() {
    if (!this->isVisible()) {
        return;
    }
    int32_t selected_index = java::fr_num(this->list->getSelectedIndex());
    if ((java::fr_cmp(selected_index, 0) <= 0)) {
        return;
    }
    this->list->setSelectedIndex((selected_index - 1));
}

void WindowSnapshot::select_next_item() {
    if (!this->isVisible()) {
        return;
    }
    int32_t selected_index = java::fr_num(this->list->getSelectedIndex());
    if (((java::fr_cmp(selected_index, 0) < 0) || (java::fr_cmp(selected_index, (this->list_model->getSize() - 1)) >= 0))) {
        return;
    }
    this->list->setSelectedIndex((selected_index + 1));
}

WindowSnapshot_AddListener::WindowSnapshot_AddListener(gui::WindowSnapshot* p_this$0) : this$0(p_this$0) {
}

void WindowSnapshot_AddListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    if (this$0->board_frame != nullptr && this$0->board_frame->routing_blocks_gui())
        return;
    interactive::SnapShot* new_snapshot = java::narrow<interactive::SnapShot*>(interactive::SnapShot::get_instance(this$0->name_field->text(), this$0->board_frame->board_panel->board_handling));
    if ((!java::fr_eq(new_snapshot, nullptr))) {
        ++this$0->snapshot_count;
        this$0->list_model->addElement(new_snapshot);
        QString next_default_name = ((this$0->resources.getString(QString::fromUtf8("\x73\x6e\x61\x70\x73\x68\x6f\x74", 8)) + QString::fromUtf8("\x20", 1)) + java::lang::Integer::toString((this$0->snapshot_count + 1)));
        this$0->name_field->setText(next_default_name);
    }
}

WindowSnapshot_DeleteListener::WindowSnapshot_DeleteListener(gui::WindowSnapshot* p_this$0) : this$0(p_this$0) {
}

void WindowSnapshot_DeleteListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    java::lang::Object* selected_snapshot = java::narrow<java::lang::Object*>(this$0->list->getSelectedValue());
    if ((!java::fr_eq(selected_snapshot, nullptr))) {
        this$0->list_model->removeElement(selected_snapshot);
    }
}

WindowSnapshot_DeleteAllListener::WindowSnapshot_DeleteAllListener(gui::WindowSnapshot* p_this$0) : this$0(p_this$0) {
}

void WindowSnapshot_DeleteAllListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    this$0->list_model->removeAllElements();
}

WindowSnapshot_GotoListener::WindowSnapshot_GotoListener(gui::WindowSnapshot* p_this$0) : this$0(p_this$0) {
}

void WindowSnapshot_GotoListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    this$0->goto_selected();
}

WindowSnapshot_SettingsListener::WindowSnapshot_SettingsListener(gui::WindowSnapshot* p_this$0) : this$0(p_this$0) {
    this->first_time = true;
}

void WindowSnapshot_SettingsListener::actionPerformed(java::awt::event::ActionEvent p_evt) {
    if (this->first_time) {
        java::awt::Point location = this$0->getLocation();
        this$0->settings_window->setLocation((static_cast<int32_t>(location.getX()) + 200), static_cast<int32_t>(location.getY()));
        (java::fr_assign(this->first_time, false));
    }
    this$0->settings_window->setVisible(true);
}

WindowSnapshot_SavedAttributes::WindowSnapshot_SavedAttributes(javax::swing::DefaultListModel* p_list_model, int32_t p_snapshot_count, java::awt::Point p_location, bool p_is_visible) {
    (java::fr_assign(this->list_model, p_list_model));
    (java::fr_assign(this->snapshot_count, p_snapshot_count));
    (java::fr_assign(this->location, p_location));
    (java::fr_assign(this->is_visible, p_is_visible));
}
}
