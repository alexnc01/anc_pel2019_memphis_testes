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

APP_NAME='teste04_redecompleta_lenet_serial'

INITIAL_INPUT_CLASS=1  # TODO: algarismo desejado + 1; organizar melhor
FINAL_INPUT_CLASS=1  # TODO: algarismo desejado + 1; organizar melhor
INITIAL_SAMPLE_NUMBER=9  # 1 to 20
FINAL_SAMPLE_NUMBER=9  # 1 to 20
# TIME_BETWEEN_EXPERIMENTS=9300  # time in seconds between testcases lauching. Helps to void having several MEMPHIS instances running at same time.
TIME_BETWEEN_EXPERIMENTS=3000000  # time in seconds between testcases lauching. Helps to void having several MEMPHIS instances running at same time.
DIM_SQUARE_PADDED_IMAGE=32
DIM_SQUARE_PADDED_IMAGE_PADDING=2
DIM_SQUARE_KERNEL=5
DIM_SQUARE_POOLING=2
# TIME_PER_TEST=143  # time limit for experiment execution, in milisseconds.
TIME_PER_TEST=20000000  # time limit for experiment execution, in milisseconds.
NUM_CHANNELS_PER_LAYER=(6 16 120 84 1)  # TODO: teste de C2 apenas! Voltar ao valor original, depois
POOLING_STRIDE=2
F6_NUMBER_OF_PERCEPTRONS_PER_TASK=14
OUTPUT_NUMBER_OF_PERCEPTRONS_PER_TASK=10


########################################################

printf 'launching %s...\n\n' "$APP_NAME"

echo KILL +++
killall -9 "$APP_NAME"            # encerra todos os processos atinentes a um suposto teste anterior
rm -rf $MEMPHIS_HOME/"$APP_NAME"-testcase  # remove as pastas do testcase
sleep 2

# gera o cenário
echo GEN  +++
memphis-gen $MEMPHIS_HOME/"$APP_NAME"-testcase.yaml  # gera um novo testcase
sleep 2

# copia arquivos referentes à aplicação
echo COPY +++
mkdir "$MEMPHIS_HOME"/"$APP_NAME"-testcase/applications/"$APP_NAME"
mkdir "$MEMPHIS_HOME"/"$APP_NAME"-testcase/applications/"$APP_NAME"/extra
cp "$MEMPHIS_HOME"/_inputdata/inputdata-$INITIAL_INPUT_CLASS-$INITIAL_SAMPLE_NUMBER.h "$MEMPHIS_HOME"/"$APP_NAME"-testcase/applications/"$APP_NAME"/extra/inputdata.h;
cp "$MEMPHIS_HOME"/extra/functions.c "$MEMPHIS_HOME"/"$APP_NAME"-testcase/applications/"$APP_NAME"/extra/.;
cp "$MEMPHIS_HOME"/extra/serial_weights.h "$MEMPHIS_HOME"/"$APP_NAME"-testcase/applications/"$APP_NAME"/extra/.;
cp "$MEMPHIS_HOME"/serial.c "$MEMPHIS_HOME"/"$APP_NAME"-testcase/applications/"$APP_NAME"/.;
sleep 2

########################################################


# INICIANDO A MEMPHIS

# constroi as aplicações
echo APP  +++
memphis-app "$APP_NAME"-testcase.yaml -all "$APP_NAME"-scenario.yaml
sleep 2

# finalmente, executa o cenário. 
echo RUN  +++
printf "\n\n=====================================================================================\n\n"
printf "\n\nExperimento em curso. Amostra $INITIAL_SAMPLE_NUMBER, classe $INITIAL_INPUT_CLASS\n\n"
date
printf "\n\n=====================================================================================\n\n"
memphis-run "$APP_NAME"-testcase.yaml "$APP_NAME"-scenario.yaml $TIME_PER_TEST



