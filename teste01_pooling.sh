#!/usr/bin/bash

### PARAMETROS #########################################

DIM_SQUARE_IMAGE=100
DIM_SQUARE_KERNEL=3
NUM_TRIOS_TAREFAS=5
SERIALIZED_KERNEL="{-1, 1, -1, 1, -1, 1, -1, 1, -1}"  # TODO: checar a codificacao de negativos! (todos signed?)

########################################################

echo KILL +++
killall -9 teste01_pooling_scenario            # encerra todos os processos atinentes a um suposto teste anterior
rm -rf $MEMPHIS_HOME/teste01_pooling_testcase  # remove a pasta do testcase
sleep 2

echo GEN  +++
memphis-gen teste01_pooling_testcase.yaml  # gera um novo testcase
sed -i "s/#define MAX_TASKS_APP               10/#define MAX_TASKS_APP               $((DIM_SQUARE_KERNEL*NUM_TRIOS_TAREFAS))/" $MEMPHIS_HOME/teste01_pooling_testcase/include/kernel_pkg.h;  # corrige o limite de tarefas por cluster no arquivo de configuração do kernel.
sleep 2

echo COPY +++
mkdir $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling
mkdir $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/extra
cp $MEMPHIS_HOME/anencodedapple.c $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/extra/anencodedapple.c;

for i in $(seq $NUM_TRIOS_TAREFAS); do
    cp $MEMPHIS_HOME/conv.c $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/conv_$i.c;
    cp $MEMPHIS_HOME/ativacao.c $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/ativacao_$i.c;
    cp $MEMPHIS_HOME/pooling.c $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/pooling_$i.c;
    
    sed -i "s/#identificador#/$i/" $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/conv_$i.c;
    sed -i "s/#dim_square_kernel#/$DIM_SQUARE_KERNEL/" $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/conv_$i.c;
    sed -i "s/#dim_square_image#/$DIM_SQUARE_IMAGE/" $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/conv_$i.c;
    sed -i "s/#a_serialized_kernel#/$SERIALIZED_KERNEL/" $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/conv_$i.c;


    sed -i "s/#identificador#/$i/" $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/ativacao_$i.c;
    sed -i "s/#dim_square_kernel#/$DIM_SQUARE_KERNEL/" $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/ativacao_$i.c;
    sed -i "s/#dim_square_image#/$DIM_SQUARE_IMAGE/" $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/ativacao_$i.c;
    

    sed -i "s/#identificador#/$i/" $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/pooling_$i.c;
    sed -i "s/#dim_square_kernel#/$DIM_SQUARE_KERNEL/" $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/pooling_$i.c;
    sed -i "s/#dim_square_image#/$DIM_SQUARE_IMAGE/" $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/pooling_$i.c;

done

sleep 2

echo APP  +++
memphis-app teste01_pooling_testcase.yaml -all teste01_pooling_scenario.yaml
sleep 2

echo RUN  +++
memphis-run teste01_pooling_testcase.yaml teste01_pooling_scenario.yaml 30
