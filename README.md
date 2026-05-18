# kNN Image Classifier with k-D Tree

Implementation of k-Nearest Neighbors (kNN) algorithm for MNIST handwritten digit classification using k-D Tree data structure for efficient nearest neighbor search.

## Features

- **k-D Tree Implementation**: Efficient spatial data structure for fast nearest neighbor queries
- **MergeSort-based tree building**: Stable sorting for consistent tree construction
- **kNN Classification**: Classify handwritten digits using k nearest neighbors
- **CSV Data Loading**: Load and process MNIST dataset
- **Train/Test Split**: Split dataset for training and evaluation

<!-- ## Data Structures

- `kDTreeNode`: Node structure with data, label, and child pointers
- `kDTree`: k-dimensional tree with insert, remove, search, and nearest neighbor operations
- `kNN`: k-Nearest Neighbors classifier using k-D Tree -->

<!-- ## Main Operations

| Operation | Description |
|-----------|-------------|
| `buildTree()` | Build k-D Tree from point list using median splitting |
| `insert()` / `remove()` | Insert/remove points from tree |
| `search()` | Search for a point in tree |
| `nearestNeighbour()` | Find nearest neighbor to target point |
| `kNearestNeighbour()` | Find k nearest neighbors |
| `fit()` | Train kNN model with labeled data |
| `predict()` | Predict labels for test data |
| `score()` | Calculate classification accuracy |

## Usage

```cpp
// Load dataset
Dataset X_train, X_test, y_train, y_test;
// ... load data from CSV

// Train kNN classifier
kNN classifier(k = 5);
classifier.fit(X_train, y_train);

// Predict and evaluate
Dataset y_pred = classifier.predict(X_test);
double accuracy = classifier.score(y_test, y_pred);
```

## Build

```bash
g++ -o main main.cpp kDTree.cpp Dataset.cpp
./main
``` -->