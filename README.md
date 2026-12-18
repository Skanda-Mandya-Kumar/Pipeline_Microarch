# Pipeline Microarch
## Motivation
After exploring cache hierarchies, branch prediction and register renaming separately, I wanted to understand how these mechanisms interact inside a processor. I started with a five-stage load-store pipeline and use it as a baseline for studying speculative out-of-order execution.
## Problem statement
Dependencies, control flow and memory latency limit instruction throughput. This C++ simulator explores how forwarding, prediction, renaming and dynamic scheduling address those limits while preserving architectural state.
