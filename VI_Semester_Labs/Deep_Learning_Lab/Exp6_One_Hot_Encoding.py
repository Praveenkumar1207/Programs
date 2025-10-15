import numpy as np
import pandas as pd
from tensorflow import keras
from sklearn.preprocessing import LabelEncoder, OneHotEncoder
import tensorflow as tf

print("One-Hot Encoding for Deep Learning\n")
print("=" * 60)

# Example 1: Manual One-Hot Encoding
def manual_one_hot_encoding():
    """Demonstrate manual one-hot encoding"""
    print("\n=== Example 1: Manual One-Hot Encoding ===\n")
    
    # Sample categorical data
    categories = ['cat', 'dog', 'bird', 'cat', 'dog', 'bird', 'fish']
    
    print("Original categorical data:")
    print(categories)
    
    # Get unique categories
    unique_categories = list(set(categories))
    unique_categories.sort()
    
    print(f"\nUnique categories: {unique_categories}")
    print(f"Number of categories: {len(unique_categories)}")
    
    # Create mapping
    category_to_index = {cat: idx for idx, cat in enumerate(unique_categories)}
    
    print("\nCategory to index mapping:")
    for cat, idx in category_to_index.items():
        print(f"  {cat}: {idx}")
    
    # Manual one-hot encoding
    num_categories = len(unique_categories)
    one_hot_manual = np.zeros((len(categories), num_categories))
    
    for i, cat in enumerate(categories):
        idx = category_to_index[cat]
        one_hot_manual[i, idx] = 1
    
    print("\nOne-hot encoded matrix:")
    print(one_hot_manual)
    
    # Show correspondence
    print("\nOriginal → One-Hot Encoding:")
    for i, cat in enumerate(categories):
        print(f"{cat:6s} → {one_hot_manual[i]}")
    
    return one_hot_manual

# Example 2: Using Keras to_categorical
def keras_one_hot_encoding():
    """One-hot encoding using Keras"""
    print("\n\n=== Example 2: Keras to_categorical ===\n")
    
    # Sample integer labels
    labels = np.array([0, 1, 2, 0, 1, 2, 3, 0, 1])
    
    print("Original integer labels:")
    print(labels)
    
    # One-hot encode
    num_classes = 4
    one_hot = keras.utils.to_categorical(labels, num_classes)
    
    print(f"\nOne-hot encoded (num_classes={num_classes}):")
    print(one_hot)
    
    print("\nShape:", one_hot.shape)
    print(f"Original: {labels.shape}, One-hot: {one_hot.shape}")
    
    # Demonstrate reverse operation
    print("\nReverse operation (argmax):")
    decoded = np.argmax(one_hot, axis=1)
    print(f"Decoded: {decoded}")
    print(f"Match with original: {np.array_equal(labels, decoded)}")
    
    return one_hot

# Example 3: Using sklearn LabelEncoder and OneHotEncoder
def sklearn_one_hot_encoding():
    """One-hot encoding using sklearn"""
    print("\n\n=== Example 3: Sklearn One-Hot Encoding ===\n")
    
    # Sample categorical data
    animals = np.array(['cat', 'dog', 'bird', 'cat', 'dog', 'bird', 'fish', 'cat'])
    
    print("Original data:")
    print(animals)
    
    # Step 1: Label Encoding
    label_encoder = LabelEncoder()
    integer_encoded = label_encoder.fit_transform(animals)
    
    print("\nAfter Label Encoding:")
    print(integer_encoded)
    print(f"Classes: {label_encoder.classes_}")
    
    # Step 2: One-Hot Encoding
    one_hot_encoder = OneHotEncoder(sparse=False)
    integer_encoded = integer_encoded.reshape(-1, 1)
    one_hot_encoded = one_hot_encoder.fit_transform(integer_encoded)
    
    print("\nOne-Hot Encoded:")
    print(one_hot_encoded)
    
    # Show mapping
    print("\nMapping:")
    for i, animal in enumerate(animals):
        print(f"{animal:6s} → {integer_encoded[i][0]} → {one_hot_encoded[i]}")
    
    return one_hot_encoded, label_encoder

