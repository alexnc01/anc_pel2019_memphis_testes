#! python

'''
constroiBFIC.py
The script that will build the C code for the necessary "buffers intercamadas" (Inter-layers buffers)
for executing our NN on Memphis platform.

It receives the following positional parameters, on evocation:
- the numeric identifier of the producing filters layer
- the number of filters that layer contains
- the size of the side of the square image  TODO: provisorio: uma camada apenas
- the size of the side of the square kernel TODO: provisorio: uma camada apenas
- the relative path where the file shall be created
'''

import sys

# Parameters
parameters = sys.argv
bfic_identifier = parameters[1]
bfic_numberOfFilters = int(parameters[2])
dim_square_image = int(parameters[3])
dim_square_kernel = int(parameters[4])
bfic_file_path = parameters[5]


bfic_expectedNumberOfMessages = (dim_square_image - dim_square_kernel + 1) ** 2


# Some code snippets
preamble = [
    '#include <api.h>\n',
    '#include <stdbool.h>\n',
    '#include <stdlib.h>\n',
    '#include "./extra/bfic_extra.c"\n',
    '\n',
    'Message msgInAtivPool;            // will receive the messages from filters\n',
    f'int numExpectedMessages = {bfic_expectedNumberOfMessages};\n',
    '\n',
    'int main() {\n\n',
    '\twhile (numExpectedMessages > 0 && checkActiveFiltersFlagsArray()) {\n\n',
]

# Building the BFIC C file.
filename = bfic_file_path + f'/bfic_{bfic_identifier}.c'
f = open(file=filename, mode='w')
f.truncate()

f.write(f'// Inter-convolutional-layers buffer number #{bfic_identifier}\n\n')  # a simple header.

f.writelines(preamble)

for filterNumber in range(bfic_numberOfFilters):  # instructions for collecting messagens from filters. TODO: provisório!

    f.write(f'\t\tif (finishedFilters[{filterNumber}] == false)\n')
    f.write('\t\t{\n')
    f.write(f'\t\t\tReceive(&msgInAtivPool, atpl_0_{bfic_identifier}_{filterNumber});\n')
    f.write(f'\t\t\tdigestMessage(&msgInAtivPool, numExpectedMessages);\n')
    f.write('\t\t}\n\n')

# finally...
f.write('\t}\n')
f.write('\texit();\n')
f.write('}\n')

f.close()



