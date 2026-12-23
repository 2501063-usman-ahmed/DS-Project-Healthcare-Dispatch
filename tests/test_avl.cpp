// Tests the AVL tree on its own (no GUI).
#include <iostream>
#include "../src/PatientAVL.h"
using namespace std;

int passed = 0, failed = 0;

void check(bool condition, string testName)
{
    if (condition) { cout << "  PASS  " << testName << endl; passed++; }
    else           { cout << "  FAIL  " << testName << endl; failed++; }
}

int main()
{
    cout << "=== AVL Tree tests ===" << endl;
    PatientAVL tree;
    int id;

    check(tree.isEmpty(), "new tree is empty");
    check(!tree.getMostCritical(id), "getMostCritical on empty tree returns false");
    check(!tree.remove(5, 100), "remove on empty tree returns false");

    tree.insert(5, 100);
    check(tree.getSize() == 1, "one element: size 1");
    check(tree.getMostCritical(id) && id == 100, "one element: it is the most critical");

    tree.insert(9, 200);
    tree.insert(3, 300);
    tree.insert(9, 400);   // same severity as 200, but bigger ID = arrived later
    check(tree.getMostCritical(id) && id == 200, "highest severity, earliest arrival (smaller ID) first");

    int order[10];
    int count = tree.getPatientsInPriorityOrder(order, 10);
    check(count == 4 && order[0] == 200 && order[1] == 400 && order[2] == 100 && order[3] == 300,
          "priority order is 200, 400, 100, 300");

    check(tree.remove(9, 200), "remove existing patient");
    check(tree.getMostCritical(id) && id == 400, "next most critical is 400");
    check(!tree.remove(9, 200), "removing the same patient again fails");

    // insert in sorted order: a normal BST would become a long line, AVL stays balanced
    PatientAVL bigTree;
    for (int i = 1; i <= 1000; i++)
        bigTree.insert(i % 10 + 1, i);
    check(bigTree.getSize() == 1000, "1000 inserts");
    check(bigTree.isBalanced(), "tree is balanced after 1000 inserts");
    check(bigTree.getTreeHeight() <= 15, "height is small (log n), not 1000");

    for (int i = 1; i <= 500; i++)
        bigTree.remove(i % 10 + 1, i);
    check(bigTree.getSize() == 500, "500 removes");
    check(bigTree.isBalanced(), "still balanced after removes");

    bigTree.clear();
    check(bigTree.isEmpty(), "clear empties the tree");

    cout << "Passed: " << passed << "  Failed: " << failed << endl << endl;
    return failed;
}
