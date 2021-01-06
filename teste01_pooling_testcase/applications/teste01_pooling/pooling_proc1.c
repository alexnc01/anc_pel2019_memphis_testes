// Max Pooling

#include <api.h>
#include <stdlib.h>

void main() {

	Message msg;
	
	// TODO: melhorar isso! :-b

	int max   = 0;
	
	for (int msg_number = 0; msg_number < 10; msg_number++) {
		Receive(&msg, ativacao11);
		if (max < msg.msg[1]) max = msg.msg[1];

		Receive(&msg, ativacao12);
		if (max < msg.msg[1]) max = msg.msg[1];

		Receive(&msg, ativacao13);
		if (max < msg.msg[1]) max = msg.msg[1];

		Receive(&msg, ativacao14);
		if (max < msg.msg[1]) max = msg.msg[1];

		Receive(&msg, ativacao15);
		if (max < msg.msg[1]) max = msg.msg[1];

		Receive(&msg, ativacao16);
		if (max < msg.msg[1]) max = msg.msg[1];

		Receive(&msg, ativacao17);
		if (max < msg.msg[1]) max = msg.msg[1];

		Receive(&msg, ativacao18);
		if (max < msg.msg[1]) max = msg.msg[1];

		Receive(&msg, ativacao19);
		if (max < msg.msg[1]) max = msg.msg[1];


}

	// imprime o valor maximo

	Echo("Max Pooling #, valor:");
	Echo(itoa(max));


	exit();

}
