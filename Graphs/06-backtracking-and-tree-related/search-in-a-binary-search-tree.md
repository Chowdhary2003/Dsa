# Search in a Binary Search Tree

> **Pattern:** BST · ordered search  
> **Section:** [Backtracking & Tree-Related Notes](../06-backtracking-and-tree-related/README.md)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

Compare the target with the current node. Move left when the target is smaller and right when it is larger; stop when found or when the pointer becomes null.

## Complexity

```text
Time: O(h), where h is the tree height (O(N) worst case, O(log N) when balanced).
Auxiliary space: O(1) for the iterative search.
```

## C++ implementation

```cpp
bool search(Node* root, int x) {

    while (root != nullptr) {

        if (root->data == x)

            return true;

        else if (root->data < x)

            root = root->right;

        else

            root = root->left;

    }

    return false;

}
```

## Pitfalls and edge cases

- The loop relies on the BST ordering invariant. Worst-case time is O(h), which can be O(N) for a skewed tree; it is O(log N) only when balanced.

## Active-recall questions

- [ ] What does the BST invariant guarantee?
- [ ] Why can one branch be discarded at each step?
- [ ] What is the worst-case height?

## Related notes

- [BST Notes (Placeholder)](../06-backtracking-and-tree-related/bst-fundamentals-placeholder.md)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay
