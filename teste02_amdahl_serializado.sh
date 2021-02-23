#!/usr/bin/bash

### PARAMETROS #########################################

NOME_APP='teste02_amdahl_serializado'
DIM_SQUARE_IMAGE=30
DIM_SQUARE_KERNEL=3
NUM_APPS=1

SERIALIZED_KERNEL="{-1, 1, -1, 1, -1, 1, -1, 1, -1}"  # TODO: checar a codificacao de negativos! (todos signed?)
PE_ALOCADA="0,1"

########################################################

printf "$NOME_APP\n\n"

echo KILL +++
killall -9 $NOME_APP-scenario            # encerra todos os processos atinentes a um suposto teste anterior
rm -rf $MEMPHIS_HOME/$NOME_APP-testcase  # remove a pasta do testcase
sleep 2

echo SCENARIO +++
printf " apps:\n" > $MEMPHIS_HOME/$NOME_APP-scenario.yaml
for i in $(seq $NUM_APPS); do
    printf " - name: %s\n" $NOME_APP         >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    printf "   cluster: 0\n"                 >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    printf "   start_time: 0\n"              >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    printf "   static_mapping:\n"            >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    printf "     srconv_1: [$s]\n" $PE_ALOCADA >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
done

echo GEN  +++
memphis-gen $NOME_APP-testcase.yaml  # gera um novo testcase
sleep 2

echo COPY +++
mkdir $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP
mkdir $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/extra
cp $MEMPHIS_HOME/conv_serial/extra/anencodedapple.c $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/extra/anencodedapple.c;
cp $MEMPHIS_HOME/conv_serial/extra/srconv.h $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/extra/srconv.h;
cp $MEMPHIS_HOME/conv_serial/extra/srativ.c $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/extra/srativ.c;
cp $MEMPHIS_HOME/conv_serial/extra/srpool.c $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/extra/srpool.c;

cp $MEMPHIS_HOME/conv_serial/srconv.c $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/srconv.c;
sed -i "s/#identificador#/0/" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/extra/srconv.h;
sed -i "s/#dim_square_kernel#/$DIM_SQUARE_KERNEL/" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/extra/srconv.h;
sed -i "s/#dim_square_image#/$DIM_SQUARE_IMAGE/" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/extra/srconv.h;
sed -i "s/#a_serialized_kernel#/$SERIALIZED_KERNEL/" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/srconv.c;

sleep 2

echo APP  +++
memphis-app $NOME_APP-testcase.yaml -all $NOME_APP-scenario.yaml
sleep 2

echo RUN  +++
memphis-run $NOME_APP-testcase.yaml $NOME_APP-scenario.yaml 500
sleep 2

echo TAIL +++
tail -f $MEMPHIS_HOME/$NOME_APP-testcase/$NOME_APP-scenario/log/log0x1.txt  # modificar
