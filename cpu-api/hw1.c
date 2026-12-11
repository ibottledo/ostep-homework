#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>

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
    int x = 100;

    if (fork_or_die() == 0) {
        x += 1;
        printf("%d\n", x);
        exit(0);
    }

    wait_or_die();
    x += 10;
    printf("%d\n", x);
    return 0;
}

