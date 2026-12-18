# Architecture
```mermaid
flowchart LR
 IF --> ID --> EX --> MEM --> WB
 MEM -. bypass .-> EX
 EX -. redirect .-> IF
```
The in-order model has four interstage slots and an instruction fetch countdown. WB precedes MEM and EX each tick; completed MEM values bypass to EX. Load-use dependencies hold decode for a cycle; memory wait blocks upstream stages. Branches redirect at EX. The model uses static sequential fetch.
```mermaid
flowchart TD
 F[Fetch and prediction] --> R[Rename]
 R --> Q[ROB-backed scheduling window]
 Q --> E[Ready operand issue]
 E --> W[Physical register writeback]
 W --> Q
 Q --> C[In-order commit]
 E --> S[Squash younger entries]
 S --> R
```
OoO combines reservation-station metadata with ROB entries. Physical readiness implements Tomasulo-style wakeup. Issue scans oldest to youngest, up to configured width. Retirement frees previous physical mappings. Branch recovery reverses younger allocations; predictor history is committed only. Loads wait for unresolved older stores and forward from the youngest matching completed store. Stores modify architectural memory only at retirement.
