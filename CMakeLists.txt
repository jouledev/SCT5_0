cmake_minimum_required(VERSION 3.16)
project(SCT5_0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 COMPONENTS Widgets REQUIRED)

# --- Cross-compiling for the Pi: use the build machine's own moc/uic/rcc ---
# Qt's CMake files in the Pi sysroot point moc, uic and rcc at the ARM
# binaries, which can't run on an x86_64 build machine. Point them at the
# host's native tools instead. Native (local) builds skip this entirely.
#
# The host tools must come from the SAME Qt major.minor version as the Qt in
# the sysroot, or the generated code won't compile against the Pi's headers.
# (Ubuntu 24.04 and Raspberry Pi OS Bookworm both ship Qt 6.4.)
if(CMAKE_CROSSCOMPILING)
    set(QT_HOST_LIBEXEC_DIR "/usr/lib/qt6/libexec" CACHE PATH
        "Directory containing the build machine's native moc, uic and rcc")

    foreach(_tool moc uic rcc)
        set(_tool_path "${QT_HOST_LIBEXEC_DIR}/${_tool}")
        if(NOT EXISTS "${_tool_path}")
            message(FATAL_ERROR
                "Host Qt tool not found: ${_tool_path}\n"
                "Install the host Qt tools (sudo apt install qt6-base-dev-tools), "
                "or point CMake at them with -DQT_HOST_LIBEXEC_DIR=<folder>.")
        endif()
        set_property(TARGET Qt6::${_tool} PROPERTY IMPORTED_LOCATION "${_tool_path}")
    endforeach()

    # Check the host tools' Qt version against the sysroot's Qt version.
    execute_process(
        COMMAND "${QT_HOST_LIBEXEC_DIR}/moc" --version
        OUTPUT_VARIABLE _moc_version_text
        ERROR_VARIABLE  _moc_version_text
        OUTPUT_STRIP_TRAILING_WHITESPACE)
    string(REGEX MATCH "[0-9]+\\.[0-9]+" _host_qt_minor "${_moc_version_text}")
    string(REGEX MATCH "^[0-9]+\\.[0-9]+" _target_qt_minor "${Qt6_VERSION}")
    message(STATUS "Cross-compiling: Pi Qt ${Qt6_VERSION}, host tools: ${_moc_version_text}")
    if(_host_qt_minor AND NOT _host_qt_minor VERSION_EQUAL _target_qt_minor)
        message(WARNING
            "Host Qt tools are ${_host_qt_minor} but the Pi sysroot has Qt ${Qt6_VERSION}. "
            "Generated moc/uic code may fail to compile or run. "
            "Use host and Pi OS releases that ship the same Qt version.")
    endif()
endif()
# ----------------------------------------------------------------------------

add_executable(SCT5_0
    src/main.cpp
    src/Core/utils.h
    src/Core/utils.cpp
    src/Core/laneColours.h
    src/Core/laneColours.cpp
    src/Core/laneTimer.h
    src/Core/laneTimer.cpp
    src/Forms/desktop.h
    src/Forms/desktop.cpp
    src/Forms/baseDialog.h
    src/Forms/baseDialog.cpp
    src/Forms/baseScreen.h
    src/Forms/baseScreen.cpp
    src/Forms/verticalLabel.h
    src/Forms/verticalLabel.cpp
    src/Forms/mainLanding/mainLanding.h
    src/Forms/mainLanding/mainLanding.cpp
    src/Forms/mainLanding/mainLanding.ui
    src/Forms/runningLaneStats/runningLaneStats.h
    src/Forms/runningLaneStats/runningLaneStats.cpp
    src/Forms/runningLaneStats/runningLaneStats.ui
    src/Forms/settingsDialog/settingsDialog.h
    src/Forms/settingsDialog/settingsDialog.cpp
    src/Forms/settingsDialog/settingsDialog.ui
    src/Forms/timingScreen/timingScreen.h
    src/Forms/timingScreen/timingScreen.cpp
    src/Forms/timingScreen/timingScreen.ui
    resources/resources.qrc
)

# Includes are written relative to src/, e.g. #include "Forms/baseDialog.h".
# This also lets code generated from Designer forms find your own widgets' headers.
target_include_directories(SCT5_0 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

target_link_libraries(SCT5_0 PRIVATE Qt6::Widgets)
