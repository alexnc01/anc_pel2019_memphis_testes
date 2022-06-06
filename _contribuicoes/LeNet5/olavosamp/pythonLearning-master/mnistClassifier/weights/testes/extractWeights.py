#! python

'''
extractWeights.py
Receives the name of a weights file and the container folder.
Extract weights and put them on "weights" folder.
'''

import sys
import json
from warnings import filters

inputFile = sys.argv[1]
outputFolder = sys.argv[2]

def parseFile(inputPath=inputFile):
    with open(inputPath, 'r') as file:
        content = json.load(file)
        return content["pesos"]

def parseConv(weights=None, group=0, lines=5, columns=5, depth=1, filters=6):
    if weights == None:
        weights = parseFile()
    parsedWeights = {}
    for filter in range(filters):
        parsedWeights[str(filter)] = {}
        parsedWeights[str(filter)]['weights'] = []
        for line in range(lines):
            for column in range(columns):
                for d in range(depth):
                    parsedWeights[str(filter)]['weights'].append(weights[group][line][column][d][filter])
        parsedWeights[str(filter)]['bias'] = weights[group + 1][filter]
    
    return parsedWeights

def parseFC(weights=None, group=0, inputs=120, filters=84):
    if weights == None:
        weights = parseFile()
    parsedWeights = {}
    for filter in range(filters):
        parsedWeights[str(filter)] = {}
        parsedWeights[str(filter)]['weights'] = []
        for input in range(inputs):
            parsedWeights[str(filter)]['weights'].append(weights[group][input][filter])
        parsedWeights[str(filter)]['bias'] = weights[group + 1][filter]
    
    return parsedWeights



if __name__ == "__main__":
    weights = parseFile()
    print("C1")
    print(parseConv(weights=weights, group=0, lines=5, columns=5, depth=0, filters=6))   #C1

    print("C3")
    print(parseConv(weights=weights, group=2, lines=5, columns=5, depth=6, filters=16))  #C3 

    print("C5")
    print(parseConv(weights=weights, group=4, lines=5, columns=5, depth=16, filters=120)) #C5

    print("F6")
    print(parseFC(weights=weights, group=6, inputs=120, filters=84)) #F6
    
    print("OUTPUT")
    print(parseFC(weights=weights, group=8, inputs=84, filters=10))  #OUTPUT

            





