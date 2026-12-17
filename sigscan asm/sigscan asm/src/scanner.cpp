#include "scanner.hpp"
#include "search.hpp"
#include <miniz.h>
#include <fstream>
#include <iostream>
#include <system_error>

namespace fs = std::filesystem;

namespace {
bool isZip(const unsigned char* p, std::size_t n) {
    return n >= 4 && p[0] == 'P' && p[1] == 'K' && p[2] == 0x03 && p[3] == 0x04;
}
}

Scanner::Scanner(std::string signature, int maxDepth, std::uint64_t maxEntrySize)
    : signature_(std::move(signature)), maxDepth_(maxDepth),
      maxEntrySize_(maxEntrySize) {}

void Scanner::scanPath(const fs::path& path) {
    std::error_code ec;
    if (!fs::exists(path, ec) || ec) {
        ++stats_.errors;
        std::cerr << "Path does not exist: " << path.string() << '\n';
        return;
    }
    if (fs::is_directory(path, ec)) {
        for (fs::recursive_directory_iterator it(
                 path, fs::directory_options::skip_permission_denied, ec), end;
             it != end; it.increment(ec)) {
            if (ec) { ++stats_.errors; ec.clear(); continue; }
            if (!it->is_regular_file(ec) || ec) { ec.clear(); continue; }
            scanRegularFile(it->path());
        }
    } else if (fs::is_regular_file(path, ec)) {
        scanRegularFile(path);
    } else {
        ++stats_.errors;
        std::cerr << "Unsupported path type: " << path.string() << '\n';
    }
}

void Scanner::scanRegularFile(const fs::path& file) {
    std::ifstream in(file, std::ios::binary);
    if (!in) {
        ++stats_.errors;
        std::cerr << "Cannot open: " << file.string() << '\n';
        return;
    }
    unsigned char header[4]{};
    in.read(reinterpret_cast<char*>(header), 4);
    const auto n = in.gcount();
    in.close();

    if (n == 4 && isZip(header, 4)) {
        scanZipFile(file, 1, file.string());
        return;
    }

    ++stats_.filesChecked;
    try {
        auto offsets = findInFile(file, signature_);
        if (!offsets.empty()) {
            ++stats_.infectedFiles;
            stats_.occurrences += offsets.size();
            findings_.push_back({file.string(), std::move(offsets)});
        }
    } catch (const std::exception& e) {
        ++stats_.errors;
        std::cerr << e.what() << '\n';
    }
}

void Scanner::scanBytes(const unsigned char* data, std::size_t size,
                        const std::string& display) {
    ++stats_.filesChecked;
    Bytes bytes;
    if (size != 0) bytes.assign(data, data + size);
    auto offsets = findAll(bytes, signature_);
    if (!offsets.empty()) {
        ++stats_.infectedFiles;
        stats_.occurrences += offsets.size();
        findings_.push_back({display, std::move(offsets)});
    }
}

void Scanner::scanZipFile(const fs::path& file, int depth,
                          const std::string& display) {
    mz_zip_archive zip{};
    if (!mz_zip_reader_init_file(&zip, file.string().c_str(), 0)) {
        ++stats_.errors;
        std::cerr << "Cannot open ZIP: " << display << '\n';
        return;
    }

    const mz_uint count = mz_zip_reader_get_num_files(&zip);
    for (mz_uint i = 0; i < count; ++i) {
        mz_zip_archive_file_stat st{};
        if (!mz_zip_reader_file_stat(&zip, i, &st) || st.m_is_directory) continue;
        const std::string name = st.m_filename ? st.m_filename : "";
        const std::string itemPath = display + "!" + name;

        if (st.m_uncomp_size > maxEntrySize_) {
            ++stats_.errors;
            std::cerr << "Entry exceeds size limit: " << itemPath << '\n';
            continue;
        }

        size_t outSize = 0;
        void* extracted = mz_zip_reader_extract_to_heap(&zip, i, &outSize, 0);
        if (!extracted) {
            ++stats_.errors;
            std::cerr << "Cannot extract entry: " << itemPath << '\n';
            continue;
        }
        const auto* bytes = static_cast<const unsigned char*>(extracted);
        if (depth < maxDepth_ && isZip(bytes, outSize)) {
            scanZipMemory(bytes, outSize, depth + 1, itemPath);
        } else {
            scanBytes(bytes, outSize, itemPath);
        }
        mz_free(extracted);
    }
    mz_zip_reader_end(&zip);
}

void Scanner::scanZipMemory(const unsigned char* data, std::size_t size,
                            int depth, const std::string& display) {
    mz_zip_archive zip{};
    if (!mz_zip_reader_init_mem(&zip, data, size, 0)) {
        ++stats_.errors;
        std::cerr << "Cannot open nested ZIP: " << display << '\n';
        return;
    }

    const mz_uint count = mz_zip_reader_get_num_files(&zip);
    for (mz_uint i = 0; i < count; ++i) {
        mz_zip_archive_file_stat st{};
        if (!mz_zip_reader_file_stat(&zip, i, &st) || st.m_is_directory) continue;
        const std::string name = st.m_filename ? st.m_filename : "";
        const std::string itemPath = display + "!" + name;
        if (st.m_uncomp_size > maxEntrySize_) {
            ++stats_.errors;
            std::cerr << "Entry exceeds size limit: " << itemPath << '\n';
            continue;
        }

        size_t outSize = 0;
        void* extracted = mz_zip_reader_extract_to_heap(&zip, i, &outSize, 0);
        if (!extracted) {
            ++stats_.errors;
            std::cerr << "Cannot extract entry: " << itemPath << '\n';
            continue;
        }
        const auto* bytes = static_cast<const unsigned char*>(extracted);
        if (depth < maxDepth_ && isZip(bytes, outSize))
            scanZipMemory(bytes, outSize, depth + 1, itemPath);
        else
            scanBytes(bytes, outSize, itemPath);
        mz_free(extracted);
    }
    mz_zip_reader_end(&zip);
}
