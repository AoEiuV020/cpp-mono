#ifndef COMMON_LOGGER_H
#define COMMON_LOGGER_H

#include <string>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <ctime>

namespace common {

class Logger {
private:
    std::string prefix;

public:
    explicit Logger(const std::string& prefix);
    
    void log(const std::string& message) const;

private:
    std::string getCurrentTime() const;
};

} // namespace common

#endif // COMMON_LOGGER_H
