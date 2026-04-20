#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int is_separator(char c) {
    if(c == '-' || c == '\r' || c == '\n' || c == '\t' || c == '.' || c == '/'
            || c == ',' || c == '"' || c == '^'){
        return 1;
    }
    return 0;
}


int main(int argc, char *argv[]) {
    char buf[512];
    if(argc < 2) {
        fprintf(2, "sixfive: sixfive filename\n");
        exit(1);
    }
    
    for(int j=1; j<argc; j++) {
        int fd = 0, current_val = 0, has_digit = 0, is_valid_seq = 1, n;
        if((fd = open(argv[j], O_RDONLY)) < 0) {
            fprintf(2, "sixfive: cannot open %s\n", argv[j]);
            exit(1);
        }

        while((n = read(fd, buf, sizeof(buf)))) {
            for(int i=0; i<n; i++) {
                if(buf[i] >= '0' && buf[i] <= '9') {
                    if(is_valid_seq) {
                        current_val = current_val * 10 + (buf[i] - '0');
                        has_digit = 1;
                    }
                } else if(is_separator(buf[i])) {
                    if(is_valid_seq && has_digit) {
                        if(current_val % 5 == 0 || current_val % 6 == 0) {
                            printf("%d\n", current_val);
                        }
                        current_val = 0;
                        has_digit = 0;

                    }
                    is_valid_seq = 1;
                } else {
                    is_valid_seq = 0;
                }
            }
        }

        if(is_valid_seq && has_digit) {
            if(current_val % 5 == 0 || current_val % 6 == 0) {
                printf("%d\n", current_val);
            }
        }

        // 检查读取是否发生错误
        if(n < 0) {
            fprintf(2, "sixfive: read error\n");
            close(fd);
            exit(1);
        }

        close(fd);
    }
    exit(0);
}