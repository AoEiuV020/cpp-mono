#ifndef COMMON_UTILS_H
#define COMMON_UTILS_H

#include <string>
#include <algorithm>
#include <cctype>

namespace common {

// 字符串转大写
inline std::string toUpper(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return std::toupper(c); });
    return result;
}

// 求最大值
inline int max(int a, int b) {
    return (a > b) ? a : b;
}

// 求最小值
inline int min(int a, int b) {
    return (a < b) ? a : b;
}

} // namespace common

#endif // COMMON_UTILS_H
