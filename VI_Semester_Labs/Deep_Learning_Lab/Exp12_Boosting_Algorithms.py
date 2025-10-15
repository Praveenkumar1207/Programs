# Experiment 12: Boosting Algorithms (AdaBoost, Gradient Boosting, XGBoost)
import pandas as pd
import numpy as np
from sklearn.model_selection import train_test_split
from sklearn.ensemble import AdaBoostClassifier, GradientBoostingClassifier
from sklearn.tree import DecisionTreeClassifier
from sklearn.metrics import accuracy_score, classification_report, confusion_matrix
from sklearn.datasets import load_breast_cancer
import matplotlib.pyplot as plt
import seaborn as sns
import warnings
warnings.filterwarnings('ignore')

# Try to import XGBoost
try:
    import xgboost as xgb
    XGBOOST_AVAILABLE = True
except ImportError:
    XGBOOST_AVAILABLE = False
    print("Note: XGBoost not installed. Install with: pip install xgboost")

def load_and_prepare_data():
    """Load and prepare breast cancer dataset"""
    print("=" * 70)
    print("EXPERIMENT 12: BOOSTING ALGORITHMS COMPARISON")
    print("=" * 70)
    
    # Load dataset
    data = load_breast_cancer()
    X = pd.DataFrame(data.data, columns=data.feature_names)
    y = data.target
    
    print(f"\n1. Dataset: Breast Cancer Wisconsin")
    print(f"   Samples: {X.shape[0]}, Features: {X.shape[1]}")
    print(f"   Classes: {data.target_names}")
    print(f"\n   Class distribution:")
    unique, counts = np.unique(y, return_counts=True)
    for u, c in zip(unique, counts):
        print(f"   {data.target_names[u]}: {c} ({c/len(y)*100:.1f}%)")
    
    # Split data
    X_train, X_test, y_train, y_test = train_test_split(
        X, y, test_size=0.3, random_state=42, stratify=y
    )
    print(f"\n2. Data split - Train: {len(X_train)}, Test: {len(X_test)}")
    
    return X_train, X_test, y_train, y_test, data.target_names, X.columns

def adaboost_classifier(X_train, X_test, y_train, y_test):
    """Train and evaluate AdaBoost Classifier"""
    print("\n" + "=" * 70)
    print("PART A: ADABOOST CLASSIFIER")
    print("=" * 70)
    
    # Train AdaBoost
    print("\n1. Training AdaBoost Classifier...")
    ada_clf = AdaBoostClassifier(
        base_estimator=DecisionTreeClassifier(max_depth=1),
        n_estimators=50,
        learning_rate=1.0,
        random_state=42
    )
    ada_clf.fit(X_train, y_train)
    
    # Predictions
    y_pred_train = ada_clf.predict(X_train)
    y_pred_test = ada_clf.predict(X_test)
    
    # Evaluate
    train_accuracy = accuracy_score(y_train, y_pred_train)
    test_accuracy = accuracy_score(y_test, y_pred_test)
    
    print(f"\n2. AdaBoost Performance:")
    print(f"   Training Accuracy: {train_accuracy:.4f}")
    print(f"   Testing Accuracy:  {test_accuracy:.4f}")
    print(f"   Number of Estimators: {ada_clf.n_estimators}")
    print(f"   Learning Rate: {ada_clf.learning_rate}")
    
    print("\n3. Classification Report:")
    print(classification_report(y_test, y_pred_test, 
                                target_names=['Malignant', 'Benign']))
    
    cm_ada = confusion_matrix(y_test, y_pred_test)
    print("\n4. Confusion Matrix:")
    print(cm_ada)
    
    return ada_clf, y_pred_test, cm_ada, test_accuracy

