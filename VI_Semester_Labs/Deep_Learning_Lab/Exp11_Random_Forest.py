# Experiment 11: Random Forest Classification and Regression
import pandas as pd
import numpy as np
from sklearn.model_selection import train_test_split, cross_val_score
from sklearn.ensemble import RandomForestClassifier, RandomForestRegressor
from sklearn.metrics import (accuracy_score, classification_report, confusion_matrix,
                            mean_squared_error, r2_score, mean_absolute_error)
from sklearn.datasets import load_iris, load_diabetes
import matplotlib.pyplot as plt
import seaborn as sns

def random_forest_classification():
    """Perform Random Forest Classification on Iris dataset"""
    print("=" * 70)
    print("PART A: RANDOM FOREST CLASSIFICATION (IRIS DATASET)")
    print("=" * 70)
    
    # Load Iris dataset
    iris = load_iris()
    X = pd.DataFrame(iris.data, columns=iris.feature_names)
    y = iris.target
    
    print(f"\n1. Dataset: {X.shape[0]} samples, {X.shape[1]} features")
    print(f"   Classes: {iris.target_names}")
    print(f"\n   Features: {list(X.columns)}")
    
    # Split data
    X_train, X_test, y_train, y_test = train_test_split(
        X, y, test_size=0.3, random_state=42, stratify=y
    )
    print(f"\n2. Data split - Train: {len(X_train)}, Test: {len(X_test)}")
    
    # Train Random Forest Classifier
    print("\n3. Training Random Forest Classifier...")
    rf_clf = RandomForestClassifier(
        n_estimators=100,
        max_depth=5,
        min_samples_split=5,
        min_samples_leaf=2,
        random_state=42
    )
    rf_clf.fit(X_train, y_train)
    
    # Predictions
    y_pred_train = rf_clf.predict(X_train)
    y_pred_test = rf_clf.predict(X_test)
    
    # Evaluate
    train_accuracy = accuracy_score(y_train, y_pred_train)
    test_accuracy = accuracy_score(y_test, y_pred_test)
    
    print(f"\n4. Model Performance:")
    print(f"   Training Accuracy: {train_accuracy:.4f}")
    print(f"   Testing Accuracy:  {test_accuracy:.4f}")
    print(f"   Number of Trees:   {rf_clf.n_estimators}")
    
    # Cross-validation
    cv_scores = cross_val_score(rf_clf, X, y, cv=5)
    print(f"\n5. Cross-Validation Scores (5-fold):")
    print(f"   Scores: {cv_scores}")
    print(f"   Mean CV Accuracy: {cv_scores.mean():.4f} (+/- {cv_scores.std() * 2:.4f})")
    
    print("\n6. Classification Report:")
    print(classification_report(y_test, y_pred_test, target_names=iris.target_names))
    
    # Confusion Matrix
    cm = confusion_matrix(y_test, y_pred_test)
    print("\n7. Confusion Matrix:")
    print(cm)
    
    # Feature Importance
    feature_importance = pd.DataFrame({
        'Feature': X.columns,
        'Importance': rf_clf.feature_importances_
    }).sort_values('Importance', ascending=False)
    
    print("\n8. Feature Importance:")
    print(feature_importance.to_string(index=False))
    
    return rf_clf, X_test, y_test, y_pred_test, cm, feature_importance, iris.target_names

