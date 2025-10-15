import numpy as np
import tensorflow as tf
from tensorflow import keras
from tensorflow.keras import layers

print("Convolutional Neural Network for MNIST\n")

# Load MNIST dataset
print("Loading MNIST dataset...")
(x_train, y_train), (x_test, y_test) = keras.datasets.mnist.load_data()

# Reshape and normalize
x_train = x_train.reshape(-1, 28, 28, 1).astype('float32') / 255.0
x_test = x_test.reshape(-1, 28, 28, 1).astype('float32') / 255.0

print(f"Training samples: {x_train.shape[0]}")
print(f"Test samples: {x_test.shape[0]}")
print(f"Input shape: {x_train.shape[1:]}")

# Build CNN model
print("\nBuilding CNN model...")
model = keras.Sequential([
    # First convolutional block
    layers.Conv2D(32, (3, 3), activation='relu', input_shape=(28, 28, 1)),
    layers.MaxPooling2D((2, 2)),
    
    # Second convolutional block
    layers.Conv2D(64, (3, 3), activation='relu'),
    layers.MaxPooling2D((2, 2)),
    
    # Third convolutional block
    layers.Conv2D(64, (3, 3), activation='relu'),
    
    # Flatten and dense layers
    layers.Flatten(),
    layers.Dense(64, activation='relu'),
    layers.Dropout(0.5),
    layers.Dense(10, activation='softmax')
])

# Compile model
model.compile(
    optimizer='adam',
    loss='sparse_categorical_crossentropy',
    metrics=['accuracy']
)

model.summary()

# Train model
print("\nTraining model...")
history = model.fit(
    x_train, y_train,
    batch_size=128,
    epochs=5,
    validation_split=0.1,
    verbose=1
)

# Evaluate model
print("\nEvaluating model...")
test_loss, test_accuracy = model.evaluate(x_test, y_test, verbose=0)
print(f"Test accuracy: {test_accuracy:.4f}")
print(f"Test loss: {test_loss:.4f}")

# Make predictions
print("\nSample predictions:")
predictions = model.predict(x_test[:10], verbose=0)
for i in range(10):
    predicted_digit = np.argmax(predictions[i])
    true_digit = y_test[i]
    confidence = predictions[i][predicted_digit]
    match = "✓" if predicted_digit == true_digit else "✗"
    print(f"Image {i+1}: Predicted={predicted_digit} ({confidence:.4f}), Actual={true_digit} {match}")

print("\nTraining completed successfully!")

"""
Sample Output:
Convolutional Neural Network for MNIST

Loading MNIST dataset...
Training samples: 60000
Test samples: 10000
Input shape: (28, 28, 1)

Building CNN model...
Model: "sequential"
_________________________________________________________________
Layer (type)                 Output Shape              Param #   
=================================================================
conv2d (Conv2D)              (None, 26, 26, 32)        320       
max_pooling2d (MaxPooling2D) (None, 13, 13, 32)        0         
conv2d_1 (Conv2D)            (None, 11, 11, 64)        18496     
max_pooling2d_1 (MaxPooling) (None, 5, 5, 64)          0         
conv2d_2 (Conv2D)            (None, 3, 3, 64)          36928     
flatten (Flatten)            (None, 576)               0         
dense (Dense)                (None, 64)                36928     
dropout (Dropout)            (None, 64)                0         
dense_1 (Dense)              (None, 10)                650       
=================================================================
Total params: 93,322

Training model...
Epoch 1/5
422/422 [==============================] - 15s 35ms/step - loss: 0.2543 - accuracy: 0.9201 - val_loss: 0.0678 - val_accuracy: 0.9812
Epoch 5/5
422/422 [==============================] - 14s 33ms/step - loss: 0.0321 - accuracy: 0.9901 - val_loss: 0.0345 - val_accuracy: 0.9912

Evaluating model...
Test accuracy: 0.9908
Test loss: 0.0298

Sample predictions:
Image 1: Predicted=7 (0.9999), Actual=7 ✓
Image 2: Predicted=2 (0.9998), Actual=2 ✓
Image 3: Predicted=1 (0.9997), Actual=1 ✓
Image 4: Predicted=0 (0.9999), Actual=0 ✓
Image 5: Predicted=4 (0.9996), Actual=4 ✓
Image 6: Predicted=1 (0.9998), Actual=1 ✓
Image 7: Predicted=4 (0.9995), Actual=4 ✓
Image 8: Predicted=9 (0.9999), Actual=9 ✓
Image 9: Predicted=5 (0.9876), Actual=5 ✓
Image 10: Predicted=9 (0.9991), Actual=9 ✓

Training completed successfully!
"""
