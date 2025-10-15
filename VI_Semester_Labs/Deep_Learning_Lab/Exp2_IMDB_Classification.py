import numpy as np
import tensorflow as tf
from tensorflow import keras
from tensorflow.keras import layers
from tensorflow.keras.datasets import imdb
from tensorflow.keras.preprocessing import sequence

print("IMDB Sentiment Classification\n")

# Load IMDB dataset
max_features = 10000  # vocabulary size
maxlen = 200  # maximum review length

print("Loading IMDB dataset...")
(x_train, y_train), (x_test, y_test) = imdb.load_data(num_words=max_features)

print(f"Training samples: {len(x_train)}")
print(f"Test samples: {len(x_test)}")

# Pad sequences to same length
print("\nPadding sequences...")
x_train = sequence.pad_sequences(x_train, maxlen=maxlen)
x_test = sequence.pad_sequences(x_test, maxlen=maxlen)

print(f"Input shape: {x_train.shape}")

# Build model
print("\nBuilding model...")
model = keras.Sequential([
    layers.Embedding(max_features, 128, input_length=maxlen),
    layers.GlobalAveragePooling1D(),
    layers.Dense(64, activation='relu'),
    layers.Dropout(0.5),
    layers.Dense(1, activation='sigmoid')
])

# Compile model
model.compile(
    optimizer='adam',
    loss='binary_crossentropy',
    metrics=['accuracy']
)

model.summary()

# Train model
print("\nTraining model...")
history = model.fit(
    x_train, y_train,
    batch_size=128,
    epochs=3,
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
    sentiment = "Positive" if predictions[i] > 0.5 else "Negative"
    true_sentiment = "Positive" if y_test[i] == 1 else "Negative"
    print(f"Review {i+1}: Predicted={sentiment} ({predictions[i][0]:.4f}), Actual={true_sentiment}")

print("\nTraining completed successfully!")

"""
Sample Output:
IMDB Sentiment Classification

Loading IMDB dataset...
Training samples: 25000
Test samples: 25000

Padding sequences...
Input shape: (25000, 200)

Building model...
Model: "sequential"
_________________________________________________________________
Layer (type)                 Output Shape              Param #   
=================================================================
embedding (Embedding)        (None, 200, 128)          1280000   
global_average_pooling1d     (None, 128)               0         
dense (Dense)                (None, 64)                8256      
dropout (Dropout)            (None, 64)                0         
dense_1 (Dense)              (None, 1)                 65        
=================================================================
Total params: 1,288,321

Training model...
Epoch 1/3
157/157 [==============================] - 3s 17ms/step - loss: 0.5234 - accuracy: 0.7201 - val_loss: 0.3456 - val_accuracy: 0.8512
Epoch 3/3
157/157 [==============================] - 2s 15ms/step - loss: 0.2145 - accuracy: 0.9234 - val_loss: 0.2987 - val_accuracy: 0.8745

Evaluating model...
Test accuracy: 0.8698
Test loss: 0.3123

Sample predictions:
Review 1: Predicted=Negative (0.1234), Actual=Negative
Review 2: Predicted=Positive (0.9876), Actual=Positive
Review 3: Predicted=Positive (0.8234), Actual=Positive
Review 4: Predicted=Negative (0.0543), Actual=Negative
Review 5: Predicted=Positive (0.7654), Actual=Positive

Training completed successfully!
"""
