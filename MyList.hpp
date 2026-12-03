#ifndef MYLIST_H
#define MYLIST_H

#include "GritVMBase.hpp"

// Node for doubly linked list, each node stores one instruction
struct ListNode {
    Instruction instr;      // The instruction stored in this node
    ListNode* next;
    ListNode* prev;

    // Constructor to initialize the node with an instruction
    ListNode(const Instruction& i) : instr(i), next(nullptr), prev(nullptr) {}
};

// Custom doubly linked list to store instructions
class MyList {
private:
    ListNode* head;
    ListNode* tail;


public:
    // Constructor
    MyList() {
        head = nullptr; 
        tail = nullptr;
    }

    // Iterator to move through the list
    struct Iterator {
        ListNode* current;

        Iterator(ListNode* node = nullptr) {
            current = node;
        }
        
        // Access the instruction at current node
        Instruction& operator*(){ 
            return current->instr; 
        }

        // Move to next node
        Iterator& operator++(){ 
            if (current != nullptr) 
                current = current->next; 
            return *this; 
        }

        // Move to previous node
        Iterator &operator--(){ 
            if (current != nullptr) 
                current = current->prev; 
            return *this; 
        }

        // Check if two iterators' values are different
        bool operator!=(const Iterator& other) const{ 
            return current != other.current; 
        }

        // Check if two iterators' values are equal
        bool operator==(const Iterator& other) const { 
            return current == other.current; 
        }

        // Check if the iterator points to nullptr
        bool isNull() const{ 
            return current == nullptr; 
        }
    };

    // Add instruction to the end of the list
    void push_back(const Instruction& instr) {
        ListNode* node = new ListNode(instr);
        if (head == nullptr) {
            head = node;
            tail = node;
        } else {
            tail->next = node;
            node->prev = tail;
            tail = node;
        }
    }

    // Clear the entire list and free memory
    void clear() {
        while (head != nullptr) {
            ListNode* temp = head;
            head = head->next;
            delete temp;
        }
        head = nullptr;
        tail = nullptr;
    }

    // get iterator to the first element
    Iterator begin(){ 
        return Iterator(head); 
    }

    // Get iterator to the end (after last element)
    Iterator end() { 
        return Iterator(nullptr); 
    }

    // Check if list is empty
    bool empty() const{
        return head == nullptr; 
    }
};

#endif