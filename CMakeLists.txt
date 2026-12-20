cmake_minimum_required(VERSION 3.21)

project(DigimonRA2PC VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(DRA2_ENABLE_DEBUG_UI "Build in-game ImGui settings and PS2 debug overlay" ON)
option(DRA2_ENABLE_FFMPEG "Enable FFmpeg MPEG video decoding in PS2Runtime" ON)
set(DRA2_RECOMP_DIR "${CMAKE_CURRENT_SOURCE_DIR}/recomp/out" CACHE PATH "Directory containing PS2Recomp generated C++ sources")
set(DRA2_DEFAULT_BOOT_ELF "${CMAKE_CURRENT_SOURCE_DIR}/game_data/SLUS_210.67" CACHE STRING "Default path to extracted SLUS_210.67 ELF")

if(NOT MSVC AND CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|AMD64|amd64")
    add_compile_options(-msse4.1)
endif()

# Forward runtime options to PS2Recomp submodule
set(PS2X_ENABLE_DEBUG_UI ${DRA2_ENABLE_DEBUG_UI} CACHE BOOL "" FORCE)
set(PS2X_ENABLE_FFMPEG ${DRA2_ENABLE_FFMPEG} CACHE BOOL "" FORCE)

add_subdirectory(third_party/PS2Recomp/ps2xIOP)
add_subdirectory(third_party/PS2Recomp/ps2xRuntime)

# Collect generated recompiled sources if present; otherwise fall back to empty dispatch table
file(GLOB DRA2_RECOMP_SOURCES CONFIGURE_DEPENDS
    "${DRA2_RECOMP_DIR}/*.cpp"
)

if(NOT DRA2_RECOMP_SOURCES)
    message(STATUS "No recompiled C++ sources found in ${DRA2_RECOMP_DIR}; using placeholder function table.")
    set(DRA2_RECOMP_SOURCES
        "${CMAKE_CURRENT_SOURCE_DIR}/third_party/PS2Recomp/ps2xRuntime/src/runner/register_functions.cpp"
    )
endif()

add_executable(dra2_pc
    src/main.cpp
    src/config/pc_config.cpp
    src/overrides/dra2_game_override.cpp
    src/ui/dra2_settings_overlay.cpp
    ${DRA2_RECOMP_SOURCES}
)

target_include_directories(dra2_pc PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
    "${DRA2_RECOMP_DIR}"
)

target_link_libraries(dra2_pc PRIVATE
    ps2_runtime
)

if(DRA2_ENABLE_DEBUG_UI)
    target_sources(dra2_pc PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/third_party/PS2Recomp/ps2xRuntime/src/lib/ps2_debug_panel.cpp"
    )
    target_link_libraries(dra2_pc PRIVATE rlImGui imgui)
    target_compile_definitions(dra2_pc PRIVATE
        PS2X_ENABLE_DEBUG_UI=1
        DRA2_ENABLE_SETTINGS_UI=1
    )
endif()

if(DRA2_DEFAULT_BOOT_ELF)
    string(REPLACE "\\" "\\\\" DRA2_DEFAULT_BOOT_ELF_ESCAPED "${DRA2_DEFAULT_BOOT_ELF}")
    target_compile_definitions(dra2_pc PRIVATE
        DRA2_DEFAULT_BOOT_ELF="${DRA2_DEFAULT_BOOT_ELF_ESCAPED}"
    )
endif()

if(MSVC)
    target_compile_options(dra2_pc PRIVATE /FS)
    target_link_options(dra2_pc PRIVATE "/FORCE:MULTIPLE")
endif()

ps2x_stage_ffmpeg_runtime_dlls(dra2_pc)

# Copy default config and shaders next to the built executable
add_custom_command(TARGET dra2_pc POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/config/dra2_pc.default.ini"
        "$<TARGET_FILE_DIR:dra2_pc>/dra2_pc.default.ini"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders"
        "$<TARGET_FILE_DIR:dra2_pc>/shaders"
)
