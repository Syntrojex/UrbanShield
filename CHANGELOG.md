# Changelog

All notable changes to **TGS CityGrid** are documented in this file.

## [2.0.0] - Phase 2

### Added
- Added an undirected road network using an adjacency-list graph.
- Added vertex index mapping for city junctions.
- Added `ROAD_ADD` to create roads between junctions.
- Added `ROAD_REMOVE` to remove existing roads.
- Added `ROAD_LIST` to display connected junctions.
- Added `GRAPH_STATS` to display graph information.
- Added Breadth-First Search (BFS).
- Added Depth-First Search (DFS).
- Added shortest-hop route finding with `ROUTE`.
- Added `WITHIN` to find junctions within a given number of hops.
- Added connected components detection.
- Added graph cycle detection.
- Added `NEAREST` to find the nearest reachable facility.
- Added `DISPATCH_NEXT` to dispatch the highest-priority pending incident to the nearest suitable emergency facility.
- Added a manually implemented circular-array queue for BFS.
- Added 13 test cases covering graph operations and dispatch scenarios.

### Improved
- Kept the Phase 1 junction and incident management features.
- Maintained AVL Tree-based junction indexing.
- Maintained BST-based incident storage.
- Maintained HashMap lookup using Separate Chaining.
- Maintained Max Heap-based emergency priority management.
- Kept graph neighbours sorted by junction ID.
- Added deterministic traversal and route selection.
- Improved memory management for dynamically allocated structures.


## [1.0.0] - Phase 1

### Added
- Initial CityGrid Operations Center.
- Junction directory using an AVL Tree.
- Incident registry using a Binary Search Tree.
- Incident lookup using a HashMap with Separate Chaining.
- Emergency priority management using a Max Heap.
- Initial command-based city operations.
- Text-file input for junctions, incidents, and commands.

---

**Project:** TGS CityGrid  
**Language:** C++  
**Course:** Data Structures