# Example 4: Pandas get_dummies
def pandas_one_hot_encoding():
    """One-hot encoding using pandas"""
    print("\n\n=== Example 4: Pandas get_dummies ===\n")
    
    # Create DataFrame
    df = pd.DataFrame({
        'Animal': ['cat', 'dog', 'bird', 'cat', 'dog'],
        'Color': ['brown', 'white', 'blue', 'black', 'brown'],
        'Size': ['small', 'large', 'small', 'small', 'large']
    })
    
    print("Original DataFrame:")
    print(df)
    
    # One-hot encode all categorical columns
    df_encoded = pd.get_dummies(df, columns=['Animal', 'Color', 'Size'])
    
    print("\nOne-Hot Encoded DataFrame:")
    print(df_encoded)
    
    print("\nColumn names:")
    print(df_encoded.columns.tolist())
    
    return df_encoded

# Example 5: One-Hot Encoding in Neural Network
def neural_network_with_one_hot():
    """Demonstrate one-hot encoding in neural network"""
    print("\n\n=== Example 5: One-Hot in Neural Network ===\n")
    
    # Sample data: Multi-class classification
    num_samples = 1000
    num_features = 20
    num_classes = 5
    
    # Generate synthetic data
    X = np.random.randn(num_samples, num_features)
    y = np.random.randint(0, num_classes, num_samples)
    
    print(f"Input data shape: {X.shape}")
    print(f"Labels shape (before one-hot): {y.shape}")
    print(f"Sample labels: {y[:10]}")
    
    # One-hot encode labels
    y_one_hot = keras.utils.to_categorical(y, num_classes)
    
    print(f"\nLabels shape (after one-hot): {y_one_hot.shape}")
    print(f"Sample one-hot encoded labels:")
    print(y_one_hot[:5])
    
    # Build model
    model = keras.Sequential([
        keras.layers.Dense(64, activation='relu', input_shape=(num_features,)),
        keras.layers.Dropout(0.3),
        keras.layers.Dense(32, activation='relu'),
        keras.layers.Dense(num_classes, activation='softmax')  # Output layer size matches num_classes
    ])
    
    model.compile(
        optimizer='adam',
        loss='categorical_crossentropy',  # For one-hot encoded labels
        metrics=['accuracy']
    )
    
    print("\nModel architecture:")
    model.summary()
    
    # Train model
    print("\nTraining model...")
    history = model.fit(
        X, y_one_hot,
        batch_size=32,
        epochs=5,
        validation_split=0.2,
        verbose=1
    )
    
    # Make predictions
    predictions = model.predict(X[:5], verbose=0)
    
    print("\nSample predictions:")
    print("Predicted probabilities:")
    print(predictions)
    
    print("\nPredicted classes:")
    predicted_classes = np.argmax(predictions, axis=1)
    true_classes = y[:5]
    
    for i in range(5):
        print(f"Sample {i+1}: Predicted={predicted_classes[i]}, True={true_classes[i]}, "
              f"Match={'✓' if predicted_classes[i] == true_classes[i] else '✗'}")
    
    return model, history

# Example 6: Sparse vs Dense One-Hot
def sparse_vs_dense_encoding():
    """Compare sparse and dense one-hot encoding"""
    print("\n\n=== Example 6: Sparse vs Dense Encoding ===\n")
    
    # Large vocabulary example
    vocab_size = 10000
    num_samples = 100
    
    # Integer encoded data
    integer_data = np.random.randint(0, vocab_size, num_samples)
    
    print(f"Vocabulary size: {vocab_size}")
    print(f"Number of samples: {num_samples}")
    print(f"Integer encoded data shape: {integer_data.shape}")
    print(f"Memory usage (integer): {integer_data.nbytes} bytes")
    
    # Dense one-hot encoding
    one_hot_dense = keras.utils.to_categorical(integer_data, vocab_size)
    
    print(f"\nDense one-hot shape: {one_hot_dense.shape}")
    print(f"Memory usage (dense): {one_hot_dense.nbytes} bytes")
    print(f"Memory increase: {one_hot_dense.nbytes / integer_data.nbytes:.2f}x")
    
    # Sparse representation
    print("\nSparse representation is more memory efficient for large vocabularies")
    print("Use integer encoding + Embedding layer instead of one-hot encoding")
    
    # Embedding layer example
    embedding_dim = 128
    
    model = keras.Sequential([
        keras.layers.Embedding(vocab_size, embedding_dim, input_length=1),
        keras.layers.Flatten(),
        keras.layers.Dense(10, activation='softmax')
    ])
    
    print(f"\nEmbedding layer parameters: {vocab_size * embedding_dim:,}")
    print(f"Much more efficient than dense one-hot: {vocab_size * num_samples:,}")

