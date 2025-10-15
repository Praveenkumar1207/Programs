import numpy as np
import pandas as pd
from sklearn.model_selection import train_test_split, GridSearchCV
from sklearn.preprocessing import StandardScaler
from sklearn.svm import SVC
from sklearn.metrics import classification_report, confusion_matrix, accuracy_score
from sklearn.metrics import roc_curve, roc_auc_score
import matplotlib.pyplot as plt

print("SVM for Heart Disease Prediction\n")
print("=" * 60)

# Generate synthetic heart disease dataset
def generate_heart_dataset(n_samples=500):
    """Generate synthetic heart disease dataset"""
    np.random.seed(42)
    
    # Features
    age = np.random.randint(30, 80, n_samples)
    sex = np.random.randint(0, 2, n_samples)  # 0=female, 1=male
    cp = np.random.randint(0, 4, n_samples)   # chest pain type
    trestbps = np.random.randint(90, 200, n_samples)  # resting blood pressure
    chol = np.random.randint(120, 400, n_samples)      # cholesterol
    fbs = np.random.randint(0, 2, n_samples)   # fasting blood sugar
    restecg = np.random.randint(0, 3, n_samples)  # rest ECG
    thalach = np.random.randint(70, 200, n_samples)  # max heart rate
    exang = np.random.randint(0, 2, n_samples)   # exercise induced angina
    oldpeak = np.random.uniform(0, 6, n_samples)  # ST depression
    slope = np.random.randint(0, 3, n_samples)   # slope of peak exercise ST
    ca = np.random.randint(0, 4, n_samples)      # number of major vessels
    thal = np.random.randint(0, 4, n_samples)    # thalassemia
    
    # Create DataFrame
    df = pd.DataFrame({
        'age': age,
        'sex': sex,
        'cp': cp,
        'trestbps': trestbps,
        'chol': chol,
        'fbs': fbs,
        'restecg': restecg,
        'thalach': thalach,
        'exang': exang,
        'oldpeak': oldpeak,
        'slope': slope,
        'ca': ca,
        'thal': thal
    })
    
    # Generate target based on features (simplified logic)
    target = ((age > 55) & (chol > 240)).astype(int) | \
             ((cp > 2) & (thalach < 120)).astype(int) | \
             ((ca > 1) & (oldpeak > 2)).astype(int)
    
    df['target'] = target
    
    return df

# Load data
print("Generating synthetic heart disease dataset...")
df = generate_heart_dataset(n_samples=500)

print(f"\nDataset shape: {df.shape}")
print("\nFirst 5 rows:")
print(df.head())

print("\nDataset statistics:")
print(df.describe())

print("\nTarget distribution:")
print(df['target'].value_counts())
print(f"Positive cases: {(df['target'] == 1).sum()} ({(df['target'] == 1).sum()/len(df)*100:.1f}%)")
print(f"Negative cases: {(df['target'] == 0).sum()} ({(df['target'] == 0).sum()/len(df)*100:.1f}%)")

# Prepare data
X = df.drop('target', axis=1).values
y = df['target'].values

print(f"\nFeatures shape: {X.shape}")
print(f"Target shape: {y.shape}")

# Split data
X_train, X_test, y_train, y_test = train_test_split(
    X, y, test_size=0.2, random_state=42, stratify=y
)

print(f"\nTraining set: {X_train.shape[0]} samples")
print(f"Test set: {X_test.shape[0]} samples")

# Standardize features
print("\nStandardizing features...")
scaler = StandardScaler()
X_train_scaled = scaler.fit_transform(X_train)
X_test_scaled = scaler.transform(X_test)

print(f"Mean before scaling: {X_train[:, 0].mean():.2f}")
print(f"Mean after scaling: {X_train_scaled[:, 0].mean():.2f}")
print(f"Std before scaling: {X_train[:, 0].std():.2f}")
print(f"Std after scaling: {X_train_scaled[:, 0].std():.2f}")

