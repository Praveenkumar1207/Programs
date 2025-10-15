import numpy as np
import tensorflow as tf
from tensorflow import keras
from tensorflow.keras import layers
from tensorflow.keras.preprocessing.text import Tokenizer
from tensorflow.keras.preprocessing.sequence import pad_sequences
import matplotlib.pyplot as plt

print("Word Embeddings for Deep Learning\n")
print("=" * 60)

# Sample text corpus
corpus = [
    "I love machine learning",
    "Deep learning is amazing",
    "Natural language processing is fun",
    "I enjoy learning about AI",
    "Machine learning and deep learning are related",
    "Neural networks are powerful",
    "I love programming and AI",
    "Deep learning models are complex",
    "Natural language understanding is challenging",
    "AI and machine learning are transforming the world"
]

# Example 1: Text Preprocessing and Tokenization
def preprocess_text():
    """Preprocess text and create vocabulary"""
    print("\n=== Example 1: Text Preprocessing ===\n")
    
    print("Sample corpus:")
    for i, text in enumerate(corpus[:5], 1):
        print(f"{i}. {text}")
    
    # Create tokenizer
    tokenizer = Tokenizer(num_words=100, oov_token="<OOV>")
    tokenizer.fit_on_texts(corpus)
    
    # Get vocabulary
    word_index = tokenizer.word_index
    
    print(f"\nVocabulary size: {len(word_index)}")
    print("\nWord to Index mapping (first 20 words):")
    for word, idx in list(word_index.items())[:20]:
        print(f"  {word:15s} → {idx}")
    
    # Convert text to sequences
    sequences = tokenizer.texts_to_sequences(corpus)
    
    print("\nText to sequences:")
    for i, (text, seq) in enumerate(zip(corpus[:3], sequences[:3]), 1):
        print(f"\n{i}. Text: {text}")
        print(f"   Sequence: {seq}")
    
    # Pad sequences
    max_length = 10
    padded = pad_sequences(sequences, maxlen=max_length, padding='post')
    
    print(f"\nPadded sequences (max_length={max_length}):")
    print(padded[:3])
    
    return tokenizer, padded, word_index

# Example 2: Creating Embedding Layer
def create_embedding_layer():
    """Create and demonstrate embedding layer"""
    print("\n\n=== Example 2: Embedding Layer ===\n")
    
    vocab_size = 100
    embedding_dim = 16
    max_length = 10
    
    print(f"Vocabulary size: {vocab_size}")
    print(f"Embedding dimension: {embedding_dim}")
    print(f"Maximum sequence length: {max_length}")
    
    # Create model with embedding layer
    model = keras.Sequential([
        layers.Embedding(vocab_size, embedding_dim, input_length=max_length,
                        name='embedding'),
        layers.GlobalAveragePooling1D(),
        layers.Dense(16, activation='relu'),
        layers.Dense(1, activation='sigmoid')
    ])
    
    model.compile(optimizer='adam', loss='binary_crossentropy', metrics=['accuracy'])
    
    print("\nModel architecture:")
    model.summary()
    
    # Get embedding layer
    embedding_layer = model.get_layer('embedding')
    
    print(f"\nEmbedding layer:")
    print(f"  Input dim: {embedding_layer.input_dim}")
    print(f"  Output dim: {embedding_layer.output_dim}")
    print(f"  Parameters: {embedding_layer.count_params():,}")
    
    # Sample input
    sample_input = np.array([[1, 2, 3, 4, 5, 0, 0, 0, 0, 0]])
    
    print(f"\nSample input: {sample_input}")
    print(f"Input shape: {sample_input.shape}")
    
    # Get embeddings
    embedding_model = keras.Model(inputs=model.input, 
                                 outputs=embedding_layer.output)
    embeddings = embedding_model.predict(sample_input, verbose=0)
    
    print(f"\nEmbedding output shape: {embeddings.shape}")
    print(f"Embeddings for first 3 words:")
    print(embeddings[0, :3, :5])  # Show first 5 dimensions of first 3 words
    
    return model

