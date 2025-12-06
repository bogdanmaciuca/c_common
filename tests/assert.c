#include "../common.h"

int main() {
  ASSERT(true, "I shall never be seen");
  ASSERT(false, "Hello world!");
  UNREACHABLE();
  return 0;
}

