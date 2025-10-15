# Experiment 10: Bayesian Network for Heart Disease Prediction
import pandas as pd
import numpy as np
from sklearn.model_selection import train_test_split
from sklearn.preprocessing import LabelEncoder
from sklearn.metrics import accuracy_score, classification_report, confusion_matrix
from sklearn.naive_bayes import GaussianNB
import matplotlib.pyplot as plt
import seaborn as sns

def load_heart_data():
    """Load or create heart disease dataset"""
    try:
        # Try to load from UCI repository or local file
        url = "https://archive.ics.uci.edu/ml/machine-learning-databases/heart-disease/processed.cleveland.data"
        columns = ['age', 'sex', 'cp', 'trestbps', 'chol', 'fbs', 'restecg', 
                   'thalach', 'exang', 'oldpeak', 'slope', 'ca', 'thal', 'target']
        data = pd.read_csv(url, names=columns, na_values='?')
        data = data.dropna()
        # Convert target to binary (0: no disease, 1: disease)
        data['target'] = (data['target'] > 0).astype(int)
    except:
        # Create synthetic heart disease data
        print("Creating synthetic heart disease data...")
        np.random.seed(42)
        n_samples = 300
        
        data = pd.DataFrame({
            'age': np.random.randint(30, 80, n_samples),
            'sex': np.random.randint(0, 2, n_samples),
            'cp': np.random.randint(0, 4, n_samples),
            'trestbps': np.random.randint(90, 200, n_samples),
            'chol': np.random.randint(120, 350, n_samples),
            'fbs': np.random.randint(0, 2, n_samples),
            'restecg': np.random.randint(0, 3, n_samples),
            'thalach': np.random.randint(70, 200, n_samples),
            'exang': np.random.randint(0, 2, n_samples),
            'oldpeak': np.random.uniform(0, 6, n_samples),
            'slope': np.random.randint(0, 3, n_samples),
            'ca': np.random.randint(0, 4, n_samples),
            'thal': np.random.randint(0, 3, n_samples)
        })
        # Create target based on risk factors
        risk_score = (data['age'] > 55).astype(int) + \
                     (data['cp'] > 1).astype(int) + \
                     (data['trestbps'] > 140).astype(int) + \
                     (data['chol'] > 240).astype(int) + \
                     data['exang'] + \
                     (data['oldpeak'] > 2).astype(int)
        data['target'] = (risk_score > 2).astype(int)
    
    return data

def bayesian_network_analysis():
    """Perform Bayesian Network analysis on heart disease data"""
    print("=" * 70)
    print("EXPERIMENT 10: BAYESIAN NETWORK FOR HEART DISEASE PREDICTION")
    print("=" * 70)
    
    # Load data
    data = load_heart_data()
    print(f"\n1. Dataset loaded: {data.shape[0]} samples, {data.shape[1]} features")
    print(f"\nFeatures: {list(data.columns[:-1])}")
    print(f"\nTarget distribution:")
    print(data['target'].value_counts())
    
    # Prepare data
    X = data.drop('target', axis=1)
    y = data['target']
    
    # Split data
    X_train, X_test, y_train, y_test = train_test_split(
        X, y, test_size=0.3, random_state=42, stratify=y
    )
    print(f"\n2. Data split - Train: {len(X_train)}, Test: {len(X_test)}")
    
    # Train Gaussian Naive Bayes (simplified Bayesian Network)
    print("\n3. Training Gaussian Naive Bayes (Bayesian) Classifier...")
    model = GaussianNB()
    model.fit(X_train, y_train)
    
    # Predictions
    y_pred_train = model.predict(X_train)
    y_pred_test = model.predict(X_test)
    y_pred_proba = model.predict_proba(X_test)
    
    # Evaluate
    train_accuracy = accuracy_score(y_train, y_pred_train)
    test_accuracy = accuracy_score(y_test, y_pred_test)
    
    print(f"\n4. Model Performance:")
    print(f"   Training Accuracy: {train_accuracy:.4f}")
    print(f"   Testing Accuracy:  {test_accuracy:.4f}")
    
    print("\n5. Classification Report:")
    print(classification_report(y_test, y_pred_test, 
                                target_names=['No Disease', 'Disease']))
    
    # Confusion Matrix
    cm = confusion_matrix(y_test, y_pred_test)
    print("\n6. Confusion Matrix:")
    print(cm)
    
    # Feature importance (based on variance)
    feature_importance = np.var(X_train, axis=0)
    feature_names = X.columns
    importance_df = pd.DataFrame({
        'Feature': feature_names,
        'Variance': feature_importance
    }).sort_values('Variance', ascending=False)
    
    print("\n7. Feature Variance (Indicator of Importance):")
    print(importance_df.to_string(index=False))
    
    # Prior and Posterior Probabilities
    print("\n8. Class Prior Probabilities:")
    for i, prior in enumerate(model.class_prior_):
        class_name = 'No Disease' if i == 0 else 'Disease'
        print(f"   {class_name}: {prior:.4f}")
    
    # Visualization
    visualize_results(cm, importance_df, y_test, y_pred_proba, data)
    
    return model, test_accuracy

def visualize_results(cm, importance_df, y_test, y_pred_proba, data):
    """Create visualizations for Bayesian Network results"""
    fig, axes = plt.subplots(2, 2, figsize=(14, 10))
    fig.suptitle('Bayesian Network - Heart Disease Prediction', fontsize=16, fontweight='bold')
    
    # Confusion Matrix
    sns.heatmap(cm, annot=True, fmt='d', cmap='Blues', ax=axes[0, 0],
                xticklabels=['No Disease', 'Disease'],
                yticklabels=['No Disease', 'Disease'])
    axes[0, 0].set_title('Confusion Matrix')
    axes[0, 0].set_ylabel('Actual')
    axes[0, 0].set_xlabel('Predicted')
    
    # Feature Variance
    top_features = importance_df.head(10)
    axes[0, 1].barh(top_features['Feature'], top_features['Variance'], color='skyblue')
    axes[0, 1].set_title('Top 10 Features by Variance')
    axes[0, 1].set_xlabel('Variance')
    axes[0, 1].invert_yaxis()
    
    # Prediction Probabilities Distribution
    axes[1, 0].hist(y_pred_proba[:, 1], bins=20, edgecolor='black', alpha=0.7, color='coral')
    axes[1, 0].set_title('Prediction Probability Distribution')
    axes[1, 0].set_xlabel('Probability of Disease')
    axes[1, 0].set_ylabel('Frequency')
    axes[1, 0].axvline(0.5, color='red', linestyle='--', label='Decision Threshold')
    axes[1, 0].legend()
    
    # Target Distribution
    target_counts = data['target'].value_counts()
    axes[1, 1].pie(target_counts, labels=['No Disease', 'Disease'], autopct='%1.1f%%',
                   colors=['lightgreen', 'lightcoral'], startangle=90)
    axes[1, 1].set_title('Dataset Target Distribution')
    
    plt.tight_layout()
    plt.savefig('bayesian_network_heart.png', dpi=300, bbox_inches='tight')
    print("\n9. Visualization saved as 'bayesian_network_heart.png'")
    plt.show()

if __name__ == "__main__":
    model, accuracy = bayesian_network_analysis()
    print("\n" + "=" * 70)
    print(f"BAYESIAN NETWORK ANALYSIS COMPLETED - Final Accuracy: {accuracy:.4f}")
    print("=" * 70)
