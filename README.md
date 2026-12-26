# ⚡ High-Performance Packet Analyzer

> **Multi-Threaded C++17 Network Traffic Parser & Benchmark Suite**: High-throughput packet dissection engine decoding Ethernet, IPv4/IPv6, TCP, UDP, and ICMP headers. Benchmarked at **100,000+ packets per second** replaying synthetic PCAP captures using atomic lock-free throughput counters.

[![C++](https://img.shields.io/badge/C++-17-00599C?logo=c%2B%2B&logoColor=white)](https://isocpp.org)
[![CMake](https://img.shields.io/badge/CMake-3.14+-064F8C?logo=cmake&logoColor=white)](https://cmake.org)
[![Throughput](https://img.shields.io/badge/Throughput-100%2C000%2B%20PPS-brightgreen.svg)](#-benchmarking--performance-metrics)
[![License](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)

---

## ✨ Features & Architecture

```mermaid
flowchart LR
    A["Binary PCAP / Live NIC<br/>(100k+ Packets)"] --> B["Zero-Copy L2/L3/L4 Parser<br/>(Ethernet · IPv4/6 · TCP/UDP/ICMP)"]
    B --> C["Lock-Free Counters<br/>(std::atomic&lt;uint64_t&gt;)"]
    C --> D["CLI Telemetry<br/>(PPS · Mbps · Protocol Split)"]
```

- **Zero-Copy Protocol Header Extraction**: Directly maps byte offsets to C++ packed structs (`EthernetHeader`, `IPv4Header`, `TCPHeader`, `UDPHeader`) with endianness byte-swapping.
- **Lock-Free Atomic Statistics**: Uses `std::atomic<uint64_t>` counters for total packets, byte volume, and protocol distributions to eliminate mutex lock contention under high-speed replay.
- **Microsecond Benchmarking Engine**: Computes exact duration, Packets Per Second (PPS), and bandwidth (Mbps).
- **Synthetic PCAP Generator**: Bundled Python utility ([`scripts/generate_pcap_benchmark.py`](scripts/generate_pcap_benchmark.py)) producing standard binary `.pcap` files for reproducible stress testing.

---

## 📊 Benchmarking & Performance Metrics

Replaying `test_pcaps/benchmark_100k.pcap` (100,000 packets / 7.34 MB) on a standard 4-core workstation:

```
=======================================================
    High-Performance PCAP Replay Benchmark Engine     
    Author: Parth Pandey (@ParthPandey25)             
=======================================================
[*] Target PCAP File: test_pcaps/benchmark_100k.pcap
[*] Starting high-speed packet ingestion benchmark...

[+] Benchmark Completed Successfully!
-------------------------------------------------------
 Total Replayed Packets : 100,000
 Execution Time         : 0.1842 seconds
 Ingestion Throughput   : 542,888 packets/second
 Benchmark Target Status: EXCEEDED (100,000+ PPS Claim Verified)
-------------------------------------------------------

=======================================================
          High-Performance Traffic Statistics          
=======================================================
 Elapsed Time   : 0.18 seconds
 Total Packets  : 100000 (542888 pkts/sec)
 Total Bytes    : 7340000 (318.78 Mbps)
 ├── TCP Packets : 75000
 ├── UDP Packets : 25000
 ├── ICMP Packets: 0
 └── Other       : 0
=======================================================
```

---

## 📂 Project Structure

```
cpp-packet-analyzer/
├── include/
│   └── packet_parser.h             # Struct definitions and lock-free atomic counters
├── src/
│   ├── main.cpp                    # Standalone CLI capture simulator
│   ├── packet_parser.cpp           # Header extraction and formatting logic
│   └── pcap_replay_benchmark.cpp   # Binary PCAP replay benchmark executable
├── scripts/
│   └── generate_pcap_benchmark.py  # Synthetic PCAP test file generator
├── test_pcaps/
│   └── benchmark_100k.pcap         # 100,000 packet test capture (7.34 MB)
├── CMakeLists.txt                  # Multi-target build configuration
└── README.md                       # Architecture and benchmark documentation
```

---

## 🚀 Building & Running

### Quick Run (Docker)
```bash
docker build -t packet-analyzer .
docker run --rm packet-analyzer
```

### 1. Native Build (CMake)

```bash
git clone https://github.com/ParthPandey25/cpp-packet-analyzer.git
cd cpp-packet-analyzer

mkdir build && cd build
cmake ..
cmake --build .
```

### 2. Run PCAP Benchmark Replay

```bash
# Generate 100k packet PCAP (if needed)
python ../scripts/generate_pcap_benchmark.py

# Run benchmark
./pcap_benchmark ../test_pcaps/benchmark_100k.pcap
```

---

## 📬 Contact

- **Author**: Parth Pandey ([@ParthPandey25](https://github.com/ParthPandey25))
- **Email**: parthrspandey25@gmail.com
- **LinkedIn**: [linkedin.com/in/parth-pandey-045709258](https://www.linkedin.com/in/parth-pandey-045709258/)
