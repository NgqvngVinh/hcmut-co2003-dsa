#ifndef KDTREE_HPP
#define KDTREE_HPP

#include "main.hpp"
#include "Dataset.hpp"
/* TODO: Please design your data structure carefully so that you can work with the given dataset
 *       in this assignment. The below structures are just some suggestions.
 */
struct kDTreeNode
{
    vector<int> data;
    kDTreeNode *left;
    kDTreeNode *right;
    int label;
    kDTreeNode(vector<int> data, kDTreeNode *left = nullptr, kDTreeNode *right = nullptr)
    {
        this->data = data;
        this->left = left;
        this->right = right;
    }
    kDTreeNode(vector<int> data, int label, kDTreeNode *left = nullptr, kDTreeNode *right = nullptr)
    {
        this->data = data;
        this->left = nullptr;
        this->right = nullptr;
        this->label = label;
    }

//cách một đối tượng kDTreeNode được xuất ra
    friend ostream &operator<<(ostream &os, const kDTreeNode &node) 
    {
        os << "(";
        for (int i = 0; i < node.data.size(); i++)
        {
            os << node.data[i];
            if (i != node.data.size() - 1)
            {
                os << ", ";
            }
        }
        os << ")";
        return os;  
    }

};


class kDTree
{
private:
    int k;   
    kDTreeNode *root;  
    int count; 

public:
    kDTree(int k = 2);  
    ~kDTree();         
    const kDTree &operator=(const kDTree &other);       //Assignment operator
    kDTree(const kDTree &other);                        //Copy constructor 

    void inorderTraversal() const;
    void inorderTraversalPrint(ostream &os, kDTreeNode *node, bool) const;

    void preorderTraversal() const;
    void preorderTraversalPrint(ostream &os, kDTreeNode *node, bool) const;

    void postorderTraversal() const;
    void postorderTraversalPrint(ostream &os, kDTreeNode *node, bool) const;

    int height() const;
    int Height(kDTreeNode *node) const; //help function

    int nodeCount() const;
    int nodeCount(kDTreeNode* node) const;  //help function

    int leafCount() const;
    int leafCount(kDTreeNode* node) const; //help function

    kDTreeNode *insertRec(const vector<int> &point, kDTreeNode *&node, int depth);

    void insert(const vector<int> &point);
    

    void remove(const vector<int> &point);
    kDTreeNode* removeRec(kDTreeNode* node ,const vector<int>& point, int depth);
    kDTreeNode* findMin(kDTreeNode *node, int d, int depth) ;

    bool searchRec(kDTreeNode *node, const vector<int> &point, int depth) const;

    bool search(const vector<int> &point);
   

    void buildTree(const vector<vector<int>> &pointList);
    void merge(vector<vector<int>>& points, int left, int mid, int right, int dimension);
    void mergeSort(vector<vector<int>>& points, int left, int right, int dimension);
    kDTreeNode* buildKDTree(vector<vector<int>>& points, int depth);
    
    int getDimension() const;
    void setDimension(int dimension);
    double distanced(const vector<int>& a, const vector<int>& b) const;
    void nearestNeighbourRecursive(kDTreeNode* node, const vector<int>& target, kDTreeNode*& best, double& bestDist, int depth);
    void kNearestNeighbourRecursive(kDTreeNode* node, const vector<int>& target, vector<kDTreeNode*>& bestList, vector<double>& bestDistances, int k, int depth);
    void nearestNeighbour(const vector<int> &target, kDTreeNode *&best);
    void kNearestNeighbour(const vector<int> &target, int k, vector<kDTreeNode *> &bestList);
    void clear(kDTreeNode* &node) const;
    kDTreeNode *copy(const kDTreeNode* node) ;
    kDTreeNode * buildTreeLabelRec(const vector<vector<int>> &pointList, const vector<int> &label,int level);
    void buildTreeLabel(const vector<vector<int>> &pointList,const vector<int> &label);
    friend class kNN;

};

class kNN
{
private:
    int k;
    Dataset *X_train;
    Dataset *y_train;
 
    kDTree train;
public:
    kNN(int k = 5):k(k){}
    void set_Dimension();
    void fit(Dataset &X_train, Dataset &y_train);
    Dataset predict(Dataset &X_test);    double score(const Dataset &y_test, const Dataset &y_pred);
};

int mostCommonLabel(const std::vector<kDTreeNode*>& neighbors);

#endif // KDTREE_HPP

