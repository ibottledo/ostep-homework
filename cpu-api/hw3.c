#include <stdio.h>
#include <stdlib.h>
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

void write_or_die(int fd, const void *buffer, size_t size) {
    ssize_t bytes_written = write(fd, buffer, size);
    if (bytes_written == -1) {
        perror("write");
        exit(EXIT_FAILURE);
    }
    if ((size_t)bytes_written != size) {
        fprintf(stderr, "write: incomplete write\n");
        exit(EXIT_FAILURE);
    }
}

void read_or_die(int fd, void *buffer, size_t size) {
    ssize_t bytes_read = read(fd, buffer, size);
    if (bytes_read == -1) {
        perror("read");
        exit(EXIT_FAILURE);
    }
    if ((size_t)bytes_read != size) {
        fprintf(stderr, "read: child did not send the pipe signal\n");
        exit(EXIT_FAILURE);
    }
}

// pipefd[0]  // 읽는 쪽
// pipefd[1]  // 쓰는 쪽

int main(void) {
    int pipefd[2];
    pipe_or_die(pipefd);
    int pid = fork_or_die();

    if (pid == 0) {
        close(pipefd[0]);   // 써야 하니깐 읽는 쪽을 닫음
        printf("hello\n");

        char signal = 'x';
        write_or_die(pipefd[1], &signal, 1);
        close(pipefd[1]);
        _exit(0);
    }

    close(pipefd[1]);       // 읽어야 하니깐 ...
    char signal;
    read_or_die(pipefd[0], &signal, 1);
    close(pipefd[0]);

    printf("goodbye\n");

    return 0;
}

