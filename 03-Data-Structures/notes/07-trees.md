# 07 - Trees

## The hook

A family tree. You start with one person at the top, they have two children, each child has two children, and the whole thing branches out downwards. A computer tree works the same way, except the root is at the top and the leaves are at the bottom, which is the opposite of a real tree and nobody has ever explained why.

A tree is a bunch of nodes connected by edges, with one root and no cycles. Each node can have children. A binary tree gives each node at most two children, a left and a right. That limit sounds small, but it is enough to build search trees, expression trees, file systems, and a lot more.

![Tree](../../assets/ds/tree.svg)

## How it actually works

A binary search tree, a BST, adds one rule. For every node, everything in its left subtree is smaller, and everything in its right subtree is bigger. That rule turns searching into a game of higher or lower. Start at the root. If your value is smaller, go left. If it is bigger, go right. If it is equal, you found it. Each step throws away half the remaining tree, so search is O(log n) when the tree is balanced.

Insert works the same way. Walk down comparing, and when you hit an empty spot, that is where the new node goes. Delete is trickier, because removing a node with two children means finding a replacement, usually the smallest value in the right subtree. I would not memorise delete on day one. Understand search and insert first, then come back for delete with a drawing.

Traversals are the three orders you walk a tree in. In-order visits left, node, right, and for a BST that prints the values in sorted order, which is a neat trick. Pre-order visits node first, then left, then right, which is handy for copying a tree. Post-order visits the children first and the node last, which is handy for deleting a tree safely, children before parent.

When does a tree beat a list? When you search a lot and your data changes a lot. A sorted array searches fast but inserts slowly, because of shifting. A linked list inserts fast but searches slowly, because you walk it. A balanced BST does both in O(log n). That middle ground is why trees matter.

## Code walkthrough

```cpp
#include <iostream>

struct TreeNode {
    int data;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int value) : data(value), left(nullptr), right(nullptr) {}
};

TreeNode* insert(TreeNode* root, int value) {
    if (root == nullptr) {
        return new TreeNode(value);
    }
    if (value < root->data) {
        root->left = insert(root->left, value);
    } else if (value > root->data) {
        root->right = insert(root->right, value);
    }
    return root;
}

bool search(TreeNode* root, int value) {
    if (root == nullptr) {
        return false;
    }
    if (value == root->data) {
        return true;
    }
    if (value < root->data) {
        return search(root->left, value);
    }
    return search(root->right, value);
}

void inorder(TreeNode* root) {
    if (root == nullptr) {
        return;
    }
    inorder(root->left);
    std::cout << root->data << ' ';
    inorder(root->right);
}

void freeTree(TreeNode* root) {
    if (root == nullptr) {
        return;
    }
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
    TreeNode* root = nullptr;
    root = insert(root, 50);
    root = insert(root, 30);
    root = insert(root, 70);
    root = insert(root, 20);
    root = insert(root, 40);

    std::cout << "In-order: ";
    inorder(root);
    std::cout << "\nSearch 40: " << (search(root, 40) ? "found" : "not found") << '\n';
    std::cout << "Search 99: " << (search(root, 99) ? "found" : "not found") << '\n';

    freeTree(root);
    return 0;
}
```

Line by line: `TreeNode` holds a value and two child pointers. `insert` is recursive. If the spot is empty, make a new node there. Otherwise go left if the value is smaller, right if it is bigger, and ignore duplicates. `search` does the same walk, returning true the moment it matches and false when it falls off the bottom. `inorder` walks left, prints, then walks right, so the output comes out sorted. `freeTree` deletes children before the parent, which is post-order, and it is the only safe order for freeing. In `main` we insert 50, 30, 70, 20, 40, then print and search.

Expected output:

```text
In-order: 20 30 40 50 70
Search 40: found
Search 99: not found
```

```mermaid
flowchart TD
    R["50"] --> L["30"]
    R --> Rr["70"]
    L --> Ll["20"]
    L --> Lr["40"]
```

## Common mistakes

Forgetting that a BST can go lopsided is the big conceptual miss. Insert 1, 2, 3, 4, 5 in order and you get a straight line, not a tree, and search drops to O(n). Balanced trees like AVL and red-black trees fix this by rebalancing, and `std::map` uses one under the hood. That is why the STL note matters here.

Forgetting to return the new root from insert is a code bug I hit more than once. If you ignore the return value in `main`, the first insert is lost because `root` stays null. Always write `root = insert(root, value)`.

And leaking a tree is easy because freeing it needs a traversal. If you just `delete root`, you leak every child. Use post-order free, or better, use smart pointers in real code.

## Practice

1. Add pre-order and post-order traversals to the code above, and predict the output before you run it.
2. Write a function that returns the height of a tree. What is the height of an empty tree, and what is the height of a single node? Decide before you code.
3. Insert 1 to 7 in order, draw the result, then insert the same numbers in a shuffled order and compare the heights. That picture will teach you balancing better than any paragraph.

## Task

Do [Task 7 - Trees](../tasks/task7-trees.md). You will build a BST, test all three traversals, and watch what sorted input does to it.