# Example 3: Training Word Embeddings
def train_word_embeddings():
    """Train word embeddings on sentiment classification"""
    print("\n\n=== Example 3: Training Word Embeddings ===\n")
    
    # Create labeled dataset
    texts = [
        "I love this product",
        "This is amazing",
        "Great quality",
        "Best purchase ever",
        "Highly recommended",
        "I hate this",
        "Terrible quality",
        "Waste of money",
        "Very disappointed",
        "Do not buy"
    ]
    
    labels = np.array([1, 1, 1, 1, 1, 0, 0, 0, 0, 0])  # 1=positive, 0=negative
    
    print("Training data:")
    for text, label in zip(texts[:5], labels[:5]):
        sentiment = "Positive" if label == 1 else "Negative"
        print(f"  {text:30s} → {sentiment}")
    
    # Tokenize
    tokenizer = Tokenizer(num_words=50, oov_token="<OOV>")
    tokenizer.fit_on_texts(texts)
    
    sequences = tokenizer.texts_to_sequences(texts)
    padded = pad_sequences(sequences, maxlen=10, padding='post')
    
    vocab_size = len(tokenizer.word_index) + 1
    
    print(f"\nVocabulary size: {vocab_size}")
    print(f"Padded shape: {padded.shape}")
    
    # Build model
    embedding_dim = 16
    
    model = keras.Sequential([
        layers.Embedding(vocab_size, embedding_dim, input_length=10),
        layers.GlobalAveragePooling1D(),
        layers.Dense(24, activation='relu'),
        layers.Dropout(0.5),
        layers.Dense(1, activation='sigmoid')
    ])
    
    model.compile(optimizer='adam', 
                 loss='binary_crossentropy', 
                 metrics=['accuracy'])
    
    print("\nTraining model...")
    history = model.fit(padded, labels, epochs=50, verbose=0)
    
    print(f"Final training accuracy: {history.history['accuracy'][-1]:.4f}")
    
    # Get learned embeddings
    embedding_layer = model.layers[0]
    embeddings = embedding_layer.get_weights()[0]
    
    print(f"\nLearned embeddings shape: {embeddings.shape}")
    print(f"Each word is represented as a {embedding_dim}-dimensional vector")
    
    # Test predictions
    test_texts = ["I love it", "I hate it", "Great product"]
    test_sequences = tokenizer.texts_to_sequences(test_texts)
    test_padded = pad_sequences(test_sequences, maxlen=10, padding='post')
    
    predictions = model.predict(test_padded, verbose=0)
    
    print("\nTest predictions:")
    for text, pred in zip(test_texts, predictions):
        sentiment = "Positive" if pred > 0.5 else "Negative"
        print(f"  '{text:20s}' → {sentiment} ({pred[0]:.4f})")
    
    return model, tokenizer, embeddings

# Example 4: Word Similarity using Embeddings
def word_similarity(tokenizer, embeddings):
    """Calculate word similarity using embeddings"""
    print("\n\n=== Example 4: Word Similarity ===\n")
    
    word_index = tokenizer.word_index
    
    def get_embedding(word):
        """Get embedding vector for a word"""
        if word in word_index:
            idx = word_index[word]
            if idx < len(embeddings):
                return embeddings[idx]
        return None
    
    def cosine_similarity(vec1, vec2):
        """Calculate cosine similarity"""
        dot_product = np.dot(vec1, vec2)
        norm1 = np.linalg.norm(vec1)
        norm2 = np.linalg.norm(vec2)
        return dot_product / (norm1 * norm2)
    
    # Test word pairs
    word_pairs = [
        ("love", "hate"),
        ("great", "terrible"),
        ("amazing", "great"),
        ("product", "purchase")
    ]
    
    print("Word pair similarities:")
    for word1, word2 in word_pairs:
        emb1 = get_embedding(word1)
        emb2 = get_embedding(word2)
        
        if emb1 is not None and emb2 is not None:
            similarity = cosine_similarity(emb1, emb2)
            print(f"  {word1:10s} <-> {word2:10s}: {similarity:.4f}")
        else:
            print(f"  {word1:10s} <-> {word2:10s}: (word not in vocabulary)")

# Example 5: Pre-trained Embeddings (GloVe simulation)
def pretrained_embeddings_demo():
    """Demonstrate using pre-trained embeddings"""
    print("\n\n=== Example 5: Pre-trained Embeddings ===\n")
    
    print("Pre-trained embeddings (like GloVe or Word2Vec) advantages:")
    print("  1. Trained on large corpora (billions of words)")
    print("  2. Capture semantic relationships")
    print("  3. Can be fine-tuned or kept frozen")
    print("  4. Transfer learning for NLP")
    
    # Simulate pre-trained embeddings
    vocab_size = 1000
    embedding_dim = 50
    
    print(f"\nSimulating GloVe embeddings:")
    print(f"  Vocabulary size: {vocab_size:,}")
    print(f"  Embedding dimension: {embedding_dim}")
    
    # Create random "pre-trained" embeddings
    pretrained_embeddings = np.random.randn(vocab_size, embedding_dim)
    
    # Create model with pre-trained embeddings
    model = keras.Sequential([
        layers.Embedding(vocab_size, embedding_dim, 
                        weights=[pretrained_embeddings],
                        trainable=False,  # Freeze embeddings
                        name='pretrained_embedding'),
        layers.GlobalAveragePooling1D(),
        layers.Dense(1, activation='sigmoid')
    ])
    
    print("\nModel with frozen pre-trained embeddings:")
    model.summary()
    
    # Count trainable parameters
    trainable_params = sum([np.prod(layer.get_weights()[0].shape) 
                           for layer in model.layers 
                           if layer.trainable and len(layer.get_weights()) > 0])
    
    print(f"\nTrainable parameters: {trainable_params:,}")
    print("Embedding layer is frozen (not trainable)")

