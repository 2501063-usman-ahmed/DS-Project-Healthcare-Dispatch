# How the System Works: Step-by-Step Flow

Intelligent Healthcare Decision Support and Emergency Dispatch (Islamabad)

## The two dispatch rules
| Severity | What happens |
|---|---|
| **7 to 10** (greater than 6), **URGENT** | The **nearest free ambulance is sent immediately** after the patient is saved. If all ambulances are busy, the patient goes to the top of the waiting list and gets the **next** free ambulance. |
| **1 to 6**, not urgent | The patient joins the **waiting list** (AVL tree, ordered by severity). When **more than 3** patients are waiting, they are compared and the free ambulances go to the **most severe first**. |

There are 3 ambulances. The *Dispatch Now* button lets the operator send waiting patients earlier.

---

## Step 1: A call comes in (Call Center screen, QUEUE)
1. The call-taker types the patient's **name**, **age** and **house/street address**.
2. The call-taker chooses the **area**. All Islamabad sectors are available: D-12, E-7 to E-12, F-5 to F-12,
   G-5 to G-16, H-8 to H-13 and I-8 to I-16, plus Blue Area, Zero Point and Faizabad.
   Use the **< >** buttons or **click the area on the map**.
3. The program checks the input:
   - name and address are not empty, age is 0 to 130, and an area is chosen;
   - **BFS** checks that the area has a road to at least one hospital.
4. *Add Call to Line* puts the call at the **back of the queue**. No ambulance yet, because the severity is not known.

## Step 2: Assessment (QUEUE, then BINARY TREE)
1. *Answer Next Call* **dequeues** the caller at the **front** of the line (the one who waited longest, FIFO).
2. The operator asks yes/no questions. Each answer moves left or right in the **binary decision tree**, and a
   leaf gives the **severity (1 to 10)** and advice. Age is already known from Step 1, so the tree does not ask it.
   The old question "Is the patient a small child or an elderly person?" was replaced by
   "Is the patient confused, very sleepy or having fits (seizures)?" (YES = severity 7, NO = severity 4).
3. The save button shows what will happen:
   - severity 7 to 10: **Save Patient & Send Ambulance Now** (red)
   - severity 1 to 6: **Save Patient & Add to Waiting List** (amber)
4. After saving, if more callers are in line, the next one is answered automatically.

## Step 3: The patient is saved (HASH TABLE + AVL TREE)
- **Hash table:** the full record (ID, name, age, address, area, symptoms, severity, status) is stored, with the
  patient ID as the key.
- **AVL tree:** the patient's ID is added to the waiting list, ordered by **severity** (highest first). When two
  patients have the same severity, the one who called first (smaller ID) comes first.
- Status = **WAITING**.

## Step 4: Automatic dispatch (`autoDispatch()`: AVL TREE + GRAPH)
Runs after every save and every time an ambulance becomes free.
```
Rule 1 (urgent):
    while (an ambulance is free AND the most critical waiting patient has severity >= 7)
        send an ambulance to that patient

Rule 2 (not urgent):
    if (more than 3 patients are waiting)
        while (an ambulance is free AND someone is waiting)
            send an ambulance to the most critical waiting patient

"send an ambulance to a patient" =
    run ONE Dijkstra from the patient's area on the Islamabad road graph
    ambulance = the free ambulance with the shortest distance
    hospital  = the hospital with the shortest distance
    route     = ambulance -> patient -> hospital
    remove the patient from the AVL tree, status = AMBULANCE SENT
```

**Example:**
| Order | Patient | Severity | Result |
|---|---|---|---|
| 1 | Hamza | 2 | waiting list (1 waiting, not more than 3) |
| 2 | Ayesha | 10 | **ambulance 1 sent immediately** |
| 3 | Bilal | 9 | **ambulance 3 sent immediately** |
| 4 | Zainab | 8 | **ambulance 2 sent immediately** |
| 5 | Low A | 2 | waiting list (2 waiting) |
| 6 | Low B | 4 | waiting list (3 waiting, all ambulances busy) |
| 7 | Low C | 5 | waiting list (4 waiting, more than 3). The next free ambulance goes to **Low C (5)**, the most severe, not to Hamza who called first |

After that, 3 patients are waiting again (Low B 4, Hamza 2, Low A 2). They are sent when a 4th patient joins the list
or when the operator presses *Dispatch Now*.

## Step 5: The ambulances drive (Live Dispatch screen)
1. Each ambulance moves along its route: **orange** going to the patient, **red** going to the hospital.
2. At the patient's area, status = **TO HOSPITAL**.
3. At the hospital, status = **AT HOSPITAL**. The ambulance is **free** and waits at that hospital.
4. `autoDispatch()` runs again (Step 4).

## Step 6: Records (Patient Records screen, HASH TABLE)
- **Search by ID** in O(1) average, or click a row in the table.
- **Update severity:** if the patient is still waiting, they are removed from the AVL tree and inserted again, so
  the order changes at once.
- **Delete:** allowed only when no ambulance is on the way to the patient.

## Where the patient ID (hash table key) is used
- The AVL tree and the ambulances store **only the patient ID**.
- `patientTable.search(id)` turns the ID back into the full record. Dispatch uses it to get the area, ambulance
  trips use it to update the status, and the GUI uses it to show names in lists, the map and the Records screen.

## Files (saved automatically after every click and every pick-up/arrival)
| File | What it keeps |
|---|---|
| `pending_calls.txt` | callers in line (the call being assessed is saved first) |
| `patients.txt` | every patient record with status, ambulance and hospital |
| `ambulances.txt` | where each ambulance is and how far it has driven on its trip |
| `dispatch_log.txt` | history: CALL, PATIENT, DISPATCH, PICKUP, ARRIVED |
| `decision_tree.txt`, `map_nodes.txt`, `map_roads.txt` | the questions and the Islamabad map (read only) |

## Summary diagram
```
 Call (name, age, address, area)
        |
        v
 [QUEUE] callers in line --- Answer Next Call ---> [BINARY TREE] questions -> severity 1-10
                                                              |
                                                              v
                                    [HASH TABLE] record  +  [AVL TREE] waiting list
                                                              |
                         severity 7-10 ------------------------+------------------- severity 1-6
                              |                                                         |
                   free ambulance? send NOW                          wait until MORE THAN 3 are waiting,
                   (else first for the next one)                      then most severe first
                              |                                                         |
                              +------------> [GRAPH] Dijkstra: nearest ambulance <------+
                                                   + nearest hospital + route
                                                              |
                                ambulance drives -> picks up -> hospital -> ambulance free -> rules run again
```
