#include "kNN.hpp"

/* TODO: You can implement methods, functions that support your data structures here.
 * */

// file kNN.hpp

template <typename T>
class Image : public List<T>
{

private:
    class Node
    {

    public:
        T data;
        Node *next;

    public:
        Node(T data, Node *next = nullptr) : data(data), next(next) {}

    };

private:
    Node *head;
    Node *tail;
    int size;

public:
    Image()
    {
        head = nullptr;
        tail = nullptr;
        size = 0;
    }

    ~Image()
    {
        Node *p;
        while (head != nullptr)
        {
            p = head;
            head = head->next;
            delete p;
        }
        tail = nullptr;
    }

    void push_back(T value)
    {
        Node *temp = new Node(value);

        if (head == nullptr)
        {
            head = tail = temp;
        }
        else
        {
            tail->next = temp;
            tail = temp;
        }
        size++;
    }

    void push_front(T value)
    {
        Node *temp = new Node(value);

        if (head == nullptr)
        {
            head = tail = temp;
        }
        else
        {
            temp->next = head;
            head = temp;
            
    
        }
        size++;
        
    }
    void insert(int index, T value)
    {
        if (index < 0 || index > size)
        { 
            return;
        }
        Node *temp = new Node(value);
        if (index == 0)
        {
            temp->next = head;
            head = temp;
            if (size == 0)
            {
                tail = temp;
            }
        }
        else if (index == size)
        { 
            if (tail != nullptr)
            { 
                tail->next = temp;
                tail = temp;
            }
            else
            { 
                head = tail = temp;
            }
        }
        else
        {
            Node *p = head;
            for (int i = 0; i < index - 1; i++)
            {
                p = p->next;
            }
            temp->next = p->next;
            p->next = temp;
        }
        size++;
    }

    void remove(int index)
    {
        if (index < 0 || index >= size)
        {
            return;
        }
        Node *temp = nullptr;
        if (size == 1)
        {
            temp = head;
            delete temp;
            head = tail = nullptr;
        }
        else if (index == 0)
        {
            temp = head;
            head = head->next;
            delete temp;
        }
        else
        {
            Node *p = head;
            for (int i = 0; i < index - 1; i++)
            {
                p = p->next;
            }
            temp = p->next;
            p->next = p->next->next;
            if (index == size - 1)
            {
                tail = p;
            }
            delete temp;
        }
        size--;
    }
    
    T &get(int index) const
    {
        if (index < 0 || index >= this->length())
        {
            throw std::out_of_range("get(): Out of range");
        }
        Node *p = head;
        for (int i = 0; i < index; i++)
        {
            p = p->next;
        }
        return p->data; 
    }
    
    int length() const
    {
        return size;
    }
    void clear()
    {
        Node *p;
        while (head != nullptr)
        {
            p = head;
            head = head->next;
            delete p;
        }
        tail = nullptr;
        size = 0;
    }
    void print() const
    {
        Node *p = head;
        while (p != nullptr)
        {
        std::cout << p->data;
        std::cout << (p->next ? " " : "");
        p = p->next;
        }

        //std::cout << std::endl;
    }
    void reverse()
    {
        Node *prev = nullptr, *current = head, *next = nullptr;
        while (current != nullptr)
        {
            next = current->next;
            current->next = prev;
            prev = current;
            current = next;
        }
        head = prev;
    }
    
    void printStartToEnd(int start, int end)
    {   
        end = min(end, this->size-1);
        if (start < 0 || start >= this->length() || end < start)
        {
            return;
        }
        Node *p = head;
        for (int i = 0; i < start; i++)
        {
            p = p->next;
        }
        for (int i = start; i <= end && p != nullptr; i++)
        {
            cout << p->data;
            if (i != end)
            {
                cout << " ";
            }
            p = p->next;
        }

        
    }

    
    List<T> *subList(int start, int end)
    {
        if (start >= size)
        {
            return nullptr;
        }
        Node *temp = head;
        for (int i = 0; i < start; i++)
        {
            temp = temp->next;
        }
        List<T> *sublist = new Image<T>();
        for (int i = start; i < end && temp != nullptr; i++)
        {
            sublist->push_back(temp->data);
            temp = temp->next;
        }
        return sublist;
    }

    
};

template class Image<int>;
template class Image<string>;

Dataset::Dataset()
{
    this->NameCol = new Image<string>();
    this->data = new Image<List<int> *>();
}
Dataset::~Dataset()
{
    if (data != nullptr) {
        for (int i = 0; i < data->length(); i++)
        {
            if (data->get(i) != nullptr)
                data->get(i)->clear();
        }

        for (int i = 0; i < data->length(); i++)
        {
            if (data->get(i) != nullptr)
                delete this->data->get(i);
        }

        delete data;
    }

    if (NameCol != nullptr) {
        delete NameCol;
    }
}

