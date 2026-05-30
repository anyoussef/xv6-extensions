#include "user.h"

static inline unsigned long long rdtscp(void) {
  unsigned int lo;
  unsigned int hi;
  asm volatile("rdtscp" : "=a"(lo), "=d"(hi) : : "ecx");
  return ((unsigned long long)hi << 32 | lo);
}

static void print_ull(int fd, unsigned long long n) {
  char buf[20];
  int i = 0;
  if (n == 0) {
    write(fd, "0", 1);
    return;
  }
  while (n > 0) {
    buf[i++] = '0' + (n % 10);
    n /= 10;
  }
  while (i > 0) {
    i--;
    write(fd, &buf[i], 1);
  }
}
int main(int argc, char *argv[]) {
  if (argc <= 2) {
    printf(2, "Usage: time [PROG] [OPT: INPUT]\n");
    exit();
  }

  int pid;
  unsigned long long start = rdtscp();
  pid = fork();

  if (pid < 0) {
    printf(2, "time: fork failed\n");
    exit();
  }

  if (pid == 0) {
    exec(argv[1], &argv[1]);
    printf(2, "time: exec failed\n");
    exit();
  }

  wait();
  unsigned long long end = rdtscp();

  printf(1, "%s took ", argv[1]);
  print_ull(1, end - start);
  printf(1, " cycles to run.\n");

  exit();
}
