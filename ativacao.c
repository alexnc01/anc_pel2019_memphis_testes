
void main() {

	Message msg;	
	
	msg.length = 3;
	msg.msg[0] = IDENTIFICADOR;  // identificador Ativacao
	
	for (int msg_number = 0; msg_number < 10; msg_number++) {

		msg.msg[1] = IDENTIFICADOR * 10 + msg_number; // valor
		

