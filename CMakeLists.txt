cmake_minimum_required(VERSION 3.20)
project(memphis_testes C)

set(CMAKE_C_STANDARD 11)

include_directories(.
        /usr/local/systemc-2.3.3/include
        /usr/local/systemc-2.3.3/lib-linux64
        /home/alexnc/opt/Memphis/software/include
        /home/alexnc/Insync/AlexandreNCardoso_GmailCom/_estudos/UERJ/PEL/_PROJETO/_code/memphis_testes
        )

add_executable(memphis_testes
        extra/inputdata.c
        filtroIntegrado_camadaC0.c
        filtroIntegrado_camadaC1.c)
