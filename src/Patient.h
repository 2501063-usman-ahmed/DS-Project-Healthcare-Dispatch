#ifndef PATIENT_H
#define PATIENT_H

#include <string>
using namespace std;

// Where the patient is in the dispatch process
const int STATUS_WAITING = 0;        // assessed, waiting for a free ambulance (in the AVL tree)
const int STATUS_AMBULANCE_SENT = 1; // an ambulance is driving to the patient
const int STATUS_TO_HOSPITAL = 2;    // picked up, ambulance driving to the hospital
const int STATUS_AT_HOSPITAL = 3;    // delivered to the hospital

// One patient record. Stored in the hash table (full record)
// and referenced by ID from the AVL tree (patients waiting for an ambulance).
// IDs are given out in order (1, 2, 3 ...), so a smaller ID means the patient called earlier.
struct Patient
{
    int id;
    string name;
    int age;
    string address;     // house / street written by the caller
    int locationId;     // the map location (sector) of the address
    string symptoms;    // result of the symptom checker
    int severity;       // 1 (minor) to 10 (critical)
    int status;         // one of the STATUS_ values above
    int ambulanceId;    // ambulance sent to this patient (0 = none yet)
    int hospitalId;     // map location of the hospital (only used after dispatch)
};

#endif
