#ifndef COMMON_C_API_H
#define COMMON_C_API_H

#ifdef __cplusplus
extern "C" {
#endif

#ifdef _WIN32
    #ifdef COMMON_EXPORTS
        #define COMMON_API __declspec(dllexport)
    #else
        #define COMMON_API __declspec(dllimport)
    #endif
#else
    #define COMMON_API __attribute__((visibility("default")))
#endif

// Logger C API
COMMON_API void* common_logger_new(const char* prefix);
COMMON_API void common_logger_delete(void* logger);
COMMON_API void common_logger_log(void* logger, const char* message);

// Utils C API
COMMON_API char* common_to_upper(const char* str);
COMMON_API int common_max(int a, int b);
COMMON_API int common_min(int a, int b);
COMMON_API void common_free_string(char* str);

#ifdef __cplusplus
}
#endif

#endif // COMMON_C_API_H
