
from PIL import Image
imagem = Image.open(r'aMNISTnumber4.jpg', 'r')
imagem_dados = list(imagem.getdata())
# print(imagem_dados)
saida = '\t'
for i in range(len(imagem_dados)):
    if i % 32 == 31:
        saida += ('%3d' % imagem_dados[i][0]) + ', '  # TODO: pressupõe que a imagem está 'grayscale', tem três valores por pixel e que estes valores são iguais.
        print(saida)
        saida = '\t'
    else:
        saida += ('%3d' % imagem_dados[i][0]) + ', '  # TODO: pressupõe que a imagem está 'grayscale', tem três valores por pixel e que estes valores são iguais.
