#  TransGuard: Graph-Based Financial Fraud Detection System

**TransGuard** is a C++ project that models financial transactions as a **graph** to detect **potential fraudulent activities** in banking networks.

It applies **graph algorithms** such as **Kosaraju’s SCC**, **DFS Cycle Detection**, and **BFS Shortest Path** to uncover:
- Suspicious money loops between accounts
- Densely connected clusters of accounts (possible collusion)
- Shortest transaction chains between flagged accounts

---

##  Key Features

-  Detects **cyclic money transfers** (A → B → C → A)
-  Finds **dense clusters** of accounts using SCCs
-  Traces **shortest transaction path** using BFS
-  Identifies **hub accounts** with high degree (frequent senders/receivers)
-  Implements all algorithms **from scratch in C++**

---

##  Data Structures Used

| Concept | Data Structure Used | Purpose |
|----------|---------------------|----------|
| Graph Representation | `unordered_map<string, vector<string>>` | Store transaction network |
| DFS / SCC | `stack`, `unordered_set` | Track visited nodes and ordering |
| BFS | `queue` | Explore shortest transaction chain |
| Degree Analysis | `unordered_map<string, int>` | Find top hub accounts |
| Sorting Hubs | `vector` + Lambda Comparator | Rank accounts by degree |

---

## Algorithms Used

1. **Kosaraju’s Algorithm (SCC Detection)**  
   - Finds strongly connected account groups (mutual transactions).  
   - Steps:
     1. Perform DFS to get finishing order  
     2. Reverse the graph  
     3. Perform DFS again in reverse order to extract SCCs  

2. **Cycle Detection (DFS)**  
   - Detects cyclic money flow among accounts (e.g., A → B → C → A).  

3. **BFS Shortest Path**  
   - Finds the shortest money trail between two accounts.  
   - Example: If A → B → D → F, shortest path from A to F = `[A, B, D, F]`.

4. **Degree Analysis**  
   - Calculates number of transactions per account to identify major hubs.



