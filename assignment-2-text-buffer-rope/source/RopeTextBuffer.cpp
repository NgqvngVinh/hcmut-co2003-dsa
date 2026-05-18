#include "RopeTextBuffer.h"

// ----------------- Rope Implementation -----------------
Rope::Rope() {
    root = nullptr;
}

Rope::~Rope() {
    destroy(root);
}

// TODO: implement other methods of DoublyLinkedList for HistoryManager
// ----------------- DoublyLinkedList -----------------
template <typename T>
DoublyLinkedList<T>::DoublyLinkedList() {
    head = nullptr;
    tail = nullptr;
    count = 0;
}

template <typename T>
DoublyLinkedList<T>::~DoublyLinkedList() {
    // TODO
    Node* curr = head;
    while (curr != nullptr) {
        Node* temp = curr;
        curr = curr->next;
        delete temp;
    }
    head = nullptr;
    tail = nullptr;
    count = 0;
}

template <typename T>
int DoublyLinkedList<T>::size() const {
    return count;
}

template <typename T>
void DoublyLinkedList<T>::insertAtTail(T data) {
    Node* newNode = new Node(data);
    
    if (tail == nullptr) {  
        head = newNode;
        tail = newNode;
    } else {              
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
    
    count++;
}

template <typename T>
T& DoublyLinkedList<T>::get(int index) const {
    if (index < 0 || index >= count) {
        throw out_of_range("Index is invalid!");
    }
    
    Node* curr;
    
    if (index <= count / 2) {
        curr = head;
        for (int i = 0; i < index; i++) {
            curr = curr->next;
        }
    } else {
        curr = tail;
        for (int i = count - 1; i > index; i--) {
            curr = curr->prev;
        }
    }
    
    return curr->data;
}

template <typename T>
void DoublyLinkedList<T>::deleteAt(int index) {
    if (index < 0 || index >= count) {
        throw out_of_range("Index is invalid!");
    }
    
    if (count == 1) {
        delete head;
        head = nullptr;
        tail = nullptr;
        count = 0;
        return;
    }
    
    Node* DeleteMe;
    
    if (index <= count / 2) {
        DeleteMe = head;  
        for (int i = 0; i < index; i++) {
            DeleteMe = DeleteMe->next;
        }
    } else {
        DeleteMe = tail; 
        for (int i = count - 1; i > index; i--) {
            DeleteMe = DeleteMe->prev;
        }
    }
    
    if (DeleteMe->prev) {
        DeleteMe->prev->next = DeleteMe->next;
    } else {
        head = DeleteMe->next;  
    }
    
    if (DeleteMe->next) {
        DeleteMe->next->prev = DeleteMe->prev;
    } else {
        tail = DeleteMe->prev;  
    }
    
    delete DeleteMe;
    count--;
}

template <typename T>
string DoublyLinkedList<T>::toString(string (*convert2str)(T&)) const {
    string result = "[";
    Node* curr = head;
    int n = size(); 
    int index = 0;
    while (curr != nullptr) {
        if (convert2str != nullptr) {
            result += convert2str(curr->data);
        }
        index++;

        if (index < n) {
            result += ", ";
        }
        curr = curr->next;
    }
    result += "]";
    return result;
}



// ----------------- RopeTextBuffer -----------------
RopeTextBuffer::RopeTextBuffer() {
    cursorPos = 0;
    history = new HistoryManager();
}

RopeTextBuffer::~RopeTextBuffer() {
    delete history;
}

int RopeTextBuffer::getCursorPos() const {
    return cursorPos;
}

void RopeTextBuffer::moveCursorTo(int index) {
    int ropeLength = rope.length();
    
    if (index < 0 || index > ropeLength) {
        throw out_of_range("Index is invalid!");
    }
    
    int oldPos = cursorPos;
    cursorPos = index;
    
    recordAction("move", oldPos, cursorPos, "J");
}

void RopeTextBuffer::moveCursorLeft() {
    if (cursorPos <= 0) {
        throw cursor_error();
    }
    
    int oldPos = cursorPos;
    cursorPos--;
    
    recordAction("move", oldPos, cursorPos, "L");
}

void RopeTextBuffer::moveCursorRight() {
    if (cursorPos >= rope.length()) {
        throw cursor_error();
    }
    
    int oldPos = cursorPos;
    cursorPos++;
    
    recordAction("move", oldPos, cursorPos, "R");
}

string RopeTextBuffer::getContent() const {
    return rope.toString();
}

void RopeTextBuffer::insert(const string& s) {
    int CursorBefore = cursorPos;
    
    rope.insert(cursorPos, s);
    cursorPos += (int)s.length();
    
    recordAction("insert", CursorBefore, cursorPos, s);
}

void RopeTextBuffer::deleteRange(int length) {
    if (length <= 0 || cursorPos + length > rope.length()) {
        throw out_of_range("Length is invalid!");
    }
    
    string deletedText = rope.substring(cursorPos, length);
    
    rope.deleteRange(cursorPos, length);
    
    recordAction("delete", cursorPos, cursorPos, deletedText);
}

void RopeTextBuffer::replace(int length, const string& s) {
    if (length < 0 || cursorPos + length > rope.length()) {
        throw out_of_range("Length is invalid!");
    }
    
    int CursorBefore = cursorPos;
    string oldText = "";
    
    if (length == 0) {
        rope.insert(cursorPos, s);
        oldText = "";
    } else {
        oldText = rope.substring(cursorPos, length);
        
        rope.deleteRange(cursorPos, length);
        
        rope.insert(cursorPos, s);
    }
    
    cursorPos += (int)s.length();
    
    recordAction("replace", CursorBefore, cursorPos, oldText, s);
}

int RopeTextBuffer::findFirst(char c) const {
    string content = rope.toString();
    
    for (int i = 0; i < (int)content.length(); i++) {
        if (content[i] == c) {
            return i;
        }
    }
    
    return -1;
}

int* RopeTextBuffer::findAll(char c) const {
    string content = rope.toString();
    
    int count = 0;
    for (int i = 0; i < (int)content.length(); i++) {
        if (content[i] == c) {
            count++;
        }
    }
    
    if (count == 0) {
        return nullptr;
    }
    
    int* result = new int[count];
    
    int index = 0;
    for (int i = 0; i < (int)content.length(); i++) {
        if (content[i] == c) {
            result[index] = i;
            index++;
        }
    }
    
    return result;
}

void RopeTextBuffer::undo() {
    if (!history->canUndo()) {
        cout << "Nothing to undo" << endl;
        return;
    }
    
    HistoryManager::Action action = history->getUndoAction();
    
    if (action.actionName == "insert") {
        int oldPos = cursorPos;
        cursorPos = action.cursorBefore;
        rope.deleteRange(action.cursorBefore, (int)action.data.length());
    }
    else if (action.actionName == "delete") {
        int oldPos = cursorPos;
        cursorPos = action.cursorBefore;
        rope.insert(action.cursorBefore, action.data);
        cursorPos = action.cursorAfter;
    }
    else if (action.actionName == "replace") {
        string oldText = action.data;
        string newText = action.newData;
        
        int oldPos = cursorPos;
        cursorPos = action.cursorBefore;
        if (newText.length() > 0) {
            rope.deleteRange(action.cursorBefore, (int)newText.length());
        }
        if (oldText.length() > 0) {
            rope.insert(action.cursorBefore, oldText);
        }
        cursorPos = action.cursorBefore;
    }
    else if (action.actionName == "move") {
        cursorPos = action.cursorBefore;
    }
}

void RopeTextBuffer::redo() {
    if (!history->canRedo()) {
        cout << "Nothing to redo" << endl;
        return;
    }
    
    HistoryManager::Action action = history->getRedoAction();
    
    if (action.actionName == "insert") {
        cursorPos = action.cursorBefore;
        rope.insert(action.cursorBefore, action.data);
        cursorPos = action.cursorAfter;
    }
    else if (action.actionName == "delete") {
        cursorPos = action.cursorBefore;
        rope.deleteRange(action.cursorBefore, (int)action.data.length());
        cursorPos = action.cursorBefore;
    }
    else if (action.actionName == "replace") {
        string oldText = action.data;
        string newText = action.newData;
        
        cursorPos = action.cursorBefore;
        if (oldText.length() > 0) {
            rope.deleteRange(action.cursorBefore, (int)oldText.length());
        }
        if (newText.length() > 0) {
            rope.insert(action.cursorBefore, newText);
        }
        cursorPos = action.cursorAfter;
    }
    else if (action.actionName == "move") {
        cursorPos = action.cursorAfter;
    }
}

void RopeTextBuffer::printHistory() const {
    history->printHistory();
}
void RopeTextBuffer::clear() {
    rope.destroy(rope.root);
    rope.root = nullptr;
    
    cursorPos = 0;
}

void RopeTextBuffer::recordAction(const string& actionName, int cursorBefore, int cursorAfter, const string& data) {
    HistoryManager::Action action;
    action.actionName = actionName;
    action.cursorBefore = cursorBefore;
    action.cursorAfter = cursorAfter;
    action.data = data;
    action.newData = "";
    history->addAction(action);
}

void RopeTextBuffer::recordAction(const string& actionName, int cursorBefore, int cursorAfter, const string& data, const string& newData) {
    HistoryManager::Action action;
    action.actionName = actionName;
    action.cursorBefore = cursorBefore;
    action.cursorAfter = cursorAfter;
    action.data = data;
    action.newData = newData;
    history->addAction(action);
}
// ----------------- HistoryManager -----------------
RopeTextBuffer::HistoryManager::HistoryManager() {
}

RopeTextBuffer::HistoryManager::~HistoryManager() {
}

void RopeTextBuffer::HistoryManager::addAction(const Action& a) {
    actions.insertAtTail(a);
    currentIndex = actions.size() - 1;
}

bool RopeTextBuffer::HistoryManager::canUndo() const {
    return currentIndex >= 0;
}

bool RopeTextBuffer::HistoryManager::canRedo() const {
    return currentIndex < actions.size() - 1;
}

RopeTextBuffer::HistoryManager::Action RopeTextBuffer::HistoryManager::getUndoAction() {
    if (!canUndo()) {
        throw runtime_error("No action to undo");
    }
    Action action = actions.get(currentIndex);
    currentIndex--;
    return action;
}

RopeTextBuffer::HistoryManager::Action RopeTextBuffer::HistoryManager::getRedoAction() {
    if (!canRedo()) {
        throw runtime_error("No action to redo");
    }
    currentIndex++;
    Action action = actions.get(currentIndex);
    return action;
}

void RopeTextBuffer::HistoryManager::printHistory() const {
    cout << "[";
    for (int i = 0; i < actions.size(); i++) {
        const Action& action = actions.get(i);
        cout << "(" << action.actionName << ", " 
             << action.cursorBefore << ", " 
             << action.cursorAfter << ", " 
             << action.data << ")";
        
        if (i < actions.size() - 1) {
            cout << ", ";
        }
    }
    cout << "]" << endl;
}

// ----------------- Rope Node Implementation -----------------
Rope::Node::Node() {
    left = nullptr;
    right = nullptr;
    data = "";
    weight = 0;
    height = 1;
    balance = BalanceFactor::EH;
}

Rope::Node::Node(const string& s){
    left = nullptr;
    right = nullptr;
    data = s;
    weight = (int)s.length();
    height = 1;
    balance = BalanceFactor::EH;
}

bool Rope::Node::isLeaf() const {
    if (left == nullptr && right == nullptr)
        return true;
    else
        return false;
}

void Rope::destroy(Node*& node) {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
    node = nullptr;
}

int Rope::height(Node* node) const {
    if (node == nullptr) {
        return 0;
    } else {
        return node->height;
    }
}

int Rope::getTotalLength(Node* node) const {
    if (node == nullptr) 
        return 0;
    if (node->isLeaf()) 
        return (int)node->data.length();
    return getTotalLength(node->left) + getTotalLength(node->right);
}

void Rope::update(Node* node) {
    if (node == nullptr) 
        return;
    if (node->isLeaf()) {
        node->weight = (int)node->data.length();
        node->height = 1;
        node->balance = Node::BalanceFactor::EH;
    } else {
        if (node->left == nullptr) {
            node->weight = 0;
        } else {
            node->weight = getTotalLength(node->left);
        }
        int lh = height(node->left);
        int rh = height(node->right);
        int maxh;
        if (lh > rh) {
            maxh = lh;
        } else {
            maxh = rh;
        }
        node->height = 1 + maxh;
        int bf = lh - rh;
        if (bf > 0) {
            node->balance = Node::BalanceFactor::LH;
        } else if (bf < 0) {
            node->balance = Node::BalanceFactor::RH;
        } else {
            node->balance = Node::BalanceFactor::EH;
        }
    }
}

Rope::Node* Rope::rotateLeft(Node* x) {
    if (x == nullptr || x->right == nullptr) 
        return x;

    Node* y = x->right;

    x->right = y->left;

    y->left = x;
    update(x);
    update(y);
    return y;
}

Rope::Node* Rope::rotateRight(Node* y) {
    if (y == nullptr || y->left == nullptr) 
        return y;
    Node* x = y->left;

    y->left = x->right;

    x->right = y;
    update(y);
    update(x);
    return x;
}

Rope::Node* Rope::rebalance(Node* node) {
    if (node == nullptr) 
        return node;
    
        update(node);

    int bf = height(node->left) - height(node->right);
    if (bf > 1) {
        if (height(node->left->left) >= height(node->left->right)) {
            node = rotateRight(node);
        } else {
            node->left = rotateLeft(node->left);
            node = rotateRight(node);
        }
    } else if (bf < -1) {
        if (height(node->right->right) >= height(node->right->left)) {
            node = rotateLeft(node);
        } else {
            node->right = rotateRight(node->right);
            node = rotateLeft(node);
        }
    }
    return node;
}

void Rope::split(Node* node, int index, Node*& outLeft, Node*& outRight) {
    if (node == nullptr) {
        outLeft = nullptr;
        outRight = nullptr;
        return;
    }
    if (node->isLeaf()) {
        if (index <= 0) {
            outLeft = nullptr;
            outRight = new Node(node->data);
        } else if (index >= (int)node->data.length()) {
            outLeft = new Node(node->data);
            outRight = nullptr;
        } else {
            outLeft = new Node(node->data.substr(0, index));
            outRight = new Node(node->data.substr(index));
        }
        return;
    }

    if (index < node->weight) {
        Node *leftL = nullptr;
        Node *leftR = nullptr;
        split(node->left, index, leftL, leftR);
        outLeft = leftL;
        outRight = concatNodes(leftR, node->right);
    } else {
        Node *rightL = nullptr;
        Node *rightR = nullptr;
        split(node->right, index - node->weight, rightL, rightR);
        outLeft = concatNodes(node->left, rightL);
        outRight = rightR;
    }
}

Rope::Node* Rope::concatNodes(Node* left, Node* right) {
    if (left == nullptr) 
        return right;
    if (right == nullptr) 
        return left;

    Node* newRoot = new Node();
    newRoot->left = left;
    newRoot->right = right;

    update(newRoot);
    return rebalance(newRoot);
}

char Rope::charAt(Node* node, int index) const {
    if (node == nullptr) 
        return '\0';
    if (node->isLeaf()) {
        if (index < 0 || index >= (int)node->data.length()) 
            return '\0';
        return node->data[index];
    }
    if (index < node->weight) {
        return charAt(node->left, index);
    } else {
        return charAt(node->right, index - node->weight);
    }
}

string Rope::toString(Node* node) const {
    if (node == nullptr) 
        return "";
    if (node->isLeaf()) 
        return node->data;
    return toString(node->left) + toString(node->right);
}

int Rope::length() const {
    return getTotalLength(root);
}

bool Rope::empty() const {
    return length() == 0;
}

char Rope::charAt(int index) const {
    if (index < 0 || index >= length()) {
        throw out_of_range("Index is invalid!");
    }
    if (root == nullptr) {
        return '\0';
    }
    return charAt(root, index);
}

string Rope::substring(int start, int len) const {
    if (start < 0 || start >= length()) {
        throw out_of_range("Index is invalid!");
    }
    if (len <= 0) {
        throw out_of_range("Length is invalid!");
    }
    
    string result = "";
    int end = start + len;
    int n = length();
    
    if (end > n) {
        throw out_of_range("Length is invalid!");
    }
    
    for (int i = start; i < end; ++i) {
        char c = charAt(i);
        result += c;
    }
    return result;
}

void Rope::insert(int index, const string& s) {
    if (index < 0 || index > length()) {
        throw out_of_range("Index is invalid!");
    }
    if (s.empty()) {
        return;
    }
    Node *left = nullptr, *right = nullptr;
    split(root, index, left, right);
    
    Node* mid = nullptr;
    int len = (int)s.length();
    
    for (int i = 0; i < len; i += CHUNK_SIZE) {
        int remaining = len - i;
    
        int chunkLen;
        if (remaining < CHUNK_SIZE) {
            chunkLen = remaining;
        } else {
            chunkLen = CHUNK_SIZE;
        }        

        string chunk = s.substr(i, chunkLen);
        Node* chunkNode = new Node(chunk);
        
        if (mid == nullptr) {
            mid = chunkNode;
        } else {
            mid = concatNodes(mid, chunkNode);
        }
    }
    
    root = concatNodes(concatNodes(left, mid), right);
}

void Rope::deleteRange(int start, int len) {
    if (start < 0 || start >= length()) {
        throw out_of_range("Index is invalid!");
    }
    if (len <= 0) {
        throw out_of_range("Length is invalid!");
    }
    if (start + len > length()) {
        throw out_of_range("Index is invalid!");
    }
    
    Node *left = nullptr, *mid = nullptr, *right = nullptr;
    split(root, start, left, mid);
    split(mid, len, mid, right);
    destroy(mid);
    root = concatNodes(left, right);
}

string Rope::toString() const {
    return toString(root);
}

// Explicit template instantiation for HistoryManager::Action
template class DoublyLinkedList<RopeTextBuffer::HistoryManager::Action>;