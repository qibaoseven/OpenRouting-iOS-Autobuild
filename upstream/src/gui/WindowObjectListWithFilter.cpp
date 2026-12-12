#include "gui/WindowObjectListWithFilter.h"
#include "gui/fr_package.h"

namespace gui {
WindowObjectListWithFilter::WindowObjectListWithFilter(gui::BoardFrame* p_board_frame) : gui::WindowObjectList(p_board_frame)
{
    auto resources = bundle("gui.resources.WindowObjectList", p_board_frame->get_locale());
    auto* input_panel = new QWidget();
    auto* input_lay = new QHBoxLayout(input_panel);
    input_lay->addWidget(new QLabel(resources.getString(QStringLiteral("filter"))));
    filter_string = new QLineEdit();
    filter_string->setMinimumWidth(80);
    input_lay->addWidget(filter_string);
    qobject_cast<QVBoxLayout*>(south_panel->layout())->addWidget(input_panel);
}

void WindowObjectListWithFilter::add_to_list(java::lang::Object* p_object)
{
    QString curr_filter_string = filter_string->text().trimmed();
    bool object_matches = curr_filter_string.isEmpty() || (p_object && p_object->toString().contains(curr_filter_string));
    if (object_matches)
        gui::WindowObjectList::add_to_list(p_object);
}

gui::WindowObjectListWithFilter_SnapshotInfo* WindowObjectListWithFilter::get_snapshot_info()
{
    java::Array<int32_t> selected_indices;
    if (list)
        selected_indices = list->getSelectedIndices();
    else
        selected_indices = java::Array<int32_t>(0);
    return new WindowObjectListWithFilter_SnapshotInfo(filter_string->text(), selected_indices);
}

void WindowObjectListWithFilter::set_snapshot_info(gui::WindowObjectListWithFilter_SnapshotInfo* p_snapshot_info)
{
    if (p_snapshot_info->filter != filter_string->text()) {
        filter_string->setText(p_snapshot_info->filter);
        recalculate();
    }
    if (list && p_snapshot_info->selected_indices.length > 0)
        list->setSelectedIndices(p_snapshot_info->selected_indices);
}

void WindowObjectListWithFilter::save(java::io::ObjectOutputStream* p_object_stream)
{
    try {
        p_object_stream->writeObject(filter_string->text());
    } catch (java::io::IOException*) {
        java::lang::System::out.println(QStringLiteral("WindowObjectListWithFilter.save: save failed"));
    }
    gui::WindowObjectList::save(p_object_stream);
}

bool WindowObjectListWithFilter::read(java::io::ObjectInputStream* p_object_stream)
{
    try {
        QString curr_string = java::as_string(p_object_stream->readObject());
        filter_string->setText(curr_string);
    } catch (java::lang::Exception*) {
        java::lang::System::out.println(QStringLiteral("WindowObjectListWithFilter.read: read failed"));
    }
    return gui::WindowObjectList::read(p_object_stream);
}

WindowObjectListWithFilter_SnapshotInfo::WindowObjectListWithFilter_SnapshotInfo(QString p_filter, java::Array<int32_t> p_selected_indices)
{
    filter = p_filter;
    selected_indices = p_selected_indices;
}
}
