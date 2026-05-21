// Server
#include <stdio.h>
#include <stdlib.h>
#include <sys/neutrino.h>
#include <sys/dispatch.h>
#include <unistd.h>

#define PULSE_CODE_A     (_PULSE_CODE_MINAVAIL + 1)
#define PULSE_CODE_B     (_PULSE_CODE_MINAVAIL + 2)
#define PULSE_CODE_EXIT  (_PULSE_CODE_MINAVAIL + 3)

int main() {
    int chid;
    struct _pulse pulse;
    int rcvid;

    // Create a channel
    chid = ChannelCreate(0);
    if (chid == -1) {
        perror("ChannelCreate");
        return EXIT_FAILURE;
    }

    printf("Server Started\n");
    printf("Server: PID = %d, Channel ID = %d\n", getpid(), chid);

    while (1) {
        // Wait for a message or pulse
        rcvid = MsgReceive(chid, &pulse, sizeof(pulse), NULL);

        if (rcvid == 0) {
            // A pulse received
            printf("Server: Received pulse. Code=%d, Value=%d\n",
                   pulse.code, pulse.value.sival_int);

            switch (pulse.code) {
            case PULSE_CODE_A:
                printf("Server: Handling Pulse A\n");
                break;

            case PULSE_CODE_B:
                printf("Server: Handling Pulse B\n");
                break;

            case PULSE_CODE_EXIT:
                printf("Server: Exit pulse received. Shutting down.\n");
                return 0;

            default:
                printf("Server: Unknown pulse code.\n");
                break;
            }
        }
        else if (rcvid > 0) {
            // If a message comes (not used here)
            printf("Server: Received a message (not pulse)\n");
            MsgReply(rcvid, EOK, NULL, 0);
        }
        else {
            perror("MsgReceive");
            break;
        }
    }

    return 0;
}
