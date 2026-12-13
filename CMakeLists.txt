cmake_minimum_required(VERSION 3.21)

project(CTDL
    VERSION 0.1.0
    DESCRIPTION "UTH 124002 - Cau truc du lieu va giai thuat"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(USE_CONSOLE "Build App as console instead of Qt 6 GUI" OFF)
option(BUILD_TESTS "Build Tests target" ON)

add_library(project_warnings INTERFACE)
if (MSVC)
    target_compile_options(project_warnings INTERFACE /W4 /utf-8 /permissive-)
else()
    target_compile_options(project_warnings INTERFACE -Wall -Wextra -Wpedantic)
endif()

# ==============================================================================
# Core (Pure C++17 - Khong phu thuoc GUI, khong dung STL container bi cam)
# ==============================================================================
add_library(Core STATIC
    src/core/Core.cpp
    src/core/PhoneDirectory.cpp
)
target_include_directories(Core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_compile_features(Core PUBLIC cxx_std_17)
target_link_libraries(Core PRIVATE project_warnings)

# ==============================================================================
# App (Mac dinh Qt 6 GUI; co the chuyen sang Console bang -DUSE_CONSOLE=ON)
# ==============================================================================
if (NOT USE_CONSOLE)
    find_package(Qt6 COMPONENTS Widgets QUIET)
endif()

if (NOT USE_CONSOLE AND Qt6_FOUND)
    message(STATUS "Qt6 found (${Qt6_VERSION}): building App (Qt 6 GUI)")
    add_executable(App
        src/app/main.cpp
        src/app/MainWindow.cpp
        src/app/MainWindow.hpp
    )
    set_target_properties(App PROPERTIES
        AUTOMOC ON
        AUTOUIC ON
        AUTORCC ON
        WIN32_EXECUTABLE $<CONFIG:Release>
    )
    target_link_libraries(App
        PRIVATE
            Core
            Qt6::Widgets
            project_warnings
    )
    if (MSVC)
        get_target_property(_qt_qmake_exe Qt6::qmake IMPORTED_LOCATION)
        if (_qt_qmake_exe)
            get_filename_component(_qt_bin_dir "${_qt_qmake_exe}" DIRECTORY)
            set_target_properties(App PROPERTIES
                VS_DEBUGGER_ENVIRONMENT "PATH=${_qt_bin_dir};%PATH%"
            )
        endif()
    endif()
else()
    if (NOT USE_CONSOLE)
        message(STATUS "Qt6 Widgets not found: falling back to Console App")
    else()
        message(STATUS "USE_CONSOLE=ON: building Console App")
    endif()
    add_executable(App
        src/app/console_main.cpp
    )
    target_link_libraries(App PRIVATE Core project_warnings)
    if (MINGW)
        target_link_options(App PRIVATE -static)
    endif()
endif()

# ==============================================================================
# Tests
# ==============================================================================
if (BUILD_TESTS)
    enable_testing()
    add_executable(Tests
        tests/test_main.cpp
    )
    target_link_libraries(Tests PRIVATE Core project_warnings)
    if (MINGW)
        target_link_options(Tests PRIVATE -static)
    endif()
    add_test(NAME CoreSmokeTest COMMAND Tests)
endif()

if (MSVC)
    set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT App)
    set_property(TARGET App PROPERTY VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
endif()
