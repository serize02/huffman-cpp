#pragma once

#include <array>
#include <cstdint>
#include <fstream>
#include <string>
#include <utility>
#include <vector>

// Declarations of functions and classes that implement Huffman coding.

constexpr size_t ALPHABET_SIZE = 256;

namespace huffman_io {
    std::pair<size_t, std::vector<unsigned char>> read_data(std::ifstream &ifs);
    size_t write_data(std::ofstream &ofs, const std::vector<unsigned char> &data);
    std::pair<size_t, std::array<uint32_t, ALPHABET_SIZE>> read_frequency_table(std::ifstream &ifs);
    size_t write_frequency_table(std::ofstream &ofs, const std::array<uint32_t, ALPHABET_SIZE> &freq_table);
    std::pair<size_t, std::vector<uint8_t>> read_compressed_data(std::ifstream &ifs);
    size_t write_compressed_data(std::ofstream &ofs, const std::vector<uint8_t> &compressed_data);
} // namespace huffman_io

struct HuffmanTree {
    HuffmanTree() = default;
    HuffmanTree(const HuffmanTree &) = delete;
    HuffmanTree &operator=(const HuffmanTree &) = delete;
    HuffmanTree(HuffmanTree &&) = delete;
    HuffmanTree &operator=(HuffmanTree &&) = delete;
    ~HuffmanTree();
    void fit(const std::array<uint32_t, ALPHABET_SIZE> &freq_table);
    std::vector<uint8_t> encode(const std::vector<unsigned char> &data) const;
    std::vector<unsigned char> decode(const std::vector<uint8_t> &compressed_data, size_t len) const;
    std::vector<std::pair<std::string, unsigned int>> verbose() const;

private:
    struct Node {
        unsigned char symb;
        uint32_t freq;
        uint32_t order; // for tie-breaking in priority queue
        Node *left;
        Node *right;
        Node(unsigned char s, uint32_t f, uint32_t ord, Node *l = nullptr, Node *r = nullptr);
        bool is_leaf() const;
    };
    Node *root_ = nullptr;
    std::array<uint64_t, ALPHABET_SIZE> codes_{};
    void build_(const std::array<uint32_t, ALPHABET_SIZE> &freq_table);
    void generate_codes_(Node *node, uint64_t code);
    void destroy_(Node *node);
};

struct HuffStats {
    size_t original_size;
    size_t compressed_size;
    size_t metadata_size;
    HuffStats(size_t original, size_t compressed, size_t metadata);
};

struct HuffmanResult {
    HuffStats stats;
    std::vector<std::pair<std::string, unsigned int>> verbose_codes;
    HuffmanResult(HuffStats s, std::vector<std::pair<std::string, unsigned int>> v) :
        stats(s), verbose_codes(std::move(v)) {}
};

namespace huffman {
    HuffmanResult compress(std::ifstream &ifs, std::ofstream &ofs, bool verbose = false);
    HuffmanResult decompress(std::ifstream &ifs, std::ofstream &ofs, bool verbose = false);
} // namespace huffman
