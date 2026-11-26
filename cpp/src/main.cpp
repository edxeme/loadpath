#include <loadpath/cpm.hpp>

#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

int main(int argc, char** argv) {
    if (argc == 5 && std::string(argv[1]) == "bench") {
        const int tasks = std::stoi(argv[2]);
        const int fanout = std::stoi(argv[3]);
        const std::uint64_t seed = std::stoull(argv[4]);
        const loadpath::Cpm dag = loadpath::generate_random_dag(tasks, fanout, seed);
        double best = std::numeric_limits<double>::infinity();
        for (int run = 0; run < 5; ++run) {
            const auto start = std::chrono::steady_clock::now();
            const auto rows = dag.schedule();
            const auto paths = dag.critical_paths();
            const auto end = std::chrono::steady_clock::now();
            best = std::min(best, std::chrono::duration<double, std::milli>(end - start).count());
        }
        std::cout << "tasks: " << tasks << "\n";
        std::cout << "fanout: " << fanout << "\n";
        std::cout << "seed: " << seed << "\n";
        std::cout << "makespan: " << loadpath::fmt_number(dag.makespan()) << "\n";
        std::cout << "min of 5 runs: " << std::fixed << std::setprecision(3) << best << " ms\n";
        return 0;
    }
    if (argc != 2) {
        std::cerr << "usage: loadpath <schedule.tsv>\n";
        return 2;
    }
    std::ifstream in(argv[1]);
    if (!in.good()) {
        std::cerr << "loadpath: cannot open " << argv[1] << "\n";
        return 1;
    }
    try {
        const loadpath::Cpm cpm = loadpath::load_tsv(in);
        std::cout << loadpath::render(cpm);
    } catch (const std::exception& err) {
        std::cerr << "loadpath: " << err.what() << "\n";
        return 1;
    }
    return 0;
}
