import numpy as np
import pandas as pd
from sklearn.feature_selection import SelectKBest
from sklearn.feature_selection import f_classif
from sklearn.model_selection import train_test_split
from sklearn.preprocessing import LabelEncoder
from sklearn.ensemble import RandomForestClassifier
from sklearn.metrics import accuracy_score, classification_report
from micromlgen import port

test = ""   

file_path = 'lidar_data.csv'

with open(file_path, 'r', encoding='utf-8') as file:
    lines = file.readlines()

with open(file_path, 'w', encoding='utf-8') as file:
    for line in lines:
        cleaned_line = line.replace('"', '').replace('[', '').replace(']', '')
        file.write(cleaned_line)

data = pd.read_csv('lidar_data.csv', header=None)
print(data.shape)
# data.rename(columns={data.columns[180]: 'Label'}, inplace=True)
# data = data[(data['Label'] != 'L') & (data['Label'] != 'R') & (data['Label'] != 'H') & (data['Label'] != 'J')]
# data.reset_index(drop=True, inplace=True)
X = data.iloc[:, :-1]
y = data.iloc[:, -1]


features = data.iloc[:, :-1]
target = data.iloc[:, -1]

# Compute correlation of each feature with the target
correlations = features.corrwith(target).sort_values(ascending=False)

# Display the top 10 and bottom 10 correlations
top_correlated = correlations.head(20)
bottom_correlated = correlations.tail(10)

print(top_correlated)


label_encoder = LabelEncoder()
y = label_encoder.fit_transform(y)

X_train, X_test, y_train, y_test = train_test_split(X, y, test_size=0.2, random_state=42)

k = 100
k_best = SelectKBest(score_func=f_classif, k=k)
k_best.fit(X_train, y_train)

selected_feature_indices = k_best.get_support(indices=True)
print("selected_feature_indices: ", selected_feature_indices)

i=0
test = (', '.join(map(str, selected_feature_indices[i:i+k])))

print(test)
clf = RandomForestClassifier(max_depth=6, random_state=42)
clf.fit(X_train.iloc[:, selected_feature_indices], y_train)

y_pred = clf.predict(X_test.iloc[:, selected_feature_indices])

accuracy = accuracy_score(y_test, y_pred)
print(f'Accuracy: {accuracy}')


arduino_code = open("arduino_random_forest10.c", mode="w+")
arduino_code.write(port(clf))
