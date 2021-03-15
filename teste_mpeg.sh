#!/usr/bin/bash

### PARAMETROS #########################################

NOME_APP='teste_mpeg'
NUM_APPS=1

########################################################

printf "$NOME_APP\n\n"

echo KILL +++
killall -9 $NOME_APP-scenario            # encerra todos os processos atinentes a um suposto teste anterior
rm -rf $MEMPHIS_HOME/$NOME_APP-testcase  # remove a pasta do testcase
sleep 2

echo SCENARIO +++
printf " apps:\n" > $MEMPHIS_HOME/$NOME_APP-scenario.yaml
for i in $( seq 0 $((NUM_APPS-1)) ); do
    printf " - name: %s\n" $NOME_APP      >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    printf "   cluster: %d\n" $i          >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    printf "   start_time: 0\n"           >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    printf "   static_mapping:\n"         >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    printf "     start: [0,1]\n"          >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    printf "     ivlc: [0,2]\n"           >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    printf "     iquant: [1,2]\n"         >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;    
    printf "     idct: [1,1]\n"           >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    printf "     print: [1,0]\n"          >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
done

echo GEN  +++
memphis-gen $NOME_APP-testcase.yaml  # gera um novo testcase
sleep 2

echo COPY +++
mkdir $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP
cp $MEMPHIS_HOME/GAPH_exemplos/mpeg/* $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/.;
sleep 2

echo APP  +++
memphis-app $NOME_APP-testcase.yaml -all $NOME_APP-scenario.yaml
sleep 2

echo RUN  +++
memphis-run $NOME_APP-testcase.yaml $NOME_APP-scenario.yaml 1000
