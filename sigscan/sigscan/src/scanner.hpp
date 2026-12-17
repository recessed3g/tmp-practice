#pragma once
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

struct Finding {
    std::string path;
    std::vector<std::uint64_t> offsets;
};

struct ScanStats {
    std::uint64_t filesChecked = 0;
    std::uint64_t infectedFiles = 0;
    std::uint64_t occurrences = 0;
    std::uint64_t errors = 0;
};

class Scanner {
public:
    explicit Scanner(std::string signature, int maxDepth = 3,
                     std::uint64_t maxEntrySize = 256ull * 1024 * 1024);
    void scanPath(const std::filesystem::path& path);
    const std::vector<Finding>& findings() const { return findings_; }
    const ScanStats& stats() const { return stats_; }

private:
    std::string signature_;
    int maxDepth_;
    std::uint64_t maxEntrySize_;
    std::vector<Finding> findings_;
    ScanStats stats_;

    void scanRegularFile(const std::filesystem::path& file);
    void scanZipFile(const std::filesystem::path& file, int depth,
                     const std::string& display);
    void scanZipMemory(const unsigned char* data, std::size_t size, int depth,
                       const std::string& display);
    void scanBytes(const unsigned char* data, std::size_t size,
                   const std::string& display);
};
