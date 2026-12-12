#pragma once
#include "gui/qt_helpers.h"
#include "fr_fwd.h"
#include "gui/WindowObjectList.h"

namespace gui {
class WindowObjectListWithFilter : public gui::WindowObjectList {
public:
    WindowObjectListWithFilter(gui::BoardFrame* p_board_frame);
    virtual void add_to_list(java::lang::Object* p_object);
    virtual gui::WindowObjectListWithFilter_SnapshotInfo* get_snapshot_info();
    virtual void set_snapshot_info(gui::WindowObjectListWithFilter_SnapshotInfo* p_snapshot_info);
    virtual void save(java::io::ObjectOutputStream* p_object_stream);
    virtual bool read(java::io::ObjectInputStream* p_object_stream);
    QLineEdit* filter_string = nullptr;
    using gui::WindowObjectList::read;
    using gui::WindowObjectList::save;
    using gui::WindowObjectList::add_to_list;
    WindowObjectListWithFilter() = default;
    virtual ~WindowObjectListWithFilter() = default;
};
class WindowObjectListWithFilter_SnapshotInfo : public virtual java::lang::Object {
public:
    WindowObjectListWithFilter_SnapshotInfo(QString p_filter, java::Array<int32_t> p_selected_indices);
    QString filter{};
    java::Array<int32_t> selected_indices{};
    WindowObjectListWithFilter_SnapshotInfo() = default;
    virtual ~WindowObjectListWithFilter_SnapshotInfo() = default;
};
}
