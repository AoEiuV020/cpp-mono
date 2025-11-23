#include "c_api.h"
#include "logger.h"
#include "utils.h"
#include <cstring>

// Logger C API Implementation
void* common_logger_new(const char* prefix) {
    return new common::Logger(prefix);
}

void common_logger_delete(void* logger) {
    delete static_cast<common::Logger*>(logger);
}

void common_logger_log(void* logger, const char* message) {
    static_cast<common::Logger*>(logger)->log(message);
}

// Utils C API Implementation
char* common_to_upper(const char* str) {
    std::string result = common::toUpper(str);
    char* c_str = new char[result.length() + 1];
    std::strcpy(c_str, result.c_str());
    return c_str;
}

int common_max(int a, int b) {
    return common::max(a, b);
}

int common_min(int a, int b) {
    return common::min(a, b);
}

void common_free_string(char* str) {
    delete[] str;
}
