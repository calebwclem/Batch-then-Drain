
#include <iostream>
#include <fstream>
#include <random>
#include <iomanip>
#include "../../../utils/TraceConfig.hpp"

static constexpr int  KEY_MIN   = 1;
static constexpr int  KEY_MAX   = 1'000'000;
static constexpr unsigned SEED  = 23;

static void generateTrace(std::size_t N, TraceConfig& config) {
        const std::string outPath = config.makeTraceFileName(SEED, N);
        std::ofstream out(outPath);
        if (!out) { std::cerr << "Failed to open " << outPath << "\n"; std::exit(1); }

        // REQUIRED header for the harness (no '#'):
        out << config.profileName << " " << N << " " << SEED << "\n";

        // RNG (deterministic per file)
        std::mt19937 rng(SEED);
        std::uniform_int_distribution<int> dist(KEY_MIN, KEY_MAX);

        // Phase 1: N inserts
        const int w = 10;
        for (std::size_t id = 0; id < N; ++id) {
                out << "I " << std::setw(w) << dist(rng) << std::setw(w) << id << "\n";
        }

        // Phase 2: N extractions — many harnesses expect a single 'E'
        for (std::size_t i = 0; i < N; ++i) {
                out << "E\n";
        }
}

int main() {
        TraceConfig config("batch_then_drain");
        for (std::size_t N : config.Ns) {
                generateTrace(N, config);
        }
        return 0;
}

