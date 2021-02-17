// Max Pooling

#include <api.h>
#include <stdlib.h>
#include "./srconv.h"

void srpool(Message *msg) {

	Message msgFromAtiv = *msg;

	Echo(":: POOLING ::");

	int max = 0;

	for (int msg_index = 1; msg_index < DIM_SQUARE_KERNEL; msg_index++) {
		if (max < msgFromAtiv.msg[msg_index + 1]) max = msgFromAtiv.msg[msg_index + 1];
	}

		// echo the max value
		Echo("Pooling:");
		Echo(itoa(max));

}

