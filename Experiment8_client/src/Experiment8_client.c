// client.c

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/neutrino.h>
#include <process.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include "msg_def.h"
#include <string.h>

int main(int argc, char *argv[]) {
	int coid; //Connection ID to server
	cksum_msg_t msg;
	int incoming_checksum; //space for server's reply
	int status; //status return value used for MsgSend
	int server_pid; //server's process ID
	int server_chid; //server's channel ID

//	if (argc != 4)
//	{
//		printf("ERROR: This program must be started with commandline arguments, for example:\n\n");
//		printf("   client 482834 1 abcdefghi    \n\n");
//		printf(" 1st arg(482834): server's pid\n");
//		printf(" 2nd arg(1): server's chid\n");
//		printf(" 3rd arg(abcdefghi): string to send to server\n"); //to make it
//		//easy, let's not bother handling spaces
//		exit(EXIT_FAILURE);
//	}

//	server_pid = atoi(argv[1]);
//	server_chid = atoi(argv[2]);

//	printf("attempting to establish connection with server pid: %d, chid %d\n", server_pid,
//			server_chid);

	//PUT CODE HERE to establish a connection to the server's channel, store the
	//connection id in the variable 'coid'
	//coid = ConnectAttach(0, server_pid, server_chid, _NTO_SIDE_CHANNEL, 0);
	coid = name_open("myserver", 0);
	if (coid == -1) { //was there an error attaching to server?
		perror("ConnectAttach"); //look up error code and print
		exit(EXIT_FAILURE);
	}

	msg.msg_type = CKSUM_MSG_TYPE;
	strlcpy(msg.string_to_cksum, "Hai", sizeof(msg.string_to_cksum));
	printf("Sending string: %s\n", msg.string_to_cksum);

	status = MsgSendPulse(coid, -1, 3, 0xdeadc0de);
	if (status == -1) {
		perror("MsgSendPulse");
	}

	//PUT CODE HERE to send message to server and get the reply
	status = MsgSend(coid, &msg,
			sizeof(msg.msg_type) + strlen(msg.string_to_cksum) + 1,
			&incoming_checksum, sizeof(incoming_checksum));
	if (status == -1) { //was there an error sending to server?
		perror("MsgSend");
		exit(EXIT_FAILURE);
	}

	printf("received checksum=%d from server\n", incoming_checksum);
	printf("MsgSend return status: %d\n", status);

	name_close(coid);
	return EXIT_SUCCESS;
}
