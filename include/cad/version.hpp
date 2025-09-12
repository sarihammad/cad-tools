#pragma once

#include <string>

namespace cad {

constexpr int VERSION_MAJOR = 1;
constexpr int VERSION_MINOR = 0;
constexpr int VERSION_PATCH = 0;

constexpr int VERSION = (VERSION_MAJOR << 16) | (VERSION_MINOR << 8) | VERSION_PATCH;

constexpr const char* VERSION_STRING = "1.0.0";

inline std::string version_string() {
    return VERSION_STRING;
}

} // namespace cad
