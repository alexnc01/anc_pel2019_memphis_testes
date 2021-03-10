#!/usr/bin/bash

### PARAMETROS #########################################

NOME_APP='teste_mpeg_serializado'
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
    printf "     srstart: [0,1]\n"          >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
done

echo GEN  +++
memphis-gen $NOME_APP-testcase.yaml  # gera um novo testcase
sleep 2

echo COPY +++
mkdir $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP
cp $MEMPHIS_HOME/mpeg_serial/sr* $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/.;
cp $MEMPHIS_HOME/mpeg_serial/*.h $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/.;
cp $MEMPHIS_HOME/mpeg_serial/*.cfg $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/.;

printf "#define	srstart 0\n" > $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/id_tasks.h
# chmod a-w $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/id_tasks.h

sleep 2

echo APP  +++
memphis-app $NOME_APP-testcase.yaml -all $NOME_APP-scenario.yaml
# chmod a+w $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/id_tasks.h
sed -i "s/\t/ /" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/id_tasks.h;
sleep 2

echo RUN  +++
memphis-run $NOME_APP-testcase.yaml $NOME_APP-scenario.yaml 100
