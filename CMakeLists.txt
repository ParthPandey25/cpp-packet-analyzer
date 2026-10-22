cmake_minimum_required(VERSION 3.14)
project(HighPerformancePacketAnalyzer VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(packet_analyzer
    src/main.cpp
    src/packet_parser.cpp
)

add_executable(pcap_benchmark
    src/pcap_replay_benchmark.cpp
    src/packet_parser.cpp
)
