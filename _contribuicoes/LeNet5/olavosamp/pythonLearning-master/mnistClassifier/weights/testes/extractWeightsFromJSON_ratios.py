#! python

'''
extractWeightsFromJSON_ratios.py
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

def checkLimits(value=0, value_limits=[-2147483647, 2147483647]):
    if value < value_limits[0]:
        print(f'Underflow: {value}. Reset to {value_limits[0]}')
        return value_limits[0]
    elif value > value_limits[1]:
        print(f'Overflow: {value}. Reset to {value_limits[1]}')
        return value_limits[1]
    else:
        return value

def formatRatio(value=[0,0]):
    return '{' + str(value[0]) + ', ' + str(value[1]) + '}'

def parseConv(weights=None, group=0, lines=5, columns=5, depth=1, filters=6):
    if weights == None:
        weights = parseFile()
    parsedWeights = {}
    for filter in range(filters):
        parsedWeights[str(filter)] = {}
        parsedWeights[str(filter)]['weights'] = []
        for d in range(depth):
            for line in range(lines):
                for column in range(columns):
                    parsedWeights[str(filter)]['weights'].append(formatRatio(value=weights[group][line][column][d][filter]))
        parsedWeights[str(filter)]['bias'] = formatRatio(value=weights[group + 1][filter])
    return parsedWeights


def parseFC(weights=None, group=0, inputs=120, filters=84):
    if weights == None:
        weights = parseFile()
    parsedWeights = {}
    for filter in range(filters):
        parsedWeights[str(filter)] = {}
        parsedWeights[str(filter)]['weights'] = []
        for input in range(inputs):
            parsedWeights[str(filter)]['weights'].append(formatRatio(value=weights[group][input][filter]))
        parsedWeights[str(filter)]['bias'] = formatRatio(value=weights[group + 1][filter])
    return parsedWeights


def formatWeights(input=[], groupsOf=0):
    output = "{"
    for count, value in enumerate(input):
        if groupsOf > 0 and count % groupsOf == 0:
            if count == 0:
                output += "{"  # grouped output, opening first group
            else:
                output = output[:-2]  # to remove that last comma
                output += "}, {"  # groupe output, intemediary closing
        output += f"{value}, "
    output = output[:-2]  # to remove that last comma
    if groupsOf > 0:
        output += "}"  #final group closing
    output += "}"
    return output


def dumpToFile(content=None, prefix='ANY', groupsOf=0):
    if content is None:
        return False
    for id in content.keys():
        with open(f'{outputFolder}/{prefix}_{id}.h', 'w') as f:
            f.truncate
            f.write(f"\n\n\n/* {prefix}_{id}.h \n")
            f.write(f"   Weights extracted from {inputFile} */ \n\n\n")
            f.write(f"#define BIAS {content[id]['bias']}\n")
            f.write(f"#define WEIGHTS {formatWeights(content[id]['weights'], groupsOf=groupsOf)}\n\n")
        f.close


def dumpToFCFile(content=None, prefix='F6', perceptronsPerTask=14, numberOfInputs=120):
    if content is None:
        return False

    perceptronCounter = perceptronsPerTask
    taskCounter = 0
    output = "{"
    bias = "{"
    for id in content.keys():
        output += formatWeights(content[id]['weights'], groupsOf=numberOfInputs)[1:-1]  # because each Perceptron receives 120 inputs
        bias += str(content[id]['bias'])
        perceptronCounter -= 1
        if perceptronCounter != 0:
            output += ", "
            bias += ", "
        else:
            output += "}"
            bias += "}"
            with open(f'{outputFolder}/{prefix}_{taskCounter}.h', 'w') as f:
                f.truncate
                f.write(f"\n\n\n/* {prefix}_{taskCounter}.h \n")
                f.write(f"   Weights extracted from {inputFile} \n")
                f.write(f"   Considering {perceptronsPerTask} Perceptrons per Task. */ \n\n\n")
                f.write(f"#define BIAS {bias}\n")
                f.write(f"#define WEIGHTS {output}\n\n")
            f.close
            perceptronCounter = perceptronsPerTask
            taskCounter += 1
            output = "{"
            bias = "{"


if __name__ == "__main__":
    weights = parseFile()
    print("C1")
    dumpToFile(content=parseConv(weights=weights, group=0, lines=5, columns=5, depth=1, filters=6), prefix="C1", groupsOf=0)   #C1

    print("C3")
    dumpToFile(content=parseConv(weights=weights, group=2, lines=5, columns=5, depth=6, filters=16), prefix="C3", groupsOf=25)  #C3 

    print("C5")
    dumpToFile(content=parseConv(weights=weights, group=4, lines=5, columns=5, depth=16, filters=120), prefix="C5", groupsOf=25) #C5

    print("F6")
    dumpToFCFile(content=parseFC(weights=weights, group=6, inputs=120, filters=84), prefix="F6", perceptronsPerTask=14, numberOfInputs=120) #F6
    
    print("OUTPUT")
    dumpToFCFile(content=parseFC(weights=weights, group=8, inputs=84, filters=10), prefix="OUTPUT", perceptronsPerTask=10, numberOfInputs=84)  #OUTPUT

            





