// Tests the Hash Table on its own (no GUI).
#include <iostream>
#include "../src/PatientHashTable.h"
using namespace std;

int passed = 0, failed = 0;

void check(bool condition, string testName)
{
    if (condition) { cout << "  PASS  " << testName << endl; passed++; }
    else           { cout << "  FAIL  " << testName << endl; failed++; }
}

Patient makePatient(int id, string name)
{
    Patient p;
    p.id = id;
    p.name = name;
    p.age = 20;
    p.symptoms = "test";
    p.severity = 5;
    return p;
}

int main()
{
    cout << "=== Hash Table tests ===" << endl;
    PatientHashTable table;

    check(table.getCount() == 0, "new table is empty");
    check(table.search(1) == nullptr, "search in empty table returns nullptr");
    check(!table.remove(1), "remove from empty table returns false");

    check(table.insert(makePatient(1, "Ali")), "insert patient 1");
    check(!table.insert(makePatient(1, "Copy")), "duplicate ID is rejected");
    check(table.getCount() == 1, "count is 1");

    // 1, 102 and 203 all go to bucket 1 (TABLE_SIZE = 101) -> tests chaining
    table.insert(makePatient(102, "Sara"));
    table.insert(makePatient(203, "Usman"));
    check(table.search(102) != nullptr && table.search(102)->name == "Sara", "find patient in same bucket (collision)");
    check(table.search(203) != nullptr && table.search(203)->name == "Usman", "find third patient in same bucket");

    Patient* found = table.search(1);
    found->severity = 9;
    check(table.search(1)->severity == 9, "update through returned pointer");

    check(table.remove(102), "remove middle of a chain");
    check(table.search(102) == nullptr, "removed patient is gone");
    check(table.search(1) != nullptr && table.search(203) != nullptr, "others in chain still there");

    for (int i = 1000; i < 1500; i++)
        table.insert(makePatient(i, "Bulk"));
    check(table.getCount() == 502, "502 patients after bulk insert");

    Patient all[600];
    check(table.getAllPatients(all, 600) == 502, "getAllPatients returns all of them");

    table.clear();
    check(table.getCount() == 0 && table.search(1) == nullptr, "clear empties the table");

    cout << "Passed: " << passed << "  Failed: " << failed << endl << endl;
    return failed;
}
