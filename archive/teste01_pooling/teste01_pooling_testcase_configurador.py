#!python

# teste01_pooling_testcase_configurador.py
# Configura arquivos de código fonte e descrição de testcase e scenario para submissao ao Memphis

import os

NUM_INSTANCIAS = 7

MEMPHIS_HOME = os.environ['MEMPHIS_HOME']

class TestesMemphisConfigurador:

    def __init__(self, num_instancias=NUM_INSTANCIAS):
