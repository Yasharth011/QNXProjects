#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

#define NUM_CHILDREN 3   // change this for more children

int main() {
    pid_t pid;

    for (int i = 0; i < NUM_CHILDREN; i++) {
        pid = fork();   // create a new child

        if (pid < 0) {
            // fork failed
            perror("fork failed");
            return 1;
        }
        else if (pid == 0) {
            // Child process
            printf("Child %d: My PID = %d, Parent PID = %d\n",
                   i+1, getpid(), getppid());
            return 0;   // important: child should exit to avoid creating more children
        }
        else {
            // Parent process
            printf("Parent: Created child %d with PID = %d\n", i+1, pid);
        }
    }

    // Parent waits before exiting (optional)
    sleep(1);
    printf("Parent process (PID=%d) finished creating all children.\n", getpid());

    return 0;
}
