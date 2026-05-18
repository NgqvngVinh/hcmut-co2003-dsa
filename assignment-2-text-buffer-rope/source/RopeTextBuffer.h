#ifndef ROPE_TEXTBUFFER_H
#define ROPE_TEXTBUFFER_H

#include "main.h"

/*
    Student can define other list data structures here
*/
template <typename T>
class DoublyLinkedList {
    // TODO: may provide some attributes

private:
    struct Node {
        T data;
        Node* next = nullptr;
        Node* prev = nullptr;

        Node(const T& value) : data(value) {}
        Node() : data(T()) {}
    };

    Node* head;
    Node* tail;
    int count;    

public:
    DoublyLinkedList();
    ~DoublyLinkedList();

    void insertAtTail(T data);
    void deleteAt(int index);
    T& get(int index) const;
    int size() const;
    string toString(string (*convert2str)(T&) = 0) const;

};

/**
 * Rope (AVL-based, fixed leaf chunk size = 8)
 */
class Rope {
public:
    static const int CHUNK_SIZE = 8;
private:
    // nested class của Rope
    class Node {
    public:
        enum BalanceFactor { LH = 1, EH = 0, RH = -1 };

    private:
        Node* left;
        Node* right;
        string data;
        int weight;
        int height;
        BalanceFactor balance;

        Node(); // default constructor
        explicit Node(const string& s);
        bool isLeaf() const;
        friend class Rope;
    };

    Node* root;

    // Basic Rope private methods
    int height(Node* node) const;
    int getTotalLength(Node* node) const;
    void update(Node* node);
    Node* rotateLeft(Node* x);
    Node* rotateRight(Node* y);
    Node* rebalance(Node* node);
    void split(Node* node, int index, Node*& outLeft, Node*& outRight);
    Node* concatNodes(Node* left, Node* right);
    char charAt(Node* node, int index) const;
    string toString(Node* node) const;
    void destroy(Node*& node);

public:
    Rope();
    ~Rope();

    int length() const;
    bool empty() const;
    char charAt(int index) const;
    string substring(int start, int length) const;
    void insert(int index, const string& s);
    void deleteRange(int start, int length);
    string toString() const;

#ifdef TESTING
    friend class TestHelper;
#endif
    friend class RopeTextBuffer;
};

class RopeTextBuffer {
public:
    class HistoryManager; 

private:
    Rope rope;
    int cursorPos;
    HistoryManager* history;
    
    // Helper method for recording actions
    void recordAction(const string& actionName, int cursorBefore, int cursorAfter, const string& data);
    void recordAction(const string& actionName, int cursorBefore, int cursorAfter, const string& data, const string& newData);  // ← Add this line


public:
    RopeTextBuffer();
    ~RopeTextBuffer();

    void insert(const string& s);
    void deleteRange(int length);
    void replace(int length, const string& s);
    void moveCursorTo(int index);
    void moveCursorLeft();
    void moveCursorRight();
    int  getCursorPos() const;
    string getContent() const;
    int findFirst(char c) const;
    int* findAll(char c) const;
    void undo();
    void redo();
    void printHistory() const;
    void clear();
#ifdef TESTING
    friend class TestHelper;
#endif
};


class RopeTextBuffer::HistoryManager {
public:
    struct Action {
        string actionName;
        int cursorBefore;
        int cursorAfter;
        string data;
        string newData;
    };

    // TODO: may provide some attributes
private:
    DoublyLinkedList<Action> actions;
    int currentIndex;

public:
    HistoryManager();
    ~HistoryManager();
    void addAction(const Action& a);
    bool canUndo() const;
    bool canRedo() const;
    Action getUndoAction();
    Action getRedoAction();
    void printHistory() const;
#ifdef TESTING
    friend class TestHelper;
#endif
};

#endif // ROPE_TEXTBUFFER_H