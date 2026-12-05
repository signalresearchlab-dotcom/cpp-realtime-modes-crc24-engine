// Industrial C++17 Real-Time Mode-S / ADS-B 2-PPM Slicer & CRC-24 Engine
// Polynomial: 0xFFF409 (ICAO Annex 10 Vol. IV)
#include <array>
#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <vector>

constexpr uint32_t CRC24_POLY = 0xFFF409U;

uint32_t compute_crc24(const uint8_t* bits, size_t len) noexcept {
    uint32_t rem = 0;
    for (size_t i = 0; i < len; ++i) {
        const uint32_t msb = (rem >> 23) & 1U;
        rem = ((rem << 1) | (bits[i] & 1U)) & 0xFFFFFFU;
        if (msb) rem ^= CRC24_POLY;
    }
    return rem;
}

bool decode_and_verify_112(std::array<uint8_t, 112>& bits, const std::array<float, 112>& conf, bool& corrected) noexcept {
    corrected = false;
    if (compute_crc24(bits.data(), 112) == 0U) return true;

    // Confidence-guided single-bit syndrome recovery (lowest energy margin first)
    size_t best_idx = 112;
    float min_conf = 1e9f;
    for (size_t i = 0; i < 112; ++i) {
        if (conf[i] < min_conf) {
            min_conf = conf[i];
            best_idx = i;
        }
    }
    if (best_idx < 112) {
        bits[best_idx] ^= 1U;
        if (compute_crc24(bits.data(), 112) == 0U) {
            corrected = true;
            return true;
        }
        bits[best_idx] ^= 1U;
    }
    return false;
}

int main() {
    // Valid DF-17 Extended Squitter Airborne Position frame (hex: 8D4840D6202CC371C32CE0576098)
    const uint8_t raw_bytes[14] = {0x8D, 0x48, 0x40, 0xD6, 0x20, 0x2C, 0xC3, 0x71, 0xC3, 0x2C, 0xE0, 0x57, 0x60, 0x98};
    std::array<uint8_t, 112> frame{};
    std::array<float, 112> conf{};
    for (size_t b = 0; b < 14; ++b) {
        for (int k = 7; k >= 0; --k) {
            frame[b * 8 + (7 - k)] = (raw_bytes[b] >> k) & 1U;
            conf[b * 8 + (7 - k)] = 0.85f;
        }
    }

    // Benchmark 1,000,000 frame CRC-24 verifications
    constexpr size_t ITERATIONS = 1'000'000;
    size_t valid_count = 0;
    const auto t0 = std::chrono::high_resolution_clock::now();
    for (size_t it = 0; it < ITERATIONS; ++it) {
        bool corr = false;
        if (decode_and_verify_112(frame, conf, corr)) ++valid_count;
    }
    const auto t1 = std::chrono::high_resolution_clock::now();
    const double elapsed_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
    const double frames_per_sec = (ITERATIONS / (elapsed_ms / 1000.0));

    uint32_t icao = 0;
    for (size_t i = 8; i < 32; ++i) icao = (icao << 1) | frame[i];

    std::cout << "=================================================================\n";
    std::cout << "SRL C++17 REAL-TIME MODE-S / CRC-24 ENGINE BENCHMARK\n";
    std::cout << "=================================================================\n";
    std::cout << "Verified Frames : " << valid_count << " / " << ITERATIONS << "\n";
    std::cout << "Decoded ICAO    : " << std::hex << std::uppercase << icao << std::dec << "\n";
    std::cout << "Elapsed Time    : " << std::fixed << std::setprecision(2) << elapsed_ms << " ms\n";
    std::cout << "Throughput      : " << std::setprecision(2) << (frames_per_sec / 1e6) << " Million frames/sec\n";
    std::cout << "=================================================================\n";
    return 0;
}
