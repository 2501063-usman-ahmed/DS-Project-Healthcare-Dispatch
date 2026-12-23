// Tests the Binary Decision Tree on its own (no GUI).
#include <iostream>
#include "../src/DecisionTree.h"
using namespace std;

int passed = 0, failed = 0;

void check(bool condition, string testName)
{
    if (condition) { cout << "  PASS  " << testName << endl; passed++; }
    else           { cout << "  FAIL  " << testName << endl; failed++; }
}

int main()
{
    cout << "=== Decision Tree (Binary Tree) tests ===" << endl;

    DecisionTree tree;
    check(!tree.isLoaded(), "empty tree is not loaded");
    check(tree.countNodes() == 0, "empty tree has 0 nodes");
    check(!tree.answer(true), "answer on empty tree returns false");
    check(!tree.loadFromFile("file_that_does_not_exist.txt"), "missing file returns false");

    // test_tree.txt holds a small tree: Fever? -> (Fever result, Pain? -> (Pain result, Healthy))
    // Works when run from the project folder or from inside the tests folder.
    bool loaded = tree.loadFromFile("tests/test_tree.txt") || tree.loadFromFile("test_tree.txt");
    check(loaded, "loads valid file");
    check(tree.countNodes() == 5, "has 5 nodes");
    check(tree.getHeight() == 3, "height is 3");
    check(tree.getCurrentText() == "Fever?", "first question is the root");
    check(!tree.isFinished(), "not finished at start");

    tree.answer(true);
    check(tree.isFinished(), "YES leads to a result");
    check(tree.getCurrentSeverity() == 6, "YES result has severity 6");
    check(!tree.answer(true), "cannot answer after a result");

    tree.restart();
    tree.answer(false);
    check(tree.getCurrentText() == "Pain?", "NO leads to second question");
    tree.answer(false);
    check(tree.getCurrentSeverity() == 1, "NO, NO gives severity 1");

    // a broken file (a question without its children) must be rejected
    bool badLoaded = tree.loadFromFile("tests/test_tree_bad.txt") || tree.loadFromFile("test_tree_bad.txt");
    check(!badLoaded, "incomplete file is rejected");
    check(tree.countNodes() == 0, "tree is empty after bad file");

    cout << "Passed: " << passed << "  Failed: " << failed << endl << endl;
    return failed;
}