def gradient_boosting_classifier(X_train, X_test, y_train, y_test):
    """Train and evaluate Gradient Boosting Classifier"""
    print("\n" + "=" * 70)
    print("PART B: GRADIENT BOOSTING CLASSIFIER")
    print("=" * 70)
    
    # Train Gradient Boosting
    print("\n1. Training Gradient Boosting Classifier...")
    gb_clf = GradientBoostingClassifier(
        n_estimators=100,
        learning_rate=0.1,
        max_depth=3,
        min_samples_split=5,
        min_samples_leaf=2,
        subsample=0.8,
        random_state=42
    )
    gb_clf.fit(X_train, y_train)
    
    # Predictions
    y_pred_train = gb_clf.predict(X_train)
    y_pred_test = gb_clf.predict(X_test)
    
    # Evaluate
    train_accuracy = accuracy_score(y_train, y_pred_train)
    test_accuracy = accuracy_score(y_test, y_pred_test)
    
    print(f"\n2. Gradient Boosting Performance:")
    print(f"   Training Accuracy: {train_accuracy:.4f}")
    print(f"   Testing Accuracy:  {test_accuracy:.4f}")
    print(f"   Number of Estimators: {gb_clf.n_estimators}")
    print(f"   Learning Rate: {gb_clf.learning_rate}")
    print(f"   Max Depth: {gb_clf.max_depth}")
    
    print("\n3. Classification Report:")
    print(classification_report(y_test, y_pred_test, 
                                target_names=['Malignant', 'Benign']))
    
    cm_gb = confusion_matrix(y_test, y_pred_test)
    print("\n4. Confusion Matrix:")
    print(cm_gb)
    
    # Feature Importance
    feature_importance_gb = pd.DataFrame({
        'Feature': X_train.columns,
        'Importance': gb_clf.feature_importances_
    }).sort_values('Importance', ascending=False).head(10)
    
    print("\n5. Top 10 Feature Importance:")
    print(feature_importance_gb.to_string(index=False))
    
    return gb_clf, y_pred_test, cm_gb, test_accuracy, feature_importance_gb

def xgboost_classifier(X_train, X_test, y_train, y_test):
    """Train and evaluate XGBoost Classifier"""
    if not XGBOOST_AVAILABLE:
        print("\n" + "=" * 70)
        print("PART C: XGBOOST CLASSIFIER - SKIPPED (not installed)")
        print("=" * 70)
        return None, None, None, None, None
    
    print("\n" + "=" * 70)
    print("PART C: XGBOOST CLASSIFIER")
    print("=" * 70)
    
    # Train XGBoost
    print("\n1. Training XGBoost Classifier...")
    xgb_clf = xgb.XGBClassifier(
        n_estimators=100,
        learning_rate=0.1,
        max_depth=3,
        min_child_weight=1,
        subsample=0.8,
        colsample_bytree=0.8,
        random_state=42,
        use_label_encoder=False,
        eval_metric='logloss'
    )
    xgb_clf.fit(X_train, y_train)
    
    # Predictions
    y_pred_train = xgb_clf.predict(X_train)
    y_pred_test = xgb_clf.predict(X_test)
    
    # Evaluate
    train_accuracy = accuracy_score(y_train, y_pred_train)
    test_accuracy = accuracy_score(y_test, y_pred_test)
    
    print(f"\n2. XGBoost Performance:")
    print(f"   Training Accuracy: {train_accuracy:.4f}")
    print(f"   Testing Accuracy:  {test_accuracy:.4f}")
    print(f"   Number of Estimators: {xgb_clf.n_estimators}")
    print(f"   Learning Rate: {xgb_clf.learning_rate}")
    print(f"   Max Depth: {xgb_clf.max_depth}")
    
    print("\n3. Classification Report:")
    print(classification_report(y_test, y_pred_test, 
                                target_names=['Malignant', 'Benign']))
    
    cm_xgb = confusion_matrix(y_test, y_pred_test)
    print("\n4. Confusion Matrix:")
    print(cm_xgb)
    
    # Feature Importance
    feature_importance_xgb = pd.DataFrame({
        'Feature': X_train.columns,
        'Importance': xgb_clf.feature_importances_
    }).sort_values('Importance', ascending=False).head(10)
    
    print("\n5. Top 10 Feature Importance:")
    print(feature_importance_xgb.to_string(index=False))
    
    return xgb_clf, y_pred_test, cm_xgb, test_accuracy, feature_importance_xgb

def compare_algorithms(ada_acc, gb_acc, xgb_acc):
    """Compare performance of all boosting algorithms"""
    print("\n" + "=" * 70)
    print("ALGORITHMS COMPARISON")
    print("=" * 70)
    
    results = {
        'Algorithm': ['AdaBoost', 'Gradient Boosting'],
        'Test Accuracy': [ada_acc, gb_acc]
    }
    
    if xgb_acc is not None:
        results['Algorithm'].append('XGBoost')
        results['Test Accuracy'].append(xgb_acc)
    
    results_df = pd.DataFrame(results).sort_values('Test Accuracy', ascending=False)
    
    print("\nTest Accuracy Comparison:")
    print(results_df.to_string(index=False))
    print(f"\nBest Algorithm: {results_df.iloc[0]['Algorithm']} "
          f"(Accuracy: {results_df.iloc[0]['Test Accuracy']:.4f})")
    
    return results_df

