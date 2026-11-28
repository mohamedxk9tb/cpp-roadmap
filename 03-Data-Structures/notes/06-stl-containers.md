# 06 - STL Containers

## The hook

You just spent five notes building structures by hand. Now I am going to tell you that in real code you will rarely build them by hand again. That sounds like a waste of time, but it is not. You built them so you know what is happening inside the boxes you are about to use. The Standard Template Library, the STL, gives you those boxes ready-made, tested, and fast.

Think about it like cooking. You learned to chop an onion by hand first. Now you get a food processor. You still need to know what chopping is, or you will put the wrong thing in and blame the machine.

![STL map](../../assets/ds/stl-map.svg)

## How it actually works

Here are the five you will use most.

`std::vector` is a dynamic array. It grows when you push past its capacity, usually by doubling its storage and copying everything over. Access by index is O(1), pushing at the back is usually O(1), inserting in the middle is O(n) because of shifting. It is the default choice when you are not sure what to pick. I reach for a vector first, and only switch when I have a reason.

`std::string` is basically a vector of characters with a lot of handy text functions. Same growth idea, same fast indexing. Treat it like a vector that knows about text.

`std::map` stores key-value pairs in sorted order, using a balanced tree inside. Looking something up is O(log n). It is slower than a hash table for a single lookup, but it can give you the keys in order, and it can find the smallest key bigger than yours. That ordered walk is something a hash table simply cannot do.

`std::set` is a map without the value, just sorted unique keys. Need to know if you have seen a number before, and need them in order? That is a set.

`std::unordered_map` stores key-value pairs in a hash table. Average lookup is O(1), which is lovely, but the keys come out in no particular order. If you iterate it twice you might get a different order each time, and that surprises people. Do not rely on its order for anything.

So which one do you pick? Ask what you need most. Fast lookup by key with no order needed, use unordered_map. Sorted keys, use map. Unique sorted values, use set. A list you mostly read by index, use vector.

## Code walkthrough

```cpp
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

int main() {
    // vector: grades in order, fast by index.
    std::vector<int> grades = {88, 92, 75};
    grades.push_back(91);
    std::cout << "Second grade: " << grades[1] << '\n';

    // unordered_map: name -> grade, fast lookup, no order.
    std::unordered_map<std::string, int> byName;
    byName["Sara"] = 88;
    byName["Omar"] = 92;
    std::cout << "Omar scored " << byName["Omar"] << '\n';

    // map: same data, but sorted by name when you walk it.
    std::map<std::string, int> sorted;
    sorted["Sara"] = 88;
    sorted["Omar"] = 92;
    sorted["Lina"] = 75;
    std::cout << "Sorted by name:\n";
    for (const auto& pair : sorted) {
        std::cout << pair.first << ": " << pair.second << '\n';
    }
    return 0;
}
```

Line by line: the vector holds grades in order and `push_back` grows it. The unordered_map maps a name to a grade, and `byName["Omar"]` finds it in roughly constant time. The map holds the same kind of data, but when we loop over it the names come out alphabetically, Lina, Omar, Sara, because a map keeps its keys sorted. Same data, different behaviour, and the choice is about what you need from it.

Expected output:

```text
Second grade: 92
Omar scored 92
Sorted by name:
Lina: 75
Omar: 92
Sara: 88
```

## Comparison table

| Container | Storage | Lookup | Insert | Order | Pick it when |
|-----------|---------|--------|--------|-------|--------------|
| vector | contiguous array | O(1) by index | O(1) back, O(n) middle | insertion order | default, index access, cache friendly |
| string | contiguous chars | O(1) by index | O(1) back | insertion order | text |
| map | balanced tree | O(log n) | O(log n) | sorted by key | you need sorted keys or range queries |
| set | balanced tree | O(log n) | O(log n) | sorted | unique sorted values, membership test |
| unordered_map | hash table | O(1) average | O(1) average | none | fast lookup by key, order does not matter |

```mermaid
flowchart TD
    Q["Do you look up by key?"] -->|No| V["vector"]
    Q -->|Yes| Q2["Do you need sorted keys?"]
    Q2 -->|Yes| M["map / set"]
    Q2 -->|No| U["unordered_map"]
```

## Common mistakes

Using `operator[]` on a map or unordered_map to check if a key exists is the trap I fell into first. `byName["Nobody"]` does not just return nothing. It inserts "Nobody" with a default value of 0. Your map grows every time you ask a question. Use `find` or `contains` when you only want to look.

Forgetting that unordered_map has no order is the second. I once printed an unordered_map and assumed the output order was meaningful. It was not. It was hash order, which can change between runs.

And storing pointers or iterators into a vector, then pushing more elements, is a classic crash. When a vector grows it moves to new memory, and your old iterators point at freed space. Grab the iterator again after the push.

## Practice

1. Count how many times each word appears in a sentence, using an unordered_map. Then print the results sorted by word, using a map.
2. Keep a list of scores in a vector. Remove duplicates using a set, and think about what order you lose.
3. Time a million lookups in a map versus an unordered_map. Which one wins, and by how much on your machine?

## Task

Do [Task 6 - STL containers](../tasks/task6-stl.md). You will solve the same small problem three ways and compare the results.
