# rsv2_switch.cmake - the recompiled tree and the SDK for the Rainbow Six: Vegas 2 build.
#
#   RSV2_GEN_DIR   generated/default of rsv2/tools/codegen.sh (holds sources.cmake)
#   REXSDK_DIR     this repository's sdk/ (rexglue-sdk-nx, with sdk-patches/ applied)

set(RSV2_GEN_DIR "" CACHE PATH "generated/default of rsv2/tools/codegen.sh (holds sources.cmake)")
if(NOT EXISTS "${RSV2_GEN_DIR}/sources.cmake")
    message(FATAL_ERROR
        "RSV2_GEN_DIR must point at the codegen output of your default.xex "
        "(no sources.cmake under '${RSV2_GEN_DIR}'). Run rsv2/tools/codegen.sh first.")
endif()

set(REXSDK_DIR "" CACHE PATH "Path to the rexglue-sdk-nx source tree")
if(NOT REXSDK_DIR)
    get_filename_component(REXSDK_DIR "${CMAKE_CURRENT_LIST_DIR}/../../sdk" ABSOLUTE)
endif()
add_subdirectory("${REXSDK_DIR}" rexglue-sdk)
message(STATUS "rsv2: ReXGlue SDK from ${REXSDK_DIR}")

find_package(Python3 3.10 REQUIRED COMPONENTS Interpreter)
set(RSV2_TREE "${CMAKE_BINARY_DIR}/generated_nx")
execute_process(
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_LIST_DIR}/../tools/prepare_tree.py"
            "${RSV2_GEN_DIR}" "${RSV2_TREE}"
    RESULT_VARIABLE _rsv2_tree_rc)
if(NOT _rsv2_tree_rc EQUAL 0)
    message(FATAL_ERROR "rsv2: tools/prepare_tree.py failed (${_rsv2_tree_rc})")
endif()
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    "${RSV2_GEN_DIR}/rsv2_pch.h"
    "${RSV2_GEN_DIR}/sources.cmake"
    "${CMAKE_CURRENT_LIST_DIR}/../tools/prepare_tree.py"
    "${CMAKE_CURRENT_LIST_DIR}/../tools/make_nx_pch.py")

set(REXGLUE_RECOMP_DEBUG_INFO "none" CACHE STRING
    "Debug info level for generated code: line-tables-only, full, or none")
set(REXGLUE_RECOMP_OPTIONS "")
if(REXGLUE_RECOMP_DEBUG_INFO STREQUAL "none")
    list(APPEND REXGLUE_RECOMP_OPTIONS $<$<CXX_COMPILER_ID:Clang,AppleClang,GNU>:-g0>)
endif()

include("${RSV2_TREE}/sources.cmake")
set(RSV2_GUEST_SOURCES ${GENERATED_SOURCES})
set_source_files_properties(${RSV2_GUEST_SOURCES} PROPERTIES COMPILE_OPTIONS "${REXGLUE_RECOMP_OPTIONS}")
set_property(SOURCE "${RSV2_TREE}/rsv2_register.cpp" APPEND PROPERTY COMPILE_OPTIONS -O0)
list(LENGTH RSV2_GUEST_SOURCES _rsv2_n)
message(STATUS "rsv2: ${_rsv2_n} recompiled sources from ${RSV2_GEN_DIR}")

macro(rsv2_setup_target target_name)
    add_library(${target_name}_recomp OBJECT ${RSV2_GUEST_SOURCES})
    target_include_directories(${target_name}_recomp PRIVATE "${RSV2_TREE}" "${CMAKE_CURRENT_SOURCE_DIR}/src")
    target_link_libraries(${target_name}_recomp PRIVATE rex::runtime)
    rexglue_apply_target_settings(${target_name}_recomp)
    target_precompile_headers(${target_name}_recomp PRIVATE "${RSV2_TREE}/rsv2_pch.h")
    target_compile_options(${target_name}_recomp PRIVATE ${REXGLUE_RECOMP_OPTIONS})
    target_link_libraries(${target_name} PRIVATE ${target_name}_recomp)
    target_include_directories(${target_name} PRIVATE "${RSV2_TREE}" "${CMAKE_CURRENT_SOURCE_DIR}/src")
    target_link_libraries(${target_name} PRIVATE rex::runtime)
    rexglue_configure_target(${target_name} ${ARGN})
endmacro()
