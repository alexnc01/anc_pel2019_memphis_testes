#!/usr/bin/bash

### PARAMETROS #########################################

NOME_APP='apresentacao_20210728'
NUM_APPS=6

########################################################

printf "$NOME_APP\n\n"

echo KILL +++
killall -9 $NOME_APP-scenario            # encerra todos os processos atinentes a um suposto teste anterior
rm -rf $MEMPHIS_HOME/$NOME_APP-testcase  # remove a pasta do testcase
sleep 2

# configura o cenário
echo SCENARIO +++
printf " apps:\n" > $MEMPHIS_HOME/$NOME_APP-scenario.yaml
for i in $(seq 0 $((NUM_APPS-1))); do
    printf " - name: %s\n" $NOME_APP      >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    printf "   cluster: 0\n"              >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    printf "   start_time: 0\n"           >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
done

# gera o cenário
echo GEN  +++
memphis-gen $NOME_APP-testcase.yaml  # gera um novo testcase
sleep 2

# copia arquivos referentes à aplicação
echo COPY +++
mkdir $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP
cp $MEMPHIS_HOME/GAPH_exemplos/mpeg/* $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/.

# constroi as aplicações
echo APP  +++
memphis-app $NOME_APP-testcase.yaml -all $NOME_APP-scenario.yaml
sleep 2

# finalmente, executa o cenário
echo RUN  +++
memphis-run $NOME_APP-testcase.yaml $NOME_APP-scenario.yaml 2000
