#ifndef _MEMPHIS_PKG_
#define _MEMPHIS_PKG_

#define PAGE_SIZE_BYTES           131072
#define MEMORY_SIZE_BYTES      524288
#define N_PE_X              1
#define N_PE_Y              2
#define N_PE                2

//Peripheral Position
#define APP_INJECTOR			1

const int pe_type[N_PE] = {1, 0};
const char io_port[N_PE]= {5, 1};

#endif
