#ifndef CALL_QUEUE_H
#define CALL_QUEUE_H

#include <string>
using namespace std;

// DATA STRUCTURE 4: QUEUE (linked list, FIFO) - the LINEAR structure
// Holds incoming phone calls that are waiting to be answered by the operator.
// The first caller in the line is answered first (First In, First Out).

struct EmergencyCall
{
    int callId;
    string callerName;  // the patient's name
    int age;
    string address;     // house / street
    int locationId;     // map location (sector) chosen by the operator
};

struct QueueNode
{
    EmergencyCall call;
    QueueNode* next;
};

class CallQueue
{
public:
    // Creates an empty queue. O(1)
    CallQueue();

    // Frees every node. O(n)
    ~CallQueue();

    // Adds a call at the back of the line. O(1)
    void enqueue(EmergencyCall newCall);

    // Removes the call at the front into 'removedCall'. Returns false if empty. O(1)
    bool dequeue(EmergencyCall& removedCall);

    // Looks at the front call without removing it. Returns false if empty. O(1)
    bool peek(EmergencyCall& frontCall);

    // True if no calls are waiting. O(1)
    bool isEmpty();

    // Number of waiting calls. O(1)
    int getSize();

    // Copies the calls, front to back, into an array (for display and saving). O(n)
    int copyToArray(EmergencyCall output[], int maxCount);

    // Removes all calls. O(n)
    void clear();

private:
    QueueNode* front;
    QueueNode* rear;
    int size;
};

#endif
