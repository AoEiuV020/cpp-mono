#ifndef STRINGLIB_PROCESSOR_H
#define STRINGLIB_PROCESSOR_H

#include "../common/logger.h"
#include <memory>
#include <string>
#include <vector>

namespace stringlib {

class StringProcessor {
private:
    std::unique_ptr<common::Logger> logger;

public:
    StringProcessor();
    
    std::string reverse(const std::string& str);
    std::string join(const std::vector<std::string>& strs, const std::string& separator);
    std::string toUpper(const std::string& str);
    int countWords(const std::string& str);
};

} // namespace stringlib

#endif // STRINGLIB_PROCESSOR_H
