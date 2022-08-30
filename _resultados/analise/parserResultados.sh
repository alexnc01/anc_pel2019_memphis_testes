#!/usr/bin/bash

INNER_PATH='home/alexnc/Insync/AlexandreNCardoso_GmailCom/_estudos/UERJ/PEL/_PROJETO/_code/anc_pel2019_memphis_testes'

echo "class,sample,inferred,match" > results.csv

for class in $(seq 1 10); do
    for sample in $(seq 1 20); do
        ls -lh ./files/teste04_redecompleta_lenet_serial-$class-$sample-testcase.zip
        unzip -p ./files/teste04_redecompleta_lenet_serial-$class-$sample-testcase.zip $INNER_PATH/teste04_redecompleta_lenet_serial-$class-$sample-testcase/teste04_redecompleta_lenet_serial-$class-$sample-scenario/log/log0x1.txt > log0x1.txt
        STRING=$(tail -n 4 log0x1.txt | head -n 1)
        [[ ${STRING: -1} == $((class - 1)) ]] && MATCH='1' || MATCH='0'
        echo $((class - 1)),$sample,${STRING: -1},$MATCH >> results.csv
        rm log0x1.txt
    done
done

