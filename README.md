# Patient BMI Management System (AVL Tree Implementation)

A medical record lookup and indexation environment written in C that models an optimized patient health database. The core engine organizes patient data inside a self-balancing binary search tree (AVL Tree) using their **Body Mass Index (BMI)** as the primary key. To gracefully manage multiple patients sharing the exact same BMI metrics, each AVL node embeds a secondary dynamic linear pipeline (Singly Linked List) to bypass key collisions.

## Project Overview

Searching through linear patient logs scales poorly as databases grow. This system solves that scalability roadblock by indexing data along a height-balanced matrix. It guarantees logarithmic time complexity for insertions and lookups while offering custom metrics tracking like demographic filters.

The system features:
* **Hybrid Structural Indexing:** Combining a multi-node AVL Tree framework with standard dynamic nodes (`Patient *next`).
* **Deterministic Balance Maintenance:** Automatically checking subtree depth gaps and shifting node hierarchies using targeted structural rotations.
* **Smart String Tokenization:** Parsing continuous file streams (`sscanf`) across raw delimiter characters (`;`).
* **Deep Architectural Scraping:** Scanning through decoupled nested datasets to extract accurate metadata values (e.g., age sorting).

---

## Architecture & Data Structures

The database logic is structured to isolate raw customer profile blocks from the operational nodes maintaining tree balance:

### 1. Patient Profile (`Patient`)
Stores individual bio-metrics and demographic identity structures:
* `name` / `surname`: Identity character buffers.
* `dob`: Chronological birth marker string (`DD.MM.YYYY`).
* `height` / `weight` / `bmi`: Floating-point physiological attributes.
* `next`: Collision linkage pointer linking to the next record with matching BMI values.

### 2. Balanced Node Descriptor (`PatientNode`)
Manages the structural distribution of sorted partitions:
* `bmi`: The central tree key used for routing and balance lookups.
* `patients`: Head pointer targeting the primary node inside the shared-key collection.
* `left` / `right`: Navigational pathways tracking smaller and larger balance partitions.
* `height`: Structural factor monitored closely to detect tree warping.

---

## Algorithmic Strategy

### Collision Handling via In-Node Chaining
Standard binary search trees either discard duplicate keys or place them in arbitrary subtrees, breaking core assumptions. This framework intercepts equal keys during evaluation:
* If a new patient's BMI equals a node's key, the tree stops traversing vertically.
* The element enters a sequential queue block tied directly to that key node, resolving the collision seamlessly.

### Numerical Chronological Evaluation
Looking up age limits using basic string operations like `strcmp` fails if strings begin with variable calendar markers like days (`DD.MM.YYYY`). To accurately locate the youngest patient, the script uses a dedicated token evaluation engine (`isYounger`):
1. Breaks raw character strings down into unique atomic structures (`Year`, `Month`, `Day`).
2. Evaluates the chronological markers hierarchically starting from the birth year down to the day.

---

## Compiling & Running

Ensure you have a configured C compiler (like `gcc`) available on your system environment paths.

### Compilation
Compile the header definition loops along with the core tracking logic by running:
```bash
gcc -o patient_system patient_system.c
