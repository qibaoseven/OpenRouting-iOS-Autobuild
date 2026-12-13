TEMPLATE = app
TARGET = freeRouting
DESTDIR = bin

QT += widgets
CONFIG += c++17 release warn_off exceptions
CONFIG -= app_bundle

CONFIG += object_parallel_to_source
unix:OBJECTS_DIR = o
unix:UI_DIR = o
unix:RCC_DIR = o
unix:MOC_DIR = o

# Only top-level dirs on -I. Leaf package dirs (geometry/planar, …) must not be
# on the include path: on case-insensitive macOS APFS, Limits.h shadows the
# system <limits.h> that libc++ pulls via <climits>, breaking Qt headers.
INCLUDEPATH += src src/jcompat

win32 {
    DEFINES += WINDOWS
    LIBS += -luser32
}
unix {
    DEFINES += LINUX
}
macx {
    DEFINES -= LINUX
    DEFINES += MACOSX
}

# iOS is a "macx" platform for qmake, so the macOS only settings below must be
# kept out of it. Qt for iOS ships QtWidgets, but the target has to be a bundle.
ios {
    CONFIG += app_bundle
    QMAKE_APPLE_DEVICE_ARCHS = arm64

    # CI emits one binary per device tier, so both knobs come from the
    # environment instead of being hard-coded here:
    #   FR_IOS_MIN_OS  oldest iOS the binary must install on
    #   FR_IOS_MCPU    -mcpu baseline, i.e. the oldest chip that tier targets
    #                  (later Apple cores are a superset of earlier ones, and
    #                  anything older is excluded by FR_IOS_MIN_OS anyway)
    FR_IOS_MIN_OS = $$(FR_IOS_MIN_OS)
    isEmpty(FR_IOS_MIN_OS): FR_IOS_MIN_OS = 14.0
    QMAKE_IOS_DEPLOYMENT_TARGET = $$FR_IOS_MIN_OS

    FR_IOS_MCPU = $$(FR_IOS_MCPU)
    !isEmpty(FR_IOS_MCPU) {
        QMAKE_CFLAGS += -mcpu=$$FR_IOS_MCPU
        QMAKE_CXXFLAGS += -mcpu=$$FR_IOS_MCPU
        QMAKE_OBJECTIVE_CFLAGS += -mcpu=$$FR_IOS_MCPU
        QMAKE_OBJECTIVE_CXXFLAGS += -mcpu=$$FR_IOS_MCPU
    }
    message("ios: min $$FR_IOS_MIN_OS, mcpu $$FR_IOS_MCPU")
    QMAKE_TARGET_BUNDLE_PREFIX = com.qibaoseven
    QMAKE_INFO_PLIST = ios/Info.plist
    DEFINES += FR_IOS
    SOURCES += src/ios/ios_main.cpp
    OBJECTIVE_SOURCES += src/ios/ios_picker.mm
    HEADERS += src/ios/ios_main.h
}

macx:!ios {
    QMAKE_APPLE_DEVICE_ARCHS = arm64
    QMAKE_MACOSX_DEPLOYMENT_TARGET = 12.3
}

SOURCES += src/main.cpp \
           src/jcompat/java_math.cpp \
           src/jcompat/java_util.cpp \
           src/jcompat/java_swing.cpp \
           src/jcompat/java_io.cpp \
           $$files(src/geometry/planar/*.cpp) \
           $$files(src/datastructures/*.cpp) \
           $$files(src/rules/*.cpp) \
           $$files(src/library/*.cpp) \
           $$files(src/board/*.cpp) \
           $$files(src/boardgraphics/*.cpp) \
           $$files(src/designformats/specctra/*.cpp) \
           $$files(src/autoroute/*.cpp) \
           $$files(src/autoroute2/*.cpp) \
           $$files(src/interactive/*.cpp) \
           $$files(src/tests/*.cpp) \
           $$files(src/gui/*.cpp) \
           $$files(src/mcp/*.cpp) \
           src/debug/debugMemoryLeak.cpp

DEFINES += FR_HAS_GUI_MAIN

HEADERS += src/jcompat/*.h \
           src/fr_fwd.h \
           src/fr_all.h

RESOURCES += resources.qrc
