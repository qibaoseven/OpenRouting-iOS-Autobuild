#include "interactive/InteractiveActionThread.h"
#include "interactive/fr_package.h"
#include "datastructures/Stoppable.h"
#include "rules/BoardRules.h"
#include "rules/ClearanceMatrix.h"
#include "rules/Nets.h"
#include "rules/Net.h"
#include "rules/NetClass.h"
#include "board/BoardObservers.h"
#include "board/ItemSelectionFilter.h"
#include "library/Padstack.h"
#include "rules/ViaInfos.h"
#include "rules/NetClasses.h"
#include "geometry/planar/IntPoint.h"
#include "geometry/planar/IntBox.h"
#include "geometry/planar/FloatPoint.h"
#include "board/Layer.h"
#include "board/BasicBoard.h"
#include "board/LayerStructure.h"
#include "board/Components.h"
#include "board/Communication.h"
#include "library/BoardLibrary.h"
#include "library/Padstacks.h"
#include "library/Packages.h"
#include "library/Package.h"
#include "library/LogicalParts.h"
#include "library/LogicalPart.h"
#include "board/RoutingBoard.h"
#include "board/FixedState.h"
#include "board/SearchTreeManager.h"
#include "board/ShapeSearchTree.h"
#include "board/ConductionArea.h"
#include "board/Item.h"
#include "geometry/planar/Polyline.h"
#include "geometry/planar/Direction.h"
#include "geometry/planar/IntPoint.h"
#include "rules/ViaInfo.h"
#include "rules/ViaRule.h"
#include "interactive/BoardHandling.h"
#include "interactive/Settings.h"
#include "interactive/AutorouteSettings.h"
#include "interactive/ScreenMessages.h"
#include "interactive/RatsNest.h"
#include "board/CoordinateTransform.h"
#include "boardgraphics/GraphicsContext.h"
#include "gui/BoardPanel.h"
#include "gui/BoardFrame.h"
#include "boardgraphics/CoordinateTransform.h"
#include "designformats/specctra/CoordinateTransform.h"
#include "datastructures/IndentFileWriter.h"
#include "datastructures/IdentifierType.h"

