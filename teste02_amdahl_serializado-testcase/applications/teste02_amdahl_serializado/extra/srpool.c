// Max Pooling

#include <api.h>
#include <stdlib.h>
#include "./srconv.h"

void srpool(Message msg) {

	int max = 0;
	char buffer[8 * sizeof(int) + 1];

	for (int msg_index = 1; msg_index < DIM_SQUARE_KERNEL; msg_index++) {
		if (max < msg.msg[msg_index + 1]) max = msg.msg[msg_index + 1];
	}

		// echo the max value
		Echo("Pooling:");
		Echo(itoa(max));

}

