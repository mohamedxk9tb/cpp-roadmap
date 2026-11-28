# Task 8 - Hash Tables

## Goal

Build a small hash table, force collisions on purpose, and watch rehashing fix the load factor. You will understand `std::unordered_map` from the inside, not just from the docs.

## Steps

1. Build the chaining hash table from the notes, with 7 buckets to start.
2. Insert 20 keys and print every bucket, so you can see which keys collided.
3. Calculate the load factor after each batch of inserts. At what point does lookup start to feel slower?
4. Add rehashing. When the load factor passes 0.7, double the bucket count and rehash every key.
5. Compare your table with `std::unordered_map` on the same keys. The results should match, even if the internal order does not.

## Check yourself

- Looking up a missing key returns your "not found" signal without crashing.
- Updating an existing key changes its value instead of adding a duplicate.
- After rehashing, every key is still findable.
- You can explain, in your own words, what a collision is and why a load factor above 1 is a warning sign.

Related note: [08 - Hash Tables](../notes/08-hash-tables.md).
