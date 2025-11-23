#include "processor.h"
#include "../common/utils.h"
#include <algorithm>
#include <sstream>

namespace stringlib {

StringProcessor::StringProcessor() {
    logger = std::make_unique<common::Logger>("StringLib");
}

std::string StringProcessor::reverse(const std::string& str) {
    std::ostringstream oss;
    oss << "反转字符串: \"" << str << "\"";
    logger->log(oss.str());
    
    std::string result = str;
    std::reverse(result.begin(), result.end());
    
    oss.str("");
    oss << "反转结果: \"" << result << "\"";
    logger->log(oss.str());
    
    return result;
}

std::string StringProcessor::join(const std::vector<std::string>& strs, 
                                   const std::string& separator) {
    std::ostringstream oss;
    oss << "连接字符串，分隔符: \"" << separator << "\"";
    logger->log(oss.str());
    
    std::string result;
    for (size_t i = 0; i < strs.size(); i++) {
        result += strs[i];
        if (i < strs.size() - 1) {
            result += separator;
        }
    }
    
    oss.str("");
    oss << "连接结果: \"" << result << "\"";
    logger->log(oss.str());
    
    return result;
}

std::string StringProcessor::toUpper(const std::string& str) {
    std::ostringstream oss;
    oss << "转换为大写: \"" << str << "\"";
    logger->log(oss.str());
    
    std::string result = common::toUpper(str);
    
    oss.str("");
    oss << "转换结果: \"" << result << "\"";
    logger->log(oss.str());
    
    return result;
}

int StringProcessor::countWords(const std::string& str) {
    std::ostringstream oss;
    oss << "统计单词数: \"" << str << "\"";
    logger->log(oss.str());
    
    std::istringstream iss(str);
    std::string word;
    int count = 0;
    
    while (iss >> word) {
        count++;
    }
    
    oss.str("");
    oss << "单词数: " << count;
    logger->log(oss.str());
    
    return count;
}

} // namespace stringlib
