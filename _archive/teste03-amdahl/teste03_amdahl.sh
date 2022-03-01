#!/usr/bin/bash

printf ' _   _ _____ ____     _       ____  _____ _\n'
printf '| | | | ____|  _ \   | |     |  _ \| ____| |\n'
printf '| | | |  _| | |_) |  | |_____| |_) |  _| | | \n'
printf '| |_| | |___|  _ < |_| |_____|  __/| |___| |___\n'
printf ' \___/|_____|_| \_\___/      |_|   |_____|_____|\n'


# cria um ambiente Python 2.7 via conda, para a execução da Memphis.
# conda create -y -n memphis-testes python=2.7
# source /home/alexnc/anaconda3/bin/activate memphis-testes
# conda install -y pyaml

### PARAMETROS #########################################

NOME_APP='teste03_amdahl'
DIM_SQUARE_IMAGE=100
DIM_SQUARE_KERNEL=3
NUM_APPS=1




########################################################

printf 'launching %s...\n\n' "$NOME_APP"

echo KILL +++
killall -9 $NOME_APP-scenario            # encerra todos os processos atinentes a um suposto teste anterior
rm -rf $MEMPHIS_HOME/$NOME_APP-testcase  # remove a pasta do testcase
sleep 2
sleep 2

# configura o cenário
echo SCENARIO +++
printf " apps:\n" > $MEMPHIS_HOME/$NOME_APP-scenario.yaml
for i in $(seq 0 $((NUM_APPS-1))); do
    printf " - name: %s\n" $NOME_APP      >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    printf "   cluster: 0\n"              >> "$MEMPHIS_HOME"/$NOME_APP-scenario.yaml ;
    printf "   start_time: 0\n"           >> "$MEMPHIS_HOME"/$NOME_APP-scenario.yaml ;
done

# gera o cenário
echo GEN  +++
memphis-gen $NOME_APP-testcase.yaml  # gera um novo testcase
sleep 2

# copia arquivos referentes à aplicação
echo COPY +++
mkdir "$MEMPHIS_HOME"/$NOME_APP-testcase/applications/$NOME_APP

# copia e configura arquivos extras atinentes às aplicações
mkdir "$MEMPHIS_HOME"/$NOME_APP-testcase/applications/$NOME_APP/extra
cp "$MEMPHIS_HOME"/teste03-serial.c "$MEMPHIS_HOME"/$NOME_APP-testcase/applications/$NOME_APP/.;
cp "$MEMPHIS_HOME"/extra/inputdata.c "$MEMPHIS_HOME"/$NOME_APP-testcase/applications/$NOME_APP/extra/inputdata.c;

# edita o arquivo bfic_extra.c
# CONV0_RESULTING_SQUARE_MATRIX_FROM_POOLING_SIDE_SIZE=$((DIM_SQUARE_IMAGE - 2))
# NUMBER_OF_EXPECTED_MESSAGES_PER_FILTER=$((CONV0_RESULTING_SQUARE_MATRIX_FROM_POOLING_SIDE_SIZE ** 2))

sleep 2

# constroi as aplicações
echo APP  +++
memphis-app $NOME_APP-testcase.yaml -all $NOME_APP-scenario.yaml
sleep 2

# finalmente, executa o cenário
echo RUN  +++
memphis-run $NOME_APP-testcase.yaml $NOME_APP-scenario.yaml 99999

printf '\n\n** Experimento em curso. Seguem logs da Memphis. **\n\n'
sleep 5

# exibe o arquivo log_tasks_full.txt na console, progressivamente.
tail -f $NOME_APP-testcase/$NOME_APP-scenario/log_tasks_full.txt
