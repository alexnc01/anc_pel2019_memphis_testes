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

APP_NAME='teste04_redecompleta_lenet'
NUM_APPS=1
DIM_SQUARE_PADDED_IMAGE=32
DIM_SQUARE_PADDED_IMAGE_PADDING=2
DIM_SQUARE_KERNEL=5
DIM_SQUARE_POOLING=2
#NUM_CHANNELS_PER_LAYER=(6 16 120)
NUM_CHANNELS_PER_LAYER=(6 16 120 84 1)  # TODO: teste de C2 apenas! Voltar ao valor original, depois
POOLING_STRIDE=2
# SERIALIZED_KERNEL="{-3, -2, -1, 0, 1, 2, 3, 2, 1, 0, -1, -2, -3, -2, -1, 0, 1, 2, 3, 2, 1, 0, -1, -2, -3}"  # TODO: checar a codificacao de negativos! (todos signed?)
SERIALIZED_KERNEL="{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}"  # TODO: checar a codificacao de negativos! (todos signed?)
F6_NUMBER_OF_PERCEPTRONS_PER_TASK=14
OUTPUT_NUMBER_OF_PERCEPTRONS_PER_TASK=10


########################################################

printf 'launching %s...\n\n' "$APP_NAME"

echo KILL +++
killall -9 $APP_NAME-scenario            # encerra todos os processos atinentes a um suposto teste anterior
rm -rf $MEMPHIS_HOME/$APP_NAME-testcase  # remove a pasta do testcase
sleep 2
sleep 2

# configura o cenário
echo SCENARIO +++
printf " apps:\n" > $MEMPHIS_HOME/$APP_NAME-scenario.yaml
for i in $(seq 0 $((NUM_APPS-1))); do
    printf " - name: %s\n" $APP_NAME      >> $MEMPHIS_HOME/$APP_NAME-scenario.yaml ;
    printf "   cluster: 0\n"              >> "$MEMPHIS_HOME"/$APP_NAME-scenario.yaml ;
    printf "   start_time: 0\n"           >> "$MEMPHIS_HOME"/$APP_NAME-scenario.yaml ;
done

# gera o cenário
echo GEN  +++
memphis-gen $APP_NAME-testcase.yaml  # gera um novo testcase
sleep 2

# copia arquivos referentes à aplicação
echo COPY +++
mkdir "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME

# copia e configura arquivos extras atinentes às aplicações
mkdir "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/extra
cp "$MEMPHIS_HOME"/extra/inputdata.c "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/extra/inputdata.c;
cp "$MEMPHIS_HOME"/extra/functions.c "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/extra/functions.c;
cp -r "$MEMPHIS_HOME"/extra/weights "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/extra/weights;

# edita o arquivo bfic_extra.c
CONV0_RESULTING_SQUARE_MATRIX_FROM_POOLING_SIDE_SIZE=$((DIM_SQUARE_PADDED_IMAGE - 2))
NUMBER_OF_EXPECTED_MESSAGES_PER_FILTER=$((CONV0_RESULTING_SQUARE_MATRIX_FROM_POOLING_SIDE_SIZE ** 2))

# # copia e edita arquivos atinentes a kernels e "ativ-pools"
# for nta in $(seq 0 $((NUM_APPS-1))); do
#     for ncc in $(seq 0 $((NUM_CAMADAS_CONV-1))); do
#         for nfc in $(seq 0 $((${NUM_CHANNELS_PER_LAYER[ncc]}-1))); do
#             cp "$MEMPHIS_HOME"/filtroIntegrado_camadaC"$ncc".c "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$nta"\_"$ncc"\_"$nfc".c;
#             sed -i "s/#identifier_convlayer#/$ncc/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$nta"\_"$ncc"\_"$nfc".c;
#             sed -i "s/#identifier_convlayer_filter#/$nfc/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$nta"\_"$ncc"\_"$nfc".c;
#             sed -i "s/#dim_square_image#/$DIM_SQUARE_PADDED_IMAGE/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$nta"\_"$ncc"\_"$nfc".c;
#             sed -i "s/#dim_square_image_padding#/$DIM_SQUARE_PADDED_IMAGE_PADDING/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$nta"\_"$ncc"\_"$nfc".c;
#             sed -i "s/#dim_square_kernel#/$DIM_SQUARE_KERNEL/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$nta"\_"$ncc"\_"$nfc".c;
#             # sed -i "s/#dimensionOfConv0ResultSide#/$CONV0_RESULTING_SQUARE_MATRIX_FROM_POOLING_SIDE_SIZE/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$nta"\_"$ncc"\_"$nfc".c;
#             # sed -i "s/#numberOfExpectedMessages#/$NUMBER_OF_EXPECTED_MESSAGES_PER_FILTER/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$nta"\_"$ncc"\_"$nfc".c;
#             sed -i "s/#a_serialized_kernel#/$SERIALIZED_KERNEL/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$nta"\_"$ncc"\_"$nfc".c;
#             sed -i "s/#pooling_stride#/$POOLING_STRIDE/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$nta"\_"$ncc"\_"$nfc".c;
#             #sed -i "s/#numberOfFilters#/$NUM_FILTROS_CAMADA/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$nta"\_"$ncc"\_"$nfc".c;
#         done
#     done
# done

