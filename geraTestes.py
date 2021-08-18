'''
    geraTestes.py
'''

import sys

dimensions = [100, 100]


preamble = [
    'int testPattern[] = {',
]

appendix = [
    '};',
]



def dumpATest(filename='testPattern.c', fillWith=[]):
    f = open(file=filename, mode='w')
    f.truncate()

    for line in preamble:
        f.write(line + '\n')

    for line in fillWith:
        f.write('\t' + line + '\n')

    for line in appendix:
        f.write(line)

    f.close()


def buildTestPattern(mode='mono', serialElements=['0']):  # TODO: provisório, melhorar
    filling = []
    aLine = ''
    
    for line in range(dimensions[0]):
        aLine = '\t'
        for column in range(dimensions[1]):
            aLine += serialElements[0] + ', '
        if line == dimensions[0] - 1: aLine = aLine[:-2]
        filling += [aLine]

    return filling


def main():
    dumpATest(fillWith=buildTestPattern())



if __name__ == "__main__":
    main()


