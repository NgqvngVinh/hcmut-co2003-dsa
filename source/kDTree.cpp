
#include "kDTree.hpp"

/* TODO: You can implement methods, functions that support your data structures here.
*/

// Constructor
kDTree::kDTree(int dimensions) : k(dimensions), root(nullptr), count(0) {}

// Clear the tree
void kDTree::clear(kDTreeNode *&root) const {
    if (root != nullptr) {
        clear(root->left);
        clear(root->right);
        delete root;
        root = nullptr;
    }
}

kDTreeNode *kDTree::copy(const kDTreeNode *node)  {
    if (!node) return nullptr;
    return new kDTreeNode(node->data, copy(node->left), copy(node->right));
}

// Destructor
kDTree::~kDTree() {
    clear(root);
}

// Assignment operator
const kDTree &kDTree::operator=(const kDTree &other) {
    if (this != &other) {
        clear(root);
        k = other.k;
        count = other.count;
        root = copy(other.root);
    }
    return *this;
}

// Copy constructor
kDTree::kDTree(const kDTree &other) : k(other.k), count(other.count) {
    this->root = this->copy(other.root);
}

// Inorder traversal
void kDTree::inorderTraversalPrint(ostream &os, kDTreeNode *node, bool firstNode) const {
    if (!node) return;
    inorderTraversalPrint(os, node->left, firstNode);
    if (!firstNode) {
        os << " ";
    } else {
        firstNode = false;
    }
    os << *node;
    inorderTraversalPrint(os, node->right, false);
}

void kDTree::inorderTraversal() const {
    inorderTraversalPrint(cout, this->root, true);
    cout << endl;
}

// Preorder traversal
void kDTree::preorderTraversalPrint(ostream &os, kDTreeNode *node, bool firstNode) const {
    if (!node) return;
    if (!firstNode) {
        os << " ";
    }
    os << *node;
    preorderTraversalPrint(os, node->left, false);
    preorderTraversalPrint(os, node->right, false);
}

void kDTree::preorderTraversal() const {
    preorderTraversalPrint(cout, this->root, true);
    cout << endl;
}

// Postorder traversal
void kDTree::postorderTraversalPrint(ostream &os, kDTreeNode *node, bool firstNode) const {
    if (!node) return;
    postorderTraversalPrint(os, node->left, false);
    postorderTraversalPrint(os, node->right, false);
    if (!firstNode) {
        os << " ";
    }
    os << *node;
}

void kDTree::postorderTraversal() const {
    postorderTraversalPrint(cout, this->root, true);
    cout << endl;
}

