#include "gui/MainApplication.h"
#include "gui/fr_package.h"
#include "board/AngleRestriction.h"
#include "board/TestLevel.h"
#include "board/TestLevel.h"

namespace {
void apply_cli_snap_angle(gui::BoardFrame* frame, board::AngleRestriction* restriction)
{
    if (frame == nullptr || restriction == nullptr || frame->board_panel == nullptr
        || frame->board_panel->board_handling == nullptr)
        return;
    frame->board_panel->board_handling->set_current_snap_angle(restriction);
    frame->refresh_windows();
}
}

namespace gui {
QString MainApplication::VERSION_NUMBER_STRING = QStringLiteral("2.0.2");

MainApplication::MainApplication() {

}

void MainApplication::main(java::Array<QString> p_args) {
    bool designFileAsParameter = java::fr_num(false);
    bool debugOption = java::fr_num(false);
    bool whiteBackground = java::fr_num(false);
    bool autoSaveSpectraSessionFileOnExit = java::fr_num(false);
    board::AngleRestriction* cli_snap_angle = nullptr;
    QString designFileName = nullptr;
    QString designDirName = nullptr;
    java::util::Locale currentLocale = java::util::Locale::getDefault();
    for (int32_t i = 0; (java::fr_cmp(i, p_args.length) < 0); ++i) {
        if (p_args[i].startsWith(QString::fromUtf8("\x2d\x64\x65", 3))) {
            if (((java::fr_cmp(p_args.length, (i + 1)) > 0) && !p_args[(i + 1)].startsWith(QString::fromUtf8("\x2d", 1)))) {
                (java::fr_assign(designFileAsParameter, true));
                (java::fr_assign(designFileName, p_args[(i + 1)]));
            }
        } else         if (p_args[i].startsWith(QString::fromUtf8("\x2d\x64\x69", 3))) {
            if (((java::fr_cmp(p_args.length, (i + 1)) > 0) && !p_args[(i + 1)].startsWith(QString::fromUtf8("\x2d", 1)))) {
                (java::fr_assign(designDirName, p_args[(i + 1)]));
            }
        } else         if (p_args[i].startsWith(QString::fromUtf8("\x2d\x6c", 2))) {
            if (((java::fr_cmp(p_args.length, (i + 1)) > 0) && p_args[(i + 1)].startsWith(QString::fromUtf8("\x64", 1)))) {
                (java::fr_assign(currentLocale, java::util::Locale::GERMAN));
            }
        } else         if (p_args[i].startsWith(QString::fromUtf8("\x2d\x73", 2))) {
            (java::fr_assign(autoSaveSpectraSessionFileOnExit, true));
        } else         if (p_args[i].startsWith(QString::fromUtf8("\x2d\x74", 2))) {
            (java::fr_assign(debugOption, true));
        } else         if (p_args[i].startsWith(QString::fromUtf8("\x2d\x64\x65\x62\x75\x67", 6))) {
            (java::fr_assign(debugOption, true));
        } else         if (p_args[i].startsWith(QString::fromUtf8("\x2d\x77\x68\x69\x74\x65", 6))) {
            (java::fr_assign(whiteBackground, true));
        } else         if (p_args[i] == QStringLiteral("--angle")) {
            if ((java::fr_cmp(p_args.length, (i + 1)) > 0)) {
                QString angle = p_args[(i + 1)];
                if (angle == QLatin1String("90"))
                    cli_snap_angle = board::AngleRestriction::NINETY_DEGREE;
                else if (angle == QLatin1String("45"))
                    cli_snap_angle = board::AngleRestriction::FORTYFIVE_DEGREE;
                else if (angle == QLatin1String("any"))
                    cli_snap_angle = board::AngleRestriction::NONE;
                else
                    java::lang::System::err.println(QStringLiteral("--angle expects 90, 45, or any"));
                ++i;
            }
        } else         if ((p_args[i].startsWith(QString::fromUtf8("\x2d\x68", 2)) || p_args[i].startsWith(QString::fromUtf8("\x2d\x2d\x68\x65\x6c\x70", 6)))) {
            java::lang::System::out.println((QString::fromUtf8("\x46\x72\x65\x65\x52\x6f\x75\x74\x69\x6e\x67\x20\x76\x65\x72\x73\x69\x6f\x6e\x20", 20) + MainApplication::VERSION_NUMBER_STRING));
            java::lang::System::out.println(QString::fromUtf8("\x63\x6f\x6d\x6d\x61\x6e\x64\x20\x6c\x69\x6e\x65\x20\x6f\x70\x74\x69\x6f\x6e\x73\x20\x61\x72\x65\x3a", 25));
            java::lang::System::out.println(QString::fromUtf8("\x2d\x64\x65\x20\x20\x70\x72\x6f\x76\x69\x64\x65\x20\x64\x65\x73\x69\x67\x6e\x20\x66\x69\x6c\x65", 24));
            java::lang::System::out.println(QString::fromUtf8("\x2d\x64\x69\x20\x20\x64\x65\x73\x69\x67\x6e\x20\x66\x6f\x6c\x64\x65\x72\x20\x75\x73\x65\x64\x20\x69\x6e\x20\x66\x69\x6c\x65\x20\x64\x69\x61\x6c\x6f\x67", 38));
            java::lang::System::out.println(QString::fromUtf8("\x2d\x6c\x20\x20\x20\x70\x72\x6f\x76\x69\x64\x65\x20\x6c\x6f\x63\x61\x6c\x65", 19));
            java::lang::System::out.println(QString::fromUtf8("\x2d\x73\x20\x20\x20\x73\x70\x65\x63\x74\x72\x61\x20\x73\x65\x73\x73\x69\x6f\x6e\x20\x66\x69\x6c\x65\x20\x69\x73\x20\x61\x75\x74\x6f\x6d\x61\x74\x69\x63\x20\x73\x61\x76\x65\x64\x20\x6f\x6e\x20\x65\x78\x69\x74", 52));
            java::lang::System::out.println(QString::fromUtf8("\x2d\x74\x20\x20\x20\x64\x65\x62\x75\x67\x20\x6f\x70\x74\x69\x6f\x6e", 17));
            java::lang::System::out.println(QString::fromUtf8("\x2d\x77\x68\x69\x74\x65\x20\x20\x20\x77\x68\x69\x74\x65\x20\x62\x61\x63\x6b\x67\x72\x6f\x75\x6e\x64", 25));
            java::lang::System::out.println(QString::fromUtf8("\x2d\x68\x20\x20\x20\x74\x68\x69\x73\x20\x68\x65\x6c\x70", 14));
            java::lang::System::out.println(QStringLiteral("--angle 90|45|any   snap angle after the design is loaded"));
            return;
        }
    }
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x67\x75\x69\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x4d\x61\x69\x6e\x41\x70\x70\x6c\x69\x63\x61\x74\x69\x6f\x6e", 29), currentLocale);
    if (designFileAsParameter) {
        gui::DesignFile* designFile = java::narrow<gui::DesignFile*>(gui::DesignFile::get_instance(designFileName));
        if (java::fr_eq(designFile, nullptr)) {
            java::lang::System::out.print((resources.getString(QString::fromUtf8("\x6d\x65\x73\x73\x61\x67\x65\x5f\x36", 9)) + QString::fromUtf8("\x20", 1)));
            java::lang::System::out.print(designFileName);
            java::lang::System::out.println((QString::fromUtf8("\x20", 1) + resources.getString(QString::fromUtf8("\x6d\x65\x73\x73\x61\x67\x65\x5f\x37", 9))));
            return;
        }
        QString message = ((resources.getString(QString::fromUtf8("\x6c\x6f\x61\x64\x69\x6e\x67\x5f\x64\x65\x73\x69\x67\x6e", 14)) + QString::fromUtf8("\x20", 1)) + designFileName);
        gui::WindowMessage* welcomeWindow = java::narrow<gui::WindowMessage*>(gui::WindowMessage::show(message));
        gui::BoardFrame* newFrame = java::narrow<gui::BoardFrame*>(MainApplication::createBoardFrame(java::narrow<gui::DesignFile*>(designFile), java::fr_num(autoSaveSpectraSessionFileOnExit), java::fr_num(debugOption), java::fr_deref(currentLocale), java::fr_num(whiteBackground)));
        welcomeWindow->dispose();
        if (java::fr_eq(newFrame, nullptr)) {
            java::lang::System::out.print((resources.getString(QString::fromUtf8("\x6d\x65\x73\x73\x61\x67\x65\x5f\x36", 9)) + QString::fromUtf8("\x20", 1)));
            java::lang::System::out.print(designFileName);
            java::lang::System::out.println((QString::fromUtf8("\x20", 1) + resources.getString(QString::fromUtf8("\x6d\x65\x73\x73\x61\x67\x65\x5f\x37", 9))));
            java::lang::Runtime::getRuntime().exit(1);
        }
        apply_cli_snap_angle(newFrame, cli_snap_angle);
        newFrame->addWindowListener([] {
            java::lang::Runtime::getRuntime().exit(0);
        });
    } else {
        gui::DesignFile* designFile = java::narrow<gui::DesignFile*>(gui::DesignFile::open_dialog(designDirName));
        if (java::fr_eq(designFile, nullptr)) {
            QString message1 = (resources.getString(QString::fromUtf8("\x6d\x65\x73\x73\x61\x67\x65\x5f\x33", 9)) + QString::fromUtf8("\x20", 1));
            QMessageBox::critical(nullptr, QStringLiteral("error"), message1);
            java::lang::Runtime::getRuntime().exit(1);
        }
        QString message = ((resources.getString(QString::fromUtf8("\x6c\x6f\x61\x64\x69\x6e\x67\x5f\x64\x65\x73\x69\x67\x6e", 14)) + QString::fromUtf8("\x20", 1)) + designFile->get_name());
        gui::WindowMessage* welcomeWindow = java::narrow<gui::WindowMessage*>(gui::WindowMessage::show(message));
        welcomeWindow->setTitle(message);
        gui::BoardFrame* newFrame = java::narrow<gui::BoardFrame*>(MainApplication::createBoardFrame(java::narrow<gui::DesignFile*>(designFile), java::fr_num(autoSaveSpectraSessionFileOnExit), java::fr_num(debugOption), java::fr_deref(currentLocale), java::fr_num(whiteBackground)));
        welcomeWindow->dispose();
        if (java::fr_eq(newFrame, nullptr))         java::lang::Runtime::getRuntime().exit(1);
        apply_cli_snap_angle(newFrame, cli_snap_angle);
        newFrame->addWindowListener([] {
            java::lang::Runtime::getRuntime().exit(0);
        });
    }
}

gui::BoardFrame* MainApplication::createBoardFrame(gui::DesignFile* designFile, bool autoSaveSpectraSessionFileOnExit, bool debugOption, java::util::Locale currentLocale, bool whiteBackground) {
    java::util::ResourceBundle resources = java::util::ResourceBundle::getBundle(QString::fromUtf8("\x67\x75\x69\x2e\x72\x65\x73\x6f\x75\x72\x63\x65\x73\x2e\x4d\x61\x69\x6e\x41\x70\x70\x6c\x69\x63\x61\x74\x69\x6f\x6e", 29), currentLocale);
    java::io::InputStream* inputStream = java::narrow<java::io::InputStream*>(designFile->get_input_stream());
    if (java::fr_eq(inputStream, nullptr))     return nullptr;
    board::TestLevel* testLevel = nullptr;
    if (debugOption)     (java::fr_assign(testLevel, board::TestLevel::CRITICAL_DEBUGGING_OUTPUT)); else     (java::fr_assign(testLevel, board::TestLevel::RELEASE_VERSION));
    gui::BoardFrame* newFrame = java::narrow<gui::BoardFrame*>(new gui::BoardFrame(designFile, autoSaveSpectraSessionFileOnExit, testLevel, currentLocale, whiteBackground));
    bool read_ok = java::fr_num(newFrame->read(java::narrow<java::io::InputStream*>(inputStream), java::fr_num(designFile->is_created_from_text_file()), static_cast<QLabel*>(nullptr)));
    if (!read_ok)     return nullptr;
    if (designFile->is_created_from_text_file()) {
        QString file_name = designFile->get_name();
        java::Array<QString> name_parts = java::lang::str_split(file_name, QString::fromUtf8("\x5c\x2e", 2));
        QString confirm_import_rules_message = resources.getString(QString::fromUtf8("\x63\x6f\x6e\x66\x69\x72\x6d\x5f\x69\x6d\x70\x6f\x72\x74\x5f\x72\x75\x6c\x65\x73", 20));
        gui::DesignFile::read_rules_file(name_parts[0], designFile->get_parent(), java::narrow<interactive::BoardHandling*>(newFrame->board_panel->board_handling), confirm_import_rules_message);
        newFrame->refresh_windows();
    }
    return java::narrow<gui::BoardFrame*>(newFrame);
}
}
