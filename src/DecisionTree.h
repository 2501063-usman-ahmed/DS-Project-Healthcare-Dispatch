#ifndef DECISION_TREE_H
#define DECISION_TREE_H

#include <string>
#include <fstream>
using namespace std;

// DATA STRUCTURE 1: BINARY TREE (linked)
// Internal nodes hold yes/no symptom questions.
// Leaf nodes hold a result (advice text + severity score).
// Left child = answer YES, right child = answer NO.

struct TreeNode
{
    string text;        // the question, or the result text
    bool isResult;      // true for a leaf (result), false for a question
    int severity;       // only used when isResult is true
    TreeNode* yesChild;
    TreeNode* noChild;
};

class DecisionTree
{
public:
    // Creates an empty tree. O(1)
    DecisionTree();

    // Frees every node. O(n)
    ~DecisionTree();

    // Builds the tree from a file written in pre-order
    // (lines "Q|question" or "R|severity|result"). Returns false on error. O(n)
    bool loadFromFile(string fileName);

    // Goes back to the first question. O(1)
    void restart();

    // Moves to the yes or no child of the current question. Returns false if already at a result. O(1)
    bool answer(bool saidYes);

    // True when the current node is a result (leaf). O(1)
    bool isFinished();

    // Text of the current question or result. O(1)
    string getCurrentText();

    // Severity of the current result (0 if still asking questions). O(1)
    int getCurrentSeverity();

    // True if a tree has been loaded. O(1)
    bool isLoaded();

    // Number of nodes in the tree (recursive). O(n)
    int countNodes();

    // Height of the tree = longest number of steps to a result (recursive). O(n)
    int getHeight();

    // Deletes all nodes (recursive). O(n)
    void clear();

private:
    TreeNode* root;
    TreeNode* currentNode;
    bool fileIsValid;

    TreeNode* buildFromFile(ifstream& file);   // reads one node and its children (recursive), O(n)
    void deleteTree(TreeNode* node);           // recursive, O(n)
    int countNodes(TreeNode* node);            // recursive, O(n)
    int getHeight(TreeNode* node);             // recursive, O(n)
};

#endif