namespace interactive {
InteractiveActionThread::InteractiveActionThread(interactive::BoardHandling* p_board_handling) {
    this->stop_requested = false;
    (java::fr_assign(this->hdlg, p_board_handling));
}

InteractiveActionThread::InteractiveActionThread() {
    this->stop_requested = false;
}

interactive::InteractiveActionThread* InteractiveActionThread::get_autoroute_instance(interactive::BoardHandling* p_board_handling) {
    return java::narrow<interactive::InteractiveActionThread*>(new interactive::InteractiveActionThread_AutorouteThread(p_board_handling));
}

interactive::InteractiveActionThread* InteractiveActionThread::get_batch_autorouter_instance(interactive::BoardHandling* p_board_handling) {
    return java::narrow<interactive::InteractiveActionThread*>(new interactive::BatchAutorouterThread(p_board_handling));
}

interactive::InteractiveActionThread* InteractiveActionThread::get_fanout_instance(interactive::BoardHandling* p_board_handling) {
    return java::narrow<interactive::InteractiveActionThread*>(new interactive::InteractiveActionThread_FanoutThread(p_board_handling));
}

interactive::InteractiveActionThread* InteractiveActionThread::get_pull_tight_instance(interactive::BoardHandling* p_board_handling) {
    return java::narrow<interactive::InteractiveActionThread*>(new interactive::InteractiveActionThread_PullTightThread(p_board_handling));
}

interactive::InteractiveActionThread* InteractiveActionThread::get_read_logfile_instance(interactive::BoardHandling* p_board_handling, java::io::InputStream* p_input_stream) {
    return java::narrow<interactive::InteractiveActionThread*>(new interactive::InteractiveActionThread_ReadLogfileThread(p_board_handling, p_input_stream));
}

void InteractiveActionThread::run() {
    hdlg->routing_active.store(true, std::memory_order_release);
    if (hdlg->get_panel() != nullptr)
        hdlg->get_panel()->note_view_size();
    hdlg->begin_exclusive_board();
    try {
        this->thread_action();
    } catch (...) {
        hdlg->end_exclusive_board();
        hdlg->routing_active.store(false, std::memory_order_release);
        throw;
    }
    hdlg->end_exclusive_board();
    hdlg->routing_active.store(false, std::memory_order_release);
    hdlg->repaint();
}

void InteractiveActionThread::request_stop() {
    (java::fr_assign(this->stop_requested, true));
}

bool InteractiveActionThread::is_stop_requested() {
    return java::fr_num(this->stop_requested);
}

void InteractiveActionThread::draw(java::awt::Graphics* p_graphics) {

}

InteractiveActionThread_AutorouteThread::InteractiveActionThread_AutorouteThread(interactive::BoardHandling* p_board_handling) : interactive::InteractiveActionThread(p_board_handling) {

}

void InteractiveActionThread_AutorouteThread::thread_action() {
    if (!(java::narrow<interactive::SelectedItemState*>(hdlg->interactive_state) != nullptr)) {
        return;
    }
    interactive::InteractiveState* return_state = java::narrow<interactive::InteractiveState*>(java::narrow<interactive::SelectedItemState*>(hdlg->interactive_state)->autoroute(java::narrow<datastructures::Stoppable*>(this)));
    this->hdlg->set_interactive_state(java::narrow<interactive::InteractiveState*>(return_state));
}

InteractiveActionThread_FanoutThread::InteractiveActionThread_FanoutThread(interactive::BoardHandling* p_board_handling) : interactive::InteractiveActionThread(p_board_handling) {

}

void InteractiveActionThread_FanoutThread::thread_action() {
    if (!(java::narrow<interactive::SelectedItemState*>(hdlg->interactive_state) != nullptr)) {
        return;
    }
    interactive::InteractiveState* return_state = java::narrow<interactive::InteractiveState*>(java::narrow<interactive::SelectedItemState*>(hdlg->interactive_state)->fanout(java::narrow<datastructures::Stoppable*>(this)));
    this->hdlg->set_interactive_state(java::narrow<interactive::InteractiveState*>(return_state));
}

InteractiveActionThread_PullTightThread::InteractiveActionThread_PullTightThread(interactive::BoardHandling* p_board_handling) : interactive::InteractiveActionThread(p_board_handling) {

}

void InteractiveActionThread_PullTightThread::thread_action() {
    if (!(java::narrow<interactive::SelectedItemState*>(hdlg->interactive_state) != nullptr)) {
        return;
    }
    interactive::InteractiveState* return_state = java::narrow<interactive::InteractiveState*>(java::narrow<interactive::SelectedItemState*>(hdlg->interactive_state)->pull_tight(java::narrow<datastructures::Stoppable*>(this)));
    this->hdlg->set_interactive_state(java::narrow<interactive::InteractiveState*>(return_state));
}

InteractiveActionThread_ReadLogfileThread::InteractiveActionThread_ReadLogfileThread(interactive::BoardHandling* p_board_handling, java::io::InputStream* p_input_stream) : interactive::InteractiveActionThread(p_board_handling) {
    (java::fr_assign(this->input_stream, p_input_stream));
}

void InteractiveActionThread_ReadLogfileThread::thread_action() {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x69\x6e\x74\x65\x72\x61\x63\x74\x69\x76\x65\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x49\x6e\x74\x65\x72\x61\x63\x74\x69\x76\x65\x53\x74\x61\x74\x65", 38), this->hdlg->get_locale());
    bool saved_board_read_only = java::fr_num(this->hdlg->is_board_read_only());
    this->hdlg->set_board_read_only(java::fr_num(true));
    QString start_message = ((resources.getString(QString::fromUtf8("\x6c\x6f\x67\x66\x69\x6c\x65", 7)) + QString::fromUtf8("\x20", 1)) + resources.getString(QString::fromUtf8("\x73\x74\x6f\x70\x5f\x6d\x65\x73\x73\x61\x67\x65", 12)));
    this->hdlg->screen_messages->set_status_message(start_message);
    this->hdlg->screen_messages->set_write_protected(java::fr_num(true));
    bool done = java::fr_num(false);
    interactive::InteractiveState* previous_state = java::narrow<interactive::InteractiveState*>(hdlg->interactive_state);
    if (!this->hdlg->logfile->start_read(java::narrow<java::io::InputStream*>(this->input_stream))) {
        (java::fr_assign(done, true));
    }
    bool interrupted = java::fr_num(false);
    int32_t debug_counter = java::fr_num(0);
    this->hdlg->get_panel()->board_frame->refresh_windows();
    (java::fr_assign(hdlg->paint_immediately, true));
    while (!done) {
            if (this->is_stop_requested()) {
                (java::fr_assign(interrupted, true));
                (java::fr_assign(done, true));
            }
            ++debug_counter;
            interactive::LogfileScope* logfile_scope = java::narrow<interactive::LogfileScope*>(this->hdlg->logfile->start_read_scope());
            if (java::fr_eq(logfile_scope, nullptr)) {
                (java::fr_assign(done, true));
            }
            if (!done) {
                try {
                interactive::InteractiveState* new_state = java::narrow<interactive::InteractiveState*>(logfile_scope->read_scope(java::narrow<interactive::Logfile*>(hdlg->logfile), java::narrow<interactive::InteractiveState*>(hdlg->interactive_state), java::narrow<interactive::BoardHandling*>(interactive::InteractiveActionThread::hdlg)));
                if (java::fr_eq(new_state, nullptr)) {
                    java::lang::System::out.println(QString::fromUtf8("\x42\x6f\x61\x72\x64\x48\x61\x6e\x64\x6c\x69\x6e\x67\x3a\x72\x65\x61\x64\x5f\x6c\x6f\x67\x66\x69\x6c\x65\x3a\x20\x69\x6e\x63\x6f\x6e\x73\x69\x73\x74\x65\x6e\x74\x20\x6c\x6f\x67\x66\x69\x6c\x65\x20\x73\x63\x6f\x70\x65", 54));
                    (java::fr_assign(new_state, previous_state));
                }
                this->hdlg->repaint();
                this->hdlg->set_interactive_state(java::narrow<interactive::InteractiveState*>(new_state));
                } catch (java::lang::Exception* e) {
                (java::fr_assign(done, true));
                }
            }
        }
    (java::fr_assign(hdlg->paint_immediately, false));
    try {
    this->input_stream->close();
    } catch (java::io::IOException* e) {
    java::lang::System::out.println(QString::fromUtf8("\x52\x65\x61\x64\x4c\x6f\x67\x66\x69\x6c\x65\x54\x68\x72\x65\x61\x64\x3a\x20\x75\x6e\x61\x62\x6c\x65\x20\x74\x6f\x20\x63\x6c\x6f\x73\x65\x20\x69\x6e\x70\x75\x74\x20\x73\x74\x72\x65\x61\x6d", 47));
    }
    this->hdlg->get_panel()->board_frame->refresh_windows();
    this->hdlg->screen_messages->set_write_protected(java::fr_num(false));
    QString curr_message;
    if (interrupted) {
        (java::fr_assign(curr_message, resources.getString(QString::fromUtf8("\x69\x6e\x74\x65\x72\x72\x75\x70\x74\x65\x64", 11))));
    } else {
        (java::fr_assign(curr_message, resources.getString(QString::fromUtf8("\x63\x6f\x6d\x70\x6c\x65\x74\x65\x64", 9))));
    }
    QString end_message = ((resources.getString(QString::fromUtf8("\x6c\x6f\x67\x66\x69\x6c\x65", 7)) + QString::fromUtf8("\x20", 1)) + curr_message);
    this->hdlg->screen_messages->set_status_message(end_message);
    this->hdlg->set_board_read_only(java::fr_num(saved_board_read_only));
    this->hdlg->get_panel()->board_frame->repaint_all();
}
}
