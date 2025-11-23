#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

#define BUFSIZE 200

int main() {
    int fd1[2]; 
    int fd2[2]; 
    pid_t pid;
    char buf[BUFSIZE];

    if (pipe(fd1) == -1 || pipe(fd2) == -1) {
        perror("pipe error");
        exit(1);
    }
    pid = fork();
    if (pid == -1) {
        perror("fork error");
        exit(1);
    }
    if (pid > 0) { 
        close(fd1[0]); 
        close(fd2[1]); 

        while (1) {
            memset(buf, 0, BUFSIZE);
            printf("[Parent] 입력: ");
            if (fgets(buf, BUFSIZE, stdin) == NULL) break;
            
            if (strncmp(buf, "quit", 4) == 0) break;

            write(fd1[1], buf, strlen(buf));

            memset(buf, 0, BUFSIZE);
            int n = read(fd2[0], buf, BUFSIZE);
            if (n <= 0) break;
            
            printf("[Parent] 자식으로부터 수신: %s", buf);
        }

        close(fd1[1]);
        close(fd2[0]);
        wait(NULL);
        printf("부모 프로세스 종료\n");

    } else {         close(fd1[1]); 
        close(fd2[0]); 

        while (1) {
            memset(buf, 0, BUFSIZE);
            int n = read(fd1[0], buf, BUFSIZE);
            if (n <= 0) break; 

            printf("[Child] 부모로부터 수신: %s", buf);

            // 답장 입력
            memset(buf, 0, BUFSIZE);
            printf("[Child] 입력: ");
            if (fgets(buf, BUFSIZE, stdin) == NULL) break;
            
            write(fd2[1], buf, strlen(buf));
        }

        close(fd1[0]);
        close(fd2[1]);
        printf("자식 프로세스 종료\n");
    }

    return 0;
}