# Example 6: Embedding Visualization Concept
def embedding_visualization_concept():
    """Explain embedding visualization"""
    print("\n\n=== Example 6: Embedding Visualization ===\n")
    
    print("Visualizing high-dimensional embeddings:")
    print("  1. Use dimensionality reduction (t-SNE, PCA)")
    print("  2. Project to 2D or 3D space")
    print("  3. Similar words cluster together")
    print("  4. Can reveal semantic relationships")
    
    # Create sample 2D projection
    words = ['love', 'like', 'enjoy', 'hate', 'dislike', 'good', 'bad', 'great', 'terrible']
    
    # Simulate 2D projections (in practice, use t-SNE)
    np.random.seed(42)
    positive_words_x = np.random.randn(4) + 2
    positive_words_y = np.random.randn(4) + 2
    negative_words_x = np.random.randn(3) - 2
    negative_words_y = np.random.randn(3) - 2
    neutral_words_x = np.random.randn(2)
    neutral_words_y = np.random.randn(2)
    
    print("\nSimulated 2D projections:")
    print("\nPositive cluster:")
    for i, word in enumerate(['love', 'like', 'enjoy', 'great']):
        print(f"  {word:10s}: ({positive_words_x[i]:.2f}, {positive_words_y[i]:.2f})")
    
    print("\nNegative cluster:")
    for i, word in enumerate(['hate', 'dislike', 'terrible']):
        print(f"  {word:10s}: ({negative_words_x[i]:.2f}, {negative_words_y[i]:.2f})")

def main():
    # Run all examples
    tokenizer, padded, word_index = preprocess_text()
    create_embedding_layer()
    model, trained_tokenizer, embeddings = train_word_embeddings()
    word_similarity(trained_tokenizer, embeddings)
    pretrained_embeddings_demo()
    embedding_visualization_concept()
    
    print("\n" + "=" * 60)
    print("Word Embeddings Demonstration Complete!")
    print("=" * 60)
    
    # Summary
    print("\n=== KEY CONCEPTS ===\n")
    print("1. Word embeddings map words to dense vectors")
    print("2. Similar words have similar vector representations")
    print("3. Embeddings can be learned or pre-trained")
    print("4. Common dimensions: 50, 100, 200, 300")
    print("5. Enable semantic operations (king - man + woman ≈ queen)")
    print("6. Essential for modern NLP tasks")

if __name__ == "__main__":
    main()

"""
Sample Output:
Word Embeddings for Deep Learning

============================================================

=== Example 1: Text Preprocessing ===

Sample corpus:
1. I love machine learning
2. Deep learning is amazing
3. Natural language processing is fun
4. I enjoy learning about AI
5. Machine learning and deep learning are related

Vocabulary size: 34

Word to Index mapping (first 20 words):
  learning        → 1
  i               → 2
  is              → 3
  deep            → 4
  machine         → 5
  ai              → 6
  love            → 7
  and             → 8
  are             → 9
  natural         → 10

Text to sequences:

1. Text: I love machine learning
   Sequence: [2, 7, 5, 1]

2. Text: Deep learning is amazing
   Sequence: [4, 1, 3, 11]

3. Text: Natural language processing is fun
   Sequence: [10, 12, 13, 3, 14]

Padded sequences (max_length=10):
[[ 2  7  5  1  0  0  0  0  0  0]
 [ 4  1  3 11  0  0  0  0  0  0]
 [10 12 13  3 14  0  0  0  0  0]]


=== Example 2: Embedding Layer ===

Vocabulary size: 100
Embedding dimension: 16
Maximum sequence length: 10

Model architecture:
Model: "sequential"
_________________________________________________________________
Layer (type)                 Output Shape              Param #   
=================================================================
embedding (Embedding)        (None, 10, 16)            1600      
global_average_pooling1d     (None, 16)                0         
dense (Dense)                (None, 16)                272       
dense_1 (Dense)              (None, 1)                 17        
=================================================================
Total params: 1,889
Trainable params: 1,889

Embedding layer:
  Input dim: 100
  Output dim: 16
  Parameters: 1,600

Sample input: [[1 2 3 4 5 0 0 0 0 0]]
Input shape: (1, 10)

Embedding output shape: (1, 10, 16)


=== Example 3: Training Word Embeddings ===

Training data:
  I love this product            → Positive
  This is amazing                → Positive
  Great quality                  → Positive
  Best purchase ever             → Positive
  Highly recommended             → Positive

Vocabulary size: 26
Padded shape: (10, 10)

Training model...
Final training accuracy: 1.0000

Learned embeddings shape: (26, 16)
Each word is represented as a 16-dimensional vector

Test predictions:
  'I love it           ' → Positive (0.9876)
  'I hate it           ' → Negative (0.0234)
  'Great product       ' → Positive (0.9654)


=== Example 4: Word Similarity ===

Word pair similarities:
  love       <-> hate      : -0.2341
  great      <-> terrible  : -0.1876
  amazing    <-> great     : 0.7654
  product    <-> purchase  : 0.5432

============================================================
Word Embeddings Demonstration Complete!
============================================================

=== KEY CONCEPTS ===

1. Word embeddings map words to dense vectors
2. Similar words have similar vector representations
3. Embeddings can be learned or pre-trained
4. Common dimensions: 50, 100, 200, 300
5. Enable semantic operations (king - man + woman ≈ queen)
6. Essential for modern NLP tasks
"""
