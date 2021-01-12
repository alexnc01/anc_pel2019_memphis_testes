#!/bin/bash

killall -9 teste01_pooling_scenario

echo GEN
memphis-gen teste01_pooling_testcase.yaml


echo COPY
rm -rf $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling
mkdir $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling
cp $MEMPHIS_HOME/ativacao.c $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/ativacao.c
cp $MEMPHIS_HOME/pooling.c $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/pooling.c


# for j in 0 1; do
# 	cat $MEMPHIS_HOME/cabecalhoPoolingProc.c > $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/pooling_proc$j.c;
# 	for i in 1 2 3 4 5 6 7 8 9; do
# 		printf "\t\tReceive(&msg, ativacao%u%u);\n\t\tif (max < msg.msg[1]) max = msg.msg[1];\n\n" $j $i >> $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/pooling_proc$j.c;
# 		cat $MEMPHIS_HOME/cabecalhoAtivacao.c > $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/ativacao$j$i.c;
# 		echo 'const int IDENTIFICADOR = ' $(echo $j$i | sed 's/^0*//') ';' >> $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/ativacao$j$i.c;
# 		cat $MEMPHIS_HOME/ativacao.c >> $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/ativacao$j$i.c;
# 		echo '		Send(&msg, pooling_proc'$j');' >> $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/ativacao$j$i.c;
# 		cat $MEMPHIS_HOME/ativacaoComplemento.c >> $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/ativacao$j$i.c;
# 		done;
# 	cat $MEMPHIS_HOME/pooling_proc.c >> $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/pooling_proc$j.c;
# done


echo APP
memphis-app teste01_pooling_testcase.yaml -all teste01_pooling_scenario.yaml

echo RUN
memphis-run teste01_pooling_testcase.yaml teste01_pooling_scenario.yaml 5