def visualize_results(cm_ada, cm_gb, cm_xgb, feature_imp_gb, feature_imp_xgb, results_df):
    """Create comprehensive visualizations"""
    n_plots = 3 if XGBOOST_AVAILABLE else 2
    fig, axes = plt.subplots(2, n_plots, figsize=(15, 10))
    fig.suptitle('Boosting Algorithms Comparison', fontsize=16, fontweight='bold')
    
    # Confusion Matrices
    sns.heatmap(cm_ada, annot=True, fmt='d', cmap='Blues', ax=axes[0, 0],
                xticklabels=['Malignant', 'Benign'],
                yticklabels=['Malignant', 'Benign'])
    axes[0, 0].set_title('AdaBoost - Confusion Matrix')
    axes[0, 0].set_ylabel('Actual')
    axes[0, 0].set_xlabel('Predicted')
    
    sns.heatmap(cm_gb, annot=True, fmt='d', cmap='Greens', ax=axes[0, 1],
                xticklabels=['Malignant', 'Benign'],
                yticklabels=['Malignant', 'Benign'])
    axes[0, 1].set_title('Gradient Boosting - Confusion Matrix')
    axes[0, 1].set_ylabel('Actual')
    axes[0, 1].set_xlabel('Predicted')
    
    if XGBOOST_AVAILABLE and cm_xgb is not None:
        sns.heatmap(cm_xgb, annot=True, fmt='d', cmap='Oranges', ax=axes[0, 2],
                    xticklabels=['Malignant', 'Benign'],
                    yticklabels=['Malignant', 'Benign'])
        axes[0, 2].set_title('XGBoost - Confusion Matrix')
        axes[0, 2].set_ylabel('Actual')
        axes[0, 2].set_xlabel('Predicted')
    
    # Accuracy Comparison
    axes[1, 0].bar(results_df['Algorithm'], results_df['Test Accuracy'], 
                   color=['#1f77b4', '#2ca02c', '#ff7f0e'][:len(results_df)])
    axes[1, 0].set_title('Test Accuracy Comparison')
    axes[1, 0].set_ylabel('Accuracy')
    axes[1, 0].set_ylim([0.9, 1.0])
    axes[1, 0].grid(axis='y', alpha=0.3)
    for i, v in enumerate(results_df['Test Accuracy']):
        axes[1, 0].text(i, v + 0.005, f'{v:.4f}', ha='center', fontweight='bold')
    
    # Feature Importance - Gradient Boosting
    axes[1, 1].barh(feature_imp_gb['Feature'], feature_imp_gb['Importance'], color='lightgreen')
    axes[1, 1].set_title('Gradient Boosting - Top 10 Features')
    axes[1, 1].set_xlabel('Importance')
    axes[1, 1].invert_yaxis()
    
    # Feature Importance - XGBoost
    if XGBOOST_AVAILABLE and feature_imp_xgb is not None:
        axes[1, 2].barh(feature_imp_xgb['Feature'], feature_imp_xgb['Importance'], 
                       color='lightsalmon')
        axes[1, 2].set_title('XGBoost - Top 10 Features')
        axes[1, 2].set_xlabel('Importance')
        axes[1, 2].invert_yaxis()
    
    plt.tight_layout()
    plt.savefig('boosting_algorithms_comparison.png', dpi=300, bbox_inches='tight')
    print("\nVisualization saved as 'boosting_algorithms_comparison.png'")
    plt.show()

if __name__ == "__main__":
    # Load data
    X_train, X_test, y_train, y_test, target_names, feature_names = load_and_prepare_data()
    
    # Train and evaluate algorithms
    ada_clf, y_pred_ada, cm_ada, ada_acc = adaboost_classifier(
        X_train, X_test, y_train, y_test
    )
    
    gb_clf, y_pred_gb, cm_gb, gb_acc, feature_imp_gb = gradient_boosting_classifier(
        X_train, X_test, y_train, y_test
    )
    
    xgb_clf, y_pred_xgb, cm_xgb, xgb_acc, feature_imp_xgb = xgboost_classifier(
        X_train, X_test, y_train, y_test
    )
    
    # Compare algorithms
    results_df = compare_algorithms(ada_acc, gb_acc, xgb_acc)
    
    # Visualize results
    visualize_results(cm_ada, cm_gb, cm_xgb, feature_imp_gb, feature_imp_xgb, results_df)
    
    print("\n" + "=" * 70)
    print("BOOSTING ALGORITHMS ANALYSIS COMPLETED")
    print("=" * 70)