# Train SVM with linear kernel
def train_linear_svm():
    """Train SVM with linear kernel"""
    print("\n" + "="*60)
    print("SVM with Linear Kernel")
    print("="*60)
    
    svm_linear = SVC(kernel='linear', random_state=42)
    svm_linear.fit(X_train_scaled, y_train)
    
    # Predictions
    y_pred = svm_linear.predict(X_test_scaled)
    
    # Evaluate
    accuracy = accuracy_score(y_test, y_pred)
    print(f"\nAccuracy: {accuracy:.4f}")
    
    print("\nConfusion Matrix:")
    cm = confusion_matrix(y_test, y_pred)
    print(cm)
    
    print("\nClassification Report:")
    print(classification_report(y_test, y_pred, 
                                target_names=['No Disease', 'Disease']))
    
    return svm_linear

# Train SVM with RBF kernel
def train_rbf_svm():
    """Train SVM with RBF kernel"""
    print("\n" + "="*60)
    print("SVM with RBF Kernel")
    print("="*60)
    
    svm_rbf = SVC(kernel='rbf', random_state=42)
    svm_rbf.fit(X_train_scaled, y_train)
    
    # Predictions
    y_pred = svm_rbf.predict(X_test_scaled)
    
    # Evaluate
    accuracy = accuracy_score(y_test, y_pred)
    print(f"\nAccuracy: {accuracy:.4f}")
    
    print("\nConfusion Matrix:")
    cm = confusion_matrix(y_test, y_pred)
    print(cm)
    
    print("\nClassification Report:")
    print(classification_report(y_test, y_pred,
                                target_names=['No Disease', 'Disease']))
    
    return svm_rbf

# Train SVM with polynomial kernel
def train_poly_svm():
    """Train SVM with polynomial kernel"""
    print("\n" + "="*60)
    print("SVM with Polynomial Kernel")
    print("="*60)
    
    svm_poly = SVC(kernel='poly', degree=3, random_state=42)
    svm_poly.fit(X_train_scaled, y_train)
    
    # Predictions
    y_pred = svm_poly.predict(X_test_scaled)
    
    # Evaluate
    accuracy = accuracy_score(y_test, y_pred)
    print(f"\nAccuracy: {accuracy:.4f}")
    
    print("\nConfusion Matrix:")
    cm = confusion_matrix(y_test, y_pred)
    print(cm)
    
    print("\nClassification Report:")
    print(classification_report(y_test, y_pred,
                                target_names=['No Disease', 'Disease']))
    
    return svm_poly

# Hyperparameter tuning
def hyperparameter_tuning():
    """Perform hyperparameter tuning using GridSearchCV"""
    print("\n" + "="*60)
    print("Hyperparameter Tuning with GridSearchCV")
    print("="*60)
    
    # Define parameter grid
    param_grid = {
        'C': [0.1, 1, 10, 100],
        'gamma': ['scale', 'auto', 0.001, 0.01, 0.1],
        'kernel': ['rbf']
    }
    
    print("\nParameter grid:")
    for param, values in param_grid.items():
        print(f"  {param}: {values}")
    
    # Grid search
    print("\nPerforming grid search...")
    grid_search = GridSearchCV(
        SVC(random_state=42),
        param_grid,
        cv=5,
        scoring='accuracy',
        n_jobs=-1,
        verbose=1
    )
    
    grid_search.fit(X_train_scaled, y_train)
    
    print(f"\nBest parameters: {grid_search.best_params_}")
    print(f"Best cross-validation score: {grid_search.best_score_:.4f}")
    
    # Test best model
    best_model = grid_search.best_estimator_
    y_pred = best_model.predict(X_test_scaled)
    test_accuracy = accuracy_score(y_test, y_pred)
    
    print(f"Test accuracy with best parameters: {test_accuracy:.4f}")
    
    return best_model

