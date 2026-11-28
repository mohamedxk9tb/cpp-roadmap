# Task 6 - STL Containers

## Goal

Solve the same small problem three ways, with a vector, a map, and an unordered_map, and compare what each one makes easy and what it makes awkward.

## Steps

1. Pick a problem: count how many times each word appears in a paragraph you write yourself.
2. Solve it with `std::unordered_map`. Time a million lookups.
3. Solve it with `std::map`. Time the same lookups and compare.
4. Print the results from the map, sorted by word. Then try to print the unordered_map results in sorted order and notice what goes wrong.
5. Store the unique words in a `std::set` and print them. Then store the same words in a vector, sort it, and remove duplicates. Which version was shorter to write?

## Check yourself

- The word counts are identical across all three versions.
- You used `find` or `contains` to test for a key, not `operator[]`, when you only wanted to look.
- You can explain, in one sentence each, when you would pick map over unordered_map and the other way round.
- Your timing comparison used the same data and the same compiler flags for both versions.

Related note: [06 - STL Containers](../notes/06-stl-containers.md).
