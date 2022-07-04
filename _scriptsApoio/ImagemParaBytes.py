import sys
from PIL import Image

inputFile = sys.argv[1]

# TODO: adicionar tratamento de imagem, para garantir dimensão e formato corretos (grayscale, 32x32).
# Se FFMPEG: ffmpeg -i <arquivo-entrada> -vf "scale=32:32 , format=gray" <arquivo-saida>

imagem = Image.open(inputFile, 'r')
imagem_dados = list(imagem.getdata())

print('\n// Based on ' + inputFile + '\n\n#include <stdlib.h>\n\nint serialized_input_data_dim[] = {32, 32};\n\nint serialized_input_data[] = { ')
saida = '\t'
for i in range(len(imagem_dados)):
    if i % 32 == 31:
        if i != 1023:
            saida += ('%3d' % imagem_dados[i]) + ', '  
        else:
            saida += ('%3d' % imagem_dados[i]) + ' \n};\n'
        print(saida)
        saida = '\t'
    else:
        saida += ('%3d' % imagem_dados[i]) + ', ' 


