#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>

void wait_or_die() {
    int rc = wait(NULL);
    assert(rc > 0);
}

int fork_or_die() {
    int rc = fork();
    assert(rc >= 0);
    return rc;
}

int main(int argc, char *argv[]) {
    int fd = open("./hw2.output", O_CREAT|O_WRONLY|O_TRUNC, S_IRWXU);

    if (fork_or_die() == 0) {
        close(STDOUT_FILENO);
        write(fd, "child\n", 6);
        close(fd);
        exit(0);
    }

    wait_or_die();
    
    write(fd, "parent\n", 6);
    close(fd);

    return 0;
}

