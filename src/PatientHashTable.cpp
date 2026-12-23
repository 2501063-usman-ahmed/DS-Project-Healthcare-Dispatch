#include "PatientHashTable.h"

PatientHashTable::PatientHashTable()
{
    for (int i = 0; i < TABLE_SIZE; i++)
        buckets[i] = nullptr;
    count = 0;
}

PatientHashTable::~PatientHashTable()
{
    clear();
}

int PatientHashTable::hashFunction(int patientId)
{
    if (patientId < 0)
        patientId = -patientId;
    return patientId % TABLE_SIZE;
}

bool PatientHashTable::insert(Patient newPatient)
{
    if (search(newPatient.id) != nullptr)
        return false;   // ID already used

    int index = hashFunction(newPatient.id);
    HashNode* newNode = new HashNode;
    newNode->data = newPatient;
    newNode->next = buckets[index];   // add at the front of the chain
    buckets[index] = newNode;
    count++;
    return true;
}

Patient* PatientHashTable::search(int patientId)
{
    int index = hashFunction(patientId);
    HashNode* current = buckets[index];
    while (current != nullptr)
    {
        if (current->data.id == patientId)
            return &current->data;
        current = current->next;
    }
    return nullptr;
}

bool PatientHashTable::remove(int patientId)
{
    int index = hashFunction(patientId);
    HashNode* current = buckets[index];
    HashNode* previous = nullptr;

    while (current != nullptr)
    {
        if (current->data.id == patientId)
        {
            if (previous == nullptr)
                buckets[index] = current->next;
            else
                previous->next = current->next;
            delete current;
            count--;
            return true;
        }
        previous = current;
        current = current->next;
    }
    return false;
}

int PatientHashTable::getCount()
{
    return count;
}

int PatientHashTable::getAllPatients(Patient output[], int maxCount)
{
    int written = 0;
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        HashNode* current = buckets[i];
        while (current != nullptr && written < maxCount)
        {
            output[written] = current->data;
            written++;
            current = current->next;
        }
    }
    return written;
}

void PatientHashTable::clear()
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        HashNode* current = buckets[i];
        while (current != nullptr)
        {
            HashNode* nextNode = current->next;
            delete current;
            current = nextNode;
        }
        buckets[i] = nullptr;
    }
    count = 0;
}
