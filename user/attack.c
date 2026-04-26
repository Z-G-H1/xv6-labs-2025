#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"
#include "kernel/riscv.h"

char data[4096];

int is_valid_char(char c) {
  if((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ) {
    return 1;
  }
  return 0;
}

int
main(int argc, char *argv[])
{
  // Your code here.
char *p = sbrk(32 * 4096);
  // for(int i=0;i<20;i++) {
    int current_size = 0;
    for(int j=0;j<32 * 4096;j++) {
      if(is_valid_char(p[j])) {
        data[current_size++] = p[j];
      } else {
        if(p[j] == '\0' && current_size >= 6 && current_size <= 12) {
          data[current_size] = '\0';
          printf("%s\n", data);
          exit(0);
        }
        current_size = 0;
      }
    }
  // }
  exit(0);
}
