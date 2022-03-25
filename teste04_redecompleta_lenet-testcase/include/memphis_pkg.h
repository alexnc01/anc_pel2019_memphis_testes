#ifndef _MEMPHIS_PKG_
#define _MEMPHIS_PKG_

#define PAGE_SIZE_BYTES           1048576
#define MEMORY_SIZE_BYTES      2097152
#define N_PE_X              5
#define N_PE_Y              5
#define N_PE                25

//Peripheral Position
#define APP_INJECTOR			5

const int pe_type[N_PE] = {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
const char io_port[N_PE]= {5, 5, 5, 5, 5, 1, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5};

#endif
