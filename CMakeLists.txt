
cmake_minimum_required(VERSION 3.25)

project(FairPricingAnalytics
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --------------------------------------------------
# External dependencies
# --------------------------------------------------

find_package(SDL3 CONFIG REQUIRED)
find_package(SQLite3 REQUIRED)

# --------------------------------------------------
# Application
# --------------------------------------------------

add_executable(fair_pricing_analytics
    src/main.cpp
    src/application/Application.cpp
    src/database/Database.cpp

    # Dear ImGui core
    external/imgui/imgui.cpp
    external/imgui/imgui_draw.cpp
    external/imgui/imgui_tables.cpp
    external/imgui/imgui_widgets.cpp

    # Dear ImGui backends
    external/imgui/backends/imgui_impl_sdl3.cpp
    external/imgui/backends/imgui_impl_sdlrenderer3.cpp

    # ImPlot
    external/implot/implot.cpp
    external/implot/implot_items.cpp
)

# --------------------------------------------------
# Include directories
# --------------------------------------------------

target_include_directories(fair_pricing_analytics
    PRIVATE
        external/imgui
        external/imgui/backends
        external/implot
)

# --------------------------------------------------
# Linking
# --------------------------------------------------

target_link_libraries(fair_pricing_analytics
    PRIVATE
        SDL3::SDL3
        SQLite::SQLite3
)