def random_forest_regression():
    """Perform Random Forest Regression on Diabetes dataset"""
    print("\n\n" + "=" * 70)
    print("PART B: RANDOM FOREST REGRESSION (DIABETES DATASET)")
    print("=" * 70)
    
    # Load Diabetes dataset
    diabetes = load_diabetes()
    X = pd.DataFrame(diabetes.data, columns=diabetes.feature_names)
    y = diabetes.target
    
    print(f"\n1. Dataset: {X.shape[0]} samples, {X.shape[1]} features")
    print(f"   Target: Disease progression (continuous)")
    print(f"\n   Features: {list(X.columns)}")
    
    # Split data
    X_train, X_test, y_train, y_test = train_test_split(
        X, y, test_size=0.3, random_state=42
    )
    print(f"\n2. Data split - Train: {len(X_train)}, Test: {len(X_test)}")
    
    # Train Random Forest Regressor
    print("\n3. Training Random Forest Regressor...")
    rf_reg = RandomForestRegressor(
        n_estimators=100,
        max_depth=10,
        min_samples_split=5,
        min_samples_leaf=2,
        random_state=42
    )
    rf_reg.fit(X_train, y_train)
    
    # Predictions
    y_pred_train = rf_reg.predict(X_train)
    y_pred_test = rf_reg.predict(X_test)
    
    # Evaluate
    train_mse = mean_squared_error(y_train, y_pred_train)
    test_mse = mean_squared_error(y_test, y_pred_test)
    train_r2 = r2_score(y_train, y_pred_train)
    test_r2 = r2_score(y_test, y_pred_test)
    test_mae = mean_absolute_error(y_test, y_pred_test)
    
    print(f"\n4. Model Performance:")
    print(f"   Training MSE: {train_mse:.4f}")
    print(f"   Testing MSE:  {test_mse:.4f}")
    print(f"   Training R²:  {train_r2:.4f}")
    print(f"   Testing R²:   {test_r2:.4f}")
    print(f"   Testing MAE:  {test_mae:.4f}")
    print(f"   Number of Trees: {rf_reg.n_estimators}")
    
    # Feature Importance
    feature_importance_reg = pd.DataFrame({
        'Feature': X.columns,
        'Importance': rf_reg.feature_importances_
    }).sort_values('Importance', ascending=False)
    
    print("\n5. Feature Importance:")
    print(feature_importance_reg.to_string(index=False))
    
    return rf_reg, y_test, y_pred_test, feature_importance_reg

def visualize_classification_results(cm, feature_importance, target_names):
    """Visualize Random Forest Classification results"""
    fig, axes = plt.subplots(1, 2, figsize=(14, 5))
    fig.suptitle('Random Forest Classification - Iris Dataset', fontsize=16, fontweight='bold')
    
    # Confusion Matrix
    sns.heatmap(cm, annot=True, fmt='d', cmap='Blues', ax=axes[0],
                xticklabels=target_names, yticklabels=target_names)
    axes[0].set_title('Confusion Matrix')
    axes[0].set_ylabel('Actual')
    axes[0].set_xlabel('Predicted')
    
    # Feature Importance
    axes[1].barh(feature_importance['Feature'], feature_importance['Importance'], color='skyblue')
    axes[1].set_title('Feature Importance')
    axes[1].set_xlabel('Importance')
    axes[1].invert_yaxis()
    
    plt.tight_layout()
    plt.savefig('random_forest_classification.png', dpi=300, bbox_inches='tight')
    print("\n9. Classification visualization saved as 'random_forest_classification.png'")
    plt.show()

def visualize_regression_results(y_test, y_pred_test, feature_importance_reg):
    """Visualize Random Forest Regression results"""
    fig, axes = plt.subplots(1, 2, figsize=(14, 5))
    fig.suptitle('Random Forest Regression - Diabetes Dataset', fontsize=16, fontweight='bold')
    
    # Actual vs Predicted
    axes[0].scatter(y_test, y_pred_test, alpha=0.6, color='coral')
    axes[0].plot([y_test.min(), y_test.max()], [y_test.min(), y_test.max()], 
                 'r--', lw=2, label='Perfect Prediction')
    axes[0].set_title('Actual vs Predicted Values')
    axes[0].set_xlabel('Actual Values')
    axes[0].set_ylabel('Predicted Values')
    axes[0].legend()
    axes[0].grid(True, alpha=0.3)
    
    # Feature Importance
    axes[1].barh(feature_importance_reg['Feature'], feature_importance_reg['Importance'], 
                color='lightgreen')
    axes[1].set_title('Feature Importance')
    axes[1].set_xlabel('Importance')
    axes[1].invert_yaxis()
    
    plt.tight_layout()
    plt.savefig('random_forest_regression.png', dpi=300, bbox_inches='tight')
    print("\n6. Regression visualization saved as 'random_forest_regression.png'")
    plt.show()

if __name__ == "__main__":
    # Classification
    rf_clf, X_test, y_test_clf, y_pred_test_clf, cm, feature_imp, target_names = \
        random_forest_classification()
    visualize_classification_results(cm, feature_imp, target_names)
    
    # Regression
    rf_reg, y_test_reg, y_pred_test_reg, feature_imp_reg = random_forest_regression()
    visualize_regression_results(y_test_reg, y_pred_test_reg, feature_imp_reg)
    
    print("\n" + "=" * 70)
    print("RANDOM FOREST ANALYSIS COMPLETED")
    print("=" * 70)
