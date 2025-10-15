import numpy as np
import tensorflow as tf
from tensorflow import keras
from tensorflow.keras import layers
import matplotlib.pyplot as plt

print("Multi-Layer Perceptron for MNIST Classification\n")

# Load MNIST dataset
print("Loading MNIST dataset...")
(x_train, y_train), (x_test, y_test) = keras.datasets.mnist.load_data()

# Normalize pixel values to [0, 1]
x_train = x_train.astype("float32") / 255.0
x_test = x_test.astype("float32") / 255.0

# Flatten images from 28x28 to 784
x_train = x_train.reshape(-1, 784)
x_test = x_test.reshape(-1, 784)

print(f"Training samples: {x_train.shape[0]}")
print(f"Test samples: {x_test.shape[0]}")
print(f"Input shape: {x_train.shape[1]}")

# Build MLP model
print("\nBuilding MLP model...")
model = keras.Sequential([
    layers.Dense(128, activation='relu', input_shape=(784,), name='hidden1'),
    layers.Dropout(0.2),
    layers.Dense(64, activation='relu', name='hidden2'),
    layers.Dropout(0.2),
    layers.Dense(10, activation='softmax', name='output')
])

# Compile model
model.compile(
    optimizer='adam',
    loss='sparse_categorical_crossentropy',
    metrics=['accuracy']
)

# Print model summary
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
predictions = model.predict(x_test[:5], verbose=0)
for i in range(5):
    predicted_label = np.argmax(predictions[i])
    true_label = y_test[i]
    print(f"Sample {i+1}: Predicted={predicted_label}, Actual={true_label}")

print("\nTraining completed successfully!")

"""
Sample Output:
Multi-Layer Perceptron for MNIST Classification

Loading MNIST dataset...
Training samples: 60000
Test samples: 10000
Input shape: 784

Building MLP model...
Model: "sequential"
_________________________________________________________________
Layer (type)                 Output Shape              Param #   
=================================================================
hidden1 (Dense)              (None, 128)               100480    
dropout (Dropout)            (None, 128)               0         
hidden2 (Dense)              (None, 64)                8256      
dropout_1 (Dropout)          (None, 64)                0         
output (Dense)               (None, 10)                650       
=================================================================
Total params: 109,386
Trainable params: 109,386

Training model...
Epoch 1/5
422/422 [==============================] - 2s 4ms/step - loss: 0.3547 - accuracy: 0.8956 - val_loss: 0.1573 - val_accuracy: 0.9550
Epoch 5/5
422/422 [==============================] - 2s 4ms/step - loss: 0.0831 - accuracy: 0.9756 - val_loss: 0.0912 - val_accuracy: 0.9758

Evaluating model...
Test accuracy: 0.9762
Test loss: 0.0845

Sample predictions:
Sample 1: Predicted=7, Actual=7
Sample 2: Predicted=2, Actual=2
Sample 3: Predicted=1, Actual=1
Sample 4: Predicted=0, Actual=0
Sample 5: Predicted=4, Actual=4

Training completed successfully!
"""
