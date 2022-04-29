#ifndef _KERNEL_PKG_
#define _KERNEL_PKG_

#define MAX_LOCAL_TASKS             1  //max task allowed to execute into a single slave processor 
#define PAGE_SIZE                   2097152//bytes
#define MAX_TASKS_APP               169 //max number of tasks for the APPs described into testcase file

//Only used by kernel master
#define MAX_SLAVE_PROCESSORS        168    //total of slave processors for the whole mpsoc
#define MAX_CLUSTER_SLAVES          168    //total of slave processors for each cluster
#define MAX_CLUSTER_APP             168    //max of app running simultaneously into each cluster
#define XDIMENSION                  13     //mpsoc  x dimension
#define YDIMENSION                  13     //mpsoc  y dimension
#define XCLUSTER                    13     //cluster x dimension
#define YCLUSTER                    13     //cluster y dimension
#define CLUSTER_NUMBER              1     //total number of cluster
//Peripherals
#define PERIPHERALS_NUMBER          1      //max number of peripherals
#define APP_INJECTOR            0xa0000001    //This number is hot encoded (1 k bit + 3 n bits + 12 zeros + 8 x bits + 8 y bits). k bit when on enable routing to external peripheral, n bits signals the port between peripheral and PE, x bits stores the X address of PE, y bits stores the Y address of PE


//This struct stores the cluster information
typedef struct {
    int master_x;		//master x address
    int master_y;		//master y address
    int xi;				//initial x address of the cluster perimeter
    int yi;				//initial y address of the cluster perimeter
    int xf;				//final x address of the cluster perimeter
    int yf;				//final y address of the cluster perimeter
    int free_resources;	//number of free pages available into the cluster's slave processors
} ClusterInfo;

extern ClusterInfo cluster_info[CLUSTER_NUMBER];

#endif
