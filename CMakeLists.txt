################################################################################
cmake_minimum_required(VERSION 3.20)

project(AppFramework
    VERSION 1.0
    LANGUAGES C CXX
    DESCRIPTION  "AppFramework"
)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_OSX_DEPLOYMENT_TARGET 14.0)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()


################################################################################

# brew install autoconf autoconf-archive automake libtool cmake ninja cppcheck
include("${CMAKE_CURRENT_SOURCE_DIR}/External/build.cmake")

find_package(Qt6 CONFIG REQUIRED COMPONENTS Widgets Network Xml Svg SvgWidgets)
list(APPEND ${PROJECT_NAME}_LINK_LIBRARIES
    Qt6::Widgets
    Qt6::Network
    Qt6::Xml
    Qt6::Svg
    Qt6::SvgWidgets
)

find_package(spdlog CONFIG REQUIRED)
list(APPEND ${PROJECT_NAME}_LINK_LIBRARIES
    spdlog::spdlog
)

find_package(doctest CONFIG REQUIRED)
list(APPEND ${PROJECT_NAME}_LINK_LIBRARIES
    doctest::doctest
)

# sass compiler
find_program(SASS_EXECUTABLE sass REQUIRED)


################################################################################

# headers
set(${PROJECT_NAME}_INCLUDE_DIRS
    "${CMAKE_CURRENT_SOURCE_DIR}/Include/"
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/"
)
file(GLOB ${PROJECT_NAME}_HEADERS
    "${CMAKE_CURRENT_SOURCE_DIR}/Include/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/Include/*.inl"
)

# source
file(GLOB ${PROJECT_NAME}_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/*.cpp"
)

# forms
file(GLOB ${PROJECT_NAME}_UI_FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/*.ui"
)

# resources
file(GLOB ${PROJECT_NAME}_RESOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/Resources/*.qrc"
    "${CMAKE_CURRENT_SOURCE_DIR}/Resources/Icons/*.svg"
)

# stylesheet
set(${PROJECT_NAME}_STYLE
    "${CMAKE_CURRENT_SOURCE_DIR}/Resources/style.scss"
)


################################################################################

# compile scss file to css
string(REPLACE ".scss" ".css" STYLE_CSS ${${PROJECT_NAME}_STYLE})
add_custom_command(OUTPUT ${STYLE_CSS}
    COMMAND ${SASS_EXECUTABLE} ${${PROJECT_NAME}_STYLE} ${STYLE_CSS}
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    DEPENDS ${${PROJECT_NAME}_STYLE}
    COMMENT "Compiling SCSS to CSS"
)
add_custom_target(compile_scss ALL DEPENDS ${STYLE_CSS})

# setup executables
function(setup_executable target is_test)
    qt_add_executable(
        ${target}
        ${${PROJECT_NAME}_HEADERS}
        ${${PROJECT_NAME}_SOURCES}
        ${${PROJECT_NAME}_UI_FILES}
        ${${PROJECT_NAME}_RESOURCES}
        ${${PROJECT_NAME}_STYLE}
    )
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        set_target_properties(${target} PROPERTIES OUTPUT_NAME "${PROJECT_NAME}_Debug")
    endif()
    add_dependencies(${target} compile_scss)
    target_precompile_headers(${target} PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/Include/Stable.h")
    target_include_directories(${target} PRIVATE ${${PROJECT_NAME}_INCLUDE_DIRS})
    target_link_libraries(${target} PRIVATE ${${PROJECT_NAME}_LINK_LIBRARIES})
    if(is_test)
        target_compile_definitions(${target} PRIVATE TEST_BUILD=1)
        set_target_properties(${target} PROPERTIES
            EXCLUDE_FROM_ALL TRUE
            MACOSX_BUNDLE FALSE
            WIN32_EXECUTABLE TRUE
        )
    else()
        target_compile_definitions(${target} PRIVATE QT_MESSAGELOGCONTEXT DOCTEST_CONFIG_DISABLE)
        set_target_properties(${target} PROPERTIES
            ${BUNDLE_ID_OPTION}
            MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
            MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
            MACOSX_BUNDLE TRUE
            WIN32_EXECUTABLE TRUE
        )
    endif()
endfunction()

setup_executable(${PROJECT_NAME} FALSE)
setup_executable(Test TRUE)


################################################################################

source_group("Headers" FILES ${${PROJECT_NAME}_HEADERS})
source_group("Source" FILES ${${PROJECT_NAME}_SOURCES})
source_group("Forms" FILES ${${PROJECT_NAME}_UI_FILES})
source_group("Resources" FILES ${${PROJECT_NAME}_RESOURCES} ${${PROJECT_NAME}_STYLE})
