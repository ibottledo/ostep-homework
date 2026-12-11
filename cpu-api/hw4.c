#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

extern char **environ;

int fork_or_die(void) {
    int pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }
    return pid;
}

void wait_or_die(void) {
    if (wait(NULL) == -1) {
        perror("wait");
        exit(EXIT_FAILURE);
    }
}

int main(void) {
    int pid = fork_or_die();

    if (pid == 0) {
        char *args[] = {"ls", NULL};

        execv("/bin/ls", args); // /bin/ls는 리눅스에서 파일·폴더 목록을 보여주는 ls 프로그램의 경로
        
        /* Replace the execv call above with one of these to try it:
        execl("/bin/ls", "ls", (char *)NULL);
        execle("/bin/ls", "ls", (char *)NULL, environ);
        execlp("ls", "ls", (char *)NULL);
        execvp("ls", args);
        execve("/bin/ls", args, environ);
        */

        perror("exec");
        _exit(EXIT_FAILURE);
    }

    wait_or_die();
    return 0;
}
