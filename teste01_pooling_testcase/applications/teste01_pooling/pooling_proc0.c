// Max Pooling

#include <api.h>
#include <stdlib.h>

void main() {

	Message msg;
	
	// TODO: melhorar isso! :-b

	int max   = 0;
	
	for (int msg_number = 0; msg_number < 10; msg_number++) {
		Receive(&msg, ativacao01);
		if (max < msg.msg[1]) max = msg.msg[1];

		Receive(&msg, ativacao02);
		if (max < msg.msg[1]) max = msg.msg[1];

		Receive(&msg, ativacao03);
		if (max < msg.msg[1]) max = msg.msg[1];

		Receive(&msg, ativacao04);
		if (max < msg.msg[1]) max = msg.msg[1];

		Receive(&msg, ativacao05);
		if (max < msg.msg[1]) max = msg.msg[1];

		Receive(&msg, ativacao06);
		if (max < msg.msg[1]) max = msg.msg[1];

		Receive(&msg, ativacao07);
		if (max < msg.msg[1]) max = msg.msg[1];

		Receive(&msg, ativacao08);
		if (max < msg.msg[1]) max = msg.msg[1];

		Receive(&msg, ativacao09);
		if (max < msg.msg[1]) max = msg.msg[1];


}

	// imprime o valor maximo

	Echo("Max Pooling #, valor:");
	Echo(itoa(max));


	exit();

}
