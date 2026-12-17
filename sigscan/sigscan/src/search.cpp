#include "search.hpp"
#include <algorithm>
#include <fstream>
#include <functional>
#include <stdexcept>

std::vector<std::uint64_t> findAll(const Bytes& data, const std::string& sig) {
    std::vector<std::uint64_t> result;
    if (sig.empty() || data.size() < sig.size()) return result;

    std::boyer_moore_horspool_searcher searcher(sig.begin(), sig.end());
    auto it = data.begin();
    while (it != data.end()) {
        it = std::search(it, data.end(), searcher);
        if (it == data.end()) break;
        result.push_back(static_cast<std::uint64_t>(it - data.begin()));
        ++it; // допускаем перекрывающиеся совпадения
    }
    return result;
}

std::vector<std::uint64_t> findInFile(
    const std::filesystem::path& file,
    const std::string& sig,
    std::size_t blockSize
) {
    if (sig.empty()) return {};
    if (blockSize == 0) throw std::invalid_argument("block size must be positive");

    std::ifstream in(file, std::ios::binary);
    if (!in) throw std::runtime_error("cannot open file: " + file.string());

    Bytes buffer;
    std::vector<std::uint64_t> result;
    std::uint64_t bufferStart = 0;

    while (true) {
        std::vector<unsigned char> block(blockSize);
        in.read(reinterpret_cast<char*>(block.data()),
                static_cast<std::streamsize>(block.size()));
        const auto got = static_cast<std::size_t>(in.gcount());
        if (got == 0) break;
        block.resize(got);
        buffer.insert(buffer.end(), block.begin(), block.end());

        auto found = findAll(buffer, sig);
        for (auto pos : found) {
            const std::uint64_t absolute = bufferStart + pos;
            // Не выдаём совпадения, полностью обработанные в предыдущем проходе.
            if (result.empty() || absolute > result.back()) result.push_back(absolute);
        }

        const std::size_t keep = std::min(sig.size() - 1, buffer.size());
        const std::size_t remove = buffer.size() - keep;
        buffer.erase(buffer.begin(), buffer.begin() + static_cast<std::ptrdiff_t>(remove));
        bufferStart += remove;
    }
    return result;
}
