/**
* @author - Ananyashree Kothari
* @file self_balancing_tree.cpp 
*
* 03/17/2025 - Created by A. Kothari; implemented AVL logic and traversal methods
*              compatible with Milestone 6 requirements.
*/

#include <iostream>
#include <string>
#include <queue>
#include <algorithm>

#include "self_balancing_tree.h"

// external logger declared in main program
extern void logToFileAndConsole(std::string msg);

SelfBalancingTree::SelfBalancingTree() : root(nullptr) {}

SelfBalancingTree::~SelfBalancingTree() {
    clear();
}

/**
 * addToTree
 */
void SelfBalancingTree::addToTree(int key, DllNode* dllNode) {
    bool inserted = false;
    root = insert(root, key, dllNode, inserted);
}

/**
 * removeNode
 */
bool SelfBalancingTree::removeNode(int key) {
    bool removed = false;
    root = removeInternal(root, key, removed);
    return removed;
}

/**
 * getHeightOfTree
 */
int SelfBalancingTree::getHeightOfTree() const {
    return getHeight(root);
}

/**
 * getNumberOfTreeNodes
 */
int SelfBalancingTree::getNumberOfTreeNodes() const {
    return getNumberOfTreeNodes(root);
}

/**
 * contains
 */
bool SelfBalancingTree::contains(int key) const {
    TreeNode* cur = root;
    while (cur != nullptr) {
        if (key == cur->key) return true;
        if (key < cur->key) cur = cur->left;
        else cur = cur->right;
    }
    return false;
}

/**
 * getRoot
 */
TreeNode* SelfBalancingTree::getRoot() const {
    return root;
}

/**
 * isEmpty
 */
bool SelfBalancingTree::isEmpty() const {
    return (root == nullptr);
}

/**
 * clear
 */
void SelfBalancingTree::clear() {
    deleteTree(root);
    root = nullptr;
}

/**
 * printNodeFromTree
 */
void SelfBalancingTree::printNodeFromTree(TreeNode* node) const {
    if (node == nullptr) return;
    std::string msg = "Node key: " + std::to_string(node->key);
    logToFileAndConsole(msg);
}

/**
 * printInOrder
 */
void SelfBalancingTree::printInOrder() const {
    logToFileAndConsole("\nPerforming in-order traversal");
    printInOrderHelper(root);
    logToFileAndConsole("End of binary search tree");
}

/**
 * printReverseOrder
 */
void SelfBalancingTree::printReverseOrder() const {
    logToFileAndConsole("\nPerforming reverse-order traversal");
    printReverseOrderHelper(root);
    logToFileAndConsole("End of binary search tree");
}

/**
 * printPreOrder
 */
void SelfBalancingTree::printPreOrder() const {
    logToFileAndConsole("Performing Pre-order traversal");
    printPreOrderHelper(root);
}

/**
 * printPostOrder
 */
void SelfBalancingTree::printPostOrder() const {
    logToFileAndConsole("Performing Post-order traversal");
    printPostOrderHelper(root);
}

/**
 * printDepthFirst
 *
 * Spec says "depth-first-order traversal"; we'll do pre-order.
 */
void SelfBalancingTree::printDepthFirst() const {
    logToFileAndConsole("Performing Depth First via PreOrder traversal");
    printPreOrder();
}

/**
 * printBreadthFirst
 */
void SelfBalancingTree::printBreadthFirst() const {
    logToFileAndConsole("Performing Breadth First traversal");

    if (root == nullptr) return;

    std::queue<TreeNode*> q;
    q.push(root);

    while (!q.empty()) {
        TreeNode* cur = q.front();
        q.pop();

        std::string msg = "Node key: " + std::to_string(cur->key);
        logToFileAndConsole(msg);

        if (cur->left) q.push(cur->left);
        if (cur->right) q.push(cur->right);
    }
}

/**
 * printRange
 */
void SelfBalancingTree::printRange(int low, int high) {
    printRangeHelper(root, low, high);
}

// ===========================
//  Private helpers (AVL)
// ===========================

/**
 * insert
 */
