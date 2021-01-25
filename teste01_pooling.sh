#!/usr/bin/bash

### PARAMETROS #########################################

NOME_APP='teste01_pooling'
DIM_SQUARE_IMAGE=100
DIM_SQUARE_KERNEL=3
NUM_TRIOS_TAREFAS_POR_APP=1
NUM_APPS=21

SERIALIZED_KERNEL="{-1, 1, -1, 1, -1, 1, -1, 1, -1}"  # TODO: checar a codificacao de negativos! (todos signed?)

########################################################

printf "$NOME_APP\n\n"

echo KILL +++
killall -9 $NOME_APP-scenario            # encerra todos os processos atinentes a um suposto teste anterior
rm -rf $MEMPHIS_HOME/$NOME_APP-testcase  # remove a pasta do testcase
sleep 2

echo SCENARIO +++
printf " apps:\n" > $MEMPHIS_HOME/$NOME_APP-scenario.yaml
for i in $(seq $NUM_APPS); do
    printf " - name: %s\n" $NOME_APP      >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    printf "   cluster: 0\n"              >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    printf "   start_time: 0\n"           >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    printf "   # static_mapping:\n"       >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    printf "     # conv_1: [ , ]\n"       >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    printf "     # ativacao_1: [ , ]\n"   >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    printf "     # pooling_1: [ , ]\n"    >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
done

echo GEN  +++
memphis-gen $NOME_APP-testcase.yaml  # gera um novo testcase
sleep 2

echo COPY +++
mkdir $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP
mkdir $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/extra
cp $MEMPHIS_HOME/anencodedapple.c $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/extra/anencodedapple.c;

for i in $(seq $NUM_TRIOS_TAREFAS_POR_APP); do
    cp $MEMPHIS_HOME/conv.c $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/conv_$i.c;
    cp $MEMPHIS_HOME/ativacao.c $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/ativacao_$i.c;
    cp $MEMPHIS_HOME/pooling.c $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/pooling_$i.c;
    
    sed -i "s/#identificador#/$i/" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/conv_$i.c;
    sed -i "s/#dim_square_kernel#/$DIM_SQUARE_KERNEL/" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/conv_$i.c;
    sed -i "s/#dim_square_image#/$DIM_SQUARE_IMAGE/" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/conv_$i.c;
    sed -i "s/#a_serialized_kernel#/$SERIALIZED_KERNEL/" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/conv_$i.c;


    sed -i "s/#identificador#/$i/" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/ativacao_$i.c;
    sed -i "s/#dim_square_kernel#/$DIM_SQUARE_KERNEL/" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/ativacao_$i.c;
    sed -i "s/#dim_square_image#/$DIM_SQUARE_IMAGE/" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/ativacao_$i.c;
    

    sed -i "s/#identificador#/$i/" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/pooling_$i.c;
    sed -i "s/#dim_square_kernel#/$DIM_SQUARE_KERNEL/" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/pooling_$i.c;
    sed -i "s/#dim_square_image#/$DIM_SQUARE_IMAGE/" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/pooling_$i.c;

done

sleep 2

echo APP  +++
memphis-app $NOME_APP-testcase.yaml -all $NOME_APP-scenario.yaml
sleep 2

echo RUN  +++
memphis-run $NOME_APP-testcase.yaml $NOME_APP-scenario.yaml 100