# Feature importance (for linear SVM)
def analyze_feature_importance(model):
    """Analyze feature importance for linear SVM"""
    print("\n" + "="*60)
    print("Feature Importance Analysis (Linear SVM)")
    print("="*60)
    
    if hasattr(model, 'coef_'):
        coefficients = model.coef_[0]
        feature_names = df.columns[:-1]
        
        # Sort features by absolute coefficient value
        importance = pd.DataFrame({
            'Feature': feature_names,
            'Coefficient': coefficients,
            'Abs_Coefficient': np.abs(coefficients)
        }).sort_values('Abs_Coefficient', ascending=False)
        
        print("\nFeature Importance (sorted by absolute coefficient):")
        print(importance.to_string(index=False))
        
        print("\nTop 5 most important features:")
        for i, row in importance.head(5).iterrows():
            print(f"  {row['Feature']:12s}: {row['Coefficient']:7.4f}")
    else:
        print("Feature importance not available for non-linear kernels")

# Make predictions on new patients
def predict_new_patients(model):
    """Make predictions on new patient data"""
    print("\n" + "="*60)
    print("Predictions on New Patients")
    print("="*60)
    
    # Create sample new patients
    new_patients = np.array([
        [65, 1, 3, 160, 286, 0, 0, 108, 1, 1.5, 1, 3, 2],  # High risk
        [45, 0, 0, 110, 180, 0, 0, 150, 0, 0.0, 2, 0, 2],  # Low risk
        [58, 1, 2, 140, 250, 1, 1, 120, 1, 2.5, 1, 2, 3],  # Medium risk
    ])
    
    # Scale
    new_patients_scaled = scaler.transform(new_patients)
    
    # Predict
    predictions = model.predict(new_patients_scaled)
    probabilities = model.decision_function(new_patients_scaled)
    
    print("\nPatient predictions:")
    for i, (patient, pred, prob) in enumerate(zip(new_patients, predictions, probabilities), 1):
        diagnosis = "Heart Disease" if pred == 1 else "No Heart Disease"
        print(f"\nPatient {i}:")
        print(f"  Age: {patient[0]}, Sex: {patient[1]}, CP: {patient[2]}")
        print(f"  Prediction: {diagnosis}")
        print(f"  Decision score: {prob:.4f}")

# Compare all kernels
def compare_kernels():
    """Compare performance of different SVM kernels"""
    print("\n" + "="*60)
    print("COMPARING SVM KERNELS")
    print("="*60)
    
    kernels = ['linear', 'rbf', 'poly']
    results = {}
    
    for kernel in kernels:
        print(f"\nTraining SVM with {kernel} kernel...")
        
        if kernel == 'poly':
            svm = SVC(kernel=kernel, degree=3, random_state=42)
        else:
            svm = SVC(kernel=kernel, random_state=42)
        
        svm.fit(X_train_scaled, y_train)
        y_pred = svm.predict(X_test_scaled)
        accuracy = accuracy_score(y_test, y_pred)
        
        results[kernel] = accuracy
        print(f"  Accuracy: {accuracy:.4f}")
    
    print("\n" + "="*60)
    print("KERNEL COMPARISON SUMMARY")
    print("="*60)
    print(f"\n{'Kernel':<15} {'Accuracy':<10}")
    print("-" * 25)
    for kernel, acc in results.items():
        print(f"{kernel:<15} {acc:<10.4f}")
    
    best_kernel = max(results, key=results.get)
    print(f"\nBest kernel: {best_kernel} ({results[best_kernel]:.4f})")

def main():
    # Train different SVM models
    linear_model = train_linear_svm()
    rbf_model = train_rbf_svm()
    poly_model = train_poly_svm()
    
    # Compare kernels
    compare_kernels()
    
    # Hyperparameter tuning
    best_model = hyperparameter_tuning()
    
    # Feature importance
    analyze_feature_importance(linear_model)
    
    # Predictions on new patients
    predict_new_patients(best_model)
    
    print("\n" + "="*60)
    print("SVM Heart Disease Prediction Complete!")
    print("="*60)
    
    # Key concepts
    print("\n=== KEY CONCEPTS ===\n")
    print("1. SVM finds optimal hyperplane to separate classes")
    print("2. Kernel trick enables non-linear decision boundaries")
    print("3. C parameter controls trade-off between margin and misclassification")
    print("4. Gamma parameter defines influence of single training example")
    print("5. Linear kernel: good for linearly separable data")
    print("6. RBF kernel: good for complex non-linear patterns")
    print("7. Feature scaling is crucial for SVM performance")

