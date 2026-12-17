#include "scanner.hpp"
#include <chrono>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

void help() {
    std::cout << "Usage: sigscan <path> [--sig STRING] [--depth N] [--report file.csv]\n"
                 "       sigscan -h | --help\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) { help(); return 2; }

    std::string path, sig = "TMP{VIRUS}", report;
    int depth = 3;
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-h" || arg == "--help") { help(); return 0; }
        else if (arg == "--sig" && i + 1 < argc) sig = argv[++i];
        else if (arg == "--depth" && i + 1 < argc) {
            try {
                const std::string value = argv[++i];
                std::size_t parsed = 0;
                depth = std::stoi(value, &parsed);
                if (parsed != value.size()) throw std::invalid_argument("invalid depth");
            } catch (...) {
                std::cerr << "Invalid depth\n";
                return 2;
            }
            if (depth < 0 || depth > 20) { std::cerr << "Depth must be 0..20\n"; return 2; }
        } else if (arg == "--report" && i + 1 < argc) report = argv[++i];
        else if (!arg.empty() && arg[0] == '-') {
            std::cerr << "Unknown or incomplete option: " << arg << '\n'; return 2;
        } else if (path.empty()) path = arg;
        else { std::cerr << "Only one input path is allowed\n"; return 2; }
    }
    if (path.empty() || sig.empty()) { help(); return 2; }

    const auto start = std::chrono::steady_clock::now();
    Scanner scanner(sig, depth);
    scanner.scanPath(path);
    const auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - start).count();

    for (const auto& f : scanner.findings()) {
        std::cout << f.path << " :";
        for (auto p : f.offsets) std::cout << ' ' << p;
        std::cout << '\n';
    }

    const auto& s = scanner.stats();
    std::cout << "Files checked: " << s.filesChecked
              << ", infected files: " << s.infectedFiles
              << ", occurrences: " << s.occurrences
              << ", errors: " << s.errors
              << ", time: " << elapsed << " ms\n";

    if (!report.empty()) {
        std::ofstream out(report);
        if (!out) { std::cerr << "Cannot create report: " << report << '\n'; return 2; }
        out << "path;offsets\n";
        for (const auto& f : scanner.findings()) {
            out << '"' << f.path << "\";";
            for (std::size_t i = 0; i < f.offsets.size(); ++i) {
                if (i) out << ' ';
                out << f.offsets[i];
            }
            out << '\n';
        }
    }
    return s.errors ? 2 : (s.infectedFiles ? 1 : 0);
}
