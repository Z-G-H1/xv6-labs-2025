#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
#include "kernel/param.h"

char* get_filename(char *path) {
    char *p;
    for(p=path+strlen(path); p >= path && *p != '/'; p--);
    return p + 1;
}

void find(char *path, char *pattern, int do_exec, char **exec_argv, int exec_argc) {
    char buf[512], *p;
    int fd;
    struct dirent de;
    struct stat st;

    if((fd = open(path, O_RDONLY)) < 0) {
        fprintf(2, "find:cannot open %s\n", path);
        return ;
    }

    // 获取传入的path的状态信息，判断它是文件还是目录
    if(fstat(fd, &st) < 0) {
        fprintf(2, "find: cannot stat %s\n", path);
        close(fd);
        return ;
    }

    switch(st.type) {
        case T_DEVICE:
        case T_FILE:
            if(strcmp(get_filename(path), pattern) == 0) {
                // 修改匹配成功的逻辑。
                if (do_exec) {
                    char *argv[MAXARG];
                    for(int i=0;i<exec_argc;i++) {
                        argv[i] = exec_argv[i];
                    }
                    argv[exec_argc] = path;
                    argv[exec_argc + 1] = 0; // exec函数要求argv 数组以NULL结尾

                    if(fork() == 0) {
                        exec(argv[0], argv);
                        fprintf(2, "find: exec failed\n");
                        exit(1);
                    }else {
                        wait(0);
                    }
                }
                else {
                    printf("%s\n", path);
                }
            }
            break;
        case T_DIR:
            if(strlen(path) + 1 + DIRSIZ + 1 > sizeof buf){
                printf("find: path too long\n");
                break;
            }
            strcpy(buf, path);
            p = buf + strlen(buf);
            *p++ = '/';
            while(read(fd, &de, sizeof(de)) == sizeof(de)) {
                if(de.inum == 0) {
                    continue;
                }
                if(strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0)
                    continue;
                memmove(p, de.name, DIRSIZ);
                p[DIRSIZ] = 0;
                if (stat(buf, &st) < 0) {
                    printf("find: cannot stat %s\n", buf);
                    continue;
                }
                find(buf, pattern, do_exec, exec_argv, exec_argc);
            }
    }
    close(fd);
}

int main(int argc, char *argv[]) {
    if(argc < 3) {
        fprintf(2, "Usage: find path pattern\n");
        exit(1);
    }
    char *exec_argv[MAXARG];
    for(int i=0; i<argc - 4; i++) {
        exec_argv[i] = argv[i+4];
    }

    if(argc > 3 && strcmp(argv[3], "-exec") == 0) {
        find(argv[1], argv[2], 1, exec_argv, argc - 4);
    } else {
        find(argv[1], argv[2], 0, exec_argv, 0);
    }

    exit(0);
}