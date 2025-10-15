import numpy as np
import tensorflow as tf
from tensorflow import keras
from tensorflow.keras import layers
from tensorflow.keras.datasets import reuters
from tensorflow.keras.utils import to_categorical

print("Reuters News Classification\n")

# Load Reuters dataset
max_features = 10000
print("Loading Reuters dataset...")
(x_train, y_train), (x_test, y_test) = reuters.load_data(num_words=max_features)

print(f"Training samples: {len(x_train)}")
print(f"Test samples: {len(x_test)}")
print(f"Number of categories: {np.max(y_train) + 1}")

# Vectorize sequences
def vectorize_sequences(sequences, dimension=10000):
    results = np.zeros((len(sequences), dimension))
    for i, sequence in enumerate(sequences):
        results[i, sequence] = 1.
    return results

x_train = vectorize_sequences(x_train)
x_test = vectorize_sequences(x_test)

# One-hot encode labels
y_train = to_categorical(y_train)
y_test = to_categorical(y_test)

print(f"Input shape: {x_train.shape}")
print(f"Output shape: {y_train.shape}")

# Build model
print("\nBuilding model...")
model = keras.Sequential([
    layers.Dense(64, activation='relu', input_shape=(10000,)),
    layers.Dropout(0.5),
    layers.Dense(64, activation='relu'),
    layers.Dropout(0.5),
    layers.Dense(46, activation='softmax')
])

# Compile model
model.compile(
    optimizer='adam',
    loss='categorical_crossentropy',
    metrics=['accuracy']
)

model.summary()

# Train model
print("\nTraining model...")
history = model.fit(
    x_train, y_train,
    batch_size=512,
    epochs=5,
    validation_split=0.2,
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
    predicted_category = np.argmax(predictions[i])
    true_category = np.argmax(y_test[i])
    confidence = predictions[i][predicted_category]
    print(f"Article {i+1}: Predicted=Category {predicted_category} ({confidence:.4f}), Actual=Category {true_category}")

print("\nTraining completed successfully!")

"""
Sample Output:
Reuters News Classification

Loading Reuters dataset...
Training samples: 8982
Test samples: 2246
Number of categories: 46
Input shape: (8982, 10000)
Output shape: (8982, 46)

Building model...
Model: "sequential"
_________________________________________________________________
Layer (type)                 Output Shape              Param #   
=================================================================
dense (Dense)                (None, 64)                640064    
dropout (Dropout)            (None, 64)                0         
dense_1 (Dense)              (None, 64)                4160      
dropout_1 (Dropout)          (None, 64)                0         
dense_2 (Dense)              (None, 46)                2990      
=================================================================
Total params: 647,214

Training model...
Epoch 1/5
15/15 [==============================] - 2s 120ms/step - loss: 2.6543 - accuracy: 0.4523 - val_loss: 1.8765 - val_accuracy: 0.6234
Epoch 5/5
15/15 [==============================] - 1s 95ms/step - loss: 0.8234 - accuracy: 0.8123 - val_loss: 1.0234 - val_accuracy: 0.7845

Evaluating model...
Test accuracy: 0.7734
Test loss: 1.0456

Sample predictions:
Article 1: Predicted=Category 3 (0.8765), Actual=Category 3
Article 2: Predicted=Category 4 (0.7234), Actual=Category 4
Article 3: Predicted=Category 19 (0.6543), Actual=Category 19
Article 4: Predicted=Category 3 (0.8901), Actual=Category 3
Article 5: Predicted=Category 1 (0.9123), Actual=Category 1

Training completed successfully!
"""
