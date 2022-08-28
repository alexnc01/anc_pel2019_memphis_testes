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

INITIAL_INPUT_CLASS=6  # TODO: algarismo desejado + 1; organizar melhor
FINAL_INPUT_CLASS=6  # TODO: algarismo desejado + 1; organizar melhor
INITIAL_SAMPLE_NUMBER=2  # 1 to 20
FINAL_SAMPLE_NUMBER=2  # 1 to 20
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
cp "$MEMPHIS_HOME"/_inputdata/inputdata-$INITIAL_SAMPLE_NUMBER-$INITIAL_INPUT_CLASS.h "$MEMPHIS_HOME"/"$APP_NAME"-testcase/applications/"$APP_NAME"/extra/inputdata.h;
cp "$MEMPHIS_HOME"/extra/functions.c "$MEMPHIS_HOME"/"$APP_NAME"-testcase/applications/"$APP_NAME"/extra/.;
cp "$MEMPHIS_HOME"/extra/serial_weights.h "$MEMPHIS_HOME"/"$APP_NAME"-testcase/applications/"$APP_NAME"/extra/.;
cp "$MEMPHIS_HOME"/serial.c "$MEMPHIS_HOME"/"$APP_NAME"-testcase/applications/"$APP_NAME"/.;
sleep 2





# copia e configura arquivos extras atinentes às aplicações


# # Código para os canais de C1
# ncc=1
# INSTRUCOES_SAIDA_C1=""  # constrói instruções de envio de mensagens para C2
# for nfc in $(seq 0 $((${NUM_CHANNELS_PER_LAYER[2]}-1))); do
#   INSTRUCOES_SAIDA_C1+="\ \ Send(\&msgOutConv1, fint_2_${nfc});\n";
# done

# for i in $(seq $INITIAL_INPUT_CLASS $FINAL_INPUT_CLASS); do
#     for j in $(seq $INITIAL_SAMPLE_NUMBER $FINAL_SAMPLE_NUMBER); do
#         for nfc in $(seq 0 $((${NUM_CHANNELS_PER_LAYER[$((ncc))]}-1))); do
#             cp "$MEMPHIS_HOME"/filtroIntegrado_camadaC"$ncc".c "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/fint_"$ncc"_"$nfc".c;
#             sed -i "s/#identifier_convlayer#/$ncc/g" "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/fint_"$ncc"_"$nfc".c;
#             sed -i "s/#identifier_convlayer_filter#/$nfc/g" "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/fint_"$ncc"_"$nfc".c;
#             sed -i "s/#dim_square_image#/$DIM_SQUARE_PADDED_IMAGE/g" "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/fint_"$ncc"_"$nfc".c;
#             sed -i "s/#dim_square_image_padding#/$DIM_SQUARE_PADDED_IMAGE_PADDING/g" "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/fint_"$ncc"_"$nfc".c;
#             sed -i "s/#dim_square_kernel#/$DIM_SQUARE_KERNEL/g" "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/fint_"$ncc"_"$nfc".c;
#             # sed -i "s/#a_serialized_kernel#/$SERIALIZED_KERNEL/g" "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/fint_"$ncc"_"$nfc".c;
#             sed -i "s/#pooling_stride#/$POOLING_STRIDE/g" "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/fint_"$ncc"_"$nfc".c;
#             sed -i "s/#sending_messages_to_c2#/$INSTRUCOES_SAIDA_C1/g" "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/fint_"$ncc"_"$nfc".c;
#             sed -i "s/#weights_file#/C3_$nfc.h/g" "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/fint_"$ncc"_"$nfc".c;
#         done
#     done
# done


# # Código para os canais de C2
# ncc=2
# INSTRUCOES_SAIDA_C2=""  # constrói instruções de recebimento de mensagens para C2
# for nfc in $(seq 0 $((${NUM_CHANNELS_PER_LAYER[3]} / ${F6_NUMBER_OF_PERCEPTRONS_PER_TASK} - 1))); do
#   INSTRUCOES_SAIDA_C2+="\ \ Send(\&msgOutConv2, f6_${nfc});\n";
# done

