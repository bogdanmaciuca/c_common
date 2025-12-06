#define COMMON_IMPL
#include "../common.h"

int main() {
  char* data;
  usize size;

  bool result = read_entire_file("files.c", (void**)&data, &size);
  ASSERT(result, "read_entire_file() failed!");
  printf("File: %s\n\n", data);

  result = read_entire_file_binary("files.c", (void**)&data, &size);
  ASSERT(result, "read_entire_file_binary() failed!");
  printf("Binary file: %s\n\n", data);

  return 0;
}

