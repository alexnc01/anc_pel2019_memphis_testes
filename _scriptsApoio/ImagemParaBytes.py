import sys
from PIL import Image

inputFile = sys.argv[1]

imagem = Image.open(inputFile, 'r')
imagem_dados = list(imagem.getdata())
# print(imagem_dados)
saida = '\t'
for i in range(len(imagem_dados)):
    if i % 32 == 31:
        #saida += ('%3d' % imagem_dados[i][0]) + ', '  # TODO: pressupõe que a imagem está 'grayscale', tem três valores por pixel e que estes valores são iguais.
        saida += ('%3d' % imagem_dados[i]) + ', '  
        print(saida)
        saida = '\t'
    else:
        #saida += ('%3d' % imagem_dados[i][0]) + ', '  # TODO: pressupõe que a imagem está 'grayscale', tem três valores por pixel e que estes valores são iguais.
        saida += ('%3d' % imagem_dados[i]) + ', ' 
