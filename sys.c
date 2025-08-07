

#include "types.h"
#include "stat.h"
#include "user.h"

int main(int argc, char *argv[]) {
 

 

  for (int i = 0; i < 10; i++) {
     int seed = rand2(); // calling syscall
    printf(1, "Random number: %d\n", seed % 99); // mod if needed
  }

  exit();
}
