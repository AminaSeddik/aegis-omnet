#!/usr/bin/env python3
import pandas as pd
import numpy as np
from sklearn.model_selection import train_test_split
from sklearn.preprocessing import StandardScaler, LabelEncoder
from sklearn.ensemble import GradientBoostingClassifier, RandomForestClassifier
from sklearn.metrics import classification_report, confusion_matrix
from imblearn.over_sampling import SMOTE
import pickle
import warnings
warnings.filterwarnings('ignore')

print("="*80)
print("TRAINING WITH 35 ENHANCED FEATURES (19 base + 16 temporal)")
print("="*80)

df = pd.read_csv('training_data_ENHANCED.csv')
print(f"\n✓ Loaded {len(df)} samples with {df.shape[1]-1} features")

print("\nClass distribution:")
for label, count in df['label'].value_counts().items():
    print(f"  {label}: {count} ({count/len(df)*100:.1f}%)")

X = df.drop('label', axis=1).values
y = df['label'].values

X_train, X_test, y_train, y_test = train_test_split(X, y, test_size=0.3, random_state=42, stratify=y)

unique, counts = np.unique(y_train, return_counts=True)
smote = SMOTE(random_state=42, k_neighbors=min(5, min(counts)-1))
X_train_balanced, y_train_balanced = smote.fit_resample(X_train, y_train)

scaler = StandardScaler()
X_train_scaled = scaler.fit_transform(X_train_balanced)
X_test_scaled = scaler.transform(X_test)

label_encoder = LabelEncoder()
y_train_encoded = label_encoder.fit_transform(y_train_balanced)
y_test_encoded = label_encoder.transform(y_test)

print("\nTraining models...")

models = {
    'Gradient Boosting': GradientBoostingClassifier(n_estimators=200, max_depth=10, learning_rate=0.05, random_state=42),
    'Random Forest': RandomForestClassifier(n_estimators=200, max_depth=20, random_state=42, class_weight='balanced')
}

results = {}
for name, model in models.items():
    print(f"\n{name}:")
    model.fit(X_train_scaled, y_train_encoded)
    train_acc = model.score(X_train_scaled, y_train_encoded)
    test_acc = model.score(X_test_scaled, y_test_encoded)
    print(f"  Train: {train_acc:.1%}, Test: {test_acc:.1%}")
    results[name] = {'model': model, 'test_acc': test_acc}

best_name = max(results, key=lambda x: results[x]['test_acc'])
best_model = results[best_name]['model']

print(f"\n{'='*80}")
print(f"BEST MODEL: {best_name}")
print(f"Accuracy: {results[best_name]['test_acc']:.1%}")
print(f"{'='*80}")

y_pred = best_model.predict(X_test_scaled)
y_pred_labels = label_encoder.inverse_transform(y_pred)
y_test_labels = label_encoder.inverse_transform(y_test_encoded)

print("\nClassification Report:")
print(classification_report(y_test_labels, y_pred_labels, zero_division=0))

print("\nConfusion Matrix:")
cm = confusion_matrix(y_test_labels, y_pred_labels, labels=label_encoder.classes_)
print(f"{'':>20}", end="")
for label in label_encoder.classes_:
    print(f"{label[:10]:>12}", end="")
print()
for i, label in enumerate(label_encoder.classes_):
    print(f"{label[:20]:>20}", end="")
    for val in cm[i]:
        print(f"{val:>12}", end="")
    print()

if best_name == 'Random Forest':
    print("\nTop 15 features:")
    feature_names = df.drop('label', axis=1).columns
    importances = best_model.feature_importances_
    indices = np.argsort(importances)[::-1][:15]
    for i, idx in enumerate(indices, 1):
        print(f"  {i:2d}. {feature_names[idx]:<35} {importances[idx]:.4f}")

model_data = {
    'model': best_model,
    'scaler': scaler,
    'label_encoder': label_encoder,
    'model_name': best_name,
    'test_accuracy': results[best_name]['test_acc'],
    'feature_count': X.shape[1]
}

with open('model_ENHANCED_35features.pkl', 'wb') as f:
    pickle.dump(model_data, f)

print(f"\n✓ Saved: model_ENHANCED_35features.pkl")
print(f"\n{'='*80}")
print("PROGRESS SUMMARY:")
print(f"  16 features (baseline): 77.3%")
print(f"  19 features (+ransomware): 87.1%")
print(f"  35 features (+temporal): {results[best_name]['test_acc']:.1%}")
print(f"{'='*80}")
