#include "gui/BoardSavableSubWindow.h"

namespace gui {

bool BoardSavableSubWindow::read(java::io::ObjectInputStream* p_object_stream)
{
    try {
        auto* saved = java::narrow<BoardSavableSubWindow_SavedAttributes*>(p_object_stream->readObject());
        if (!saved)
            return false;
        setGeometry(saved->bounds);
        setVisible(saved->is_visible);
        return true;
    } catch (java::lang::Exception*) {
        return false;
    }
}

void BoardSavableSubWindow::save(java::io::ObjectOutputStream* p_object_stream)
{
    auto* saved = new BoardSavableSubWindow_SavedAttributes(geometry(), isVisible());
    try {
        p_object_stream->writeObject(saved);
    } catch (java::io::IOException*) {
    }
}

void BoardSavableSubWindow::refresh() {}

BoardSavableSubWindow_SavedAttributes::BoardSavableSubWindow_SavedAttributes(const QRect& p_bounds, bool p_is_visible)
{
    bounds = p_bounds;
    is_visible = p_is_visible;
}

}
