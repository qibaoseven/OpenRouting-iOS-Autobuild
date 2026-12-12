#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace gui {
class MainApplication : public virtual java::lang::Object {
public:
    static void main(java::Array<QString> p_args);
    static gui::BoardFrame* createBoardFrame(gui::DesignFile* designFile, bool autoSaveSpectraSessionFileOnExit, bool debugOption, java::util::Locale currentLocale, bool whiteBackground);
    MainApplication();
    static QString VERSION_NUMBER_STRING;
    virtual ~MainApplication() = default;
};
}
