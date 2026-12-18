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
Default OoO width 4, ROB 128, physical registers 128. Default L1 cache 64 sets, 4 ways, 64-byte lines; unified L2 512 sets, 8 ways. Modeled access costs 1, 11 or 101 cycles. In-order instruction fetch and data accesses use separate caches; OoO instruction fetch timing is not yet modeled, so raw IPC comparisons are not fair architectural speedup measurements.
## Example
The demo sums integers 5 through 1, stores 15 at address 64, reloads it and computes 30. The simulator compares final registers and memory against the reference before printing modeled counters.
## Documentation
- [Architecture](docs/architecture.md)
- [Limitations](docs/limitations.md)
## Status
Initial integrated implementation. Tests and CI configuration are included, but successful execution has not been independently confirmed. Further ISA coverage, timing fidelity, separate reservation stations, integrated MSHRs, speculative memory replay and frontend recovery remain planned.

## Extended implementation
Both engines share L1/L2 tag timing. OoO models functional unit contention and a tagged indirect branch target buffer. Integer immediate ALU operations are decoded. Standalone local/tournament predictor, RAS, MSHR and stride prefetch modules are provided but not integrated.
```sh
./build/trace_sim > pipeline.csv
./build/trace_sim ooo > rob.csv
```
Additional documentation: [Tomasulo scheduling](docs/tomasulo.md), [memory hierarchy](docs/memory.md), [validation](docs/validation.md). Component and seeded random differential tests are registered with CTest. No passing test result is claimed until execution is verified.