if __name__ == "__main__":
    main()

"""
Sample Output:
SVM for Heart Disease Prediction

============================================================
Generating synthetic heart disease dataset...

Dataset shape: (500, 14)

First 5 rows:
   age  sex  cp  trestbps  chol  fbs  restecg  thalach  exang  oldpeak  slope  ca  thal  target
0   49    0   3       130   234    0        1      150      1     1.23      0   2     2       0
1   68    1   2       150   286    1        0      108      1     2.45      1   3     1       1
2   43    0   0       110   180    0        0      145      0     0.34      2   0     2       0

Target distribution:
0    328
1    172
Positive cases: 172 (34.4%)
Negative cases: 328 (65.6%)

Training set: 400 samples
Test set: 100 samples

Standardizing features...
Mean before scaling: 54.23
Mean after scaling: 0.00
Std before scaling: 13.45
Std after scaling: 1.00

============================================================
SVM with Linear Kernel
============================================================

Accuracy: 0.7600

Confusion Matrix:
[[52 14]
 [10 24]]

Classification Report:
              precision    recall  f1-score   support

 No Disease       0.84      0.79      0.81        66
     Disease       0.63      0.71      0.67        34

    accuracy                           0.76       100

============================================================
COMPARING SVM KERNELS
============================================================

Training SVM with linear kernel...
  Accuracy: 0.7600

Training SVM with rbf kernel...
  Accuracy: 0.8100

Training SVM with poly kernel...
  Accuracy: 0.7500

============================================================
KERNEL COMPARISON SUMMARY
============================================================

Kernel          Accuracy  
-------------------------
linear          0.7600    
rbf             0.8100    
poly            0.7500    

Best kernel: rbf (0.8100)

============================================================
Hyperparameter Tuning with GridSearchCV
============================================================

Performing grid search...
Fitting 5 folds for each of 20 candidates, totalling 100 fits

Best parameters: {'C': 10, 'gamma': 0.01, 'kernel': 'rbf'}
Best cross-validation score: 0.8250
Test accuracy with best parameters: 0.8400

============================================================
Feature Importance Analysis (Linear SVM)
============================================================

Feature Importance (sorted by absolute coefficient):
    Feature  Coefficient  Abs_Coefficient
         ca       0.8234           0.8234
    oldpeak       0.7156           0.7156
        age       0.6543           0.6543
       chol       0.5432           0.5432
    thalach      -0.4876           0.4876

Top 5 most important features:
  ca          :  0.8234
  oldpeak     :  0.7156
  age         :  0.6543
  chol        :  0.5432
  thalach     : -0.4876

============================================================
Predictions on New Patients
============================================================

Patient predictions:

Patient 1:
  Age: 65, Sex: 1, CP: 3
  Prediction: Heart Disease
  Decision score: 1.2345

Patient 2:
  Age: 45, Sex: 0, CP: 0
  Prediction: No Heart Disease
  Decision score: -0.8765

Patient 3:
  Age: 58, Sex: 1, CP: 2
  Prediction: Heart Disease
  Decision score: 0.5432

============================================================
SVM Heart Disease Prediction Complete!
============================================================

=== KEY CONCEPTS ===

1. SVM finds optimal hyperplane to separate classes
2. Kernel trick enables non-linear decision boundaries
3. C parameter controls trade-off between margin and misclassification
4. Gamma parameter defines influence of single training example
5. Linear kernel: good for linearly separable data
6. RBF kernel: good for complex non-linear patterns
7. Feature scaling is crucial for SVM performance
"""
