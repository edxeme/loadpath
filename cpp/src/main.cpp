#include <loadpath/cpm.hpp>

#include <fstream>
#include <iostream>

int main(int argc, char** argv) {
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
