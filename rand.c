
#include "types.h"
#include "user.h"

unsigned int a;
unsigned int c;
unsigned int m;

int Linear_random(int x) {
  return (a * x + c) % m;
}

int main(int argc, char *argv[]) {
  if (argc < 5) {
    printf(1, "Usage: %s a c m modulo\n", argv[0]);
    exit();
  }

  a = atoi(argv[1]);
  c = atoi(argv[2]);
  m = atoi(argv[3]);
  int modulo = atoi(argv[4]);

  int ar[255];
  ar[0] = 1;

  for (int i = 0; i < 245; i++) {
    ar[i + 1] = Linear_random(ar[i]);
    printf(1, "this is x[i] linear rand %d\n", ar[i + 1]);
    printf(1, "this is a random number %d\n", ar[i + 1] % modulo);
  }

  exit();
}
