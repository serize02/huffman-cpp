#include "huffman.hpp"

#include <algorithm>
#include <bit>
#include <queue>

// Definition of functions and classes that implement Huffman coding.
std::pair<size_t, std::vector<unsigned char>> huffman_io::read_data(std::ifstream &ifs) {
    std::vector<unsigned char> data;
    unsigned char c = 0;
    while (ifs.read(reinterpret_cast<char *>(&c), sizeof(c))) {
        data.push_back(c);
    }
    return {data.size(), data};
}

size_t huffman_io::write_data(std::ofstream &ofs, const std::vector<unsigned char> &data) {
    for (unsigned char c: data) {
        ofs.put(c);
    }
    return data.size();
}

std::pair<size_t, std::array<uint32_t, ALPHABET_SIZE>> huffman_io::read_frequency_table(std::ifstream &ifs) {
    std::array<uint32_t, ALPHABET_SIZE> freq_table{};
    size_t bytes = 0;
    uint16_t uniq = 0;
    ifs.read(reinterpret_cast<char *>(&uniq), sizeof(uniq));
    bytes += sizeof(uniq);

    for (size_t i = 0; i < uniq; ++i) {
        unsigned char c = 0;
        uint32_t freq = 0;
        ifs.read(reinterpret_cast<char *>(&c), sizeof(c));
        ifs.read(reinterpret_cast<char *>(&freq), sizeof(freq));
        freq_table[c] = freq;
        bytes += sizeof(c) + sizeof(freq);
    }
    return {bytes, freq_table};
}

size_t huffman_io::write_frequency_table(std::ofstream &ofs, const std::array<uint32_t, ALPHABET_SIZE> &freq_table) {
    size_t bytes = 0;
    uint16_t uniq = 0;
    for (size_t i = 0; i < ALPHABET_SIZE; ++i) {
        if (freq_table[i]) {
            ++uniq;
        }
    }
    ofs.write(reinterpret_cast<const char *>(&uniq), sizeof(uniq));
    bytes += sizeof(uniq);

    for (size_t i = 0; i < ALPHABET_SIZE; ++i) {
        if (freq_table[i]) {
            auto c = static_cast<unsigned char>(i);
            ofs.write(reinterpret_cast<const char *>(&c), sizeof(c));
            ofs.write(reinterpret_cast<const char *>(&freq_table[i]), sizeof(freq_table[i]));
            bytes += sizeof(c) + sizeof(freq_table[i]);
        }
    }
    return bytes;
}

std::pair<size_t, std::vector<uint8_t>> huffman_io::read_compressed_data(std::ifstream &ifs) {
    std::vector<uint8_t> compressed_data;
    uint8_t byte = 0;
    while (ifs.read(reinterpret_cast<char *>(&byte), sizeof(byte))) {
        compressed_data.push_back(byte);
    }
    return {compressed_data.size(), compressed_data};
}

size_t huffman_io::write_compressed_data(std::ofstream &ofs, const std::vector<uint8_t> &compressed_data) {
    for (uint8_t byte: compressed_data) {
        ofs.put(byte);
    }
    return compressed_data.size();
}

HuffmanTree::Node::Node(unsigned char s, uint32_t f, uint32_t ord, Node *l, Node *r) :
    symb(s), freq(f), order(ord), left(l), right(r) {}

bool HuffmanTree::Node::is_leaf() const { return this->left == nullptr && this->right == nullptr; }

void HuffmanTree::fit(const std::array<uint32_t, ALPHABET_SIZE> &freq_table) {
    destroy_(root_); // clean up previous tree if exists
    root_ = nullptr;
    codes_.fill(0);
    build_(freq_table);
    generate_codes_(root_, 1);
}

std::vector<uint8_t> HuffmanTree::encode(const std::vector<unsigned char> &data) const {
    std::vector<uint8_t> compressed_data;
    uint8_t byte = 0;
    size_t cnt = 0;

    for (unsigned char c: data) {
        uint64_t code = codes_[c];
        int msb = std::bit_width(code) - 1;
        for (int i = msb - 1; i >= 0; --i) {
            byte = (byte << 1) | ((code >> i) & 1);
            ++cnt;
            if (cnt == 8) {
                compressed_data.push_back(byte);
                byte = 0;
                cnt = 0;
            }
        }
    }

    if (cnt != 0) {
        byte <<= (8 - cnt);
        compressed_data.push_back(byte);
    }
    return compressed_data;
}

std::vector<unsigned char> HuffmanTree::decode(const std::vector<uint8_t> &compressed_data, size_t len) const {
    std::vector<unsigned char> decoded_data;

    if (len == 0 || root_ == nullptr) {
        return decoded_data;
    }

    Node *curr = root_;

    for (uint8_t byte: compressed_data) {
        for (int i = 7; len && i >= 0; --i) {
            Node *next = ((byte >> i) & 1) ? curr->right : curr->left;
            if (next == nullptr) {
                break;
            }
            curr = next;
            if (curr->is_leaf()) {
                decoded_data.push_back(curr->symb);
                curr = root_;
                --len;
            }
        }
    }

    return decoded_data;
}

