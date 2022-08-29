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
FINAL_INPUT_CLASS=10  # TODO: algarismo desejado + 1; organizar melhor
INITIAL_SAMPLE_NUMBER=1  # 1 to 20
FINAL_SAMPLE_NUMBER=20  # 1 to 20
TIME_BETWEEN_EXPERIMENTS=480  # time in seconds between testcases lauching. Helps to void having several MEMPHIS instances running at same time.
DIM_SQUARE_PADDED_IMAGE=32
DIM_SQUARE_PADDED_IMAGE_PADDING=2
DIM_SQUARE_KERNEL=5
DIM_SQUARE_POOLING=2
TIME_PER_TEST=330  # time limit for experiment execution, in milisseconds.
NUM_CHANNELS_PER_LAYER=(6 16 120 84 1)  # TODO: teste de C2 apenas! Voltar ao valor original, depois
POOLING_STRIDE=2
F6_NUMBER_OF_PERCEPTRONS_PER_TASK=14
OUTPUT_NUMBER_OF_PERCEPTRONS_PER_TASK=10


########################################################

for class in $(seq $INITIAL_INPUT_CLASS $FINAL_INPUT_CLASS); do
    for sample in $(seq $INITIAL_SAMPLE_NUMBER $FINAL_SAMPLE_NUMBER); do

        printf 'launching %s...\n\n' "$MEMPHIS_HOME/"$APP_NAME"-$class-$sample"
    
        # configura o cenário
        echo SCENARIO +++
        printf "apps:\n"                                                        >  $MEMPHIS_HOME/"$APP_NAME"-$class-$sample-scenario.yaml
        printf "  - name: %s\n" "$APP_NAME"-$class-$sample                      >> $MEMPHIS_HOME/"$APP_NAME"-$class-$sample-scenario.yaml ;
        printf "    cluster: 0\n"                                               >> $MEMPHIS_HOME/"$APP_NAME"-$class-$sample-scenario.yaml ;
        printf "    start_time_ms: 0"                                           >> $MEMPHIS_HOME/"$APP_NAME"-$class-$sample-scenario.yaml ;

        # gera o testcase
        echo GEN  +++
        cp $MEMPHIS_HOME/$APP_NAME-testcase.yaml $MEMPHIS_HOME/"$APP_NAME"-$class-$sample-testcase.yaml
        memphis-gen $MEMPHIS_HOME/"$APP_NAME"-$class-$sample-testcase.yaml  # gera um novo testcase

        # copia arquivos referentes à aplicação
        echo COPY +++
        mkdir $MEMPHIS_HOME/"$APP_NAME"-$class-$sample-testcase/applications/"$APP_NAME"-$class-$sample
        mkdir $MEMPHIS_HOME/"$APP_NAME"-$class-$sample-testcase/applications/"$APP_NAME"-$class-$sample/extra
        cp $MEMPHIS_HOME/_inputdata/inputdata-$INITIAL_INPUT_CLASS-$INITIAL_SAMPLE_NUMBER.h $MEMPHIS_HOME/"$APP_NAME"-$class-$sample-testcase/applications/"$APP_NAME"-$class-$sample/extra/inputdata.h;
        cp $MEMPHIS_HOME/extra/functions.c $MEMPHIS_HOME/"$APP_NAME"-$class-$sample-testcase/applications/"$APP_NAME"-$class-$sample/extra/.;
        cp $MEMPHIS_HOME/extra/serial_weights.h $MEMPHIS_HOME/"$APP_NAME"-$class-$sample-testcase/applications/"$APP_NAME"-$class-$sample/extra/.;
        cp $MEMPHIS_HOME/serial.c $MEMPHIS_HOME/"$APP_NAME"-$class-$sample-testcase/applications/"$APP_NAME"-$class-$sample/.;

        ########################################################


        # INICIANDO A MEMPHIS

        # constroi as aplicações
        echo APP  +++
        memphis-app $MEMPHIS_HOME/"$APP_NAME"-$class-$sample-testcase.yaml -all $MEMPHIS_HOME/"$APP_NAME"-$class-$sample-scenario.yaml
        sleep 2

        # finalmente, executa o cenário. 
        echo RUN  +++
        printf "\n\n=====================================================================================\n\n"
        printf "\n\nExperimento em curso. Amostra $INITIAL_SAMPLE_NUMBER, classe $INITIAL_INPUT_CLASS\n\n"
        date
        printf "\n\n=====================================================================================\n\n"
        memphis-run $MEMPHIS_HOME/"$APP_NAME"-$class-$sample-testcase.yaml $MEMPHIS_HOME/"$APP_NAME"-$class-$sample-scenario.yaml $TIME_PER_TEST
        
        sleep 10
        while ! tail -n 1 $MEMPHIS_HOME/"$APP_NAME"-$class-$sample-testcase/"$APP_NAME"-$class-$sample-scenario/log/log0x1.txt | grep -q 'terminated'
            do
                sleep 10
            done

        echo KILL +++
        killall -9 $MEMPHIS_HOME/"$APP_NAME"-$class-$sample
        pkill -9 -f Memphis
        zip -9r $MEMPHIS_HOME/_resultados/"$APP_NAME"-$class-$sample-testcase.zip $MEMPHIS_HOME/"$APP_NAME"-$class-$sample-testcase
        rm -rf $MEMPHIS_HOME/"$APP_NAME"-$class-$sample-testcase
        rm -rf $MEMPHIS_HOME/applications/$MEMPHIS_HOME/"$APP_NAME"-$class-$sample
        rm $MEMPHIS_HOME/"$APP_NAME"-$class-$sample-scenario.yaml # remove antigos arquivos de scenario
        rm $MEMPHIS_HOME/"$APP_NAME"-$class-$sample-testcase.yaml # remove especificação antiga de testcase

    done
done




