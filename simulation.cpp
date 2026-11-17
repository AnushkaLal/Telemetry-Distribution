#include "telemetry.hpp"
#include "structures.hpp"
#include <thread>
#include <atomic>
#include <chrono>
#include <iostream>
#include <iomanip>
#include <algorithm>
using namespace std;

SimulationStats runSimulation(const vector<Telemetry>& records,
                              const SimulationConfig& cfg,
                              bool showProgress) {
    SimulationStats stats;
    const size_t target = cfg.targetRecords;
    const size_t workers = max<size_t>(1, cfg.workerCount);
    BoundedQueue<Telemetry> queue(cfg.queueCapacity);
    atomic<size_t> done{0};
    stats.workerEvents.assign(workers, 0);
    vector<thread> pool;
    auto start = chrono::steady_clock::now();

    for (size_t i = 0; i < workers; ++i) {
        if (static_cast<int>(i) == cfg.offlineWorker) continue;
        pool.emplace_back([&, i] {
            Telemetry item;
            while (queue.pop(item)) {
                int delay = cfg.workerDelayMs;
                if (static_cast<int>(i) == cfg.slowWorker) delay += cfg.slowWorkerDelayMs;
                if (delay > 0) this_thread::sleep_for(chrono::milliseconds(delay));
                ++stats.workerEvents[i];
                ++done;
            }
        });
    }

    for (size_t i = 0; i < target; ++i) {
        const Telemetry& item = records[i % records.size()];
        if (!queue.push(item)) break;
        ++stats.submitted;
        if (cfg.throttleDelayMs > 0)
            this_thread::sleep_for(chrono::milliseconds(cfg.throttleDelayMs));
        if (showProgress && (i % max<size_t>(1, target / 20) == 0 || i + 1 == target)) {
            int pct = static_cast<int>((100.0 * (i + 1)) / target);
            cout << "\r  Ingesting telemetry  [" << string(pct / 5, '#')
                      << string(20 - pct / 5, ' ') << "] " << pct << "%" << flush;
        }
    }
    queue.close();
    for (auto& t : pool) if (t.joinable()) t.join();
    auto end = chrono::steady_clock::now();
    if (showProgress) cout << "\n";
    stats.processed = done.load();
    stats.peakQueue = queue.peakOccupancy();
    stats.blockedPushes = queue.blockedPushes();
    stats.seconds = chrono::duration<double>(end - start).count();
    stats.throughput = stats.seconds > 0 ? stats.processed / stats.seconds : 0;
    return stats;
}
