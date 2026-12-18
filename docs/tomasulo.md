# Tomasulo-style scheduling
Dispatch reads source physical tags before allocating a destination. A ROB entry holds tags, readiness indirectly through the physical register file, execution status and completion cycle. Oldest ready instructions compete for functional units. Completion writes a physical value and marks it ready; retirement updates RRAT and frees the previous committed mapping.
Example: ADD x1,x2,x3 and SUB x1,x4,x5 allocate distinct physical destinations. A subsequent consumer of x1 reads the SUB tag. WAR and WAW dependencies disappear, RAW remains.
This is a ROB-backed scheduling window rather than separate reservation station banks. Result broadcasts are modeled as readiness updates, without a finite common data bus.
