/**
* @author - Ananyashree Kothari
* @file self_balancing_tree.h 
*
* 03/17/2025 - Created by A. Kothari; implemented AVL self-balancing tree for Milestone 6.
*
* This tree stores integer keys and a pointer to the corresponding FIFO (DllNode)
* so it can be used by the CacheManager.
*/

#ifndef SELF_BALANCING_TREE_H
#define SELF_BALANCING_TREE_H

#include "tree_node.h"

/**
 * @class SelfBalancingTree
 * @brief An AVL-based self-balancing binary search tree.
 *
 * Supports insertion, removal, traversals, height, contains, and range queries.
 */
class SelfBalancingTree {
public:
    /// Default constructor: creates an empty tree
    SelfBalancingTree();

    /// Destructor: deletes all nodes
    ~SelfBalancingTree();

    /**
     * @brief Add a key to the tree, and point to FIFO node.
     * @param key Key to insert
     * @param dllNode Pointer to the associated FIFO list node
     */
    void addToTree(int key, DllNode* dllNode);

    /**
     * @brief Remove a specific node from the self-balancing tree.
     * @param key Key to remove
     * @return true if removed; false if not found
     */
    bool removeNode(int key);

    /**
     * @brief Get the height of the tree (1 for a single-node tree, 0 for empty).
     * @return Height of the tree
     */
    int getHeightOfTree() const;

    /**
     * @brief Get the total number of nodes in the tree.
     * @return Number of nodes
     */
    int getNumberOfTreeNodes() const;

    /**
     * @brief Check if a key is in the self-balancing tree.
     * @param key Key to search
     * @return true if found, false otherwise
     */
    bool contains(int key) const;

    /**
     * @brief Getter for the root node of the self-balancing tree.
     * @return Pointer to root node
     */
    TreeNode* getRoot() const;

    /**
     * @brief Check if tree is empty.
     * @return true if empty, false otherwise
     */
    bool isEmpty() const;

    /**
     * @brief Removes the entire tree.
     */
    void clear();

    /**
     * @brief Prints the data of a specific node (currently prints just the key).
     * @param node Node to print
     */
    void printNodeFromTree(TreeNode* node) const;

    /**
     * @brief Print the tree in an in-order traversal.
     */
    void printInOrder() const;

    /**
     * @brief Print the tree in reverse-order traversal.
     */
    void printReverseOrder() const;

    /**
     * @brief Print the tree in pre-order traversal.
     */
    void printPreOrder() const;

    /**
     * @brief Print the tree in post-order traversal.
     */
    void printPostOrder() const;

    /**
     * @brief Print the tree in a depth-first-order traversal (via pre-order).
     */
    void printDepthFirst() const;

    /**
     * @brief Print the tree in breadth-first (level-order) traversal.
     */
    void printBreadthFirst() const;

    /**
     * @brief Traverse and print out the cache information given a low and high value.
     * @param low  Lower bound (inclusive)
     * @param high Upper bound (inclusive)
     */
    void printRange(int low, int high);

private:
    TreeNode* root;   ///< Pointer to the root node

    // === Core AVL helpers ===
    TreeNode* insert(TreeNode* node, int key, DllNode* dllNode, bool& inserted);
    TreeNode* removeInternal(TreeNode* node, int key, bool& removed);
    TreeNode* minValueNode(TreeNode* node);

    void deleteTree(TreeNode* node);

    /// Helper function to calculate height of a node (0 for nullptr)
    int getHeight(TreeNode* node) const;

    /// Helper: compute number of nodes in subtree (used by getNumberOfTreeNodes)
    int getNumberOfTreeNodes(TreeNode* node) const;

    /// Helper: balance factor = height(left) - height(right)
    int getBalance(TreeNode* node) const;

    /// Right rotation
    TreeNode* rotateRight(TreeNode* y);

    /// Left rotation
    TreeNode* rotateLeft(TreeNode* x);

    /// Recompute height metadata for a node
    void updateNodeMetadata(TreeNode* node);

    // === Traversal helpers ===
    void printInOrderHelper(TreeNode* node) const;
    void printReverseOrderHelper(TreeNode* node) const;
    void printPreOrderHelper(TreeNode* node) const;
    void printPostOrderHelper(TreeNode* node) const;
    void printRangeHelper(TreeNode* node, int low, int high);
};

#endif // SELF_BALANCING_TREE_H
