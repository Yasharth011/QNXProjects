#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

int main(void) {
  while (1) {
    puts("Main thread sleeping...");
    if (delay(2000) != 0)
      puts("Error");
  }
  return EXIT_SUCCESS;
}
