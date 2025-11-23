#ifndef STRINGLIB_C_API_H
#define STRINGLIB_C_API_H

#ifdef __cplusplus
extern "C" {
#endif

#ifdef _WIN32
    #ifdef STRINGLIB_EXPORTS
        #define STRINGLIB_API __declspec(dllexport)
    #else
        #define STRINGLIB_API __declspec(dllimport)
    #endif
#else
    #define STRINGLIB_API __attribute__((visibility("default")))
#endif

// StringProcessor C API
STRINGLIB_API void* stringlib_processor_new();
STRINGLIB_API void stringlib_processor_delete(void* processor);
STRINGLIB_API char* stringlib_processor_reverse(void* processor, const char* str);
STRINGLIB_API char* stringlib_processor_join(void* processor, const char** strs, int count, const char* separator);
STRINGLIB_API char* stringlib_processor_to_upper(void* processor, const char* str);
STRINGLIB_API int stringlib_processor_count_words(void* processor, const char* str);
STRINGLIB_API void stringlib_free_string(char* str);

#ifdef __cplusplus
}
#endif

#endif // STRINGLIB_C_API_H
