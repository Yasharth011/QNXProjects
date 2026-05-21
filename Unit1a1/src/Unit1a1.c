#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

int main(void) {
    pid_t pid;
    pthread_t tid;

    /* Get process and thread IDs */
    pid = getpid();
    tid = pthread_self();

    printf("=== QNX Process Information ===\n");
    printf("Process ID (PID) : %d\n", pid);
    printf("Thread ID  (TID) : %lu\n", (unsigned long)tid);

    printf("\n=== Address Space Information ===\n");
    printf("This program runs in protected USER address space.\n");
    printf("Direct hardware access is not permitted without kernel privileges.\n");

    return 0;
}
