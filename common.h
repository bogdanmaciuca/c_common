#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#ifndef ALLOC
#define ALLOC malloc
#endif

#ifndef FREE
#define FREE free
#endif

#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"

#define STATIC_ASSERT _Static_assert

#ifdef __GNUC__
#define FUNCTION_NAME __func__
#else
#error "This platform does not support FUNCTION_NAME."
#endif

#ifndef NDEBUG

#define ASSERT_FMT_STRING                            \
  (ANSI_COLOR_RED "=== Assertion failed ===\n"       \
  ANSI_COLOR_BLUE "%s"   ANSI_COLOR_RESET ": "       \
  ANSI_COLOR_BLUE "%d"   ANSI_COLOR_RESET ": "       \
  ANSI_COLOR_BLUE "%s()" ANSI_COLOR_RESET ":\n"      \
  "%s" ANSI_COLOR_BLUE " => " ANSI_COLOR_RED "%s\n\n")

#define ASSERT(condition, message)                                                     \
  if (!(bool)(condition)) {                                                            \
    printf(ASSERT_FMT_STRING, __FILE__, __LINE__, FUNCTION_NAME, #condition, message); \
    exit(1);                                                                           \
  }
#undef ASSERT_STRING

#define UNREACHABLE()                                               \
  printf(                                                           \
    ANSI_COLOR_RED "=== Unreachable ===\n" ANSI_COLOR_RESET         \
    "This was supposed to be unreachable, yet it was reached!i\n\n" \
  );

#define DEBUG_PRINT_ERROR(message, ...) \
  printf(ANSI_COLOR_RED "Error: " ANSI_COLOR_RESET message "\n", __VA_ARGS__)

#else
#define ASSERT(condition, message)      ((void)0);
#define UNREACHABLE(condition, message) ((void)0);
#define DEBUG_PRINT_ERROR(message)
#endif // NDEBUG

#define ARR_LEN(arr) (sizeof(arr) / sizeof(arr[0]))

#define UNUSED(x) ((void)(x))

typedef uint8_t  u8;
typedef int8_t   i8;
typedef uint16_t u16;
typedef int16_t  i16;
typedef uint32_t u32;
typedef int32_t  i32;
typedef uint64_t u64;
typedef int64_t  i64;
typedef size_t   usize;
typedef float    f32;
typedef double   f64;

bool read_entire_file(const char* path, void** data, usize* size);

#ifdef COMMON_IMPL

bool read_entire_file_helper(const char* path, void** data, usize* size, const char* mode) {
  FILE* file = fopen(path, mode);
  if (file == NULL) {
    DEBUG_PRINT_ERROR("Could not open file: %s with mode %s.", path, mode);
    return false;
  }

  fseek(file, 0, SEEK_END);
  *size = ftell(file);
  fseek(file, 0, SEEK_SET);

  *data = ALLOC(*size + 1);
  usize bytes_read = fread(*data, 1, *size, file);
  ((u8*)*data)[*size] = '\0';

  if (bytes_read < *size) {
    DEBUG_PRINT_ERROR("Could only read %zu/%zu bytes from the file.", bytes_read, *size);
    return false;
  }

  return true;
}

bool read_entire_file(const char* path, void** data, usize* size) {
  return read_entire_file_helper(path, data, size, "r");
}

bool read_entire_file_binary(const char* path, void** data, usize* size) {
  return read_entire_file_helper(path, data, size, "rb");
}

#endif // COMMON_IMPL

