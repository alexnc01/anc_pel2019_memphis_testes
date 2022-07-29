
import json
from json import JSONEncoder
import numpy as np
from traceback import print_exc
from fractions import Fraction

from keras import utils
from keras.models import Sequential, load_model
from keras.layers import Dense, Activation, Conv2D, ZeroPadding2D, MaxPooling2D

files = ['leNet5-01', 'leNet5-02', 'leNet5-10', 'leNet5-11', 'test']
multiplier = 1000

# TODO: seguimos escrevendo código em dois idiomas. :-D

class NumpyArrayEncoder(JSONEncoder):
    def default(self, obj):
        if isinstance(obj, np.ndarray):
            return obj.tolist()
        return JSONEncoder.default(self, obj)

def weights_structure(w):
    if isinstance(w, list) or isinstance(w, np.ndarray):
      return {'tamanho': len(w), 'conteudo': [weights_structure(j) for j in w]}
    else:
      pass

def valuesFromList(m):
  for v in m:
    if isinstance(v, np.ndarray):
      yield from valuesFromList(v)
    else:
      yield v

#def roundList(l):
    #if isinstance(l, float):
      #return round(l)
    #else:
      #return [roundList(i) for i in l]

def roundList(l):
    if isinstance(l, list) or isinstance(l, np.ndarray):
      return [roundList(i) for i in l]
    else:
      return round(l)

def weightsAsRatios(weights):
    if isinstance(weights, list) or isinstance(weights, np.ndarray):
      return [weightsAsRatios(i) for i in weights]
    else:
      v = Fraction(str(weights)).limit_denominator(max_denominator=2147483647)
      return (v.numerator, v.denominator)


def create_model():
    inputShape = (28, 28, 1)
    model = Sequential()

    #Input
    model.add(ZeroPadding2D(padding=(2,2), input_shape=inputShape))

    # C1
    model.add(Conv2D(filters=6, kernel_size=5))
    model.add(Activation('relu'))

    # S2
    model.add(MaxPooling2D(pool_size=2, strides=2))

    # C3
    model.add(Conv2D(filters=16, kernel_size=5))
    model.add(Activation('relu'))

    # S4
    model.add(MaxPooling2D(pool_size=2, strides=2))

    # C5
    model.add(Conv2D(filters=120, kernel_size=5))
    model.add(Activation('relu'))

    # F6
    model.add(Dense(units=84))
    model.add(Activation('relu'))

    # Output
    model.add(Dense(units=10))
    model.add(Activation('softmax'))

    return model


for f in files:
    model = create_model()
    print(f)
    try:
        model.load_weights(f'../{f}')
        print('carregado.')
        weights = model.get_weights()
        weights_InvertedAndMultiplied = (np.power(np.array(weights), -1) * multiplier).tolist()
        weights_asRatios = weightsAsRatios(weights)
        weights_Structure = weights_structure(weights)

        jsonPesos = {'pesos': weights}
        jsonStructure = {'estrutura': weights_Structure}
        listPesos = list(valuesFromList(weights))
        jsonPesosInvertidosEMultiplicados = {'pesos': roundList(weights_InvertedAndMultiplied)}
        jsonPesosComoFracoes = {'pesos': weights_asRatios}

        with open(f'{f}.json', "w") as write_file:
            write_file.truncate()
            json.dump(jsonPesos, write_file, cls=NumpyArrayEncoder)

        with open(f'{f}_structure.json', "w") as write_file:
            write_file.truncate()
            json.dump(jsonStructure, write_file, cls=NumpyArrayEncoder)

        with open(f'{f}.csv', "w") as write_file_csv:
            write_file_csv.truncate()
            for l in listPesos:
                write_file_csv.writelines(str(l) + '\n')

        with open(f'{f}_invertedAndMultiplied.json', "w") as write_file_invertedAndMultiplied:
            write_file_invertedAndMultiplied.truncate()
            json.dump(jsonPesosInvertidosEMultiplicados, write_file_invertedAndMultiplied, cls=NumpyArrayEncoder)

        with open(f'{f}_ratios.json', "w") as write_file:
            write_file.truncate()
            json.dump(jsonPesosComoFracoes, write_file, cls=NumpyArrayEncoder)

    except:
        print_exc()
        pass
