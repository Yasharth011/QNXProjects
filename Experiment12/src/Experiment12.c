#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <time.h>
#include <unistd.h>

/* Signal handler for timer expiration */
void timer_handler(int signo)
{
    printf("10 seconds elapsed. Killing the process.\n");
    exit(0);
}

int main()
{
    timer_t timerid;
    struct sigevent event;
    struct itimerspec it;
    struct sigaction sa;

    /* Install signal handler */
    sa.sa_handler = timer_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGALRM, &sa, NULL);

    /* Configure timer to send SIGALRM */
    event.sigev_notify = SIGEV_SIGNAL;
    event.sigev_signo = SIGALRM;

    /* Create timer */
    if (timer_create(CLOCK_MONOTONIC, &event, &timerid) == -1)
    {
        perror("timer_create");
        exit(EXIT_FAILURE);
    }

    /* Set timer: expires after 10 seconds, no repeat */
    it.it_value.tv_sec = 10;
    it.it_value.tv_nsec = 0;
    it.it_interval.tv_sec = 0;
    it.it_interval.tv_nsec = 0;

    if (timer_settime(timerid, 0, &it, NULL) == -1)
    {
        perror("timer_settime");
        exit(EXIT_FAILURE);
    }

    printf("Process started. Will terminate after 10 seconds...\n");

    /* Keep process alive */
    while (1)
    {
        pause();   // wait for signal
    }

    return 0;
}