std::vector<std::pair<std::string, unsigned int>> HuffmanTree::verbose() const {
    std::vector<std::pair<std::string, unsigned int>> table;

    for (size_t i = 0; i < ALPHABET_SIZE; ++i) {
        uint64_t code = codes_[i];
        if (code == 0) {
            continue;
        }
        int msb = std::bit_width(code) - 1; // change for log
        std::string bits;
        bits.reserve(static_cast<size_t>(msb));
        for (int bit = msb - 1; bit >= 0; --bit) {
            bits.push_back(((code >> bit) & 1ULL) ? '1' : '0');
        }
        table.push_back({bits, static_cast<unsigned int>(i)});
    }

    std::sort(table.begin(), table.end(), [](const auto &a, const auto &b) {
        if (a.first != b.first) {
            return a.first < b.first;
        }
        return a.second < b.second;
    });

    return table;
}

void HuffmanTree::build_(const std::array<uint32_t, ALPHABET_SIZE> &freq_table) {
    auto cmp = [](Node *a, Node *b) {
        if (a->freq != b->freq) {
            return a->freq > b->freq;
        }
        return a->order > b->order;
    };
    std::priority_queue<Node *, std::vector<Node *>, decltype(cmp)> heap(cmp);
    for (size_t i = 0; i < ALPHABET_SIZE; ++i) {
        if (freq_table[i]) {
            Node *node = new Node(static_cast<unsigned char>(i), freq_table[i], static_cast<uint32_t>(i));
            heap.push(node);
        }
    }

    if (heap.size() == 1) {
        Node *only = heap.top();
        heap.pop();
        Node *parent = new Node(0, only->freq, only->order, only, nullptr);
        heap.push(parent);
    }
    while (heap.size() > 1) {
        Node *left = heap.top();
        heap.pop();
        Node *right = heap.top();
        heap.pop();
        Node *parent = new Node(0, left->freq + right->freq, std::min(left->order, right->order), left, right);
        heap.push(parent);
    }
    root_ = heap.empty() ? nullptr : heap.top();
}

void HuffmanTree::generate_codes_(Node *node, uint64_t code) {
    if (node == nullptr) {
        return;
    }
    if (node->is_leaf()) {
        codes_[node->symb] = code;
        return;
    }
    generate_codes_(node->left, code << 1);
    generate_codes_(node->right, (code << 1) | 1);
}

HuffmanTree::~HuffmanTree() { destroy_(root_); }

void HuffmanTree::destroy_(Node *node) {
    if (node == nullptr) {
        return;
    }
    destroy_(node->left);
    destroy_(node->right);
    delete node;
}

HuffStats::HuffStats(size_t original, size_t compressed, size_t metadata) :
    original_size(original), compressed_size(compressed), metadata_size(metadata) {}

HuffmanResult huffman::compress(std::ifstream &ifs, std::ofstream &ofs, bool verbose) {
    auto [original, data] = huffman_io::read_data(ifs);
    std::array<uint32_t, ALPHABET_SIZE> freq_table{};
    for (unsigned char v: data) {
        freq_table[v]++;
    }
    HuffmanTree tree;
    tree.fit(freq_table);
    std::vector<uint8_t> encoding = tree.encode(data);
    size_t metadata = huffman_io::write_frequency_table(ofs, freq_table);
    size_t compressed = huffman_io::write_compressed_data(ofs, encoding);
    std::vector<std::pair<std::string, unsigned int>> verbose_codes;
    if (verbose) {
        verbose_codes = tree.verbose();
    }
    return HuffmanResult(HuffStats(original, compressed, metadata), verbose_codes);
}

HuffmanResult huffman::decompress(std::ifstream &ifs, std::ofstream &ofs, bool verbose) {
    auto [metadata, freq_table] = huffman_io::read_frequency_table(ifs);
    size_t len = 0;
    for (size_t i = 0; i < ALPHABET_SIZE; ++i) {
        len += freq_table[i];
    }
    HuffmanTree tree;
    tree.fit(freq_table);
    auto [compressed, encoding] = huffman_io::read_compressed_data(ifs);
    std::vector<unsigned char> data = tree.decode(encoding, len);
    size_t original = huffman_io::write_data(ofs, data);
    std::vector<std::pair<std::string, unsigned int>> verbose_codes;
    if (verbose) {
        verbose_codes = tree.verbose();
    }
    return HuffmanResult(HuffStats(original, compressed, metadata), verbose_codes);
}