Dataset::Dataset(const Dataset &other)
{
   
    this->data = new Image<List<int> *>();
    this->NameCol = new Image<string>();

   
    for (int i = 0; i < other.data->length(); i++)
    { 
        List<int> *sublist = new Image<int>();
        for (int j = 0; j < other.data->get(i)->length(); j++)
        {
            sublist->push_back(other.data->get(i)->get(j));
        }
        this->data->push_back(sublist);
    }

    for (int i = 0; i < other.NameCol->length(); i++)
    {
        this->NameCol->push_back(other.NameCol->get(i));
    }
}

Dataset &Dataset::operator=(const Dataset &other)
{
  
    if (this != &other)
    { 
        delete this->data;
        delete this->NameCol;
        
        this->data = new Image<List<int> *>(); 
        this->NameCol = new Image<string>();
        for (int i = 0; i < other.data->length(); i++)
        { 
            List<int> *sublist = new Image<int>();
            for (int j = 0; j < other.data->get(i)->length(); j++)
            {
                sublist->push_back(other.data->get(i)->get(j));
            }
            this->data->push_back(sublist);
        }

        for (int i = 0; i < other.NameCol->length(); i++)
        {
            this->NameCol->push_back(other.NameCol->get(i));
        }
    }

    return *this;
}

bool Dataset::loadFromCSV(const char *fileName)
{
    ifstream fileStream(fileName);
    if (!fileStream.is_open())
    {
        return false;
    }

    string line;
    getline(fileStream, line); 
    for (char &character : line)
    {
        if (character == ',')
        {
            character = ' ';
        }
    }

    stringstream lineStream(line);

    string columnName;
    while (lineStream >> columnName)
    {
        NameCol->push_back(columnName);
    }

    while (getline(fileStream, line))
    {
        for (char &character : line)
        {
            if (character == ',')
            {
                character = ' ';
            }
        }

        stringstream valueStream(line);
        auto *tempList = new Image<int>();
        int number;
        while (valueStream >> number)
        {
            tempList->push_back(number);
        }
        data->push_back(tempList);
    }

    return true;
}


void Dataset::getShape(int &nRows, int &nCols) const
{
    nRows = this->data->length();
    if (nRows == 0)
    {
        nCols = 0;
    }
    else
    {
        nCols = this->data->get(0)->length();
    }
}

void Dataset::columns() const
{

    if (this->data->length() > 0)
    {
        return NameCol->print(); 
    }
    else
    {
        cout << "label";
    }
}

void Dataset::printHead(int nRows, int nCols) const
{

    if (nRows <= 0 || nCols <= 0 || this->data->length() == 0 || this->NameCol->length() == 0)
    {
        cout << this->NameCol->length() << endl;
        cout << this->data->length() << endl;
        return;
    }

    nCols = min(nCols, this->data->length());
    this->NameCol->printStartToEnd(0, nCols - 1);
    cout << endl;

    nRows = min(nRows, this->data->length());
    for (int i = 0; i < nRows; ++i)
    {
        this->data->get(i)->printStartToEnd(0, nCols - 1);
        if (i == nRows - 1) break;
        else
        cout << endl;
    }
}


void Dataset::printTail(int nRows, int nCols) const
{
    if (nRows <= 0 || nCols <= 0 || this->data->length() == 0 || this->NameCol->length() == 0)
    {
        return;
    }

    nCols = min(nCols, this->NameCol->length());
    this->NameCol->printStartToEnd(this->NameCol->length() - nCols, this->NameCol->length() - 1);
    cout << endl;
    nRows = min(nRows, this->data->length());
    for (int i = this->data->length() - nRows; i < this->data->length(); ++i)
    {
        this->data->get(i)->printStartToEnd(this->data->get(i)->length() - nCols, this->data->get(i)->length() - 1);
        if (i == this->data->length() - 1) break;
        else cout << endl;
    }
}


bool Dataset::drop(int axis, int index, std::string columns)
{
    if (axis != 0 && axis != 1) {
        axis = 0;
    }

    if (axis == 0) {
        if (index < 0 || index >= this->data->length()) {
            return false;
        }
        this->data->remove(index);
        return true;
    }

    if (this->data->length() == 0) {
        return false;
    }

    if (axis == 1) {
        int colIndex = -1;
        for (int i = 0; i < this->NameCol->length(); ++i) {
            if (this->NameCol->get(i) == columns) {
                colIndex = i;
                break;
            }
        }
        if (colIndex == -1) {
            return false;
        }

        for (int i = 0; i < this->data->length(); ++i) {
            List<int>* row = this->data->get(i);
            row->remove(colIndex);
        }

        this->NameCol->remove(colIndex);
        return true;
    }

    return false;
}


