
import numpy as np
from keras.models import load_model

saved_model = load_model('leNet5-01')
np.savetxt('leNet05-01.csv', saved_model.get_weights() , fmt='%s', delimiter=','))
