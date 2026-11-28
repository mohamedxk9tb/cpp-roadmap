# C++ Roadmap - Visual Assets

All assets were created from scratch for this repo (Python + Pillow for the
banner and GIFs, hand-written SVG for the diagrams). Dark-friendly palette:
navy `#0B1F3A`, C++ blue `#00599C`, accent `#659AD2`.

## Banner

| File | Size | Dimensions | Used in |
|---|---|---|---|
| `banner.png` | 31 KB | 1200×400 | `README.md` (top banner) |

## Basics - `assets/basics/`

| File | Size | Used in |
|---|---|---|
| `variables-memory.svg` | 4.0 KB | 01-basics - variables & memory layout (int/float/char/bool sizes) |
| `references-vs-pointers.svg` | 3.8 KB | 01-basics - pointers vs references side-by-side |
| `file-io.svg` | 3.3 KB | 01-basics - file I/O flow (program → fstream → file) |
| `pointer.gif` (5 frames, 520×320, loops) | 30 KB | 01-basics - pointer moving through memory (`p = &a`, `p++`, `*p = 99`) |
| `loop.gif` (5 frames, 520×320, loops) | 27 KB | 01-basics - `for` loop counter `i = 0..4` with array highlight |

## OOP - `assets/oop/`

| File | Size | Used in |
|---|---|---|
| `classes.svg` | 3.5 KB | 02-oop - class blueprint → objects |
| `inheritance.svg` | 3.3 KB | 02-oop - Animal → Dog / Cat / Bird hierarchy |
| `smart-pointers.svg` | 3.5 KB | 02-oop - unique_ptr / shared_ptr / weak_ptr ownership |
| `raii.svg` | 3.1 KB | 02-oop - RAII timeline (constructor acquires, destructor releases) |
| `polymorphism.gif` (4 frames, 520×320, loops) | 33 KB | 02-oop - same virtual `speak()` call on Dog / Cat / Bird |

## Data Structures - `assets/ds/`

| File | Size | Used in |
|---|---|---|
| `array.svg` | 3.4 KB | 03-data-structures - contiguous memory, `a[i] = base + i × size` |
| `stl-map.svg` | 3.4 KB | 03-data-structures - problem → right container (`std::map` vs `std::unordered_map`) |
| `tree.svg` | 3.3 KB | 03-data-structures - BST with in-order traversal (sorted output) |
| `hash-table.svg` | 3.9 KB | 03-data-structures - keys → hash → buckets, one chained collision |
| `linked-list.gif` (5 frames, 520×320, loops) | 26 KB | 03-data-structures - inserting a node at the head, arrows rewiring |
| `stack.gif` (5 frames, 520×320, loops) | 20 KB | 03-data-structures - push A/B/C then pop, top pointer moving |
| `queue.gif` (5 frames, 520×320, loops) | 20 KB | 03-data-structures - enqueue/dequeue, front pointer moving |

## Notes

- Every GIF loops forever and carries a caption inside each frame, so it
  reads on its own without the surrounding text.
- SVGs are plain hand-written XML with a `viewBox` - they scale cleanly and
  render on dark backgrounds.
- To regenerate: the generator scripts live outside the repo (they were
  one-off build scripts, not part of the deliverable).
