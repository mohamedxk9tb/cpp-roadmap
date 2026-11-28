# Task 7 - Trees

## Goal

Build a binary search tree, test all three traversals, and watch what sorted input does to it. This is the task where the picture matters more than the code.

## Steps

1. Implement a BST with insert and search, using the recursive code from the notes.
2. Add in-order, pre-order and post-order traversals. Predict each output before you run it.
3. Insert 50, 30, 70, 20, 40, 60, 80 and print the in-order result. It should come out sorted.
4. Now insert 1, 2, 3, 4, 5, 6, 7 in order into a fresh tree. Draw the result and measure its height. Compare it with the height of the balanced tree from step 3.
5. Add a function that returns the height of a tree, and a function that counts the nodes.

## Check yourself

- In-order traversal of a BST prints sorted values.
- Searching for a value that is not there returns false without crashing.
- The sorted-input tree is much taller than the shuffled one, and you can explain why.
- Every node is freed at the end, children before parents.

Related note: [07 - Trees](../notes/07-trees.md).
