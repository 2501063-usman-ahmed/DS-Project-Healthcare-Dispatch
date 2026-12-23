#ifndef PATIENT_HASH_TABLE_H
#define PATIENT_HASH_TABLE_H

#include "Patient.h"

// DATA STRUCTURE 3: HASH TABLE (separate chaining)
// Stores full patient records. Key = patient ID.
// Each bucket is a small linked list, so two IDs with the same hash can both be stored.

const int TABLE_SIZE = 101;   // a prime number spreads the IDs out better

struct HashNode
{
    Patient data;
    HashNode* next;
};

class PatientHashTable
{
public:
    // Creates an empty table. O(TABLE_SIZE)
    PatientHashTable();

    // Frees every node. O(n + TABLE_SIZE)
    ~PatientHashTable();

    // Adds a patient. Returns false if the ID already exists. O(1) average
    bool insert(Patient newPatient);

    // Returns a pointer to the patient (so it can be updated), or nullptr if not found. O(1) average
    Patient* search(int patientId);

    // Removes a patient. Returns false if not found. O(1) average
    bool remove(int patientId);

    // Number of patients stored. O(1)
    int getCount();

    // Copies all patients into the output array (used for saving). Returns how many. O(n + TABLE_SIZE)
    int getAllPatients(Patient output[], int maxCount);

    // Removes all patients. O(n + TABLE_SIZE)
    void clear();

private:
    HashNode* buckets[TABLE_SIZE];
    int count;

    int hashFunction(int patientId);   // patient ID -> bucket number (ID mod TABLE_SIZE), O(1)
};

#endif
