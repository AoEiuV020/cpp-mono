#include "logger.h"

namespace common {

Logger::Logger(const std::string& prefix) : prefix(prefix) {}

std::string Logger::getCurrentTime() const {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()) % 1000;
    
    std::tm tm_buf;
    localtime_r(&time, &tm_buf);
    
    std::ostringstream oss;
    oss << std::put_time(&tm_buf, "%Y-%m-%d %H:%M:%S");
    oss << '.' << std::setfill('0') << std::setw(3) << ms.count();
    
    return oss.str();
}

void Logger::log(const std::string& message) const {
    std::cout << "[" << getCurrentTime() << "] [" << prefix << "] " 
              << message << std::endl;
}

} // namespace common
