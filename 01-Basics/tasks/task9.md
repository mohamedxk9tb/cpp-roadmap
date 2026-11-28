# Task 9 - Rewrite the Swap with References

Related note: [09 - References](../notes/09-references.md)

## Goal

Rewrite Task 8's swap using references, then compare the two versions side by side.

## Steps

1. Create `task9.cpp`.
2. Write `void swapWithReferences(int& a, int& b)`.
3. Call it with plain variable names, no `&` at the call site and no `*` inside the function.
4. Add a `const std::string&` parameter to a print function and call it with a literal string.
5. In a comment at the top, write three lines: what got simpler, what got less obvious, and when you would still pick a pointer.

## Check yourself

- Does the call site read more cleanly than the pointer version?
- Can you still tell, just from the call, that the arguments might change?
- Did you mark read-only parameters as `const`?
