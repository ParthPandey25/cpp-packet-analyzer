#include "packet_parser.h"
#include <iomanip>
#include <sstream>

// Standard network structures representation
struct EthernetHeader {
    uint8_t dest_mac[6];
    uint8_t src_mac[6];
    uint16_t ether_type;
};

struct IPv4Header {
    uint8_t ihl_version;
    uint8_t tos;
    uint16_t total_length;
    uint16_t id;
    uint16_t flags_frag_offset;
    uint8_t ttl;
    uint8_t protocol;
    uint16_t checksum;
    uint32_t src_ip;
    uint32_t dest_ip;
};

PacketParser::PacketParser() {
    start_time = std::chrono::steady_clock::now();
}

PacketParser::~PacketParser() {}

static std::string format_ip(uint32_t ip) {
    std::ostringstream ss;
    ss << ((ip >> 24) & 0xFF) << "."
       << ((ip >> 16) & 0xFF) << "."
       << ((ip >> 8) & 0xFF) << "."
       << (ip & 0xFF);
    return ss.str();
}

void PacketParser::parse_packet(const uint8_t* packet_data, uint32_t length, uint32_t cap_len) {
    if (cap_len < sizeof(EthernetHeader)) return;

    stats.total_packets++;
    stats.total_bytes += length;

    const EthernetHeader* eth = reinterpret_cast<const EthernetHeader*>(packet_data);
    uint16_t ether_type = (eth->ether_type << 8) | (eth->ether_type >> 8); // Swap endianness

    // Check for IPv4 (0x0800)
    if (ether_type == 0x0800 && cap_len >= sizeof(EthernetHeader) + sizeof(IPv4Header)) {
        const IPv4Header* ip = reinterpret_cast<const IPv4Header*>(packet_data + sizeof(EthernetHeader));
        
        switch (ip->protocol) {
            case 6:  // TCP
                stats.tcp_packets++;
                break;
            case 17: // UDP
                stats.udp_packets++;
                break;
            case 1:  // ICMP
                stats.icmp_packets++;
                break;
            default:
                stats.other_packets++;
                break;
        }
    } else {
        stats.other_packets++;
    }
}

void PacketParser::print_statistics() const {
    auto now = std::chrono::steady_clock::now();
    double duration = std::chrono::duration_cast<std::chrono::milliseconds>(now - start_time).count() / 1000.0;
    if (duration == 0) duration = 0.001;

    double pps = stats.total_packets.load() / duration;
    double mbps = (stats.total_bytes.load() * 8.0) / (duration * 1000000.0);

    std::cout << "\n=======================================================\n";
    std::cout << "          High-Performance Traffic Statistics          \n";
    std::cout << "=======================================================\n";
    std::cout << " Elapsed Time   : " << std::fixed << std::setprecision(2) << duration << " seconds\n";
    std::cout << " Total Packets  : " << stats.total_packets.load() << " (" << std::fixed << std::setprecision(0) << pps << " pkts/sec)\n";
    std::cout << " Total Bytes    : " << stats.total_bytes.load() << " (" << std::fixed << std::setprecision(2) << mbps << " Mbps)\n";
    std::cout << " ├── TCP Packets : " << stats.tcp_packets.load() << "\n";
    std::cout << " ├── UDP Packets : " << stats.udp_packets.load() << "\n";
    std::cout << " ├── ICMP Packets: " << stats.icmp_packets.load() << "\n";
    std::cout << " └── Other       : " << stats.other_packets.load() << "\n";
    std::cout << "=======================================================\n";
}
