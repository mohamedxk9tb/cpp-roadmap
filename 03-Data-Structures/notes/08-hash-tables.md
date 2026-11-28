# 08 - Hash Tables

## The hook

A library with no catalogue would be a nightmare. You would walk the shelves until you found your book. A library with a good catalogue is different. You look up the title, it tells you shelf 4, row 2, and you walk straight there. A hash table is that catalogue, built into your program.

A hash table stores key-value pairs, but it does not keep them in order. It runs each key through a hash function, which turns the key into a number, and that number picks a bucket in an array. To find a value later, you hash the key again and jump straight to the same bucket. Average lookup is O(1). That is the whole trick.

![Hash table](../../assets/ds/hash-table.svg)

## How it actually works

A hash function takes a key like "Sara" and returns an index, say 3. The value goes into bucket 3. A good hash function spreads keys evenly across the buckets. A bad one dumps everything into the same bucket, and your O(1) table quietly becomes a slow list.

Collisions happen when two different keys hash to the same bucket. You cannot avoid them completely. You handle them. The two common ways are chaining, where each bucket holds a small list of entries, and open addressing, where you probe forward to the next free bucket. Chaining is easier to understand, and it is what most teaching examples use. `std::unordered_map` uses a version of chaining under the hood.

Load factor is the number that tells you when the table is getting crowded. It is `entries / buckets`. When it gets too high, say above 0.7 or 1.0, the table rehashes: it makes a bigger array, usually about twice the size, and rehashes every key into the new buckets. That one operation is expensive, but it keeps every later lookup fast. Think of it like moving to a bigger library before the shelves overflow.

Here is a question worth pausing on. If hash tables are O(1) on average, why would you ever use a tree, which is O(log n)? Because a hash table cannot give you sorted keys, and it cannot find the next key after yours. If you need order, a tree wins. If you only need fast lookup by exact key, a hash table wins.

## Code walkthrough

```cpp
#include <iostream>
#include <list>
#include <string>
#include <vector>

class HashTable {
private:
    static const int BUCKETS = 7;
    std::vector<std::list<std::pair<std::string, int>>> table;

    int hash(const std::string& key) const {
        int sum = 0;
        for (char c : key) {
            sum += static_cast<int>(c);
        }
        return sum % BUCKETS;
    }

public:
    HashTable() : table(BUCKETS) {}

    void put(const std::string& key, int value) {
        int index = hash(key);
        for (auto& pair : table[index]) {
            if (pair.first == key) {
                pair.second = value;
                return;
            }
        }
        table[index].push_back({key, value});
    }

    int get(const std::string& key) const {
        int index = hash(key);
        for (const auto& pair : table[index]) {
            if (pair.first == key) {
                return pair.second;
            }
        }
        return -1;  // not found
    }

    double loadFactor(int entries) const {
        return static_cast<double>(entries) / BUCKETS;
    }
};

int main() {
    HashTable ht;
    ht.put("Sara", 88);
    ht.put("Omar", 92);
    ht.put("Lina", 75);

    std::cout << "Sara: " << ht.get("Sara") << '\n';
    std::cout << "Omar: " << ht.get("Omar") << '\n';
    std::cout << "Nobody: " << ht.get("Nobody") << '\n';
    std::cout << "Load factor with 3 entries: " << ht.loadFactor(3) << '\n';
    return 0;
}
```

Line by line: the table is a vector of 7 buckets, and each bucket is a list of key-value pairs, which is chaining. The hash function adds up the character codes of the key and takes the result modulo 7, so the index is always a valid bucket. `put` hashes the key, checks if the key already lives in that bucket and updates it if so, otherwise appends a new pair. `get` hashes the same way and scans only that one bucket, which is why lookup is fast even when the table holds a lot of keys. `loadFactor` is just entries divided by buckets. In `main` we store three names, read two back, and ask for a missing name, which returns -1.

Expected output:

```text
Sara: 88
Omar: 92
Nobody: -1
Load factor with 3 entries: 0.428571
```

```mermaid
flowchart LR
    K["hash('Sara')"] --> B3["bucket 3"]
    B3 --> E1["Sara: 88"]
    K2["hash('Omar')"] --> B1["bucket 1"]
    B1 --> E2["Omar: 92"]
```

## Common mistakes

Using a weak hash function is the first. Adding character codes, like the example above, is fine for learning, but it puts anagrams in the same bucket. "Sara" and "Aras" would collide. Real hash functions mix the bits much better. In real code, use `std::hash`, not your own quick sum.

Forgetting that -1 might be a real value is another. If your values can legitimately be -1, returning -1 for "not found" is ambiguous. Use `std::optional`, or a separate `contains` check, when that matters.

And trusting worst-case O(1) is a misunderstanding. Hash tables are O(1) on average, with a good hash function and a sane load factor. If an attacker can pick keys that all collide, lookup drops to O(n). That is a real security issue in some systems, and it is why good hash functions matter.

## Practice

1. Change the bucket count from 7 to 3 in the code above and watch the collisions grow. Print each bucket to see it.
2. Write a better hash function. Multiply by a prime as you go, instead of just adding. Does it spread your test names more evenly?
3. Count word frequencies in a paragraph using `std::unordered_map`, then think about where the collisions would be if you could see inside it.

## Task

Do [Task 8 - Hash tables](../tasks/task8-hash-tables.md). You will build a small hash table, force collisions on purpose, and watch rehashing fix the load factor.
