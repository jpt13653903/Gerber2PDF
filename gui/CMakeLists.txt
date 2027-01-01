#-------------------------------------------------------------------------------
#
# SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
# SPDX-License-Identifier: GPL-3.0-or-later
#-------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.21)

project(gerber2pdf_gui VERSION 2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD          20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
#-------------------------------------------------------------------------------

find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets OPTIONAL_COMPONENTS PdfWidgets)
qt_standard_project_setup()
#-------------------------------------------------------------------------------

# The GUI reads job files with the same YAML parser as the CLI
set(TOOLBOX ${CMAKE_CURRENT_SOURCE_DIR}/../src/external/toolbox/toolbox)

if(NOT EXISTS ${TOOLBOX}/Yaml.cpp)
    message(FATAL_ERROR
        "The toolbox submodule is missing.  Run:\n"
        "  git submodule update --init --recursive")
endif()
#-------------------------------------------------------------------------------

qt_add_executable(gerber2pdf_gui WIN32 MACOSX_BUNDLE
    src/main.cpp
    src/Job.cpp
    src/ColourEdit.cpp
    src/Editors.cpp
    src/MainWindow.cpp

    ${TOOLBOX}/Yaml.cpp
    ${TOOLBOX}/Reader.cpp
    ${TOOLBOX}/Unicode.cpp
)

target_include_directories(gerber2pdf_gui PRIVATE ${TOOLBOX})

target_compile_definitions(gerber2pdf_gui PRIVATE
    GUI_VERSION="${PROJECT_VERSION}"
)

target_link_libraries(gerber2pdf_gui PRIVATE Qt6::Widgets)

if(TARGET Qt6::PdfWidgets)
    target_link_libraries     (gerber2pdf_gui PRIVATE Qt6::PdfWidgets)
    target_compile_definitions(gerber2pdf_gui PRIVATE HAVE_QTPDF)
    message(STATUS "Qt PDF found: the built-in preview is enabled")
else()
    message(STATUS "Qt PDF not found: the built-in preview is disabled")
endif()

if(MSVC)
    target_compile_options(gerber2pdf_gui PRIVATE /utf-8 /permissive-)
endif()

set_target_properties(gerber2pdf_gui PROPERTIES
    MACOSX_BUNDLE_BUNDLE_NAME "Gerber2PDF"
    MACOSX_BUNDLE_GUI_IDENTIFIER "gerber2pdf.gui"
)
#-------------------------------------------------------------------------------