# for i in $(seq $INITIAL_INPUT_CLASS $FINAL_INPUT_CLASS); do
#     for j in $(seq $INITIAL_SAMPLE_NUMBER $FINAL_SAMPLE_NUMBER); do
#         for nfc in $(seq 0 $((${NUM_CHANNELS_PER_LAYER[$((ncc))]}-1))); do
#             cp "$MEMPHIS_HOME"/filtroIntegrado_camadaC"$ncc".c "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/fint_"$ncc"_"$nfc".c;
#             # sed -i "s/#identifier_convlayer#/$ncc/g" "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/fint_"$ncc"_"$nfc".c;
#             sed -i "s/#identifier_convlayer_filter#/$nfc/g" "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/fint_"$ncc"_"$nfc".c;
#             # sed -i "s/#dim_square_image#/$DIM_SQUARE_PADDED_IMAGE/g" "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/fint_"$ncc"_"$nfc".c;
#             # sed -i "s/#dim_square_image_padding#/$DIM_SQUARE_PADDED_IMAGE_PADDING/g" "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/fint_"$ncc"_"$nfc".c;
#             # sed -i "s/#dim_square_kernel#/$DIM_SQUARE_KERNEL/g" "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/fint_"$ncc"_"$nfc".c;
#             # sed -i "s/#a_serialized_kernel#/$SERIALIZED_KERNEL/g" "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/fint_"$ncc"_"$nfc".c;
#             sed -i "s/#sending_messages_to_f6#/$INSTRUCOES_SAIDA_C2/g" "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/fint_"$ncc"_"$nfc".c;
#             sed -i "s/#weights_file#/C5_$nfc.h/g" "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/fint_"$ncc"_"$nfc".c;
#         done
#     done
# done


# # Código para os canais de F6
# ncc=3

# INSTRUCOES_ENTRADA_F6=""  # constrói instruções de envio de mensagens para C2
# for nfc in $(seq 0 $((${NUM_CHANNELS_PER_LAYER[2]}-1))); do
#   INSTRUCOES_ENTRADA_F6+="\ \ Receive(\&msgInC5, fint_2_${nfc});\n\ \ insertValue(${nfc}, \&msgInC5);\n\n";
# done

# for i in $(seq $INITIAL_INPUT_CLASS $FINAL_INPUT_CLASS); do
#     for j in $(seq $INITIAL_SAMPLE_NUMBER $FINAL_SAMPLE_NUMBER); do
#         for nfc in $(seq 0 $((${NUM_CHANNELS_PER_LAYER[$((ncc))]}/${F6_NUMBER_OF_PERCEPTRONS_PER_TASK}-1))); do
#             cp "$MEMPHIS_HOME"/fc_camadaF6.c "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/f6_"$nfc".c;
#             # sed -i "s/#identifier_convlayer#/$ncc/g" "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/f6_"$nfc".c;
#             sed -i "s/#identifier_layer_task#/$nfc/g" "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/f6_"$nfc".c;
#             # sed -i "s/#dim_square_image#/$DIM_SQUARE_PADDED_IMAGE/g" "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/f6_"$nfc".c;
#             # sed -i "s/#dim_square_image_padding#/$DIM_SQUARE_PADDED_IMAGE_PADDING/g" "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/f6_"$nfc".c;
#             # sed -i "s/#dim_square_kernel#/$DIM_SQUARE_KERNEL/g" "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/f6_"$nfc".c;
#             # sed -i "s/#a_serialized_kernel#/$SERIALIZED_KERNEL/g" "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/f6_"$nfc".c;
#             sed -i "s/#acquire_data_from_c5#/$INSTRUCOES_ENTRADA_F6/g" "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/f6_"$nfc".c;
#             sed -i "s/#weights_file#/F6_$nfc.h/g" "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/f6_"$nfc".c;
#         done
#     done
# done

# # Código para os canais de OUTPUT
# ncc=4
# INSTRUCOES_ENTRADA_OUTPUT=""  # constrói instruções de envio de mensagens para C2
# for nfc in $(seq 0 $((${NUM_CHANNELS_PER_LAYER[3]}/${F6_NUMBER_OF_PERCEPTRONS_PER_TASK}-1))); do
#   INSTRUCOES_ENTRADA_OUTPUT+="\ \ Receive(\&msgInF6, f6_${nfc});\n\ \ insertValue(${nfc}, \&msgInF6);\n\n";
# done

# for i in $(seq $INITIAL_INPUT_CLASS $FINAL_INPUT_CLASS); do
#     for j in $(seq $INITIAL_SAMPLE_NUMBER $FINAL_SAMPLE_NUMBER); do
#         for nfc in $(seq 0 $((${NUM_CHANNELS_PER_LAYER[$((ncc))]}-1))); do
#             cp "$MEMPHIS_HOME"/fc_output.c "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/out_"$nfc".c;
#             sed -i "s/#acquire_data_from_f6#/$INSTRUCOES_ENTRADA_OUTPUT/g" "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/out_"$nfc".c;
#             sed -i "s/#weights_file#/OUTPUT_$nfc.h/g" "$MEMPHIS_HOME"/"$APP_NAME"_$j-testcase/applications/"$APP_NAME"_"$j"_"$i"/out_"$nfc".c;
#         done
#     done
# done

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



