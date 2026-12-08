
cmake_minimum_required(VERSION 3.25)

project(FairPricingAnalytics LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SDL3 CONFIG REQUIRED)

add_executable(fair_pricing_analytics
    src/main.cpp
    src/application/Application.cpp
)

target_link_libraries(fair_pricing_analytics
    PRIVATE
        SDL3::SDL3
)
