#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

#include "gui/BoardSavableSubWindow.h"
namespace gui {
class WindowAbout : public gui::BoardSavableSubWindow {
public:
    static constexpr int64_t serialVersionUID = 7524472765628777213LL;
    WindowAbout(java::util::Locale p_locale);
    WindowAbout() = default;
    virtual ~WindowAbout() = default;
};
}
