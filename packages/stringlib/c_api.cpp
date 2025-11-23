#include "c_api.h"
#include "processor.h"
#include <cstring>

void* stringlib_processor_new() {
    return new stringlib::StringProcessor();
}

void stringlib_processor_delete(void* processor) {
    delete static_cast<stringlib::StringProcessor*>(processor);
}

char* stringlib_processor_reverse(void* processor, const char* str) {
    std::string result = static_cast<stringlib::StringProcessor*>(processor)->reverse(str);
    char* c_str = new char[result.length() + 1];
    std::strcpy(c_str, result.c_str());
    return c_str;
}

char* stringlib_processor_join(void* processor, const char** strs, int count, const char* separator) {
    std::vector<std::string> vec;
    for (int i = 0; i < count; i++) {
        vec.push_back(strs[i]);
    }
    
    std::string result = static_cast<stringlib::StringProcessor*>(processor)->join(vec, separator);
    char* c_str = new char[result.length() + 1];
    std::strcpy(c_str, result.c_str());
    return c_str;
}

char* stringlib_processor_to_upper(void* processor, const char* str) {
    std::string result = static_cast<stringlib::StringProcessor*>(processor)->toUpper(str);
    char* c_str = new char[result.length() + 1];
    std::strcpy(c_str, result.c_str());
    return c_str;
}

int stringlib_processor_count_words(void* processor, const char* str) {
    return static_cast<stringlib::StringProcessor*>(processor)->countWords(str);
}

void stringlib_free_string(char* str) {
    delete[] str;
}
