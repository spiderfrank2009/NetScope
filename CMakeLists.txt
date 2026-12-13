cmake_minimum_required(VERSION 3.20)

project(NetScope LANGUAGES CXX)

if(NOT WIN32)
    message(FATAL_ERROR "NetScope currently supports Windows only.")
endif()

add_executable(NetScope
    NetScope/NetScope.cpp
    NetScope/network.cpp
    NetScope/scanner.cpp
    NetScope/services.cpp
    NetScope/terminal.cpp
)

target_include_directories(NetScope PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/NetScope"
)

target_compile_features(NetScope PRIVATE cxx_std_17)

target_compile_definitions(NetScope PRIVATE
    WIN32_LEAN_AND_MEAN
    NOMINMAX
)

target_link_libraries(NetScope PRIVATE
    ws2_32
    iphlpapi
)
