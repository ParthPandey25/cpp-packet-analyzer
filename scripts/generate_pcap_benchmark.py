#!/usr/bin/env python3
"""
Synthetic PCAP Generator for High-Throughput Benchmarking
Author: Parth Pandey (@ParthPandey25)
Generates a standard libpcap binary file (.pcap) containing 100,000 synthetic 
Ethernet/IPv4/TCP/UDP packets to benchmark parser throughput.
"""

import struct
import os

def create_synthetic_pcap(filename, packet_count=100000):
    print(f"[*] Generating {packet_count} packets into '{filename}'...")
    
    # PCAP Global Header: magic_number, version_major, version_minor, thiszone, sigfigs, snaplen, network
    # network = 1 (LINKTYPE_ETHERNET)
    global_header = struct.pack('<IHHIIII', 0xa1b2c3d4, 2, 4, 0, 0, 65535, 1)

    # Sample TCP and UDP raw Ethernet frames (64 bytes each)
    tcp_frame = bytes([
        0x00, 0x1A, 0x2B, 0x3C, 0x4D, 0x5E, 0x00, 0x50, 0x56, 0xC0, 0x00, 0x08,
        0x08, 0x00, # EtherType: IPv4
        0x45, 0x00, 0x00, 0x34, 0x12, 0x34, 0x40, 0x00, 0x40, 0x06, 0x00, 0x00,
        0xC0, 0xA8, 0x01, 0x64, 0xC0, 0xA8, 0x01, 0x01, # 192.168.1.100 -> 192.168.1.1
        0x04, 0xD2, 0x01, 0xBB, 0x00, 0x00, 0x00, 0x01, # Port 1234 -> 443
        0x00, 0x00, 0x00, 0x00, 0x50, 0x02, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    ])

    udp_frame = bytes([
        0x00, 0x1A, 0x2B, 0x3C, 0x4D, 0x5E, 0x00, 0x50, 0x56, 0xC0, 0x00, 0x08,
        0x08, 0x00, # EtherType: IPv4
        0x45, 0x00, 0x00, 0x2E, 0x12, 0x35, 0x40, 0x00, 0x40, 0x11, 0x00, 0x00,
        0xC0, 0xA8, 0x01, 0x64, 0x08, 0x08, 0x08, 0x08, # 192.168.1.100 -> 8.8.8.8
        0xC0, 0x01, 0x00, 0x35, 0x00, 0x1A, 0x00, 0x00, # Port 49153 -> 53 (DNS)
        0x00, 0x01, 0x01, 0x00, 0x00, 0x01, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    ])

    os.makedirs(os.path.dirname(filename) or '.', exist_ok=True)
    with open(filename, 'wb') as f:
        f.write(global_header)
        for i in range(packet_count):
            frame = udp_frame if (i % 4 == 0) else tcp_frame
            caplen = len(frame)
            wirelen = len(frame)
            # Packet header: ts_sec, ts_usec, incl_len, orig_len
            pkt_hdr = struct.pack('<IIII', 1727000000 + (i // 10000), (i % 10000) * 100, caplen, wirelen)
            f.write(pkt_hdr)
            f.write(frame)

    file_size_mb = os.path.getsize(filename) / (1024 * 1024)
    print(f"[+] Successfully generated '{filename}' ({file_size_mb:.2f} MB). Ready for benchmark replay.")

if __name__ == '__main__':
    target_path = os.path.join(os.path.dirname(__file__), '..', 'test_pcaps', 'benchmark_100k.pcap')
    create_synthetic_pcap(target_path, 100000)
