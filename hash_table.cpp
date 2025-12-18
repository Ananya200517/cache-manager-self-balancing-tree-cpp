/**
* @author - Ananyashree Kothari
* @file hash_table.cpp -  This file contains the method implementations
*                         for the HashTable class.
*
* 2/12/2025 - Ananyashree Kothari created file.
* 3/12/2025 - modified by Ananyashree Kothari; added logging to console and output file.
*
*/

#include <iostream>
#include <string>

#include "hash_table.h"

// external logger declared in main program
extern void logToFileAndConsole(std::string msg);

/**
*
* HashTable
*
* Default constructor.
*
* @param  none
*
* @return nothing
*/
HashTable::HashTable() {
    numberOfItems = 0;
    numberOfBuckets = 10;     // default
    table = new HashNode * [numberOfBuckets];

    for (int i = 0; i < numberOfBuckets; i++) {
        table[i] = nullptr;
    }
}


/**
*
* getTable
*
* Method to return pointer to hash table.
*
* @param  none
*
* @return pointer to hash table array
*/
HashNode** HashTable::getTable() {
    return table;
}


/**
*
* getSize
*
* Method to return number of buckets in hash table.
*
* @param  none
*
* @return number of buckets
*/
int HashTable::getSize() {
    return numberOfBuckets;
}


/**
*
* calculateHashCode
*
* Method to calculate hashCode based on key and table size.
*
* @param  currentKey  key to hash
*
* @return hashcode for currentKey
*/
int HashTable::calculateHashCode(int currentKey) {
    return currentKey % numberOfBuckets;
}


/**
*
* isEmpty
*
* Method to check if HashTable is empty.
*
* @param  none
*
* @return true if empty, false otherwise
*/
bool HashTable::isEmpty() {
    return (numberOfItems == 0);
}


/**
*
* getNumberOfItems
*
* Method to return number of items in the table.
*
* @param  none
*
* @return numberOfItems
*/
int HashTable::getNumberOfItems() {
    return numberOfItems;
}


/**
*
* add
*
* Method to add a HashNode to the table.
*
* @param  curKey key of node
* @param  myNode pointer to HashNode
*
* @return true if success, false otherwise
*/
bool HashTable::add(int curKey, HashNode* myNode) {

    if (myNode == nullptr) return false;

    int hashCode = calculateHashCode(curKey);

    myNode->hashCode = hashCode;
    myNode->next = nullptr;
    myNode->prev = nullptr;

    if (table[hashCode] == nullptr) {
        table[hashCode] = myNode;
    }
    else {
        // Insert at front of chain
        HashNode* head = table[hashCode];
        myNode->next = head;
        head->prev = myNode;
        table[hashCode] = myNode;
    }

    numberOfItems++;
    return true;
}


/**
*
* remove
*
* Method to remove node with specified key.
*
* @param curKey key of node to remove
*
* @return true if removed, false otherwise
*/
bool HashTable::remove(int curKey) {

    int hashCode = calculateHashCode(curKey);
    HashNode* cur = table[hashCode];

    while (cur != nullptr) {

        if (cur->key == curKey) {

            if (cur->prev == nullptr) {
                // removing head of chain
                table[hashCode] = cur->next;
                if (cur->next != nullptr)
                    cur->next->prev = nullptr;
            }
            else {
                cur->prev->next = cur->next;
                if (cur->next != nullptr)
                    cur->next->prev = cur->prev;
            }

            delete cur;
            numberOfItems--;
            return true;
        }

        cur = cur->next;
    }

    return false;   
}


/**
*
* clear
*
* Method to remove all nodes from the hash table.
*
* @param  none
*
* @return nothing
*/
void HashTable::clear() {

    for (int i = 0; i < numberOfBuckets; i++) {

        HashNode* cur = table[i];

        while (cur != nullptr) {
            HashNode* tmp = cur;
            cur = cur->next;
            delete tmp;
        }

        table[i] = nullptr;
    }

    numberOfItems = 0;
}


/**
*
* getItem
*
* Method to retrieve HashNode with given key.
*
* @param  curKey key of item to retrieve
*
* @return pointer to HashNode, or nullptr if not found
*/
HashNode* HashTable::getItem(int curKey) {

    int hashCode = calculateHashCode(curKey);
    HashNode* cur = table[hashCode];

    while (cur != nullptr) {
        if (cur->key == curKey) {
            return cur;
        }
        cur = cur->next;
    }

    return nullptr;
}


/**
*
* contains
*
* Method to check if key exists in table.
*
* @param  curKey  key to look up
*
* @return true if found, false otherwise
*/
bool HashTable::contains(int curKey) {
    return (getItem(curKey) != nullptr);
}


/**
*
* printTable
*
* Method to print out hash table contents.
*
* @param none
*
* @return nothing; prints to console and file
*/
void HashTable::printTable() {

    for (int i = 0; i < numberOfBuckets; i++) {

        HashNode* cur = table[i];

        if (cur == nullptr) {
            logToFileAndConsole("Bucket " + std::to_string(i) + ": Empty");
        }
        else {
            logToFileAndConsole("Bucket " + std::to_string(i) + ": ");

            while (cur != nullptr) {
                if (cur->fifoNode != nullptr) {
                    cur->fifoNode->printNode();   
                }
                cur = cur->next;
            }
        }
    }

    logToFileAndConsole("End of table");
}
