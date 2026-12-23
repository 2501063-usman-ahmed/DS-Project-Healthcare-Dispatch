#include "DecisionTree.h"
#include "InputHelper.h"

DecisionTree::DecisionTree()
{
    root = nullptr;
    currentNode = nullptr;
    fileIsValid = true;
}

DecisionTree::~DecisionTree()
{
    clear();
}

bool DecisionTree::loadFromFile(string fileName)
{
    clear();
    ifstream file(fileName);
    if (!file.is_open())
        return false;

    fileIsValid = true;
    root = buildFromFile(file);
    file.close();

    if (root == nullptr || !fileIsValid)
    {
        clear();
        return false;
    }
    currentNode = root;
    return true;
}

// Recursive: reads one node, then its YES subtree, then its NO subtree (pre-order).
TreeNode* DecisionTree::buildFromFile(ifstream& file)
{
    string line;
    if (!getline(file, line))
    {
        fileIsValid = false;   // file ended too early (a question is missing a child)
        return nullptr;
    }

    string parts[3];
    int partCount = splitLine(line, parts, 3);

    TreeNode* newNode = new TreeNode;
    newNode->yesChild = nullptr;
    newNode->noChild = nullptr;
    newNode->severity = 0;

    if (parts[0] == "Q" && partCount >= 2)
    {
        newNode->text = parts[1];
        newNode->isResult = false;
        newNode->yesChild = buildFromFile(file);
        newNode->noChild = buildFromFile(file);
    }
    else if (parts[0] == "R" && partCount >= 3)
    {
        newNode->isResult = true;
        newNode->text = parts[2];
        if (!textToNumber(parts[1], newNode->severity))
            fileIsValid = false;
    }
    else
    {
        newNode->isResult = true;
        newNode->text = "Bad line in file";
        fileIsValid = false;
    }
    return newNode;
}

void DecisionTree::restart()
{
    currentNode = root;
}

bool DecisionTree::answer(bool saidYes)
{
    if (currentNode == nullptr || currentNode->isResult)
        return false;

    if (saidYes)
        currentNode = currentNode->yesChild;
    else
        currentNode = currentNode->noChild;
    return true;
}

bool DecisionTree::isFinished()
{
    return currentNode != nullptr && currentNode->isResult;
}

string DecisionTree::getCurrentText()
{
    if (currentNode == nullptr)
        return "Decision tree not loaded.";
    return currentNode->text;
}

int DecisionTree::getCurrentSeverity()
{
    if (currentNode == nullptr || !currentNode->isResult)
        return 0;
    return currentNode->severity;
}

bool DecisionTree::isLoaded()
{
    return root != nullptr;
}

int DecisionTree::countNodes()
{
    return countNodes(root);
}

int DecisionTree::countNodes(TreeNode* node)
{
    if (node == nullptr)
        return 0;
    return 1 + countNodes(node->yesChild) + countNodes(node->noChild);
}

int DecisionTree::getHeight()
{
    return getHeight(root);
}

int DecisionTree::getHeight(TreeNode* node)
{
    if (node == nullptr)
        return 0;
    int yesHeight = getHeight(node->yesChild);
    int noHeight = getHeight(node->noChild);
    if (yesHeight > noHeight)
        return 1 + yesHeight;
    return 1 + noHeight;
}

void DecisionTree::clear()
{
    deleteTree(root);
    root = nullptr;
    currentNode = nullptr;
}

void DecisionTree::deleteTree(TreeNode* node)
{
    if (node == nullptr)
        return;
    deleteTree(node->yesChild);
    deleteTree(node->noChild);
    delete node;
}