def main():
    # Run all examples
    manual_one_hot_encoding()
    keras_one_hot_encoding()
    sklearn_one_hot_encoding()
    pandas_one_hot_encoding()
    neural_network_with_one_hot()
    sparse_vs_dense_encoding()
    
    print("\n" + "=" * 60)
    print("One-Hot Encoding Demonstration Complete!")
    print("=" * 60)
    
    # Summary
    print("\n=== KEY TAKEAWAYS ===\n")
    print("1. One-hot encoding converts categories to binary vectors")
    print("2. Each category gets a unique position in the vector")
    print("3. Essential for multi-class classification in neural networks")
    print("4. Use categorical_crossentropy loss with one-hot labels")
    print("5. For large vocabularies, use embedding layers instead")
    print("6. Always match output layer size with number of classes")

if __name__ == "__main__":
    main()

"""
Sample Output:
One-Hot Encoding for Deep Learning

============================================================

=== Example 1: Manual One-Hot Encoding ===

Original categorical data:
['cat', 'dog', 'bird', 'cat', 'dog', 'bird', 'fish']

Unique categories: ['bird', 'cat', 'dog', 'fish']
Number of categories: 4

Category to index mapping:
  bird: 0
  cat: 1
  dog: 2
  fish: 3

One-hot encoded matrix:
[[0. 1. 0. 0.]
 [0. 0. 1. 0.]
 [1. 0. 0. 0.]
 [0. 1. 0. 0.]
 [0. 0. 1. 0.]
 [1. 0. 0. 0.]
 [0. 0. 0. 1.]]

Original → One-Hot Encoding:
cat    → [0. 1. 0. 0.]
dog    → [0. 0. 1. 0.]
bird   → [1. 0. 0. 0.]


=== Example 2: Keras to_categorical ===

Original integer labels:
[0 1 2 0 1 2 3 0 1]

One-hot encoded (num_classes=4):
[[1. 0. 0. 0.]
 [0. 1. 0. 0.]
 [0. 0. 1. 0.]
 [1. 0. 0. 0.]
 [0. 1. 0. 0.]
 [0. 0. 1. 0.]
 [0. 0. 0. 1.]
 [1. 0. 0. 0.]
 [0. 1. 0. 0.]]

Shape: (9, 4)
Original: (9,), One-hot: (9, 4)

Reverse operation (argmax):
Decoded: [0 1 2 0 1 2 3 0 1]
Match with original: True

Training model...
Epoch 1/5
25/25 [==============================] - 1s 25ms/step - loss: 1.6234 - accuracy: 0.2100 - val_loss: 1.6012 - val_accuracy: 0.2400
Epoch 5/5
25/25 [==============================] - 0s 18ms/step - loss: 1.5234 - accuracy: 0.3200 - val_loss: 1.5456 - val_accuracy: 0.3100

Sample predictions:
Predicted probabilities:
[[0.18 0.22 0.19 0.21 0.20]
 [0.17 0.23 0.18 0.22 0.20]
 [0.19 0.21 0.20 0.19 0.21]
 [0.20 0.20 0.19 0.21 0.20]
 [0.18 0.22 0.21 0.19 0.20]]

Predicted classes:
Sample 1: Predicted=1, True=2, Match=✗
Sample 2: Predicted=1, True=4, Match=✗
Sample 3: Predicted=4, True=3, Match=✗
Sample 4: Predicted=3, True=1, Match=✗
Sample 5: Predicted=1, True=0, Match=✗

============================================================
One-Hot Encoding Demonstration Complete!
============================================================

=== KEY TAKEAWAYS ===

1. One-hot encoding converts categories to binary vectors
2. Each category gets a unique position in the vector
3. Essential for multi-class classification in neural networks
4. Use categorical_crossentropy loss with one-hot labels
5. For large vocabularies, use embedding layers instead
6. Always match output layer size with number of classes
"""
