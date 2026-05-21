#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
  pid_t pid;
  int pipe_fd[2]; // array to store file descriptors of pipe

  // create pipe for reading and writing
  if (pipe(pipe_fd) == -1) {
    perror("Pipe Failed");
    return EXIT_FAILURE;
  }

  // create a child process of the parent process(here it is the main thread)
  pid = fork();

  if (pid < 0) {
    perror("Fork Failed");
    return EXIT_FAILURE;
  }

  if (pid > 0) {
    close(pipe_fd[0]); // close reading end of parents

    // map a page for the parent process
    char *secret_ptr =
        mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);

    if (secret_ptr == MAP_FAILED) {
      perror("Parent Map Failed");
      return EXIT_FAILURE;
    }

    sprintf(secret_ptr, "Parent Process Data");
    printf("[Parent] Allocated new memory");

    write(pipe_fd[1], &secret_ptr, sizeof(secret_ptr));
    close(pipe_fd[1]);

    int status;
    wait(&status); // wait for child process to die 

    if (WIFSIGNALED(status)) {
      printf("\n[Parent] Proof Confirmed: Child process crashed.\n");
      printf("[Parent] Signal received: %d (SIGSEGV = 11)\n", WTERMSIG(status));
      if (WTERMSIG(status) == 11) {
        printf("[Parent] CONCLUSION: The OS successfully blocked the illegal "
               "access.\n");
      }
    } else {
      printf("[Parent] Child finished normally (Test Failed?)\n");
    }
  } else {
    close(pipe_fd[1]);
    char *target_addr;
    read(pipe_fd[0], &target_addr, sizeof(target_addr));
    close(pipe_fd[0]);
    printf("[Child]  Received target address: %p\n", (void *)target_addr);
    printf("[Child]  Attempting to read that address...\n");

    // 2. THE ILLEGAL ACCESS
    // This pointer is valid in the Parent, but UNMAPPED in the Child.
    char stolen_byte = *target_addr;

    // We should never reach here
    printf("[Child]  Success? Read: %c\n", stolen_byte);
    exit(0);
  }
  return EXIT_SUCCESS;
}
