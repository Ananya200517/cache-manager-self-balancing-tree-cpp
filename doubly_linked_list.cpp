/**
* @author - Ananyashree Kothari
* @file doubly_linked_list.cpp - This file contains the method implementations
*                                for the DoublyLinkedList class.
*
* 2/12/2025 - Ananyashree Kothari created file.
* 3/12/2025 - modified by Ananyashree Kothari; added logging to console and output file.
*
*/

#include <iostream>
#include <fstream>
#include <string>

#include "doubly_linked_list.h"

// external logger declared in main program
extern void logToFileAndConsole(std::string msg);

/**
*
* DoublyLinkedList
*
* Constructor to initialize an empty list.
*
* @param  none
*
* @return nothing
*/
DoublyLinkedList::DoublyLinkedList() {
    head = nullptr;
    tail = nullptr;
    size = 0;
}


/**
*
* ~DoublyLinkedList
*
* Destructor to clear list memory.
*
* @param none
*
* @return nothing
*/
DoublyLinkedList::~DoublyLinkedList() {
    clear();
}


/**
*
* getSize
*
* Method to return number of entries in the list.
*
* @param  none
*
* @return size of list
*/
int DoublyLinkedList::getSize() {
    return size;
}


/**
*
* isEmpty
*
* Method to check if the list is empty.
*
* @param  none
*
* @return true if empty, false otherwise
*/
bool DoublyLinkedList::isEmpty() {
    return (head == nullptr);
}


/**
*
* insertAtHead
*
* Method to insert a new node at the head of the list.
*
* @param  key key value for new node (not modified here)
* @param  newNode pointer to the DllNode
*
* @return nothing; updates doubly linked list
*/
void DoublyLinkedList::insertAtHead(int key, DllNode* newNode) {

    if (!newNode) return;

    if (head == nullptr) {
        // empty list
        head = newNode;
        tail = newNode;
        newNode->prev = nullptr;
        newNode->next = nullptr;
    }
    else {
        newNode->next = head;
        newNode->prev = nullptr;
        head->prev = newNode;
        head = newNode;
    }

    size++;
}


/**
*
* insertAtTail
*
* Method to insert a new node at the tail of the list.
*
* @param  key  key value for new node (not modified here)
* @param  newNode pointer to the DllNode
*
* @return nothing; updates doubly linked list
*/
void DoublyLinkedList::insertAtTail(int key, DllNode* newNode) {

    if (!newNode) return;

    if (tail == nullptr) {
        head = newNode;
        tail = newNode;
        newNode->prev = nullptr;
        newNode->next = nullptr;
    }
    else {
        newNode->prev = tail;
        newNode->next = nullptr;
        tail->next = newNode;
        tail = newNode;
    }

    size++;
}


/**
*
* remove
*
* Method to remove the first node with a specific key from the list.
*
* @param key  key of node to remove
*
* @return nothing
*/
void DoublyLinkedList::remove(int key) {

    if (isEmpty()) return;

    DllNode* cur = head;

    while (cur != nullptr) {

        if (cur->key == key) {

            if (cur == head) {
                removeHeaderNode();
            }
            else if (cur == tail) {
                removeTailNode();
            }
            else {
                cur->prev->next = cur->next;
                cur->next->prev = cur->prev;
                delete cur;
                size--;
            }
            return;
        }

        cur = cur->next;
    }
}


/**
*
* removeHeaderNode
*
* Method to remove the head node of the list.
*
* @param  none
*
* @return nothing
*/
void DoublyLinkedList::removeHeaderNode() {

    if (isEmpty()) return;

    DllNode* oldHead = head;

    if (head == tail) {
        head = nullptr;
        tail = nullptr;
    }
    else {
        head = head->next;
        head->prev = nullptr;
    }

    delete oldHead;
    size--;
}


/**
*
* removeTailNode
*
* Method to remove the tail node of the list.
*
* @param none
*
* @return nothing
*/
void DoublyLinkedList::removeTailNode() {

    if (isEmpty()) return;

    DllNode* oldTail = tail;

    if (head == tail) {
        head = nullptr;
        tail = nullptr;
    }
    else {
        tail = tail->prev;
        tail->next = nullptr;
    }

    delete oldTail;
    size--;
}


/**
*
* moveNodeToHead
*
* Method to move a node with given key to head.
*
* @param  key key of the node to move
*
* @return nothing
*/
void DoublyLinkedList::moveNodeToHead(int key) {

    if (isEmpty()) return;

    DllNode* cur = head;

    while (cur != nullptr) {
        if (cur->key == key) {

            if (cur == head) return; 

            if (cur == tail) {
                tail = tail->prev;
                tail->next = nullptr;
            }
            else {
                cur->prev->next = cur->next;
                cur->next->prev = cur->prev;
            }

            cur->prev = nullptr;
            cur->next = head;
            head->prev = cur;
            head = cur;

            return;
        }

        cur = cur->next;
    }
}


/**
*
* moveNodeToTail
*
* Method to move a node with given key to tail.
*
* @param key key of the node to move
*
* @return nothing
*/
void DoublyLinkedList::moveNodeToTail(int key) {

    if (isEmpty()) return;

    DllNode* cur = head;

    while (cur != nullptr) {

        if (cur->key == key) {

            if (cur == tail) return; 

            if (cur == head) {
                head = head->next;
                head->prev = nullptr;
            }
            else {
                cur->prev->next = cur->next;
                cur->next->prev = cur->prev;
            }

            cur->prev = tail;
            cur->next = nullptr;
            tail->next = cur;
            tail = cur;

            return;
        }

        cur = cur->next;
    }
}


/**
*
* clear
*
* Method to delete all nodes.
*
* @param  none
*
* @return nothing; list becomes empty
*/
void DoublyLinkedList::clear() {

    DllNode* cur = head;

    while (cur != nullptr) {
        DllNode* tmp = cur;
        cur = cur->next;
        delete tmp;
    }

    head = nullptr;
    tail = nullptr;
    size = 0;
}


/**
*
* printList
*
* Method to print the doubly linked list from tail to head
*
* @param  none
*
* @return nothing
*/
void DoublyLinkedList::printList() {
    DllNode* cur = tail;

    while (cur != nullptr) {
        std::string msg = "FIFO Node key: " + std::to_string(cur->key) + " ";
        logToFileAndConsole(msg);
        cur = cur->prev;
    }
}


/**
*
* reversePrintList
*
* Method to print the doubly linked list from tail to head,
* using each node's printNode method.
*
* @param  none
*
* @return nothing
*/
void DoublyLinkedList::reversePrintList() {

    DllNode* cur = tail;

    while (cur != nullptr) {
        cur->printNode();
        cur = cur->prev;
    }
}