// Calculate height
int kDTree::Height(kDTreeNode *node) const {
    if (node == nullptr) return 0;
    int leftHeight = Height(node->left);
    int rightHeight = Height(node->right);
    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

int kDTree::height() const {
    return Height(root);
}

// Count nodes
int kDTree::nodeCount(kDTreeNode *node) const {
    if (node == nullptr) return 0;
    return 1 + nodeCount(node->left) + nodeCount(node->right);
}

int kDTree::nodeCount() const {
    return nodeCount(root);
}

// Count leaf nodes
int kDTree::leafCount(kDTreeNode *node) const {
    if (node == nullptr) return 0;
    if (node->left == nullptr && node->right == nullptr) return 1;
    return leafCount(node->left) + leafCount(node->right);
}

int kDTree::leafCount() const {
    return leafCount(root);
}

// Insert a new node
kDTreeNode *kDTree::insertRec(const vector<int> &point, kDTreeNode *&node, int depth) {

    if (node == nullptr) {
        
        return new kDTreeNode(point);
    }

    int cd = depth % k;
    if (point[cd] < node->data[cd]) {
        node->left = insertRec(point, node->left, depth + 1);
    } else {
        node->right = insertRec(point, node->right, depth + 1);
    }
    return node;
}

void kDTree::insert(const vector<int> &point) {
   
    
        this->root = this->insertRec(point, root, 0);
        this->count++; // Tăng số lượng node trong cây
  
}

// Find the minimum node
kDTreeNode *kDTree::findMin(kDTreeNode *node, int d, int depth) {
    int k = getDimension();
    if (node == nullptr) return nullptr;

    int cd = depth % k;
    if (cd == d) {
        if (node->left == nullptr) return node;
        return findMin(node->left, d, depth + 1);
    } else {
        kDTreeNode *leftMin = findMin(node->left, d, depth + 1);
        kDTreeNode *rightMin = findMin(node->right, d, depth + 1);
        kDTreeNode *minNode = node;
        if (leftMin != nullptr && leftMin->data[d] < minNode->data[d])
            minNode = leftMin;
        if (rightMin != nullptr && rightMin->data[d] < minNode->data[d])
            minNode = rightMin;
        return minNode;
    }
}

// Remove a node
kDTreeNode *kDTree::removeRec(kDTreeNode *node, const vector<int> &point, int depth) {
    if (node == nullptr) return nullptr;
    int k = getDimension();
    int cd = depth % k;
    if (point == node->data) {
        if (node->right != nullptr) {
            kDTreeNode *min = findMin(node->right, cd, depth + 1);
            node->data = min->data;
            node->right = removeRec(node->right, min->data, depth + 1);
        } else if (node->left != nullptr) {
            kDTreeNode *min = findMin(node->left, cd, depth + 1);
            node->data = min->data;
            node->left=removeRec(node->left, min->data, depth + 1);
            node->right = node->left;
            node->left = nullptr;
        } else {
            delete node;
            return nullptr;
        }
    } else if (point[cd] < node->data[cd]) {
        node->left = removeRec(node->left, point, depth + 1);
    } else {
        node->right = removeRec(node->right, point, depth + 1);
    }
    return node;
}

void kDTree::remove(const vector<int> &point) {
   
        this->root = removeRec(root, point, 0);
    
}

// Search for a node
bool kDTree::searchRec(kDTreeNode *node, const vector<int> &point, int depth) const {
    if (node == nullptr) return false;

    int k = getDimension();
    int cd = depth % k;

    if (node->data == point) return true;

    if (point[cd] < node->data[cd]) {
        return searchRec(node->left, point, depth + 1);
    } else {
        return searchRec(node->right, point, depth + 1);
    }
}

bool kDTree::search(const vector<int> &point) {
    return searchRec(root, point, 0);
}

void kDTree::merge(vector<vector<int>> &points, int left, int mid, int right, int dimension) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<vector<int>> L(n1);
    vector<vector<int>> R(n2);

    for (int i = 0; i < n1; i++)
        L[i] = points[left + i];
    for (int i = 0; i < n2; i++)
        R[i] = points[mid + 1 + i];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i][dimension] <= R[j][dimension]) {
            points[k] = L[i];
            i++;
        } else {
            points[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        points[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        points[k] = R[j];
        j++;
        k++;
    }
}

void kDTree::mergeSort(vector<vector<int>> &points, int left, int right, int dimension) {
    if (left < right) {
        int mid = left + (right - left) / 2;

        mergeSort(points, left, mid, dimension);
        mergeSort(points, mid + 1, right, dimension);

        merge(points, left, mid, right, dimension);
    }
}

// Build KD Tree
kDTreeNode *kDTree::buildKDTree(vector<vector<int>> &points, int depth) {
    int k = getDimension();
    if (points.empty()) return nullptr;

    int cd = depth % k;
    mergeSort(points, 0, points.size() - 1, cd);

    size_t medianIndex = (points.size() - 1) / 2;
    while (medianIndex > 0 && points[medianIndex][cd] == points[medianIndex -1][cd]) {
        medianIndex--;  // Điều chỉnh về bên trái nếu giá trị trùng nhau
    }

    kDTreeNode *node = new kDTreeNode(points[medianIndex]);
    this->count++;

    vector<vector<int>> leftPoints(points.begin(), points.begin() + medianIndex);
    vector<vector<int>> rightPoints(points.begin() + medianIndex + 1, points.end());
    node->left = buildKDTree(leftPoints, depth + 1);
    node->right = buildKDTree(rightPoints, depth + 1);
    return node;
}

void kDTree::buildTree(const vector<vector<int>> &points) {
    vector<vector<int>> pointsCopy = points;
    this->root = buildKDTree(pointsCopy, 0);
}

int kDTree::getDimension() const { return k; }

void kDTree::setDimension(int dimension) { this->k = dimension; }

double kDTree::distanced(const vector<int> &a, const vector<int> &b) const {
    double sum = 0.0;
    for (size_t i = 0; i < a.size(); ++i) {
        sum += (a[i] - b[i]) * (a[i] - b[i]);
    }
    return sum;
}

// Find nearest neighbor
void kDTree::nearestNeighbour(const vector<int> &target, kDTreeNode *&best) {
    double bestDist = 1e308;
    nearestNeighbourRecursive(root, target, best, bestDist, 0);
}

void kDTree::nearestNeighbourRecursive(kDTreeNode *node, const vector<int> &target, kDTreeNode *&best, double &bestDist, int depth) {
    if (!node) return;

    int cd = depth % target.size();
    kDTreeNode *next = target[cd] < node->data[cd] ? node->left : node->right;
    kDTreeNode *opposite = target[cd] < node->data[cd] ? node->right : node->left;

    nearestNeighbourRecursive(next, target, best, bestDist, depth + 1);    
    double nodeDist = distanced(target, node->data);
    if (nodeDist < bestDist) {
        bestDist = nodeDist;
        best = node;
    }

    double diff = target[cd] - node->data[cd];
    if (diff * diff < bestDist) {
        nearestNeighbourRecursive(opposite, target, best, bestDist, depth + 1);
    }
}
int findMaxElementIndex(const vector<double>& vec) {
    int maxIndex = 0;
    for (int i = 1; i < vec.size(); ++i) {
        if (vec[i] > vec[maxIndex]) {
            maxIndex = i;
        }
    }
    return maxIndex;
}
void bubbleSort(vector<kDTreeNode*>& nodes, vector<double>& distances) {
    bool swapped;
    do {
        swapped = false;
        for (size_t i = 1; i < distances.size(); ++i) {
            if (distances[i - 1] > distances[i]) {
                std::swap(distances[i - 1], distances[i]);
                std::swap(nodes[i - 1], nodes[i]);
                swapped = true;
            }
        }
    } while (swapped);
}

// Find k nearest neighbors
void kDTree::kNearestNeighbourRecursive(kDTreeNode *node, const vector<int> &target, vector<kDTreeNode *> &bestList, vector<double> &bestDistances, int k, int depth) {
    if (!node) return;

    double dist = distanced(target, node->data);
    int cd = depth % target.size();
    kDTreeNode* next = target[cd] < node->data[cd] ? node->left : node->right;
    kDTreeNode* opposite = target[cd] < node->data[cd] ? node->right : node->left;

    // Đệ quy tìm kiếm trong nhánh chính
    kNearestNeighbourRecursive(next, target, bestList, bestDistances, k, depth + 1);

    // Thêm hoặc cập nhật bestList và bestDistances
    if (bestList.size() < k) {
        bestList.push_back(node);
        bestDistances.push_back(dist);
    } else {
        // Nếu danh sách đã đủ k phần tử, chỉ thay thế nếu tìm thấy khoảng cách nhỏ hơn
        int maxIndex = findMaxElementIndex(bestDistances);
        if (dist < bestDistances[maxIndex]) {
            // bestList[maxIndex] = node;
            // bestDistances[maxIndex] = dist;
            bestList.erase(bestList.begin()+maxIndex);
            bestList.push_back(node);
            bestDistances.erase(bestDistances.begin()+maxIndex);
            bestDistances.push_back(dist);
        }
    }    // Kiểm tra và tìm kiếm trong nhánh đối diện nếu cần thiết
    double diff = target[cd] - node->data[cd];
    double maxDistanceInBest = bestDistances[findMaxElementIndex(bestDistances)];

    if (bestList.size() < k || diff * diff < maxDistanceInBest) {
        kNearestNeighbourRecursive(opposite, target, bestList, bestDistances, k, depth + 1);
    }
      bubbleSort(bestList, bestDistances);
    
}


void kDTree::kNearestNeighbour(const vector<int> &target, int k, vector<kDTreeNode *> &bestList) {
   
  
    vector<double> bestDistances;
    kNearestNeighbourRecursive(root, target, bestList, bestDistances, k, 0);\
    
}

// Build labeled KD Tree
kDTreeNode *kDTree::buildTreeLabelRec(const vector<vector<int>> &pointList, const vector<int> &label, int level) {
    if (pointList.empty()) return nullptr;

    int axis = level % k;
    vector<pair<vector<int>, int>> pairedPointsLabels;
    for (size_t i = 0; i < pointList.size(); ++i) {
        pairedPointsLabels.push_back({pointList[i], label[i]});
    }

    for (size_t i = 1; i < pairedPointsLabels.size(); ++i) {
        auto key = pairedPointsLabels[i];
        int j = i - 1;
        while (j >= 0 && pairedPointsLabels[j].first[axis] > key.first[axis]) {
            pairedPointsLabels[j + 1] = pairedPointsLabels[j];
            j--;
        }
        pairedPointsLabels[j + 1] = key;
    }

    size_t midIndex = pairedPointsLabels.size() / 2;
    while (midIndex > 0 && pairedPointsLabels[midIndex].first[axis] == pairedPointsLabels[midIndex - 1].first[axis]) {
        midIndex--;
    }

    vector<vector<int>> leftPoints;
    vector<int> leftLabels;
    vector<vector<int>> rightPoints;
    vector<int> rightLabels;

    for (size_t i = 0; i < midIndex; ++i) {
        leftPoints.push_back(pairedPointsLabels[i].first);
        leftLabels.push_back(pairedPointsLabels[i].second);
    }

    for (size_t i = midIndex + 1; i < pairedPointsLabels.size(); ++i) {
        rightPoints.push_back(pairedPointsLabels[i].first);
        rightLabels.push_back(pairedPointsLabels[i].second);
    }

    kDTreeNode *node = new kDTreeNode(pairedPointsLabels[midIndex].first, pairedPointsLabels[midIndex].second);
    node->left = buildTreeLabelRec(leftPoints, leftLabels, level + 1);
    node->right = buildTreeLabelRec(rightPoints, rightLabels, level + 1);

    return node;
}

void kDTree::buildTreeLabel(const vector<vector<int>> &pointList, const vector<int> &label) {
    this->count = pointList.size();
    this->root = this->buildTreeLabelRec(pointList, label, 0);
}

// Convert list to vector
vector<vector<int>> cv_List_Vector(const list<list<int>> &lst) {
    vector<vector<int>> vec;
    vec.reserve(lst.size());

    for (const auto &sublist : lst) {
        vector<int> subVec(sublist.begin(), sublist.end());
        vec.push_back(subVec);
    }

    return vec;
}

// Convert vector to list
list<list<int>> cv_Vector_List(const vector<vector<int>> &vec) {
    list<list<int>> lst;

    for (const auto &subVec : vec) {
        list<int> sublist(subVec.begin(), subVec.end());
        lst.push_back(sublist);
    }

    return lst;
}

// kNN class implementation


// // Calculate accuracy score
double kNN::score(const Dataset &y_test, const Dataset &y_pred) {
    if (y_test.data.empty() || y_pred.data.empty()) return 0.0;

    auto it_test = y_test.data.begin();
    auto it_pred = y_pred.data.begin();
    int correctCount = 0;
    int total = 0;

    while (it_test != y_test.data.end() && it_pred != y_pred.data.end()) {
        if (!it_test->empty() && !it_pred->empty() && it_test->front() == it_pred->front()) {
            correctCount++;
        }
        ++it_test;
        ++it_pred;
        ++total;
    }

    if (total == 0) return 0.0;
    return static_cast<double>(correctCount) / total;
}

void kNN::fit(Dataset &X_train, Dataset &y_train)
{
    // Cập nhật X_train và y_train
    this->X_train = &X_train;
    this->y_train = &y_train;

    // Kiểm tra nếu X_train có dữ liệu
    if (!X_train.data.empty()) {
        // Cập nhật số chiều bằng cách lấy số chiều trong X_train
        int dimension = X_train.data.front().size();
        train.k = dimension;
    
        // Chuyển đổi X_train.data thành pointList và y_train.data thành label
        vector<vector<int>> pointList;
        pointList.reserve(X_train.data.size());
        for (const auto& sublist : X_train.data) {
            vector<int> subVec(sublist.begin(), sublist.end());
            pointList.push_back(subVec);
        }

        vector<int> label;
        for (const auto& labelList : y_train.data) {
            if (!labelList.empty()) {
                label.push_back(labelList.front());
            }
        }

        // Xây dựng kDTree từ pointList và label
       train.buildTreeLabel(pointList,label);
    }
}

Dataset kNN::predict(Dataset &X_test)
{
     Dataset result;
    result.columnName.push_back("label");  // Xác nhận cột cho nhãn

    // Chuyển đổi X_test.data từ list sang vector
    vector<vector<int>> testData;
    testData=cv_List_Vector(X_test.data);

    vector<int> predictions;

    // Duyệt qua tất cả các điểm trong X_test
    for (const auto& target : testData) {
        vector<kDTreeNode*> bestList;
        // Tìm k láng giềng gần nhất
        train.kNearestNeighbour(target,this->k, bestList);
        // Tính nhãn phổ biến nhất trong bestList
        int predictedLabel = mostCommonLabel(bestList);
        predictions.push_back(predictedLabel);
    }
   
    // Chuyển danh sách nhãn dự đoán sang dạng list và thêm vào result
    for (const auto& label : predictions) {
        std::list<int> row;
        row.push_back(label);
        result.data.push_back(row);
    }

    return result;
}

int mostCommonLabel(const std::vector<kDTreeNode*>& nodeList) {
    const int labelRange = 10;  // Thay đổi giá trị này nếu nhãn của bạn có phạm vi khác
    int labelCount[labelRange] = {0};  // Khởi tạo mảng để đếm số lần xuất hiện của mỗi nhãn

    // Đếm số lần xuất hiện của mỗi nhãn
    for (const auto& node : nodeList) {
        if (node != nullptr) {
            labelCount[node->label]++;
        }
    }

    // Tìm nhãn xuất hiện nhiều nhất
    int mostFrequent = 0;
    int maxCount = 0;
    for (int i = 0; i < labelRange; ++i) {
        if (labelCount[i] > maxCount) {
            maxCount = labelCount[i];
            mostFrequent = i;
        }
    }

    return mostFrequent;
}