Dataset Dataset::extract(int startRow, int endRow, int startCol, int endCol) const
{

    Dataset subDataset;

    if(this->getData()->get(0)->length() < 0 || endRow < -1 || endCol < -1 || startRow > endRow && endRow != -1 || startCol > endCol && endCol != -1){
        throw out_of_range("get(): Out of range");
    }

    int rowEnd = (endRow == -1) ? this->data->length() - 1 : std::min(endRow, this->data->length() - 1);
    int colEnd = (endCol == -1) ? this->NameCol->length() - 1 : std::min(endCol, this->NameCol->length() - 1);

    for (int col = startCol; col <= colEnd; ++col)
    {
        subDataset.NameCol->push_back(this->NameCol->get(col));
    }

    for (int row = startRow; row <= rowEnd; ++row)
    {
        List<int> *rowSubset = new Image<int>();
        for (int col = startCol; col <= colEnd; ++col)
        {
            rowSubset->push_back(this->data->get(row)->get(col));
        }
        subDataset.data->push_back(rowSubset);
    }

    return subDataset;
}

double distanceEuclidean(const List<int> *x, const List<int> *y)
{
    
    if (x->length() != y->length())
    {
        return 0;
    }
    double sum = 0;
    for (int i = 0; i < x->length(); i++)
    {
        sum += pow(x->get(i) - y->get(i), 2);
    }
    return sqrt(sum);
}

List<List<int> *> *Dataset::getData() const
{
    return this->data;
}

List<string> *Dataset::getNameCol() const
{
    return this->NameCol;
}

Dataset Dataset::predict(const Dataset &X_train, const Dataset &Y_train, const int k) const
{

    if (X_train.getData()->length() < k){
        throw out_of_range("get(): Out of range");
    }
    Dataset result;
    result.NameCol = new Image<string>();
    result.NameCol->push_back("label");
    result.data = new Image<List<int> *>();

    for (int i = 0; i < this->data->length(); ++i)
    {
        List<int> *saveLabel = new Image<int>();
        double *kc = new double[X_train.data->length()];
        double *indexes = new double[X_train.data->length()];

        for (int j = 0; j < X_train.data->length(); ++j)
        {
            kc[j] = distanceEuclidean(this->data->get(i), X_train.data->get(j));
            indexes[j] = j;
        }
        
        for (int p = 0; p < X_train.data->length(); ++p)
        {
            for (int q = p + 1; q < X_train.data->length(); ++q)
            {
                if (kc[p] > kc[q])
                {
                    std::swap(kc[p], kc[q]);
                    std::swap(indexes[p], indexes[q]);
                }
            }
        }

        int label_C[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
        for (int i = 0; i < k; ++i)
        {
            int label = Y_train.data->get(indexes[i])->get(0);
            label_C[label]++;
        }

        int mFLabel = 0, mCount = 0;
        for (int idx = 0; idx < 10; ++idx)
        {
            if (label_C[idx] > mCount || (label_C[idx] == mCount && idx < mFLabel))
            {
                mFLabel = idx;
                mCount = label_C[idx];
            }
        }

        saveLabel->push_back(mFLabel);
        result.data->push_back(saveLabel);
        delete[] kc;
        delete[] indexes;
    }

    return result;
}

Dataset kNN::predict(const Dataset &X_test) const
{ 
    return X_test.predict(X_train, Y_train, k);
}

double kNN::score(const Dataset &y_test, const Dataset &y_pred) const
{
    if (y_test.getData()->length() != y_pred.getData()->length() || y_test.getData()->length() == 0 || y_test.getData()->length() == 0)
    {
        return -1;
    }

    int correct = 0;

    for (int i = 0; i < y_test.getData()->length(); ++i)
    {
        if (y_test.getData()->get(i)->get(0) == y_pred.getData()->get(i)->get(0))
        {
            correct++;
        }
    }

    return static_cast<double>(correct) / y_test.getData()->length();
}

void train_test_split(Dataset &X, Dataset &Y, double test_size, Dataset &X_train, Dataset &X_test, Dataset &Y_train, Dataset &Y_test)
{
    if (X.getData()->length() != Y.getData()->length() || test_size >= 1 || test_size <= 0)
        return;

    double delta = 1.0e-15;
    int totalRows = X.getData()->length();
    double splitRow = totalRows * (1 - test_size);
    if (abs(round(splitRow) - splitRow) < delta * totalRows)
        splitRow = round(splitRow);

    X_train = X.extract(0, splitRow - 1, 0, -1);
    Y_train = Y.extract(0, splitRow - 1, 0, -1);
    
    X_test = X.extract(splitRow, -1, 0, -1);
    Y_test = Y.extract(splitRow, -1, 0, -1);
}






