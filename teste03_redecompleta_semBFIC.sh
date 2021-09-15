#!/usr/bin/bash

source /home/$USER/anaconda3/bin/activate python2

### PARAMETROS #########################################

NOME_APP='teste03_redecompleta_semBFIC'
DIM_SQUARE_IMAGE=100
DIM_SQUARE_KERNEL=3
NUM_APPS=1
NUM_CAMADAS_CONV=2
NUM_FILTROS_CAMADA=8

# SERIALIZED_KERNEL="{-1, 0, 1, -2, 0, 2, -1, 0, 1}"  # TODO: checar a codificacao de negativos! (todos signed?)
SERIALIZED_KERNEL="{1, 1, 1, 1, 1, 1, 1, 1, 1}"  # TODO: checar a codificacao de negativos! (todos signed?)

########################################################

printf "$NOME_APP\n\n"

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
    printf "   cluster: 0\n"              >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
    printf "   start_time: 0\n"           >> $MEMPHIS_HOME/$NOME_APP-scenario.yaml ;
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
mkdir $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP

# copia e configura arquivos extras atinentes às aplicações
mkdir $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/extra

cp $MEMPHIS_HOME/anencodedapple.c $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/extra/anencodedapple.c;
# cp $MEMPHIS_HOME/bfic_extra.c $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/extra/bfic_extra.c;

# edita o arquivo bfic_extra.c
CONV0_RESULTING_SQUARE_MATRIX_FROM_POOLING_SIDE_SIZE=$((DIM_SQUARE_IMAGE - 2))
NUMBER_OF_EXPECTED_MESSAGES_PER_FILTER=$((CONV0_RESULTING_SQUARE_MATRIX_FROM_POOLING_SIDE_SIZE ** 2))
# sed -i "s/#numberOfFilters#/$NUM_FILTROS_CAMADA/g" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/extra/bfic_extra.c;
# sed -i "s/#dimensionOfConv0ResultSide#/$CONV0_RESULTING_SQUARE_MATRIX_FROM_POOLING_SIDE_SIZE/g" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/extra/bfic_extra.c;
# sed -i "s/#numberOfExpectedMessages#/$NUMBER_OF_EXPECTED_MESSAGES_PER_FILTER/g" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/extra/bfic_extra.c;

# copia e edita arquivos atinentes a kernels e "ativ-pools"
for nta in $(seq 0 $((NUM_APPS-1))); do
    for ncc in $(seq 0 $((NUM_CAMADAS_CONV-1))); do

        # python constroiBFIC.py $ncc $NUM_FILTROS_CAMADA $DIM_SQUARE_IMAGE $DIM_SQUARE_KERNEL $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP

        for nfc in $(seq 0 $((NUM_FILTROS_CAMADA-1))); do
            # cp $MEMPHIS_HOME/kernel.c $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/kern_$nta\_$ncc\_$nfc.c;
            # cp $MEMPHIS_HOME/ativpool.c $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/atpl_$nta\_$ncc\_$nfc.c;
            cp $MEMPHIS_HOME/filtroIntegrado_camadaC$ncc.c $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/fint_$nta\_$ncc\_$nfc.c;
        
            # sed -i "s/#identifier_app#/$nta/g" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/kern_$nta\_$ncc\_$nfc.c;
            # sed -i "s/#identifier_convlayer#/$ncc/g" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/kern_$nta\_$ncc\_$nfc.c;
            # sed -i "s/#identifier_convlayer_filter#/$nfc/g" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/kern_$nta\_$ncc\_$nfc.c;
            # sed -i "s/#dim_square_kernel#/$DIM_SQUARE_KERNEL/g" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/kern_$nta\_$ncc\_$nfc.c;
            # sed -i "s/#dim_square_image#/$DIM_SQUARE_IMAGE/g" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/kern_$nta\_$ncc\_$nfc.c;
            # sed -i "s/#a_serialized_kernel#/$SERIALIZED_KERNEL/g" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/kern_$nta\_$ncc\_$nfc.c;

            # sed -i "s/#identifier_app#/$nta/g" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/atpl_$nta\_$ncc\_$nfc.c;
            # sed -i "s/#identifier_convlayer#/$ncc/g" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/atpl_$nta\_$ncc\_$nfc.c;
            # sed -i "s/#identifier_convlayer_filter#/$nfc/g" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/atpl_$nta\_$ncc\_$nfc.c;
            # sed -i "s/#dim_square_kernel#/$DIM_SQUARE_KERNEL/g" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/atpl_$nta\_$ncc\_$nfc.c;
            # sed -i "s/#dim_square_image#/$DIM_SQUARE_IMAGE/g" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/atpl_$nta\_$ncc\_$nfc.c;

            # sed -i "s/#identifier_app#/$nta/g" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/fint_$nta\_$ncc\_$nfc.c;
            sed -i "s/#identifier_convlayer#/$ncc/g" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/fint_$nta\_$ncc\_$nfc.c;
            sed -i "s/#identifier_convlayer_filter#/$nfc/g" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/fint_$nta\_$ncc\_$nfc.c;
            sed -i "s/#dim_square_kernel#/$DIM_SQUARE_KERNEL/g" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/fint_$nta\_$ncc\_$nfc.c;
            sed -i "s/#dim_square_image#/$DIM_SQUARE_IMAGE/g" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/fint_$nta\_$ncc\_$nfc.c;
            sed -i "s/#dimensionOfConv0ResultSide#/$CONV0_RESULTING_SQUARE_MATRIX_FROM_POOLING_SIDE_SIZE/g" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/fint_$nta\_$ncc\_$nfc.c;
            sed -i "s/#numberOfExpectedMessages#/$NUMBER_OF_EXPECTED_MESSAGES_PER_FILTER/g" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/fint_$nta\_$ncc\_$nfc.c;
            sed -i "s/#a_serialized_kernel#/$SERIALIZED_KERNEL/g" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/fint_$nta\_$ncc\_$nfc.c;
            sed -i "s/#numberOfFilters#/$NUM_FILTROS_CAMADA/g" $MEMPHIS_HOME/$NOME_APP-testcase/applications/$NOME_APP/fint_$nta\_$ncc\_$nfc.c;
            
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
