#include "PatientAVL.h"

PatientAVL::PatientAVL()
{
    root = nullptr;
    size = 0;
}

PatientAVL::~PatientAVL()
{
    clear();
}

// true if patient A should be treated before patient B
bool PatientAVL::isMoreCritical(int severityA, int idA, int severityB, int idB)
{
    if (severityA != severityB)
        return severityA > severityB;
    return idA < idB;   // same severity: whoever arrived first
}

int PatientAVL::nodeHeight(AVLNode* node)
{
    if (node == nullptr)
        return 0;
    return node->height;
}

void PatientAVL::updateHeight(AVLNode* node)
{
    int leftHeight = nodeHeight(node->left);
    int rightHeight = nodeHeight(node->right);
    if (leftHeight > rightHeight)
        node->height = 1 + leftHeight;
    else
        node->height = 1 + rightHeight;
}

int PatientAVL::balanceFactor(AVLNode* node)
{
    return nodeHeight(node->left) - nodeHeight(node->right);
}

// Left rotation: the right child moves up and 'node' becomes its left child.
// Used when the right side is too tall.
AVLNode* PatientAVL::rotateLeft(AVLNode* node)
{
    AVLNode* newTop = node->right;
    node->right = newTop->left;
    newTop->left = node;
    updateHeight(node);
    updateHeight(newTop);
    return newTop;
}

// Right rotation: the left child moves up and 'node' becomes its right child.
// Used when the left side is too tall.
AVLNode* PatientAVL::rotateRight(AVLNode* node)
{
    AVLNode* newTop = node->left;
    node->left = newTop->right;
    newTop->right = node;
    updateHeight(node);
    updateHeight(newTop);
    return newTop;
}

// Fixes the four AVL cases (LL, LR, RR, RL) after an insert or delete
AVLNode* PatientAVL::rebalance(AVLNode* node)
{
    updateHeight(node);
    int balance = balanceFactor(node);

    if (balance > 1)    // left side too tall
    {
        if (balanceFactor(node->left) < 0)          // Left-Right case
            node->left = rotateLeft(node->left);
        return rotateRight(node);                   // Left-Left case
    }
    if (balance < -1)   // right side too tall
    {
        if (balanceFactor(node->right) > 0)         // Right-Left case
            node->right = rotateRight(node->right);
        return rotateLeft(node);                    // Right-Right case
    }
    return node;
}

void PatientAVL::insert(int severity, int patientId)
{
    root = insertNode(root, severity, patientId);
}

AVLNode* PatientAVL::insertNode(AVLNode* node, int severity, int patientId)
{
    if (node == nullptr)
    {
        AVLNode* newNode = new AVLNode;
        newNode->severity = severity;
        newNode->patientId = patientId;
        newNode->height = 1;
        newNode->left = nullptr;
        newNode->right = nullptr;
        size++;
        return newNode;
    }

    if (isMoreCritical(severity, patientId, node->severity, node->patientId))
        node->right = insertNode(node->right, severity, patientId);
    else
        node->left = insertNode(node->left, severity, patientId);

    return rebalance(node);
}

bool PatientAVL::remove(int severity, int patientId)
{
    bool wasRemoved = false;
    root = removeNode(root, severity, patientId, wasRemoved);
    if (wasRemoved)
        size--;
    return wasRemoved;
}

AVLNode* PatientAVL::removeNode(AVLNode* node, int severity, int patientId, bool& wasRemoved)
{
    if (node == nullptr)
        return nullptr;

    if (node->severity == severity && node->patientId == patientId)
    {
        wasRemoved = true;

        // zero or one child: replace the node by its child
        if (node->left == nullptr || node->right == nullptr)
        {
            AVLNode* child = node->left;
            if (child == nullptr)
                child = node->right;
            delete node;
            return child;
        }

        // two children: copy the smallest node of the right subtree here, then delete that one
        AVLNode* successor = node->right;
        while (successor->left != nullptr)
            successor = successor->left;

        node->severity = successor->severity;
        node->patientId = successor->patientId;
        node->right = removeNode(node->right, successor->severity, successor->patientId, wasRemoved);
    }
    else if (isMoreCritical(severity, patientId, node->severity, node->patientId))
    {
        node->right = removeNode(node->right, severity, patientId, wasRemoved);
    }
    else
    {
        node->left = removeNode(node->left, severity, patientId, wasRemoved);
    }

    return rebalance(node);
}

bool PatientAVL::getMostCritical(int& patientId)
{
    if (root == nullptr)
        return false;

    AVLNode* current = root;
    while (current->right != nullptr)
        current = current->right;

    patientId = current->patientId;
    return true;
}

int PatientAVL::getPatientsInPriorityOrder(int idArray[], int maxCount)
{
    int count = 0;
    reverseInOrder(root, idArray, maxCount, count);
    return count;
}

// right subtree first (most critical), then node, then left subtree
void PatientAVL::reverseInOrder(AVLNode* node, int idArray[], int maxCount, int& count)
{
    if (node == nullptr || count >= maxCount)
        return;
    reverseInOrder(node->right, idArray, maxCount, count);
    if (count < maxCount)
    {
        idArray[count] = node->patientId;
        count++;
    }
    reverseInOrder(node->left, idArray, maxCount, count);
}

int PatientAVL::getSize()
{
    return size;
}

bool PatientAVL::isEmpty()
{
    return size == 0;
}

int PatientAVL::getTreeHeight()
{
    return nodeHeight(root);
}

void PatientAVL::clear()
{
    deleteAll(root);
    root = nullptr;
    size = 0;
}

void PatientAVL::deleteAll(AVLNode* node)
{
    if (node == nullptr)
        return;
    deleteAll(node->left);
    deleteAll(node->right);
    delete node;
}

bool PatientAVL::isBalanced()
{
    return isBalanced(root);
}

bool PatientAVL::isBalanced(AVLNode* node)
{
    if (node == nullptr)
        return true;
    int balance = balanceFactor(node);
    if (balance > 1 || balance < -1)
        return false;
    return isBalanced(node->left) && isBalanced(node->right);
}
