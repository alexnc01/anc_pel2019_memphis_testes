#!/usr/bin/bash

killall -9 teste01_pooling_scenario

echo GEN
memphis-gen teste01_pooling_testcase.yaml


echo COPY
rm -rf $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling
mkdir $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling

for i in {1..8}; do
    cp $MEMPHIS_HOME/conv.c $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/conv_$i.c;
    cp $MEMPHIS_HOME/ativacao.c $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/ativacao_$i.c;
    cp $MEMPHIS_HOME/pooling.c $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/pooling_$i.c;
    
    sed -i "s/#identificador#/$i/" $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/conv_$i.c;
    sed -i "s/#identificador#/$i/" $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/ativacao_$i.c;
    sed -i "s/#identificador#/$i/" $MEMPHIS_HOME/teste01_pooling_testcase/applications/teste01_pooling/pooling_$i.c;
done

echo APP
memphis-app teste01_pooling_testcase.yaml -all teste01_pooling_scenario.yaml

echo RUN
memphis-run teste01_pooling_testcase.yaml teste01_pooling_scenario.yaml 10
