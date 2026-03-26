cmake_minimum_required(VERSION 3.10)
project(DeLijnBusTracker LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find dependencies
find_package(CURL REQUIRED)
find_package(nlohmann_json REQUIRED)

include_directories(src/include)

# Executable
add_executable(bus-tracker
    src/main.cpp
    src/DeLijnClient.cpp
    src/CurlNetworkClient.cpp
    src/ConsoleDisplay.cpp
    src/ConfigManager.cpp
)

target_link_libraries(bus-tracker PRIVATE CURL::libcurl nlohmann_json::nlohmann_json)

# Testing (setup for GoogleTest)
enable_testing()
# In a real project, we'd use FetchContent or find_package(GTest)
# For now, I'll prepare the placeholders
