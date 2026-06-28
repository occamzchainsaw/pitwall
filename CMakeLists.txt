cmake_minimum_required(VERSION 3.15)
project(RaceDashboard VERSION 1.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
    yaml-cpp
    GIT_REPOSITORY https://github.com/jbeder/yaml-cpp.git
    GIT_TAG 0.8.0
)
FetchContent_MakeAvailable(yaml-cpp)

option(USE_MOCK_IRSDK "Replay a recorded .ibt file instead of reading live sim memory" OFF)
set(MOCK_IBT_PATH "" CACHE STRING "Path to the .ibt file IrsdkMockSource replays")

add_executable(race_dashboard
    main.cpp
    backend.cpp
    domain_system.cpp
    fuel_system.cpp
    pit_system.cpp
    tire_system.cpp
)

if(USE_MOCK_IRSDK)
    target_sources(race_dashboard PRIVATE
        irsdk-1.20/irsdk_diskclient.cpp
        irsdk-1.20/yaml_parser.cpp
    )
    target_compile_definitions(race_dashboard PRIVATE
        USE_MOCK_IRSDK
        MOCK_IBT_PATH="${MOCK_IBT_PATH}"
    )
else()
    target_sources(race_dashboard PRIVATE
        irsdk-1.20/irsdk_client.cpp
        irsdk-1.20/irsdk_utils.cpp
    )
endif()

target_include_directories(race_dashboard PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(race_dashboard PRIVATE yaml-cpp::yaml-cpp)
