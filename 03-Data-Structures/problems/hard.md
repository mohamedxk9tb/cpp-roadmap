# Hard Problems - Data Structures

These are the ones that make you stare at the ceiling for a while. That is normal. Take a break, draw it, come back.

## 1. Merge two sorted linked lists

Merge two sorted linked lists into one sorted list, without allocating new nodes. Reuse the existing ones by rewiring pointers.

Hint: Keep a dummy node at the front so you never have to special-case the head. At each step, attach the smaller of the two current nodes, then advance that list. When one list runs out, attach the rest of the other.

## 2. Detect a cycle in a linked list

Given a linked list, decide if it has a cycle, and if so, find where the cycle starts.

Hint: Floyd's tortoise and hare. A slow pointer and a fast pointer will meet inside the cycle if one exists. Once they meet, reset one pointer to the head and move both one step at a time. They meet again at the cycle start. Work out why on paper before you code it.

## 3. LRU cache

Design a cache with a fixed capacity. `get(key)` returns the value or -1. `put(key, value)` stores it, and if the cache is full, it evicts the least recently used item. Both operations should be O(1) on average.

Hint: You need two structures working together. A hash map from key to node gives O(1) lookup. A doubly linked list keeps the order, most recent at the front, least recent at the back. Every access moves a node to the front.

## 4. Lowest common ancestor in a BST

Given a binary search tree and two values, find their lowest common ancestor, the deepest node that has both values in its subtree.

Hint: Use the BST rule. If both values are smaller than the current node, go left. If both are bigger, go right. Otherwise, the current node is the answer. Why does that work, and what breaks if the tree is not a BST?

## 5. Sliding window maximum

Given an array and a window size k, print the maximum of every window of k consecutive elements. Example: `[1, 3, -1, -3, 5, 3, 6, 7]`, k = 3, gives `[3, 3, 5, 5, 6, 7]`.

Hint: A deque holds candidate indices in decreasing order of value. Add the new element at the back, dropping smaller ones first, and drop indices that fell out of the window from the front. The front always holds the current maximum. Try it with k = 3 on paper before you code.

## 6. Serialize and deserialize a binary tree

Write functions that turn a binary tree into a string, and turn that string back into the same tree. The round trip must work for any tree, including an empty one.

Hint: Use pre-order traversal and a marker like `#` for null children. Without the markers, you cannot tell where one subtree ends and the next begins. Write the deserializer to read the same order the serializer wrote.
