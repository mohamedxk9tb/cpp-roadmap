# 09 - Complexity in Practice

## The hook

Big-O looks neat on a slide. O(1), O(log n), O(n), O(n log n), O(n squared). Then you write a real program, and the O(n) version beats the O(log n) version on your actual data, and you feel lied to. You were not lied to. Big-O hides the constants, the hardware, and the size of your input. This note is about closing the gap between the theory and the stopwatch.

I once "optimised" a program by swapping a vector for a fancy tree, because the tree had better Big-O for my operation. It got slower. The vector was small, it fit in cache, and the tree chased pointers all over memory. The theory was right. My choice was still wrong, because my input was tiny.

## How it actually works

Big-O describes how the work grows as n grows. It does not tell you how fast a single operation is. O(1) could be one nanosecond or one second. O(n) on 10 elements is nothing. O(n squared) on 10 elements is also nothing. The differences only bite when n gets big, and "big" depends on the operation.

The honest way to choose is to measure. Write a small benchmark, run it on realistic data, and time it. C++ gives you `<chrono>` for this, and it is easy to use. Run each test a few times, because the first run warms up the cache and the operating system might be doing something else. Take the middle result, not the best one. The best one is usually a fluke.

Here is a simple rule that works most of the time. If n is under a hundred, almost anything is fast enough, so pick the code you can read and debug. If n is in the thousands, avoid O(n squared) in hot loops. If n is in the millions, O(n log n) or better is not optional, and memory layout starts to matter as much as the algorithm. A vector that marches through memory in order will beat a linked list that jumps around, even when the theory says they tie, because the CPU cache rewards predictable access.

## Code walkthrough

```cpp
#include <chrono>
#include <iostream>
#include <vector>

int main() {
    const int n = 1000000;
    std::vector<int> data(n, 1);

    // Time a simple sum over a vector.
    auto start = std::chrono::high_resolution_clock::now();
    long long total = 0;
    for (int value : data) {
        total += value;
    }
    auto end = std::chrono::high_resolution_clock::now();

    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "Sum = " << total << '\n';
    std::cout << "Summing " << n << " ints took " << ms.count() << " ms\n";

    // Time random access, for contrast.
    start = std::chrono::high_resolution_clock::now();
    long long probe = 0;
    for (int i = 0; i < 100000; ++i) {
        probe += data[i * 10 % n];
    }
    end = std::chrono::high_resolution_clock::now();
    ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "Probe sum = " << probe << '\n';
    std::cout << "100k random-ish reads took " << ms.count() << " ms\n";
    return 0;
}
```

Line by line: we build a vector of a million ones. We grab the clock before the loop and after it, then subtract to get the duration, which we print in milliseconds. The first loop is a straight sequential sum, the kind of access a CPU cache loves. The second loop jumps around with a stride, which is still O(1) per read, but the memory pattern is worse. Run this on your machine. The numbers will not match mine, and that is the point. Your hardware, your compiler flags, your numbers.

Expected output (your timings will differ):

```text
Sum = 1000000
Summing 1000000 ints took 1 ms
Probe sum = 100000
100k random-ish reads took 0 ms
```

Do not be surprised if both say 0 or 1 ms. A million integers is small for a modern CPU. Bump n to 100 million if you want numbers you can actually argue about. And compile with `-O2` when you benchmark, because unoptimised code measures the compiler, not your structure. That mistake cost me a whole afternoon once. I compared two structures in debug mode and concluded the wrong one was faster.

```mermaid
flowchart LR
    A["n = 100"] --> B["almost anything is fine"]
    B --> C["n = 10,000"]
    C --> D["avoid O(n^2) in hot loops"]
    D --> E["n = 1,000,000"]
    E --> F["measure, check the cache, pick O(n log n) or better"]
```

## Big-O comparison table

| Operation | Array / vector | Linked list | Stack | Queue | BST (balanced) | Hash table (average) |
|-----------|----------------|-------------|-------|-------|----------------|----------------------|
| Access by index / key | O(1) | O(n) | O(1) top only | O(1) front only | O(log n) | O(1) |
| Search | O(n) | O(n) | O(n) | O(n) | O(log n) | O(1) |
| Insert at end / top / back | O(1)* | O(1) if you have the node | O(1) | O(1) | O(log n) | O(1) |
| Insert in middle | O(n) | O(1) once positioned | not allowed | not allowed | O(log n) | O(1) |
| Delete in middle | O(n) | O(1) once positioned | O(1) top only | O(1) front only | O(log n) | O(1) |
| Memory layout | contiguous | scattered | contiguous* | contiguous* | scattered | scattered buckets |

\* Vector insert at the end is amortised O(1). It occasionally copies everything when it grows. Stack and queue are contiguous only in the array versions used in this section. A linked-list version scatters like a list.

## Choosing a structure by use case

- You mostly read by index, and you rarely insert in the middle: vector.
- You insert and delete in the middle a lot, and you rarely jump to an index: linked list.
- You need undo, or last-in-first-out order: stack.
- You need fairness, first-in-first-out: queue.
- You need both ends open: deque.
- You look up by key, no order needed: unordered_map.
- You look up by key and need the keys sorted: map, which is a balanced tree inside.
- You search a lot, insert a lot, and need order: balanced BST.
- You are not sure yet: vector. Then measure, and switch only if the measurement says so.

That last line is the most useful one in this note. Start simple. Measure. Change when the numbers tell you to.

## Common mistakes

Quoting Big-O without the n is meaningless. "O(n) is slow" means nothing. O(n) with n = 50 is instant. Always ask how big n actually is in your program.

Benchmarking once and trusting it is another. Run it five times. Throw away the fastest and the slowest. If the results jump around, your machine was busy, not your code.

And comparing debug builds is the trap I already mentioned. Optimisation changes everything. Benchmark with `-O2`, same flags for both versions, same machine, same data.

## Practice

1. Time linear search versus binary search on a sorted vector of a million ints. At what size does the difference become obvious?
2. Time inserting 100,000 elements at the front of a vector versus at the front of a list. Predict the result first, then measure.
3. Pick a program you wrote earlier in this roadmap. Profile one slow part with `<chrono>` and see if the slow part is where you thought it was. It usually is not.

## Task

There is no separate task for this note. Your task is the exam. Sit it, and bring your timings with you when you argue about a choice in the short-answer questions.
