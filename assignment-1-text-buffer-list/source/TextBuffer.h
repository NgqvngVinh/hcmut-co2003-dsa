#ifndef __TEXT_BUFFER_H__
#define __TEXT_BUFFER_H__

#include "main.h"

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

    void insertAtHead(T data);
    void insertAtTail(T data);
    void insertAt(int index, T data);
    void deleteAt(int index);
    T& get(int index) const;
    int indexOf(T item) const;
    bool contains(T item) const;
    int size() const;
    void reverse();
    string toString(string (*convert2str)(T&) = 0) const;
};

class TextBuffer {
private:
    DoublyLinkedList<char> buffer; 
    string beforeSort; // Store content before sorting
    int cursorPos;

    // TODO: may provide some attributes
    // Helper methods for sorting (merge sort implementation)
    void mergeSort(char* arr, int left, int right);
    void merge(char* arr, int left, int mid, int right);
    bool isCharLessThan(char a, char b);  


public:
    TextBuffer();
    ~TextBuffer();


    void insert(char c);
    void deleteChar();
    void moveCursorLeft();
    void moveCursorRight();
    void moveCursorTo(int index);
    string getContent() const;
    int getCursorPos() const;
    int findFirstOccurrence(char c) const;
    int* findAllOccurrences(char c, int &count) const;
    void sortAscending();
    void deleteAllOccurrences(char c);
    void undo();
    void redo();
    void printHistory() const {
        historyManager->printHistory();
    }

    // Public methods to access history for testing
    int getHistorySize() const;
    bool canUndo() const;
    bool canRedo() const;

public:
    class HistoryManager {
        // TODO: may provide some attributes
    private:
        DoublyLinkedList<string> actionNames; 
        DoublyLinkedList<int> cursorPositions; 
        DoublyLinkedList<char> actionChars; 
        
        DoublyLinkedList<int> destPositions; 
        int currentActionIndex; 

    public:
        HistoryManager();
        ~HistoryManager();

        void addAction(const string &actionName, int cursorPos, char c);
        void addActionWithDestination(const string &actionName, int cursorPos, char c, int destinationPos);
        void printHistory() const;
        int size() const;

        // Helper methods for undo/redo
        bool canUndo() const;
        bool canRedo() const;
        
        // Methods for undo/redo operations
        string getUndoActionName();
        int getUndoCursorPos();
        char getUndoActionChar();
        int getUndoDestPosition();
        
        string getRedoActionName();
        int getRedoCursorPos();
        char getRedoActionChar();
        int getRedoDestPosition();
        
        void moveToNextUndo();
        void moveToNextRedo();
        void clearRedoActions();
    };

private:
    // History manager instance
    HistoryManager* historyManager;
};

#endif // __TEXT_BUFFER_H__

