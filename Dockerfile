FROM ubuntu:22.04

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential cmake libpcap-dev && \
    rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY . .

RUN mkdir -p build && cd build && cmake .. && cmake --build .

CMD ["./build/pcap_replay_benchmark", "test_pcaps/benchmark_100k.pcap"]
