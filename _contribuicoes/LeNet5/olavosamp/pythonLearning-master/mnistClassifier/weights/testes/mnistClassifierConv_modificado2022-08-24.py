import numpy 			 as np

from keras 				import utils
from keras.models 		import Sequential
from keras.layers 		import Dense, Activation, Conv2D, ZeroPadding2D, MaxPooling2D
from keras.preprocessing.image        import load_img, img_to_array, ImageDataGenerator


test_set_folder = './MNIST_Images'

## Network
model = Sequential()

# Architecture
	# LeNet-5
	# in-C1-S2-C3-S4-C5-F6-out

image = load_img('3a.png', color_mode='grayscale')
input_arr = img_to_array(image)
input_arr = np.array([input_arr])  # Convert single image to a batch.


#datagen = ImageDataGenerator(rescale=1. / 255, )
#generator_dataset = datagen.flow_from_directory(directory=test_set_folder, target_size=(32, 32), color_mode='grayscale',)


inputShape = input_arr[0].shape 	# Input dimension
print("Input shape: ", inputShape)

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
# model.add(Activation('softmax'))
model.add(Activation('relu'))

# Configure optimizer
# sgd = SGD(lr=learningRate, nesterov=False)
model.compile(loss="categorical_crossentropy", optimizer='adam', metrics=['accuracy'])

# evaluate and print test accuracy
model.load_weights('./leNet5-11.h5')


predictions = model.predict(input_arr[:1])

print(predictions)

