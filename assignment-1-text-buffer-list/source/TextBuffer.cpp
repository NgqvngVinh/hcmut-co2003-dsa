#include "TextBuffer.h"

// ----------------- DoublyLinkedList -----------------
template <typename T>
DoublyLinkedList<T>::DoublyLinkedList() {
    // TODO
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

// TODO: implement other methods of DoublyLinkedList

template <typename T>
int DoublyLinkedList<T>::size() const {
    return count;
}

template <typename T>
void DoublyLinkedList<T>::insertAtHead(T data){

    Node* newNode = new Node(data);
    if (head == nullptr){
        head = newNode;
        tail = newNode;
        } 
    else {
        newNode->next = head;
        head->prev = newNode;
        // update head to newNode
        head = newNode;
        }

    count++;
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
    
    // Optimize: choose shorter path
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
int DoublyLinkedList<T>::indexOf(T item) const {
    Node* curr = head;
    int index = 0;
    
    while (curr != nullptr) {
        if (curr->data == item) {
            return index;  
        }
        
        curr = curr->next;
        index++;
    }
    
    return -1;
}

template <typename T>
bool DoublyLinkedList<T>::contains(T item) const {
    int CIndex = indexOf(item);
    
    if (CIndex == -1) {
        return false;  
    } else {
        return true;   
    }
}

template <typename T>
void DoublyLinkedList<T>::insertAt(int index, T data) {
    if (index < 0 || index > count) {
        throw out_of_range("Index is invalid!");
    }
    
    if (index == 0) {
        insertAtHead(data);  
        return;
    }
    
    if (index == count) {
        insertAtTail(data);  
        return;
    }
    
    Node* newNode = new Node(data);
    Node* curr;
    
    if (index <= count / 2){
        curr = head;  
        for (int i = 0; i < index; i++) {
            curr = curr->next;
        }
    }
    else {
        curr = tail;  
        for (int i = count - 1; i > index; i--) {
            curr = curr->prev;
        }
    }
    
    newNode->next = curr;          
    newNode->prev = curr->prev;     
    curr->prev->next = newNode;     
    curr->prev = newNode;           
    
    count++;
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
void DoublyLinkedList<T>::reverse() {
    if (count <= 1) {
        return;  
    }
    
    Node* curr = head;
    Node* temp = nullptr;
    
    while (curr != nullptr) {
        temp = curr->prev;
        
        curr->prev = curr->next;
        curr->next = temp;
        
        curr = curr->prev;
    }
    
    temp = head;
    head = tail;
    tail = temp;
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
        } else {
            stringstream ss;
            ss << curr->data;
            result += ss.str();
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

// ----------------- TextBuffer -----------------
TextBuffer::TextBuffer() {
    // TODO
    cursorPos = 0;
    historyManager = new HistoryManager();
}

TextBuffer::~TextBuffer() {
    // TODO
    delete historyManager;
}


// TODO: implement other methods of TextBuffer


string TextBuffer::getContent() const {
    string result = "";
    for (int i = 0; i < buffer.size(); i++) {
        result += buffer.get(i);
    }
    return result;
}

int TextBuffer::getCursorPos() const {
    return cursorPos;
}

void TextBuffer::insert(char c) {
    historyManager->clearRedoActions();
    
    historyManager->addAction("insert", cursorPos, c);
    
    buffer.insertAt(cursorPos, c);
    cursorPos++;  
}

void TextBuffer::deleteChar() {
    if (cursorPos <= 0) {
        throw cursor_error();  
    }
    
    historyManager->clearRedoActions();
    
    char deletedChar = buffer.get(cursorPos - 1);
    
    historyManager->addAction("delete", cursorPos, deletedChar);
    
    buffer.deleteAt(cursorPos - 1);
    cursorPos--;  
}

void TextBuffer::moveCursorLeft() {
    if (cursorPos <= 0) {
        throw cursor_error();
    }
    
    historyManager->addAction("move", cursorPos, 'L');
    
    cursorPos--;
}

void TextBuffer::moveCursorRight() {
    if (cursorPos >= buffer.size()) {
        throw cursor_error();
    }
    
    historyManager->addAction("move", cursorPos, 'R');
    
    cursorPos++;
}

void TextBuffer::moveCursorTo(int index) {
    if (index < 0 || index > buffer.size()) {
        throw out_of_range("Index is invalid!");
    }
    
    historyManager->addActionWithDestination("move", cursorPos, 'J', index);
    
    cursorPos = index;
}

int TextBuffer::findFirstOccurrence(char c) const {
    for (int i = 0; i < buffer.size(); i++) {
        if (buffer.get(i) == c) {
            return i;  
        }
    }
    return -1;  
}

int* TextBuffer::findAllOccurrences(char c, int &count) const {
    count = 0;
    
    for (int i = 0; i < buffer.size(); i++) {
        if (buffer.get(i) == c) {
            count++;
        }
    }
    
    if (count == 0) {
        return nullptr;
    }
    
    int* positions = new int[count];
    int index = 0;
    
    for (int i = 0; i < buffer.size(); i++) {
        if (buffer.get(i) == c) {
            positions[index] = i;
            index++;
        }
    }
    
    return positions;
}

bool TextBuffer::isCharLessThan(char a, char b) {
    char lowerA;
    if (a >= 'A' && a <= 'Z') {
        lowerA = a + 32; 
    } else {
        lowerA = a;
    }
    char lowerB;
    if (b >= 'A' && b <= 'Z') {
        lowerB = b + 32;
    } else {
        lowerB = b;
    }


    if (lowerA != lowerB) {
        if (lowerA < lowerB) {
            return true;  
        } else {
            return false; 
        }
    } else {
        bool isUpperA = (a >= 'A' && a <= 'Z');
        bool isUpperB = (b >= 'A' && b <= 'Z');

        if (isUpperA && !isUpperB) {
            return true;
        } else {
            return false;
        }
    }
}

void TextBuffer::merge(char* arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    
    char* L = new char[n1];
    char* R = new char[n2];
    
    for (int i = 0; i < n1; i++) {
        L[i] = arr[left + i];
    }
    for (int j = 0; j < n2; j++) {
        R[j] = arr[mid + 1 + j];
    }
    
    int i = 0, j = 0, k = left;
    
    while (i < n1 && j < n2) {
        if (isCharLessThan(L[i], R[j]) || L[i] == R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }
    
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }
    
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
    
    delete[] L;
    delete[] R;
}

void TextBuffer::mergeSort(char* arr, int left, int right) {
    if (left >= right) {
        return;  
    }
    
    int mid = left + (right - left) / 2;
    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);
    merge(arr, left, mid, right);
}

void TextBuffer::sortAscending() {
    historyManager->addAction("sort", cursorPos, '\0');
    beforeSort = getContent();

    int size = buffer.size();
    
    if (size <= 1) {
        cursorPos = 0;
        return;  
    }
    
    char* chars = new char[size];
    for (int i = 0; i < size; i++) {
        chars[i] = buffer.get(i);
    }
    
    mergeSort(chars, 0, size - 1);
    
    while (buffer.size() > 0) {
        buffer.deleteAt(0);
    }
    
    for (int i = 0; i < size; i++) {
        buffer.insertAtTail(chars[i]);
    }
    
    delete[] chars;
    cursorPos = 0;  
}

void TextBuffer::deleteAllOccurrences(char c) {
    bool found = false;
    int i = 0;
    

    while (i < buffer.size()) {
        if (buffer.get(i) == c) {
            found = true;
            buffer.deleteAt(i);
        } else {
            i++;  
        }
    }
    
    if (found) {
        cursorPos = 0;  
    }
}

void TextBuffer::undo() {
    if (!historyManager->canUndo()) {
        return; 
    }
    
    string actionName = historyManager->getUndoActionName();
    int actionCursorPos = historyManager->getUndoCursorPos();
    char actionChar = historyManager->getUndoActionChar();
    
    historyManager->moveToNextUndo();
    
    if (actionName == "insert") {
        if (actionCursorPos < buffer.size()) {
            buffer.deleteAt(actionCursorPos);
            cursorPos = actionCursorPos;  

        }
        
        
    } else if (actionName == "delete") {
        buffer.insertAt(actionCursorPos - 1, actionChar);
        cursorPos = actionCursorPos;
        
    } else if (actionName == "move") {
        cursorPos = actionCursorPos;
        
    } else if (actionName == "sort") {
        
        while (buffer.size() > 0) {
            buffer.deleteAt(0);
        }
        
        for (int i = 0; i < beforeSort.length(); i++) {
            buffer.insertAtTail(beforeSort[i]);
        }
        
        cursorPos = actionCursorPos;
    }
}

void TextBuffer::redo() {
    if (!historyManager->canRedo()) {
        return;  
    }
    
    string actionName = historyManager->getRedoActionName();
    int actionCursorPos = historyManager->getRedoCursorPos();
    char actionChar = historyManager->getRedoActionChar();
    int destPos = historyManager->getRedoDestPosition();  
    
    historyManager->moveToNextRedo();
    
    if (actionName == "insert") {
        buffer.insertAt(actionCursorPos, actionChar);
        cursorPos = actionCursorPos + 1;
        
    } else if (actionName == "delete") {
        if (actionCursorPos > 0 && actionCursorPos <= buffer.size()) {
            buffer.deleteAt(actionCursorPos - 1);
        }
        cursorPos = actionCursorPos - 1;
        
    } else if (actionName == "move") {
        if (actionChar == 'L') {
            cursorPos = actionCursorPos - 1;
        } else if (actionChar == 'R') {
            cursorPos = actionCursorPos + 1;
        } else if (actionChar == 'J') {
            if (destPos >= 0) {
                cursorPos = destPos;
            } else {
                cursorPos = actionCursorPos;
            }
        }
        
    } else if (actionName == "sort") {
        int size = buffer.size();
        
        if (size <= 1) {
            cursorPos = 0;
            return;  
        }
        
        char* chars = new char[size];
        for (int i = 0; i < size; i++) {
            chars[i] = buffer.get(i);
        }
        
        mergeSort(chars, 0, size - 1);
        
        while (buffer.size() > 0) {
            buffer.deleteAt(0);
        }
        
        for (int i = 0; i < size; i++) {
            buffer.insertAtTail(chars[i]);
        }
        
        delete[] chars;
        cursorPos = 0;  
    }
}


// Public methods to access history for testing
int TextBuffer::getHistorySize() const {
    return historyManager->size();
}

bool TextBuffer::canUndo() const {
    return historyManager->canUndo();
}

bool TextBuffer::canRedo() const {
    return historyManager->canRedo();
}

// ----------------- HistoryManager -----------------
TextBuffer::HistoryManager::HistoryManager() {
    // TODO
    currentActionIndex = -1;  
}

TextBuffer::HistoryManager::~HistoryManager() {
    // TODO
}

void TextBuffer::HistoryManager::addAction(const string &actionName, int cursorPos, char c) {

    if (currentActionIndex >= 0 && currentActionIndex < actionNames.size() - 1) {
        while (actionNames.size() > currentActionIndex + 1) {
            actionNames.deleteAt(actionNames.size() - 1);
            cursorPositions.deleteAt(cursorPositions.size() - 1);
            actionChars.deleteAt(actionChars.size() - 1);
            if (destPositions.size() > currentActionIndex + 1) {
                destPositions.deleteAt(destPositions.size() - 1);
            }
        }
    }
    
    actionNames.insertAtTail(actionName);
    cursorPositions.insertAtTail(cursorPos);
    actionChars.insertAtTail(c);
    
    destPositions.insertAtTail(-1);
    
    currentActionIndex = actionNames.size() - 1;
}

void TextBuffer::HistoryManager::addActionWithDestination(const string &actionName, int cursorPos, char c, int destinationPos) {
    addAction(actionName, cursorPos, c);
    
    destPositions.deleteAt(destPositions.size() - 1);
    destPositions.insertAtTail(destinationPos);
}

void TextBuffer::HistoryManager::printHistory() const {
    string result = "[";
    for (int i = 0; i < actionNames.size(); i++) {
        result += "(";
        result += actionNames.get(i);
        result += ", ";
        
        stringstream ss;
        ss << cursorPositions.get(i);
        result += ss.str();
        result += ", ";
        
        char c = actionChars.get(i);
        if (c == '\0') {
            result += "\\0";
        } else {
            result += c;
        }
        result += ")";
        
        if (i < actionNames.size() - 1) {
            result += ", ";
        }
    }
    result += "]";
    cout << result << endl;
}


int TextBuffer::HistoryManager::size() const {
    return actionNames.size();
}

bool TextBuffer::HistoryManager::canUndo() const {
    return currentActionIndex >= 0;
}

bool TextBuffer::HistoryManager::canRedo() const {
    return currentActionIndex < actionNames.size() - 1;
}

string TextBuffer::HistoryManager::getUndoActionName() {
    if (!canUndo()) {
        return "";
    }
    return actionNames.get(currentActionIndex);
}

int TextBuffer::HistoryManager::getUndoCursorPos() {
    if (!canUndo()) {
        return 0;
    }
    return cursorPositions.get(currentActionIndex);
}

char TextBuffer::HistoryManager::getUndoActionChar() {
    if (!canUndo()) {
        return '\0';
    }
    return actionChars.get(currentActionIndex);
}

int TextBuffer::HistoryManager::getUndoDestPosition() {
    if (!canUndo()) {
        return -1;
    }
    return destPositions.get(currentActionIndex);
}

string TextBuffer::HistoryManager::getRedoActionName() {
    if (!canRedo()) {
        return "";
    }
    return actionNames.get(currentActionIndex + 1);
}

int TextBuffer::HistoryManager::getRedoCursorPos() {
    if (!canRedo()) {
        return 0;
    }
    return cursorPositions.get(currentActionIndex + 1);
}

char TextBuffer::HistoryManager::getRedoActionChar() {
    if (!canRedo()) {
        return '\0';
    }
    return actionChars.get(currentActionIndex + 1);
}

int TextBuffer::HistoryManager::getRedoDestPosition() {
    if (!canRedo()) {
        return -1;
    }
    return destPositions.get(currentActionIndex + 1);
}

void TextBuffer::HistoryManager::moveToNextUndo() {
    if (canUndo()) {
        currentActionIndex--;
    }
}

void TextBuffer::HistoryManager::moveToNextRedo() {
    if (canRedo()) {
        currentActionIndex++;
    }
}



void TextBuffer::HistoryManager::clearRedoActions() {

    if (currentActionIndex >= 0 && currentActionIndex < actionNames.size() - 1) {
        while (actionNames.size() > currentActionIndex + 1) {
            actionNames.deleteAt(actionNames.size() - 1);
            cursorPositions.deleteAt(cursorPositions.size() - 1);
            actionChars.deleteAt(actionChars.size() - 1);
            if (destPositions.size() > currentActionIndex + 1) {
                destPositions.deleteAt(destPositions.size() - 1);
            }
        }
    }
}


// Explicit template instantiation for char, string, int, double, float, and Point
template class DoublyLinkedList<char>;
template class DoublyLinkedList<string>;
template class DoublyLinkedList<int>;
template class DoublyLinkedList<double>;
template class DoublyLinkedList<float>;
template class DoublyLinkedList<Point>;