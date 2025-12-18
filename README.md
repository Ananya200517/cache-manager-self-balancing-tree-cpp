```mermaid
classDiagram
    class CacheManager {
        - HashTable* hashTable
        - DoublyLinkedList* doublyLinkedList
        - SelfBalancingTree* selfBalancingTree
        - int maxCacheSize

        + CacheManager(int myMaxCacheSize, int myHashTableSize)
        + HashTable* getTable()
        + DoublyLinkedList* getList()
        + SelfBalancingTree* getBst()
        + int getSize()
        + bool isEmpty()
        + bool add(int curKey, DllNode* myNode)
        + bool remove(int curKey)
        + void clear()
        + DllNode* getItem(int curKey)
        + int getMaxCacheSize()
        + bool contains(int curKey)
        + void printCache()
        + void printRange(int low, int high)
        + void printSort(bool ascending)
    }

    class HashTable {
        - HashNode** table
        - int numberOfItems
        - int numberOfBuckets

        + HashTable()
        + HashTable(int hashTableSize)
        + HashNode** getTable()
        + int getSize()
        + int calculateHashCode(int currentKey)
        + bool isEmpty()
        + int getNumberOfItems()
        + bool add(int curKey, HashNode* myNode)
        + bool remove(int curKey)
        + void clear()
        + HashNode* getItem(int curKey)
        + bool contains(int curKey)
        + void printTable()
    }

    class HashNode {
        + int key
        + int hashCode
        + HashNode* next
        + HashNode* prev
        + DllNode* fifoNode

        + HashNode(int myKeyValue, DllNode* myDllNode)
        + DllNode* getFifoNode()
    }

    class DoublyLinkedList {
        + DllNode* head
        + DllNode* tail
        - int size

        + DoublyLinkedList()
        + ~DoublyLinkedList()
        + int getSize()
        + bool isEmpty()
        + void insertAtHead(int key, DllNode* newNode)
        + void insertAtTail(int key, DllNode* newNode)
        + void remove(int key)
        + void removeHeaderNode()
        + void removeTailNode()
        + void moveNodeToHead(int key)
        + void moveNodeToTail(int key)
        + void clear()
        + void printList()
        + void reversePrintList()
    }

    class DllNode {
        + int key
        + string fullName
        + string address
        + string city
        + string state
        + string zip
        + DllNode* prev
        + DllNode* next

        + DllNode(int value)
        + DllNode(int value, string fullName, string address, string city, string state, string zip)
        + void printNode()
    }

    class SelfBalancingTree {
        - TreeNode* root

        + SelfBalancingTree()
        + ~SelfBalancingTree()
        + void addToTree(int key, DllNode* dllNode)
        + bool removeNode(int key)
        + int getHeightOfTree() const
        + int getNumberOfTreeNodes() const
        + bool contains(int key) const
        + TreeNode* getRoot() const
        + bool isEmpty() const
        + void clear()
        + void printNodeFromTree(TreeNode* node) const
        + void printInOrder() const
        + void printReverseOrder() const
        + void printPreOrder() const
        + void printPostOrder() const
        + void printDepthFirst() const
        + void printBreadthFirst() const
        + void printRange(int low, int high)
    }

    class TreeNode {
        + int key
        + int numberOfNodes
        + int height
        + TreeNode* left
        + TreeNode* right
        + DllNode* fifoNode

        + TreeNode(int k = 0, int numNodes = 1, int h = 0, TreeNode* l = nullptr, TreeNode* r = nullptr, DllNode* f = nullptr)
        + TreeNode(int k, DllNode* fifoNode)
    }

    class Milestone6 {
        + int main()
        + void processTestCase(CacheManager* cacheManager, string testCaseName, json testCaseArray)
        + void logToFileAndConsole(string message)
    }

    Milestone6 --> CacheManager : creates/uses
    CacheManager *-- HashTable
    CacheManager *-- DoublyLinkedList
    CacheManager *-- SelfBalancingTree

    HashTable o-- HashNode : "buckets"
    DoublyLinkedList o-- DllNode : "nodes"
    SelfBalancingTree o-- TreeNode : "nodes"

    HashNode --> DllNode : "points to"
    TreeNode --> DllNode : "points to"
```

```mermaid
sequenceDiagram
    actor User as User
    participant Main as main()
    participant PT as processTestCase()
    participant CM as CacheManager
    participant HT as HashTable
    participant DLL as DoublyLinkedList
    participant SBT as SelfBalancingTree

    User ->> Main: run milestone6
    Main ->> Main: read milestone6_config.json\n(get input/output, sizes)
    Main ->> CM: new CacheManager(FIFO_SIZE, HASH_SIZE)
    Main ->> Main: read milestone6.json\n(parse test cases)
    Main ->> PT: processTestCase(CM, testCaseName, testCaseArray)

    loop for each command in testCaseArray
        PT ->> PT: detect "add"\nextract key + fields
        PT ->> PT: new DllNode(key, fullName,\naddress, city, state, zip)
        PT ->> CM: add(key, newDllNode)

        activate CM
            CM ->> HT: contains(key)
            HT -->> CM: bool (found / not found)

            alt key doesn't exist
                CM ->> HT: add(key, new HashNode(key, newDllNode))
                CM ->> DLL: insertAtTail(key, newDllNode)
                CM ->> SBT: addToTree(key, newDllNode)

                CM ->> HT: getNumberOfItems()
                HT -->> CM: count

                alt count > maxCacheSize
                    CM ->> DLL: read head->key as removeKey
                    CM ->> CM: remove(removeKey)

                    CM ->> HT: remove(removeKey)
                    CM ->> DLL: remove(removeKey)
                    CM ->> SBT: removeNode(removeKey)
                end
            else key already exists
                CM ->> CM: log \"Key already exists\"
            end
        deactivate CM

        PT ->> PT: log \"Successfully added: key\"
    end
    PT -->> Main: done with test case
    Main ->> CM: clear()  // between test cases
    Main -->> User: End of unit tests
```
