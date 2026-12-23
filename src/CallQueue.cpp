#include "CallQueue.h"

CallQueue::CallQueue()
{
    front = nullptr;
    rear = nullptr;
    size = 0;
}

CallQueue::~CallQueue()
{
    clear();
}

void CallQueue::enqueue(EmergencyCall newCall)
{
    QueueNode* newNode = new QueueNode;
    newNode->call = newCall;
    newNode->next = nullptr;

    if (rear == nullptr)        // queue was empty
    {
        front = newNode;
        rear = newNode;
    }
    else
    {
        rear->next = newNode;
        rear = newNode;
    }
    size++;
}

bool CallQueue::dequeue(EmergencyCall& removedCall)
{
    if (front == nullptr)
        return false;

    QueueNode* oldFront = front;
    removedCall = oldFront->call;
    front = front->next;
    if (front == nullptr)       // queue is now empty
        rear = nullptr;

    delete oldFront;
    size--;
    return true;
}

bool CallQueue::peek(EmergencyCall& frontCall)
{
    if (front == nullptr)
        return false;
    frontCall = front->call;
    return true;
}

bool CallQueue::isEmpty()
{
    return front == nullptr;
}

int CallQueue::getSize()
{
    return size;
}

int CallQueue::copyToArray(EmergencyCall output[], int maxCount)
{
    int written = 0;
    QueueNode* current = front;
    while (current != nullptr && written < maxCount)
    {
        output[written] = current->call;
        written++;
        current = current->next;
    }
    return written;
}

void CallQueue::clear()
{
    EmergencyCall unused;
    while (dequeue(unused))
    {
        // keep removing until empty
    }
}