TreeNode* SelfBalancingTree::insert(TreeNode* node, int key, DllNode* dllNode, bool& inserted) {
    if (node == nullptr) {
        inserted = true;
        // TreeNode ctor links in fifoNode
        TreeNode* newNode = new TreeNode(key, dllNode);
        // height & numberOfNodes will be updated by updateNodeMetadata up the recursion
        newNode->height = 1;      // leaf height
        return newNode;
    }

    if (key < node->key) {
        node->left = insert(node->left, key, dllNode, inserted);
    }
    else if (key > node->key) {
        node->right = insert(node->right, key, dllNode, inserted);
    }
    else {
        // duplicate key – do not insert a duplicate node
        inserted = false;
        return node;
    }

    // Update height metadata
    updateNodeMetadata(node);

    // Rebalance
    int balance = getBalance(node);

    // Left Left
    if (balance > 1 && key < node->left->key) {
        return rotateRight(node);
    }
    // Right Right
    if (balance < -1 && key > node->right->key) {
        return rotateLeft(node);
    }
    // Left Right
    if (balance > 1 && key > node->left->key) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    // Right Left
    if (balance < -1 && key < node->right->key) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

/**
 * removeInternal
 */
TreeNode* SelfBalancingTree::removeInternal(TreeNode* node, int key, bool& removed) {
    if (node == nullptr) {
        return node;
    }

    if (key < node->key) {
        node->left = removeInternal(node->left, key, removed);
    }
    else if (key > node->key) {
        node->right = removeInternal(node->right, key, removed);
    }
    else {
        // Found node to delete
        removed = true;

        // Node with one or zero children
        if (node->left == nullptr || node->right == nullptr) {
            TreeNode* temp = node->left ? node->left : node->right;

            if (temp == nullptr) {
                // No children
                temp = node;
                node = nullptr;
            }
            else {
                // One child
                *node = *temp; // copy contents
            }
            delete temp;
        }
        else {
            // Node with two children: get inorder successor (min in right subtree)
            TreeNode* temp = minValueNode(node->right);

            // Copy successor's key + fifoNode
            node->key = temp->key;
            node->fifoNode = temp->fifoNode;

            // Delete successor
            node->right = removeInternal(node->right, temp->key, removed);
        }
    }

    // If the tree had only one node
    if (node == nullptr) {
        return node;
    }

    // Update height
    updateNodeMetadata(node);

    // Rebalance
    int balance = getBalance(node);

    // Left Left
    if (balance > 1 && getBalance(node->left) >= 0) {
        return rotateRight(node);
    }

    // Left Right
    if (balance > 1 && getBalance(node->left) < 0) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    // Right Right
    if (balance < -1 && getBalance(node->right) <= 0) {
        return rotateLeft(node);
    }

    // Right Left
    if (balance < -1 && getBalance(node->right) > 0) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

/**
 * minValueNode
 */
TreeNode* SelfBalancingTree::minValueNode(TreeNode* node) {
    TreeNode* cur = node;
    while (cur && cur->left != nullptr) {
        cur = cur->left;
    }
    return cur;
}

/**
 * deleteTree
 */
void SelfBalancingTree::deleteTree(TreeNode* node) {
    if (node == nullptr) return;
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}

/**
 * getHeight(TreeNode*)
 */
int SelfBalancingTree::getHeight(TreeNode* node) const {
    if (node == nullptr) return 0;
    return node->height;
}

/**
 * getNumberOfTreeNodes(TreeNode*)
 */
int SelfBalancingTree::getNumberOfTreeNodes(TreeNode* node) const {
    if (node == nullptr) return 0;
    return 1 + getNumberOfTreeNodes(node->left) + getNumberOfTreeNodes(node->right);
}

/**
 * getBalance
 */
int SelfBalancingTree::getBalance(TreeNode* node) const {
    if (node == nullptr) return 0;
    return getHeight(node->left) - getHeight(node->right);
}

/**
 * rotateRight
 */
TreeNode* SelfBalancingTree::rotateRight(TreeNode* y) {
    TreeNode* x = y->left;
    TreeNode* T2 = x->right;

    // Perform rotation
    x->right = y;
    y->left = T2;

    // Update heights
    updateNodeMetadata(y);
    updateNodeMetadata(x);

    return x;
}

/**
 * rotateLeft
 */
TreeNode* SelfBalancingTree::rotateLeft(TreeNode* x) {
    TreeNode* y = x->right;
    TreeNode* T2 = y->left;

    // Perform rotation
    y->left = x;
    x->right = T2;

    // Update heights
    updateNodeMetadata(x);
    updateNodeMetadata(y);

    return y;
}

/**
 * updateNodeMetadata
 */
void SelfBalancingTree::updateNodeMetadata(TreeNode* node) {
    if (node == nullptr) return;
    int leftHeight = getHeight(node->left);
    int rightHeight = getHeight(node->right);
    node->height = 1 + std::max(leftHeight, rightHeight);
    // numberOfNodes field is not strictly required for core logic; can be updated
    // via getNumberOfTreeNodes when needed.
}

// ===========================
//  Traversal helpers
// ===========================

void SelfBalancingTree::printInOrderHelper(TreeNode* node) const {
    if (node == nullptr) return;
    printInOrderHelper(node->left);
    std::string msg = "Node key: " + std::to_string(node->key);
    logToFileAndConsole(msg);
    printInOrderHelper(node->right);
}

void SelfBalancingTree::printReverseOrderHelper(TreeNode* node) const {
    if (node == nullptr) return;
    printReverseOrderHelper(node->right);
    std::string msg = "Node key: " + std::to_string(node->key);
    logToFileAndConsole(msg);
    printReverseOrderHelper(node->left);
}

void SelfBalancingTree::printPreOrderHelper(TreeNode* node) const {
    if (node == nullptr) return;
    std::string msg = "Node key: " + std::to_string(node->key);
    logToFileAndConsole(msg);
    printPreOrderHelper(node->left);
    printPreOrderHelper(node->right);
}

void SelfBalancingTree::printPostOrderHelper(TreeNode* node) const {
    if (node == nullptr) return;
    printPostOrderHelper(node->left);
    printPostOrderHelper(node->right);
    std::string msg = "Node key: " + std::to_string(node->key);
    logToFileAndConsole(msg);
}

void SelfBalancingTree::printRangeHelper(TreeNode* node, int low, int high) {
    if (node == nullptr) return;

    if (node->key > low) {
        printRangeHelper(node->left, low, high);
    }

    if (node->key >= low && node->key <= high) {
        std::string msg = "Node key: " + std::to_string(node->key);
        logToFileAndConsole(msg);
    }

    if (node->key < high) {
        printRangeHelper(node->right, low, high);
    }
}
