# C++17 Real-Time Mode-S / ADS-B CRC-24 & Soft-Decision Decoder Engine

A zero-dependency, low-latency **C++17 (`-O3`)** implementation of the ICAO Annex 10 Mode-S Extended Squitter **CRC-24 (`0xFFF409`)** polynomial engine and confidence-guided single-bit error recovery pipeline.

## Industrial Design Goals
* **Zero Heap Allocations in Hot Path:** Uses fixed-size `std::array<uint8_t, 112>` registers for deterministic real-time execution on embedded Linux and SDR edge nodes.
* **Sub-Microsecond Frame Verification:** Processes millions of 112-bit Extended Squitter frames per second on standard x86_64 hardware.
* **Drop-In Companion to Python SDR Pipelines:** Designed to accelerate high-rate `1090 MHz` baseband ingest pipelines.

## Build & Run
```bash
make
./modes_crc24_engine
```