########################################################


# Código para os canais de C0
ncc=0
for nfc in $(seq 0 $((${NUM_CHANNELS_PER_LAYER[$((ncc))]}-1))); do
  cp "$MEMPHIS_HOME"/filtroIntegrado_camadaC"$ncc".c "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$ncc"_"$nfc".c;
  sed -i "s/#identifier_convlayer#/$ncc/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$ncc"_"$nfc".c;
  sed -i "s/#identifier_convlayer_filter#/$nfc/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$ncc"_"$nfc".c;
  sed -i "s/#dim_square_image#/$DIM_SQUARE_PADDED_IMAGE/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$ncc"_"$nfc".c;
  sed -i "s/#dim_square_image_padding#/$DIM_SQUARE_PADDED_IMAGE_PADDING/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$ncc"_"$nfc".c;
  sed -i "s/#dim_square_kernel#/$DIM_SQUARE_KERNEL/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$ncc"_"$nfc".c;
  # sed -i "s/#a_serialized_kernel#/$SERIALIZED_KERNEL/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$ncc"_"$nfc".c;
  sed -i "s/#pooling_stride#/$POOLING_STRIDE/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$ncc"_"$nfc".c;
  sed -i "s/#dim_square_pooling#/$DIM_SQUARE_POOLING/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$ncc"_"$nfc".c;
  sed -i "s/#weights_file#/C1_$nfc.h/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$ncc"_"$nfc".c;
done

# Código para os canais de C1
ncc=1
INSTRUCOES_SAIDA_C1=""  # constrói instruções de envio de mensagens para C2
for nfc in $(seq 0 $((${NUM_CHANNELS_PER_LAYER[2]}-1))); do
  INSTRUCOES_SAIDA_C1+="\ \ Send(\&msgOutConv1, fint_2_${nfc});\n";
done

for nfc in $(seq 0 $((${NUM_CHANNELS_PER_LAYER[$((ncc))]}-1))); do
  cp "$MEMPHIS_HOME"/filtroIntegrado_camadaC"$ncc".c "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$ncc"_"$nfc".c;
  sed -i "s/#identifier_convlayer#/$ncc/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$ncc"_"$nfc".c;
  sed -i "s/#identifier_convlayer_filter#/$nfc/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$ncc"_"$nfc".c;
  sed -i "s/#dim_square_image#/$DIM_SQUARE_PADDED_IMAGE/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$ncc"_"$nfc".c;
  sed -i "s/#dim_square_image_padding#/$DIM_SQUARE_PADDED_IMAGE_PADDING/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$ncc"_"$nfc".c;
  sed -i "s/#dim_square_kernel#/$DIM_SQUARE_KERNEL/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$ncc"_"$nfc".c;
  # sed -i "s/#a_serialized_kernel#/$SERIALIZED_KERNEL/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$ncc"_"$nfc".c;
  sed -i "s/#pooling_stride#/$POOLING_STRIDE/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$ncc"_"$nfc".c;
  sed -i "s/#sending_messages_to_c2#/$INSTRUCOES_SAIDA_C1/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$ncc"_"$nfc".c;
  sed -i "s/#weights_file#/C3_$nfc.h/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$ncc"_"$nfc".c;
done


# Código para os canais de C2
ncc=2
INSTRUCOES_SAIDA_C2=""  # constrói instruções de recebimento de mensagens para C2
for nfc in $(seq 0 $((${NUM_CHANNELS_PER_LAYER[3]} / ${F6_NUMBER_OF_PERCEPTRONS_PER_TASK} - 1))); do
  INSTRUCOES_SAIDA_C2+="\ \ Send(\&msgOutConv2, f6_${nfc});\n";
done

