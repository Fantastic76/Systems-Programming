#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <list>
#include <deque>
#include <iterator>
#include <numeric>
#include <string>
#include <algorithm>
#include <functional>
#include <iomanip>
#include <stdexcept>
#include <limits>
#include <random>
#include <chrono>
#include <utility>
#include <type_traits>
#include <filesystem>
using namespace std;

// Text form of a path for messages and logs (UTF-8, so non-ASCII folder names survive on Windows).
inline string pathText(const filesystem::path& p) {
    auto s = p.u8string();                 // std::string in C++17, std::u8string in C++20
    return string(s.begin(), s.end());
}
