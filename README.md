# Pipeline Microarch
## Motivation
After exploring cache hierarchies, branch prediction and register renaming separately, I wanted to understand how these mechanisms interact inside a processor. I started with a five-stage load-store pipeline and use it as a baseline for studying speculative out-of-order execution.
## Problem statement
Dependencies, control flow and memory latency limit instruction throughput. This C++ simulator explores how forwarding, prediction, renaming and dynamic scheduling address those limits while preserving architectural state.

## Architecture
```mermaid
flowchart TD
 P[Shared RV32 subset program] --> A[Sequential reference]
 P --> B[Five-stage in-order]
 P --> C[Superscalar OoO]
 B --> D[Cache timing]
 C --> D
 A --> E[Architectural comparison]
 B --> E
 C --> E
```
## Build and run
```sh
git clone https://github.com/Skanda-Mandya-Kumar/Pipeline_Microarch.git
cd Pipeline_Microarch
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/simulator
```
## Implemented design
| Component | Implementation |
|---|---|
| ISA | RV32 integer subset plus MUL |
| In-order | IF/ID/EX/MEM/WB, bypass, load-use stall, branch redirect |
| OoO | Configurable width, RAT/RRAT, PRF, free list, ROB-backed ready scheduling |
| Prediction | Bimodal or gshare, committed history |
| Memory | Sparse aligned words, tag-only LRU timing, conservative store forwarding |
| Retirement | In-order register and store commitment, reverse rename rollback |
| Verification | Sequential reference and directed differential tests |
Default OoO width 4, ROB 128, physical registers 128. Default cache 64 sets, 4 ways, 64-byte lines, hit 1 cycle and miss 40 cycles. In-order instruction fetch and data accesses use separate caches; OoO instruction fetch timing is not yet modeled, so raw IPC comparisons are not fair architectural speedup measurements.
## Example
The demo sums integers 5 through 1, stores 15 at address 64, reloads it and computes 30. The simulator compares final registers and memory against the reference before printing modeled counters.
## Documentation
- [Architecture](docs/architecture.md)
- [Limitations](docs/limitations.md)
## Status
Initial integrated implementation. Tests and CI configuration are included, but successful execution has not been independently confirmed. Further ISA coverage, timing fidelity, separate reservation stations, functional unit contention, L2, MSHRs, speculative memory replay and frontend recovery remain planned.
