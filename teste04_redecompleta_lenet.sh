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

NOME_APP='teste04_redecompleta_lenet'
DIM_SQUARE_IMAGE=100
DIM_SQUARE_KERNEL=3
NUM_APPS=1
NUM_CAMADAS_CONV=2
NUM_FILTROS_CAMADA=8

# SERIALIZED_KERNEL="{1, 1, 1, 1, 1, 1, 1, 1, 1}"  # TODO: checar a codificacao de negativos! (todos signed?)
SERIALIZED_KERNEL="{-2, -1, 0, 1, 2, 1, 0, -1, -2}"  # TODO: checar a codificacao de negativos! (todos signed?)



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
    # printf "   static_mapping:\n"           >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    # printf "     fint_0_0_0: [0,7]\n"       >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    # printf "     fint_0_0_1: [1,7]\n"       >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    # printf "     fint_0_0_2: [2,7]\n"       >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    # printf "     fint_0_0_3: [3,7]\n"       >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    # printf "     fint_0_0_4: [4,7]\n"       >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    # printf "     fint_0_0_5: [5,7]\n"       >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    # printf "     fint_0_0_6: [6,7]\n"       >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    # printf "     fint_0_0_7: [7,7]\n"       >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    # printf "     fint_0_1_0: [0,1]\n"       >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    # printf "     fint_0_1_1: [1,1]\n"       >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    # printf "     fint_0_1_2: [2,1]\n"       >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    # printf "     fint_0_1_3: [3,1]\n"       >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    # printf "     fint_0_1_4: [4,1]\n"       >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    # printf "     fint_0_1_5: [5,1]\n"       >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    # printf "     fint_0_1_6: [6,1]\n"       >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    # printf "     fint_0_1_7: [7,1]\n"       >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    # printf "     bfic_0: [1,2]\n"           >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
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
cp "$MEMPHIS_HOME"/extra/inputdata.c "$MEMPHIS_HOME"/$NOME_APP-testcase/applications/$NOME_APP/extra/inputdata.c;

# edita o arquivo bfic_extra.c
CONV0_RESULTING_SQUARE_MATRIX_FROM_POOLING_SIDE_SIZE=$((DIM_SQUARE_IMAGE - 2))
NUMBER_OF_EXPECTED_MESSAGES_PER_FILTER=$((CONV0_RESULTING_SQUARE_MATRIX_FROM_POOLING_SIDE_SIZE ** 2))

# copia e edita arquivos atinentes a kernels e "ativ-pools"
for nta in $(seq 0 $((NUM_APPS-1))); do
    for ncc in $(seq 0 $((NUM_CAMADAS_CONV-1))); do
        for nfc in $(seq 0 $((NUM_FILTROS_CAMADA-1))); do
            cp "$MEMPHIS_HOME"/filtroIntegrado_camadaC"$ncc".c "$MEMPHIS_HOME"/$NOME_APP-testcase/applications/$NOME_APP/fint_"$nta"\_"$ncc"\_"$nfc".c;
            sed -i "s/#identifier_convlayer#/$ncc/g" "$MEMPHIS_HOME"/$NOME_APP-testcase/applications/$NOME_APP/fint_"$nta"\_"$ncc"\_"$nfc".c;
            sed -i "s/#identifier_convlayer_filter#/$nfc/g" "$MEMPHIS_HOME"/$NOME_APP-testcase/applications/$NOME_APP/fint_"$nta"\_"$ncc"\_"$nfc".c;
            sed -i "s/#dim_square_kernel#/$DIM_SQUARE_KERNEL/g" "$MEMPHIS_HOME"/$NOME_APP-testcase/applications/$NOME_APP/fint_"$nta"\_"$ncc"\_"$nfc".c;
            sed -i "s/#dim_square_image#/$DIM_SQUARE_IMAGE/g" "$MEMPHIS_HOME"/$NOME_APP-testcase/applications/$NOME_APP/fint_"$nta"\_"$ncc"\_"$nfc".c;
            sed -i "s/#dimensionOfConv0ResultSide#/$CONV0_RESULTING_SQUARE_MATRIX_FROM_POOLING_SIDE_SIZE/g" "$MEMPHIS_HOME"/$NOME_APP-testcase/applications/$NOME_APP/fint_"$nta"\_"$ncc"\_"$nfc".c;
            sed -i "s/#numberOfExpectedMessages#/$NUMBER_OF_EXPECTED_MESSAGES_PER_FILTER/g" "$MEMPHIS_HOME"/$NOME_APP-testcase/applications/$NOME_APP/fint_"$nta"\_"$ncc"\_"$nfc".c;
            sed -i "s/#a_serialized_kernel#/$SERIALIZED_KERNEL/g" "$MEMPHIS_HOME"/$NOME_APP-testcase/applications/$NOME_APP/fint_"$nta"\_"$ncc"\_"$nfc".c;
            sed -i "s/#numberOfFilters#/$NUM_FILTROS_CAMADA/g" "$MEMPHIS_HOME"/$NOME_APP-testcase/applications/$NOME_APP/fint_"$nta"\_"$ncc"\_"$nfc".c;

        done
    done
done

# copia e configura camada0Serial.c
# cp $MEMPHIS_HOME/camada0Serial.c $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/l0sr.c;
# sed -i "s/#numberOfFilters#/$NUM_FILTROS_CAMADA/g" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/l0sr.c;
# sed -i "s/#dimensionOfConv0ResultSide#/$CONV0_RESULTING_SQUARE_MATRIX_FROM_POOLING_SIDE_SIZE/g" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/l0sr.c;
# sed -i "s/#numberOfExpectedMessages#/$NUMBER_OF_EXPECTED_MESSAGES_PER_FILTER/g" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/l0sr.c;
# sed -i "s/#dim_square_image#/$DIM_SQUARE_IMAGE/g" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/l0sr.c;
# sed -i "s/#dim_square_kernel#/$DIM_SQUARE_KERNEL/g" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/l0sr.c;

sleep 2

# constroi as aplicações
echo APP  +++
memphis-app $NOME_APP-testcase.yaml -all $NOME_APP-scenario.yaml
sleep 2

# finalmente, executa o cenário
echo RUN  +++
memphis-run $NOME_APP-testcase.yaml $NOME_APP-scenario.yaml 2000

printf '\n\n** Experimento em curso. Seguem logs da Memphis. **\n\n'
sleep 5

# exibe o arquivo log0x0.txt.
printf "$NOME_APP, iniciando teste...\n" > $NOME_APP-execucao.log
while [ true ]
do
  date >> $NOME_APP-execucao.log
  tail $NOME_APP-testcase/$NOME_APP-scenario/log/log0x11.txt >> $NOME_APP-execucao.log
  sleep 120
done
