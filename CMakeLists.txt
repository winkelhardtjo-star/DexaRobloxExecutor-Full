cmake_minimum_required(VERSION 3.16)
project(DexaRobloxExecutor)

set(CMAKE_CXX_STANDARD 17)

set(IMGUI_DIR ${CMAKE_SOURCE_DIR}/imgui)
set(IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    src/imgui_impl_win32.cpp
    src/imgui_impl_dx11.cpp
)

add_executable(DexaExecutor
    src/main.cpp
    src/Memory.cpp
    ${IMGUI_SOURCES}
)

target_include_directories(DexaExecutor PRIVATE
    ${IMGUI_DIR}
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/offsets
)

target_link_libraries(DexaExecutor PRIVATE
    d3d11
    dxgi
)

if(WIN32)
    target_compile_definitions(DexaExecutor PRIVATE UNICODE _UNICODE)
endif()
