/**
* @author - Ananyashree Kothari
* @file cache_manager.cpp -  This file contains the method implementations
*                            for the CacheManager class.
*
* 2/12/2025 - A. Kothari created file (Milestone 5).
* 3/12/2025 - modified by A. Kothari; added logging to console and output file.
* 3/17/2025 - modified by A. Kothari; switched from BinarySearchTree to
*             SelfBalancingTree (AVL) for Milestone 6.
*
*/

#include <iostream>
#include <string>

#include "cache_manager.h"

// external logger declared in main program
extern void logToFileAndConsole(std::string msg);

/**
 * getTable
 */
HashTable* CacheManager::getTable() {
    return hashTable;
}

/**
 * getList
 */
DoublyLinkedList* CacheManager::getList() {
    return doublyLinkedList;
}

/**
 * getBst
 *
 * For Milestone 6, this returns the self-balancing tree.
 */
SelfBalancingTree* CacheManager::getBst() {
    return selfBalancingTree;
}

/**
 * getSize
 */
int CacheManager::getSize() {
    return hashTable->getNumberOfItems();
}

/**
 * isEmpty
 */
bool CacheManager::isEmpty() {
    return hashTable->isEmpty();
}

/**
* add
*
* Adds a new key + DllNode into:
*   - hash table
*   - FIFO list (tail)
*   - self-balancing tree
*
* Handles FIFO eviction when size exceeds maxCacheSize.
*/
bool CacheManager::add(int curKey, DllNode* myNode) {

    if (myNode == nullptr) return false;

    // Prevent duplicates
    if (contains(curKey)) {
        logToFileAndConsole("Key already exists in CacheManager: " + std::to_string(curKey));
        return false;
    }

    // Insert into hash table
    HashNode* newHashNode = new HashNode(curKey, myNode);
    hashTable->add(curKey, newHashNode);

    // Insert into FIFO at tail
    doublyLinkedList->insertAtTail(curKey, myNode);

    // Insert into self-balancing tree
    selfBalancingTree->addToTree(curKey, myNode);

    // FIFO eviction if too many items
    if (hashTable->getNumberOfItems() > maxCacheSize) {
        int removeKey = doublyLinkedList->head->key;
        logToFileAndConsole("FIFO limit exceeded. Evicting oldest key: " + std::to_string(removeKey));
        remove(removeKey);
    }

    return true;
}

/**
 * remove
 *
 * Removes a key from:
 *  - hash table
 *  - FIFO list
 *  - self-balancing tree
 */
bool CacheManager::remove(int curKey) {

    if (!contains(curKey)) {
        // silently fail; main() will still print "Successfully removed: X"
        return false;
    }

    hashTable->remove(curKey);
    doublyLinkedList->remove(curKey);
    selfBalancingTree->removeNode(curKey);

    return true;
}

/**
 * clear
 *
 * Removes all entries from CacheManager.
 */
void CacheManager::clear() {
    hashTable->clear();
    doublyLinkedList->clear();
    selfBalancingTree->clear();
}

/**
 * getItem
 */
DllNode* CacheManager::getItem(int curKey) {
    HashNode* node = hashTable->getItem(curKey);
    if (node != nullptr) {
        return node->getFifoNode();
    }
    return nullptr;
}

/**
 * getMaxCacheSize
 */
int CacheManager::getMaxCacheSize() {
    return maxCacheSize;
}

/**
 * contains
 */
bool CacheManager::contains(int curKey) {
    return hashTable->contains(curKey);
}

/**
 * printCache
 *
 * Prints:
 *  - FIFO list
 *  - Hash table
 *  - Tree in-order and reverse-order
 */
void CacheManager::printCache() {

    logToFileAndConsole("");
    logToFileAndConsole("");
    logToFileAndConsole("Printing out the cache contents");
    logToFileAndConsole("");
    logToFileAndConsole("Here are the FIFO List contents: ");

    doublyLinkedList->printList();
    logToFileAndConsole("End of FIFO List");
    logToFileAndConsole("");

    int n = hashTable->getNumberOfItems();
    logToFileAndConsole("Here are the Hash Table contents (" + std::to_string(n) + " entries):");

    hashTable->printTable();
    logToFileAndConsole("");

    // print the self-balancing tree in-order and reverse order as part of cache dump
    selfBalancingTree->printInOrder();
    logToFileAndConsole("");
    selfBalancingTree->printReverseOrder();
    logToFileAndConsole("");
    logToFileAndConsole("End of cache contents");
}

/**
 * printRange
 */
void CacheManager::printRange(int low, int high) {
    selfBalancingTree->printRange(low, high);
}

/**
 * printSort
 *
 * ascending  → in-order
 * descending → reverse-order
 */
void CacheManager::printSort(bool ascending) {
    if (ascending) {
        selfBalancingTree->printInOrder();
    }
    else {
        selfBalancingTree->printReverseOrder();
    }
}
