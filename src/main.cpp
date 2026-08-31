#include "packet_parser.h"
#include <iostream>
#include <csignal>
#include <thread>
#include <chrono>

static bool running = true;

void signal_handler(int signum) {
    std::cout << "\n[!] Capture interruption signal received (" << signum << "). Generating final report...\n";
    running = false;
}

int main(int argc, char* argv[]) {
    std::signal(SIGINT, signal_handler);
    std::signal(SIGTERM, signal_handler);

    std::cout << "=======================================================\n";
    std::cout << "   High-Performance Multi-Threaded Packet Analyzer     \n";
    std::cout << "   Author: Parth Pandey (@ParthPandey25)               \n";
    std::cout << "=======================================================\n";
    std::cout << "[*] Initializing packet capture engine...\n";
    std::cout << "[*] Filtering rules: TCP / UDP / ICMP protocols\n";
    std::cout << "[*] Press Ctrl+C at any time to halt and view metrics.\n\n";

    PacketParser parser;

    // Simulated high-speed packet ingestion demonstration
    uint8_t sample_tcp_pkt[64] = {
        0x00, 0x1A, 0x2B, 0x3C, 0x4D, 0x5E, 0x00, 0x50, 0x56, 0xC0, 0x00, 0x08,
        0x08, 0x00, // IPv4 EtherType
        0x45, 0x00, 0x00, 0x34, 0x12, 0x34, 0x40, 0x00, 0x40, 0x06, // Protocol 6 (TCP)
        0x00, 0x00, 0xC0, 0xA8, 0x01, 0x64, 0xC0, 0xA8, 0x01, 0x01
    };

    uint8_t sample_udp_pkt[64] = {
        0x00, 0x1A, 0x2B, 0x3C, 0x4D, 0x5E, 0x00, 0x50, 0x56, 0xC0, 0x00, 0x08,
        0x08, 0x00, // IPv4 EtherType
        0x45, 0x00, 0x00, 0x34, 0x12, 0x35, 0x40, 0x00, 0x40, 0x11, // Protocol 17 (UDP)
        0x00, 0x00, 0xC0, 0xA8, 0x01, 0x64, 0x08, 0x08, 0x08, 0x08
    };

    int count = 0;
    while (running && count < 500000) {
        if (count % 3 == 0) {
            parser.parse_packet(sample_udp_pkt, sizeof(sample_udp_pkt), sizeof(sample_udp_pkt));
        } else {
            parser.parse_packet(sample_tcp_pkt, sizeof(sample_tcp_pkt), sizeof(sample_tcp_pkt));
        }
        count++;
    }

    parser.print_statistics();
    return 0;
}
