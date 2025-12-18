/**
*
* cache_manager.h : This is the header file for cache_manager.cpp.
*
* 09/23/24 - Created by ChatGPT
* 10/17/24 - Modified by jhui
* 01/11/25 - Modified by hhui; 1) added calculateHashCode, 2) modified methods to include hash table size parameter
* 01/16/2025 - Modified by hhui; created separate node structure file
* 01/27/2025 - Modified by hhui; added getMaxCacheSize
* 03/17/2025 - Modified by A. Kothari; replaced BinarySearchTree with SelfBalancingTree (AVL) for Milestone 6
*/

#ifndef _CACHE_MANAGER
#define _CACHE_MANAGER

#include <iostream>

#include "hash_table.h"
#include "doubly_linked_list.h"
#include "self_balancing_tree.h"

// Define a class for the CacheManager 
class CacheManager {
private:
    HashTable* hashTable;
    DoublyLinkedList* doublyLinkedList;
    SelfBalancingTree* selfBalancingTree;

    int maxCacheSize;

public:
    // Constructor initializes an empty cache
    CacheManager(int myMaxCacheSize, int myHashTableSize) {
        if (myHashTableSize > myMaxCacheSize) {
            myMaxCacheSize = myHashTableSize;
            std::cout << "Resetting MaxCacheSize, " << myMaxCacheSize
                      << ", to match myHashTableSize of : " << myHashTableSize
                      << "!  Reconsider your life choices!!!" << std::endl;
        }

        hashTable = new HashTable(myHashTableSize);
        doublyLinkedList = new DoublyLinkedList();
        selfBalancingTree = new SelfBalancingTree();

        maxCacheSize = myHashTableSize;
    }

    /**
    * getTable
    */
    HashTable* getTable();

    /**
    * getList
    */
    DoublyLinkedList* getList();

    /**
    * getBst
    *
    * Returns the self-balancing tree (formerly BST).
    */
    SelfBalancingTree* getBst();

    /**
    * getSize
    */
    int getSize();

    /**
    * isEmpty
    */
    bool isEmpty();

    /**
    * add
    *
    * Adds a new node to the CacheManager.
    */
    bool add(int curKey, DllNode* myNode);

    /**
    * remove
    */
    bool remove(int curKey);

    /**
    * clear
    */
    void clear();

    /**
    * getItem
    */
    DllNode* getItem(int curKey);

    /**
    * getMaxCacheSize
    */
    int getMaxCacheSize();

    /**
    * contains
    */
    bool contains(int curKey);

    /**
    * printCache
    */
    void printCache();

    /**
    * printRange
    */
    void printRange(int low, int high);

    /**
    * printSort
    *
    * ascending == true → in-order
    * ascending == false → reverse-order
    */
    void printSort(bool ascending);

}; // end CacheManager

#endif 
