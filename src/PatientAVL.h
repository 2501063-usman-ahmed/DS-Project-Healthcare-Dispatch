#ifndef PATIENT_AVL_H
#define PATIENT_AVL_H

// DATA STRUCTURE 2: AVL TREE
// Keeps patients ordered by how critical they are.
// "More critical" = higher severity; if severity is equal, the one who arrived first (smaller ID).
// More critical patients go to the RIGHT, so the most critical patient is the right-most node.

struct AVLNode
{
    int severity;
    int patientId;      // full record is in the hash table
    int height;
    AVLNode* left;
    AVLNode* right;
};

class PatientAVL
{
public:
    // Creates an empty tree. O(1)
    PatientAVL();

    // Frees every node. O(n)
    ~PatientAVL();

    // Adds a patient and rebalances the tree. O(log n)
    void insert(int severity, int patientId);

    // Removes the patient with this severity and ID. Returns false if not found. O(log n)
    bool remove(int severity, int patientId);

    // Gives the ID of the most critical patient (right-most node). Returns false if empty. O(log n)
    bool getMostCritical(int& patientId);

    // Fills idArray with patient IDs from most to least critical (reverse in-order).
    // Returns how many IDs were written. O(n)
    int getPatientsInPriorityOrder(int idArray[], int maxCount);

    // Number of patients in the tree. O(1)
    int getSize();

    // True if the tree has no patients. O(1)
    bool isEmpty();

    // Height of the tree (stays about log2(n) because it is balanced). O(1)
    int getTreeHeight();

    // Deletes all nodes. O(n)
    void clear();

    // Checks every node is balanced (used by the tests). O(n)
    bool isBalanced();

private:
    AVLNode* root;
    int size;

    bool isMoreCritical(int severityA, int idA, int severityB, int idB);   // compare two patients, O(1)
    int nodeHeight(AVLNode* node);                  // height, 0 for an empty tree, O(1)
    void updateHeight(AVLNode* node);               // recalculates height from children, O(1)
    int balanceFactor(AVLNode* node);               // left height - right height, O(1)
    AVLNode* rotateLeft(AVLNode* node);             // O(1)
    AVLNode* rotateRight(AVLNode* node);            // O(1)
    AVLNode* rebalance(AVLNode* node);              // fixes LL, LR, RR, RL cases, O(1)
    AVLNode* insertNode(AVLNode* node, int severity, int patientId);                    // recursive, O(log n)
    AVLNode* removeNode(AVLNode* node, int severity, int patientId, bool& wasRemoved);  // recursive, O(log n)
    void reverseInOrder(AVLNode* node, int idArray[], int maxCount, int& count);         // recursive, O(n)
    void deleteAll(AVLNode* node);                  // recursive, O(n)
    bool isBalanced(AVLNode* node);                 // recursive, O(n)
};

#endif
