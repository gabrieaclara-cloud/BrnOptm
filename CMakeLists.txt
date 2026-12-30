cmake_minimum_required(VERSION 3.20)
project(BrnOtm LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB IMGUI_SRC
    "imgui/imgui.cpp"
    "imgui/imgui_draw.cpp"
    "imgui/imgui_tables.cpp"
    "imgui/imgui_widgets.cpp"
    "imgui/backends/imgui_impl_win32.cpp"
    "imgui/backends/imgui_impl_dx11.cpp"
)

add_executable(BrnOtm
    src/main.cpp
    ${IMGUI_SRC}
)

target_include_directories(BrnOtm PRIVATE
    imgui
    imgui/backends
    src
)

target_link_libraries(BrnOtm PRIVATE
    d3d11
    dxgi
    d3dcompiler
    user32
    gdi32
    winmm
    advapi32
    shell32
)

if (MSVC)
    target_compile_options(BrnOtm PRIVATE /W3 /O2)
    target_link_options(BrnOtm PRIVATE /SUBSYSTEM:WINDOWS)
endif()
