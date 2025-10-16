import numpy as np
import pandas as pd
from sklearn.feature_selection import SelectKBest, f_classif
from sklearn.model_selection import train_test_split, RandomizedSearchCV
from sklearn.preprocessing import LabelEncoder
from sklearn.ensemble import RandomForestClassifier
from sklearn.metrics import accuracy_score, classification_report
from micromlgen import port

# Preprocessing the CSV
file_path = 'lidar_data.csv'
data = pd.read_csv(file_path, header=None)

# Replace empty strings or invalid values with np.nan
data.replace(['', 'NaN', 'nan'], np.nan, inplace=True)

# Optionally, replace sentinel values (like 65535) with np.nan
data.replace(65535, np.nan, inplace=True)

# Fill NaNs with a placeholder (e.g., 0) or column mean
data.fillna(0, inplace=True)
# OR, alternatively: data.fillna(data.mean(), inplace=True)

# Split features and labels
X = data.iloc[:, :-1]
y = data.iloc[:, -1]

print("Number of NaNs in X:", X.isna().sum().sum())
print("Number of NaNs in y:", y.isna().sum())

# Correlation analysis (optional for debugging)
features = data.iloc[:, :-1]
target = data.iloc[:, -1]
correlations = features.corrwith(target).sort_values(ascending=False)
print("Top correlated features:\n", correlations.head(20))
print("Least correlated features:\n", correlations.tail(10))

# Label encoding
label_encoder = LabelEncoder()
y = label_encoder.fit_transform(y)

# Train/test split
X_train, X_test, y_train, y_test = train_test_split(X, y, test_size=0.2, random_state=42)

# Feature selection
k = 100
k_best = SelectKBest(score_func=f_classif, k=k)
k_best.fit(X_train, y_train)
selected_feature_indices = k_best.get_support(indices=True)
print("Selected feature indices:", selected_feature_indices)
print(','.join(map(str, selected_feature_indices)))
# Reduce dataset to top k features
X_train_selected = X_train.iloc[:, selected_feature_indices]
X_test_selected = X_test.iloc[:, selected_feature_indices]

# Define hyperparameter distribution for RandomizedSearchCV
param_dist = {
    'n_estimators': [1, 10, 30],
    'max_depth': [1, 5, 10, 12],
    'min_samples_split': [2, 5, 10, 15],
    'min_samples_leaf': [1, 2, 4],
    'bootstrap': [True, False]
}

# Initialize base classifier
rf = RandomForestClassifier(random_state=42)

# Setup randomized search
random_search = RandomizedSearchCV(
    estimator=rf,
    param_distributions=param_dist,
    n_iter=20,                 # number of combinations to try
    cv=5,                      # 5-fold cross-validation
    verbose=2,
    random_state=42,
    n_jobs=-1,
    scoring='accuracy'
)

# Train using RandomizedSearchCV
random_search.fit(X_train_selected, y_train)

# Retrieve best model
best_clf = random_search.best_estimator_
print("Best Parameters:", random_search.best_params_)

# Evaluate model
y_pred = best_clf.predict(X_test_selected)
accuracy = accuracy_score(y_test, y_pred)
print(f'Tuned Accuracy: {accuracy}')
print(classification_report(y_test, y_pred))

# Export model to Arduino
with open("arduino_random_forest_tuned.c", mode="w+") as arduino_code:
    arduino_code.write(port(best_clf, classmap={i: int(i) for i in np.unique(y_train)}))
