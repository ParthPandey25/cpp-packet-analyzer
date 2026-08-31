#ifndef PACKET_PARSER_H
#define PACKET_PARSER_H

#include <iostream>
#include <string>
#include <cstdint>
#include <atomic>
#include <chrono>

struct PacketStatistics {
    std::atomic<uint64_t> total_packets{0};
    std::atomic<uint64_t> total_bytes{0};
    std::atomic<uint64_t> tcp_packets{0};
    std::atomic<uint64_t> udp_packets{0};
    std::atomic<uint64_t> icmp_packets{0};
    std::atomic<uint64_t> other_packets{0};
};

class PacketParser {
public:
    PacketParser();
    ~PacketParser();

    void parse_packet(const uint8_t* packet_data, uint32_t length, uint32_t cap_len);
    void print_statistics() const;

private:
    PacketStatistics stats;
    std::chrono::steady_clock::time_point start_time;
};

#endif // PACKET_PARSER_H