for nfc in $(seq 0 $((${NUM_CHANNELS_PER_LAYER[$((ncc))]}-1))); do
  cp "$MEMPHIS_HOME"/filtroIntegrado_camadaC"$ncc".c "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$ncc"_"$nfc".c;
  # sed -i "s/#identifier_convlayer#/$ncc/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$ncc"_"$nfc".c;
  sed -i "s/#identifier_convlayer_filter#/$nfc/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$ncc"_"$nfc".c;
  # sed -i "s/#dim_square_image#/$DIM_SQUARE_PADDED_IMAGE/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$ncc"_"$nfc".c;
  # sed -i "s/#dim_square_image_padding#/$DIM_SQUARE_PADDED_IMAGE_PADDING/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$ncc"_"$nfc".c;
  # sed -i "s/#dim_square_kernel#/$DIM_SQUARE_KERNEL/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$ncc"_"$nfc".c;
  # sed -i "s/#a_serialized_kernel#/$SERIALIZED_KERNEL/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$ncc"_"$nfc".c;
  sed -i "s/#sending_messages_to_f6#/$INSTRUCOES_SAIDA_C2/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$ncc"_"$nfc".c;
  sed -i "s/#weights_file#/C5_$nfc.h/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/fint_"$ncc"_"$nfc".c;
done


# Código para os canais de F6
ncc=3

INSTRUCOES_ENTRADA_F6=""  # constrói instruções de envio de mensagens para C2
for nfc in $(seq 0 $((${NUM_CHANNELS_PER_LAYER[2]}-1))); do
  INSTRUCOES_ENTRADA_F6+="\ \ Receive(\&msgInC5, fint_2_${nfc});\n\ \ insertValue(${nfc}, \&msgInC5);\n\n";
done

for nfc in $(seq 0 $((${NUM_CHANNELS_PER_LAYER[$((ncc))]}/${F6_NUMBER_OF_PERCEPTRONS_PER_TASK}-1))); do
  cp "$MEMPHIS_HOME"/fc_camadaF6.c "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/f6_"$nfc".c;
  # sed -i "s/#identifier_convlayer#/$ncc/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/f6_"$nfc".c;
  sed -i "s/#identifier_layer_task#/$nfc/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/f6_"$nfc".c;
  # sed -i "s/#dim_square_image#/$DIM_SQUARE_PADDED_IMAGE/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/f6_"$nfc".c;
  # sed -i "s/#dim_square_image_padding#/$DIM_SQUARE_PADDED_IMAGE_PADDING/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/f6_"$nfc".c;
  # sed -i "s/#dim_square_kernel#/$DIM_SQUARE_KERNEL/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/f6_"$nfc".c;
  # sed -i "s/#a_serialized_kernel#/$SERIALIZED_KERNEL/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/f6_"$nfc".c;
  sed -i "s/#acquire_data_from_c5#/$INSTRUCOES_ENTRADA_F6/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/f6_"$nfc".c;
  sed -i "s/#weights_file#/F6_$nfc.h/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/f6_"$nfc".c;
done

# Código para os canais de OUTPUT
ncc=4
INSTRUCOES_ENTRADA_OUTPUT=""  # constrói instruções de envio de mensagens para C2
for nfc in $(seq 0 $((${NUM_CHANNELS_PER_LAYER[3]}/${F6_NUMBER_OF_PERCEPTRONS_PER_TASK}-1))); do
  INSTRUCOES_ENTRADA_OUTPUT+="\ \ Receive(\&msgInF6, f6_${nfc});\n\ \ insertValue(${nfc}, \&msgInF6);\n\n";
done

for nfc in $(seq 0 $((${NUM_CHANNELS_PER_LAYER[$((ncc))]}-1))); do
  cp "$MEMPHIS_HOME"/fc_output.c "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/out_"$nfc".c;
  sed -i "s/#acquire_data_from_f6#/$INSTRUCOES_ENTRADA_OUTPUT/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/out_"$nfc".c;
  sed -i "s/#weights_file#/OUTPUT_$nfc.h/g" "$MEMPHIS_HOME"/$APP_NAME-testcase/applications/$APP_NAME/out_"$nfc".c;
done

########################################################


# INICIANDO A MEMPHIS

# constroi as aplicações
echo APP  +++
memphis-app $APP_NAME-testcase.yaml -all $APP_NAME-scenario.yaml
sleep 2

# finalmente, executa o cenário. Tempo limite: 2000ms
echo RUN  +++
memphis-run $APP_NAME-testcase.yaml $APP_NAME-scenario.yaml 2000

printf '\n\n** Experimento em curso. **\n\n'
sleep 5

# exibe o arquivo log0x0.txt.
# printf "$APP_NAME, iniciando teste...\n" > $APP_NAME-execucao.log
# while [ true ]
# do
#   date >> $APP_NAME-execucao.log
#   tail $APP_NAME-testcase/$APP_NAME-scenario/log/log0x11.txt >> $APP_NAME-execucao.log
#   sleep 120
# done
