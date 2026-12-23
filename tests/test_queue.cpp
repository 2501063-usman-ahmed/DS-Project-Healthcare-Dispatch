// Tests the Call Queue on its own (no GUI).
#include <iostream>
#include "../src/CallQueue.h"
using namespace std;

int passed = 0, failed = 0;

void check(bool condition, string testName)
{
    if (condition) { cout << "  PASS  " << testName << endl; passed++; }
    else           { cout << "  FAIL  " << testName << endl; failed++; }
}

EmergencyCall makeCall(int id)
{
    EmergencyCall call;
    call.callId = id;
    call.callerName = "Caller " + to_string(id);
    call.age = 30;
    call.locationId = 0;
    call.address = "House " + to_string(id);
    return call;
}

int main()
{
    cout << "=== Queue tests ===" << endl;
    CallQueue queue;
    EmergencyCall call;

    check(queue.isEmpty(), "new queue is empty");
    check(!queue.dequeue(call), "dequeue from empty queue returns false");
    check(!queue.peek(call), "peek on empty queue returns false");

    queue.enqueue(makeCall(1));
    check(queue.getSize() == 1, "one element: size 1");
    check(queue.peek(call) && call.callId == 1, "peek shows the only element");
    check(queue.dequeue(call) && call.callId == 1 && queue.isEmpty(), "dequeue the only element");

    queue.enqueue(makeCall(1));
    queue.enqueue(makeCall(2));
    queue.enqueue(makeCall(3));
    queue.dequeue(call);
    check(call.callId == 1, "FIFO: first in, first out");
    queue.enqueue(makeCall(4));

    EmergencyCall all[10];
    int count = queue.copyToArray(all, 10);
    check(count == 3 && all[0].callId == 2 && all[1].callId == 3 && all[2].callId == 4,
          "order after mixed operations is 2, 3, 4");

    queue.clear();
    check(queue.isEmpty() && queue.getSize() == 0, "clear empties the queue");
    queue.enqueue(makeCall(9));
    check(queue.peek(call) && call.callId == 9, "queue works again after clear");

    cout << "Passed: " << passed << "  Failed: " << failed << endl << endl;
    return failed;
}
