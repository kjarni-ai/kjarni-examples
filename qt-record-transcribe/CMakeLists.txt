cmake_minimum_required(VERSION 3.21)
project(kjarni_qt_speech LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)   # std::expected in kjarni.hpp
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Quick QuickControls2 Multimedia Concurrent)
qt_standard_project_setup(REQUIRES 6.5)

qt_add_executable(kjarni_qt_speech main.cpp)
qt_add_qml_module(kjarni_qt_speech
    URI KjarniSpeech
    QML_FILES Main.qml
    SOURCES speech.h speech.cpp)

target_include_directories(kjarni_qt_speech PRIVATE "${KJARNI_DIR}")
target_link_directories(kjarni_qt_speech PRIVATE "${KJARNI_DIR}")
target_link_libraries(kjarni_qt_speech PRIVATE
    Qt6::Quick Qt6::QuickControls2 Qt6::Multimedia Qt6::Concurrent kjarni_ffi)
set_target_properties(kjarni_qt_speech PROPERTIES BUILD_RPATH "${KJARNI_DIR}")
