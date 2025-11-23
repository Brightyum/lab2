#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <signal.h>
#include <sys/wait.h>

#define MAX_TEXT 512

struct msgbuf {
    long mtype;
    char mtext[MAX_TEXT];
};

int main(int argc, char *argv[]) {
    key_t key;
    int qid;
    struct msgbuf msg;
    pid_t pid;
    int id; 
    if (argc != 2) {
        printf("Usage: %s <id (1 or 2)>\n", argv[0]);
        exit(1);
    }
    id = atoi(argv[1]);
    if (id != 1 && id != 2) {
        printf("ID must be 1 or 2\n");
        exit(1);
    }

    if ((key = ftok(".", 'a')) == -1) { 
        perror("ftok");
        exit(1);
    }

    if ((qid = msgget(key, IPC_CREAT | 0666)) == -1) {
        perror("msgget");
        exit(1);
    }

    printf("--- 채팅 시작 (ID: %d) ---\n", id);
    printf("'quit'을 입력하면 종료합니다.\n");

    long send_type = id;            
    long recv_type = (id == 1) ? 2 : 1; 
    pid = fork();

    if (pid == -1) {
        perror("fork");
        exit(1);
    }

    if (pid == 0) { 
        
        while (1) {
            if (msgrcv(qid, &msg, MAX_TEXT, recv_type, 0) == -1) {
                
                break;
            }
            
            if (strncmp(msg.mtext, "quit", 4) == 0) {
                printf("\n상대방이 나갔습니다.\n");
                kill(getppid(), SIGTERM); 
                break;
            }

            printf("\n[상대방]: %s[나]: ", msg.mtext);
            fflush(stdout); 
        }
        exit(0);

    } else { 
       
        while (1) {
            printf("[나]: ");
            if (fgets(msg.mtext, MAX_TEXT, stdin) == NULL) break;
            
            // 개행 문자 제거
            msg.mtext[strcspn(msg.mtext, "\n")] = '\0';

            msg.mtype = send_type; 
            if (msgsnd(qid, &msg, strlen(msg.mtext) + 1, 0) == -1) {
                perror("msgsnd");
                break;
            }

            if (strcmp(msg.mtext, "quit") == 0) {
                break;
            }
        }

        kill(pid, SIGTERM); 
        
        printf("종료합니다.\n");
        wait(NULL);
    }

    return 0;
}