// Client
#include <stdio.h>
#include <stdlib.h>
#include <sys/neutrino.h>
#include <unistd.h>

#define PULSE_CODE_A     (_PULSE_CODE_MINAVAIL + 1)
#define PULSE_CODE_B     (_PULSE_CODE_MINAVAIL + 2)
#define PULSE_CODE_EXIT  (_PULSE_CODE_MINAVAIL + 3)

int main(int argc, char *argv[]) {

    if (argc != 3) {
        printf("Usage: %s <server_pid> <server_chid>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int pid  = atoi(argv[1]);
    int chid = atoi(argv[2]);

    // Connect to the server channel
    int coid = ConnectAttach(0, pid, chid, 0, 0);
    if (coid == -1) {
        perror("ConnectAttach");
        return EXIT_FAILURE;
    }

    printf("Client: Connected to server PID=%d CHID=%d (COID=%d)\n",
           pid, chid, coid);

    // Send Pulse A
    MsgSendPulse(coid, SIGEV_PULSE_PRIO_INHERIT, PULSE_CODE_A, 100);
    printf("Client: Sent Pulse A\n");
    sleep(1);

    // Send Pulse B
    MsgSendPulse(coid, SIGEV_PULSE_PRIO_INHERIT, PULSE_CODE_B, 200);
    printf("Client: Sent Pulse B\n");
    sleep(1);

    // Send Exit Pulse
    MsgSendPulse(coid, SIGEV_PULSE_PRIO_INHERIT, PULSE_CODE_EXIT, 999);
    printf("Client: Sent Exit Pulse\n");

    ConnectDetach(coid);

    return 0; }
