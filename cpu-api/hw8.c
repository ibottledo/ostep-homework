#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

void pipe_or_die(int pipefd[2]) {
    if (pipe(pipefd) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }
}

int fork_or_die(void) {
    int pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }
    return pid;
}

void dup2_or_die(int oldfd, int newfd) {
    if (dup2(oldfd, newfd) == -1) {
        perror("dup2");
        exit(EXIT_FAILURE);
    }
}

void waitpid_or_die(int pid) {
    if (waitpid(pid, NULL, 0) == -1) {
        perror("waitpid");
        exit(EXIT_FAILURE);
    }
}

int main(void) {
    int pipefd[2];
    pipe_or_die(pipefd);

    // pipefd[0]  // 읽는 쪽
    // pipefd[1]  // 쓰는 쪽

    int producer = fork_or_die();
    if (producer == 0) {
        close(pipefd[0]);   // 써야 하니깐
        dup2_or_die(pipefd[1], STDOUT_FILENO);  // 표준출력이 파이프의 쓰기 쪽을 가리킴
        close(pipefd[1]);
        execlp("ls", "ls", "-1", (char *)NULL);
        perror("execlp ls");
        _exit(EXIT_FAILURE);
    }

    int consumer = fork_or_die();
    if (consumer == 0) {
        close(pipefd[1]);   // 읽어야 하니깐
        dup2_or_die(pipefd[0], STDIN_FILENO);   // 표준 입력이 파이프의 읽기 쪽을 가리킴
        close(pipefd[0]);
        execlp("wc", "wc", "-l", (char *)NULL);
        perror("execlp wc");
        _exit(EXIT_FAILURE);
    }

    close(pipefd[0]);
    close(pipefd[1]);
    waitpid_or_die(producer);
    waitpid_or_die(consumer);

    return 0;
}

// ls -1 | wc -l    // 폴더 내 항목을 한 줄씩 출력 + 줄 수를 출력 => 모든 항목의 개수 출력