#ifndef COMMON_H
#define COMMON_H

#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <stdexcept>


inline std::string readFile(const std::string& path)
{
    std::ifstream in(path, std::ios::binary);
    if (!in)
        throw std::runtime_error("Cannot open file: " + path);
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

inline void writeFile(const std::string& path, const std::string& data)
{
    std::ofstream out(path, std::ios::binary);
    if (!out)
        throw std::runtime_error("Cannot create file: " + path);
    out << data;
}

inline std::string trim(const std::string& s)
{
    const char* ws = " \t\r\n";
    std::size_t b = s.find_first_not_of(ws);
    if (b == std::string::npos) return "";
    std::size_t e = s.find_last_not_of(ws);
    return s.substr(b, e - b + 1);
}

inline std::string xorCipher(const std::string& data, const std::string& key)
{
    if (key.empty())
        throw std::runtime_error("Empty key");
    std::string out(data.size(), '\0');
    for (std::size_t i = 0; i < data.size(); ++i)
        out[i] = static_cast<char>(data[i] ^ key[i % key.size()]);
    return out;
}


static const std::string B64_ALPHABET =
"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

inline std::string base64Encode(const std::string& in)
{
    std::string out;
    unsigned int buffer = 0;
    int bits = -6;
    for (unsigned char c : in) {
        buffer = (buffer << 8) | c;
        bits += 8;
        while (bits >= 0) {
            out.push_back(B64_ALPHABET[(buffer >> bits) & 0x3F]);
            bits -= 6;
        }
    }
    if (bits > -6)
        out.push_back(B64_ALPHABET[((buffer << 8) >> (bits + 8)) & 0x3F]);
    while (out.size() % 4 != 0)
        out.push_back('=');
    return out;
}

inline std::string base64Decode(const std::string& in)
{
    std::vector<int> table(256, -1);
    for (int i = 0; i < 64; ++i)
        table[static_cast<unsigned char>(B64_ALPHABET[i])] = i;

    std::string out;
    unsigned int buffer = 0;
    int bits = -8;
    for (unsigned char c : in) {
        if (table[c] == -1) break;
        buffer = (buffer << 6) | static_cast<unsigned int>(table[c]);
        bits += 6;
        if (bits >= 0) {
            out.push_back(static_cast<char>((buffer >> bits) & 0xFF));
            bits -= 8;
        }
    }
    return out;
}

#endif
