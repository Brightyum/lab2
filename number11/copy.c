#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>

int main(int argc, char *argv[]) {
    int fd_in, fd_out;
    char *src, *dst;
    struct stat sb;

    if (argc != 3) {
        printf("Usage: %s <source file> <destination file>\n", argv[0]);
        exit(1);
    }

    if ((fd_in = open(argv[1], O_RDONLY)) == -1) {
        perror("open src");
        exit(1);
    }

    if (fstat(fd_in, &sb) == -1) {
        perror("fstat");
        exit(1);
    }

    if (sb.st_size == 0) {
        // 대상 파일만 생성하고 종료
        fd_out = open(argv[2], O_RDWR | O_CREAT | O_TRUNC, 0644);
        if (fd_out == -1) perror("open dst");
        close(fd_out);
        close(fd_in);
        return 0;
    }
    if ((fd_out = open(argv[2], O_RDWR | O_CREAT | O_TRUNC, 0644)) == -1) {
        perror("open dst");
        exit(1);
    }

    if (ftruncate(fd_out, sb.st_size) == -1) {
        perror("ftruncate");
        exit(1);
    }

    src = mmap(NULL, sb.st_size, PROT_READ, MAP_PRIVATE, fd_in, 0);
    if (src == MAP_FAILED) {
        perror("mmap src");
        exit(1);
    }
    dst = mmap(NULL, sb.st_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd_out, 0);
    if (dst == MAP_FAILED) {
        perror("mmap dst");
        exit(1);
    }

    memcpy(dst, src, sb.st_size);

    munmap(src, sb.st_size);
    munmap(dst, sb.st_size);

    close(fd_in);
    close(fd_out);

    return 0;
}