
from PIL import Image
imagem = Image.open(r'example_4.JPG', 'r')
imagem_dados = list(imagem.getdata())

saida = '\t'
for i in range(len(imagem_dados)):
    if i % 32 == 31:
        saida += ('%3d' % imagem_dados[i]) + ', '
        print(saida)
        saida = '\t'
    else:
        saida += ('%3d' % imagem_dados[i]) + ', '
