#include <iostream>

#include "huffman.hpp"

namespace {

    struct CliOptions {
        bool verbose = false;
        bool compress = true;
        std::string input_file;
        std::string output_file;
    };
    bool parse_mode(const std::string &arg, bool &verbose, bool &compress) {
        std::string mode = arg;
        if (!mode.empty() && mode[0] == '-') {
            mode.erase(mode.begin());
        }

        if (mode == "c") {
            compress = true;
            return true;
        }
        if (mode == "d") {
            compress = false;
            return true;
        }
        if (mode == "vc") {
            verbose = true;
            compress = true;
            return true;
        }
        if (mode == "vd") {
            verbose = true;
            compress = false;
            return true;
        }

        return false;
    }

    bool parse_cli(int argc, char *argv[], CliOptions &options) {
        if (argc == 4) {
            if (!parse_mode(argv[1], options.verbose, options.compress)) {
                return false;
            }
            options.input_file = argv[2];
            options.output_file = argv[3];
            return true;
        }

        if (argc == 5 && std::string(argv[1]) == "-v") {
            options.verbose = true;
            if (!parse_mode(argv[2], options.verbose, options.compress)) {
                return false;
            }
            options.input_file = argv[3];
            options.output_file = argv[4];
            return true;
        }
        return false;
    }
} // namespace


int main(int argc, char *argv[]) {
    CliOptions options;
    if (!parse_cli(argc, argv, options)) {
        return 1;
    }

    std::ifstream ifs(options.input_file, std::ios::binary);
    if (!ifs) {
        return 1;
    }

    std::ofstream ofs(options.output_file, std::ios::binary);
    if (!ofs) {
        return 1;
    }

    HuffmanResult result = options.compress ? huffman::compress(ifs, ofs, options.verbose)
                                            : huffman::decompress(ifs, ofs, options.verbose);

    const HuffStats &stats = result.stats;

    if (options.compress) {
        std::cout << stats.original_size << ' ' << stats.compressed_size << ' ' << stats.metadata_size << '\n';
    } else {
        std::cout << stats.compressed_size << ' ' << stats.original_size << ' ' << stats.metadata_size << '\n';
    }

    if (options.verbose) {
        for (const auto &[bits, symbol]: result.verbose_codes) {
            std::cout << bits << ' ' << symbol << '\n';
        }
    }

    return 0;
}
