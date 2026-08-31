# ⚡ High-Performance Packet Analyzer

> Multi-threaded C++ network traffic analyzer decoding Ethernet, IPv4, TCP, UDP, and ICMP structures with sub-millisecond latency and real-time bandwidth & packet throughput calculation.

[![C++](https://img.shields.io/badge/C++-17-00599C?logo=c%2B%2B&logoColor=white)](https://isocpp.org)
[![CMake](https://img.shields.io/badge/CMake-3.14+-064F8C?logo=cmake&logoColor=white)](https://cmake.org)
[![License](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)

---

## ✨ Features

- **Protocol Decoding**: Unpacks raw byte buffers into structured Ethernet, IPv4, TCP, UDP, and ICMP headers.
- **Lock-Free Atomic Counters**: Uses `std::atomic` to aggregate throughput metrics across high packet ingestion rates without mutex contention.
- **Throughput & PPS Telemetry**: Computes live Packets Per Second (PPS) and bandwidth (Mbps) statistics.
- **Signal Handling**: Graceful capture shutdown on `SIGINT` / `SIGTERM` with final summary reports.

---

## 📂 Project Structure

```
cpp-packet-analyzer/
├── include/
│   └── packet_parser.h    # Class definitions and atomic statistics struct
├── src/
│   ├── main.cpp           # CLI harness and benchmark test loop
│   └── packet_parser.cpp  # Header extraction and formatting logic
├── CMakeLists.txt         # Cross-platform build configuration
└── README.md              # Documentation and benchmarks
```

---

## 🚀 Building & Running

### Prerequisites
- C++17 compliant compiler (`g++`, `clang++`, or MSVC)
- CMake 3.14+

### Build Instructions

```bash
git clone https://github.com/ParthPandey25/cpp-packet-analyzer.git
cd cpp-packet-analyzer

mkdir build && cd build
cmake ..
cmake --build .
```

### Run

```bash
./packet_analyzer
```

---

## 📬 Contact

- **Author**: Parth Pandey ([@ParthPandey25](https://github.com/ParthPandey25))
- **Email**: parthrspandey25@gmail.com
- **LinkedIn**: [linkedin.com/in/parth-pandey-045709258](https://www.linkedin.com/in/parth-pandey-045709258/)
