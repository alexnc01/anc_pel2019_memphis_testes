#!/usr/bin/bash
# baseado em teste-mpeg

### PARAMETROS #########################################

NOME_APP='atividade_ed_20210528'
NUM_APPS=2

########################################################

printf "$NOME_APP\n\n"

echo KILL +++
killall -9 $NOME_APP-scenario            # encerra todos os processos atinentes a um suposto teste anterior
rm -rf $MEMPHIS_HOME/$NOME_APP-testcase  # remove a pasta do testcase
sleep 2

echo SCENARIO +++
printf " apps:\n" > $MEMPHIS_HOME/$NOME_APP-scenario.yaml
for i in $( seq 0 $((NUM_APPS-1)) ); do
    printf " - name: mpeg%d\n" $i         >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    printf "   cluster: 0\n"              >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    printf "   start_time: 0\n"           >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    printf " - name: prod_cons%d\n" $i    >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    printf "   cluster: 0\n"              >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    printf "   start_time: 0\n"           >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
done

# printf " - name: mpeg_serializado\n"  >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
# printf "   cluster: 0\n"              >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
# printf "   start_time: 0\n"           >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;

echo GEN  +++
memphis-gen $NOME_APP-testcase.yaml  # gera um novo testcase
sleep 2

echo COPY +++
for i in $( seq 0 $((NUM_APPS-1)) ); do
    mkdir $MEMPHIS_HOME/$NOME_APP-testcase/applications/mpeg$i
    cp $MEMPHIS_HOME/GAPH_exemplos/mpeg/* $MEMPHIS_HOME/$NOME_APP-testcase/applications/mpeg$i/.;
    mkdir $MEMPHIS_HOME/$NOME_APP-testcase/applications/prod_cons$i
    cp $MEMPHIS_HOME/GAPH_exemplos/prod_cons/* $MEMPHIS_HOME/$NOME_APP-testcase/applications/prod_cons$i/.;
done

# mkdir $MEMPHIS_HOME/$NOME_APP-testcase/applications/mpeg_serializado
# cp $MEMPHIS_HOME/mpeg_serial/*.c $MEMPHIS_HOME/$NOME_APP-testcase/applications/mpeg_serializado/.;
# cp $MEMPHIS_HOME/mpeg_serial/*.h $MEMPHIS_HOME/$NOME_APP-testcase/applications/mpeg_serializado/.;
# cp $MEMPHIS_HOME/mpeg_serial/*.cfg $MEMPHIS_HOME/$NOME_APP-testcase/applications/mpeg_serializado/.;

sleep 2

echo APP  +++
memphis-app $NOME_APP-testcase.yaml -all $NOME_APP-scenario.yaml
sleep 2

echo RUN  +++
memphis-run $NOME_APP-testcase.yaml $NOME_APP-scenario.yaml 10000
