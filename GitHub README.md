# 🏥 Hospital Emergency Room Triage System Using Max Heap Priority Queue

A Data Structures and Algorithms (DSA) mini-project implemented in **C** that simulates a dynamic Hospital Emergency Room (ER) triage system. By utilizing a **Max-Heap Priority Queue**, the system ensures that patients with the most critical medical conditions receive immediate attention while dynamically adapting to deteriorating vitals and preventing patient starvation.

---

## 📋 Project Overview

In a real-world Emergency Room, patients arrive unpredictably with conditions ranging from minor lacerations to life-threatening cardiac arrest. Unlike standard FIFO (First-In, First-Out) queues, an ER must continuously prioritize patients based on clinical urgency. 

This system assigns each incoming patient an integer **severity score from `1` (least urgent) to `10` (most critical)** and manages treatment order efficiently in logarithmic time.

### ✨ Key Features
* **Severity-Based Prioritization:** Uses a Max-Heap data structure so the highest-severity patient is always at the root ($O(1)$ peek, $O(\log n)$ extraction).
* **Dynamic Priority Updates:** Supports real-time severity escalation (`increaseKey`) if a waiting patient's vitals suddenly deteriorate.
* **Anti-Starvation Aging Logic:** Prevents low-severity patients from waiting indefinitely by gradually incrementing their priority score based on waiting time.
* **High-Scale Simulation & Benchmarking:** Validated with a **10,000-patient stress test simulation** to analyze execution speed, heap stability, and comparative data structure efficiency.

---

## 🛠️ Tech Stack & Concepts
* **Language:** C
* **Core Data Structure:** Binary Max-Heap (Array-based Priority Queue)
* **Key Algorithms:** `heapifyUp` (Sift-Up), `heapifyDown` (Sift-Down), `insertPatient`, `extractMax`, `updatePriority`, and Aging Mechanism.

---

## 📊 Time Complexity Analysis

| Operation | Description | Time Complexity |
| :--- | :--- | :---: |
| **Peek Next Patient** | View the most critical patient at the root | $O(1)$ |
| **Admit Patient** | Insert a new patient and restore heap property | $O(\log n)$ |
| **Treat Patient** | Extract the highest-severity patient from the ER | $O(\log n)$ |
| **Update Vitals** | Escalate a patient's severity score dynamically | $O(\log n)$ |
| **Aging Check** | Increment severity for long-waiting patients | $O(n)$ |

---

## 📂 Project Report Structure

This repository accompanies an 8-page technical project report covering:
1. **Chapter 1:** Introduction, Background, Problem Statement & Objectives
2. **Chapter 2:** Project Planning & Comparative Data Structure Analysis (Array vs. Linked List vs. Binary Heap)
3. **Chapter 3:** Requirement Analysis & Feasibility Study
4. **Chapter 4:** System Design, Max-Heap Trace, Priority Update & Aging Logic
5. **Chapter 5:** Implementation Details & Core C Algorithms
6. **Chapter 6:** Testing, Validation & 10,000-Patient Simulation Results
7. **Chapter 7:** Conclusion, Limitations & Future Scope

---

## 🚀 Getting Started

### Prerequisites
Make sure you have a C compiler (such as `gcc`) installed on your system.

### Compilation & Execution
1. **Clone the repository:**
   ```bash
   git clone https://github.com/your-username/er-triage-max-heap.git
   cd er-triage-max-heap
   ```

2. **Compile the C source code:**
   ```bash
   gcc main.c -o triage_system
   ```

3. **Run the executable:**
   ```bash
   ./triage_system
   ```
   *(On Windows, run `triage_system.exe`)*

---

## 👨‍💻 Author

* **Name:** Abhay Mula  
* **Roll No:** 27600125098  
* **Department:** Department of Computer Science & Engineering (CSE), BBIT  

---

## 🔮 Future Scope
* Integrating a tie-breaking mechanism using arrival timestamps (FIFO ordering for patients with identical severity scores).
* Developing a graphical user interface (GUI) or web dashboard for hospital staff visualization.
* Multi-doctor resource allocation simulation using multiple concurrent triage queues.