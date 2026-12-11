#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int waitpid_or_die(int child_pid) {
    int rc = waitpid(child_pid, NULL, 0);
    assert(rc == child_pid);
    return rc;
}

int fork_or_die() {
    int rc = fork();
    assert(rc >= 0);
    return rc;
}

int main(void) {
    int x = 100;
    int pid1 = fork_or_die();

    if (pid1 == 0) {
        x += 1;
        printf("%d\n", x);
        exit(0);
    }

    int pid2 = fork_or_die();

    if (pid2 == 0) {
        sleep(1);
        x += 2;
        printf("%d\n", x);
        exit(0);
    }

    waitpid_or_die(pid1);

    x += 10;
    printf("%d\n", x);

    waitpid_or_die(pid2);   // 두 자식의 실행순서는 랜덤
    
    return 0;
}

