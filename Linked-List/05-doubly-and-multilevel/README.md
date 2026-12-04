# Doubly and Multilevel Lists

Maintain `prev` links and work with child/multilevel structures.

**8 notes** in this section.

| Problem | Difficulty | Pattern | Complexity |
|---|---|---|---|
| [Construct a Doubly Linked List from an Array](construct-doubly-list.md) | Beginner | tail construction with prev links | O(n) |
| [Delete All Occurrences of a Key in a DLL](delete-key-all-occurrences-dll.md) | Intermediate | safe traversal while deleting | O(n) |
| [Delete at a Given Position in a DLL](delete-position-dll.md) | Intermediate | reconnect prev and next | O(n) |
| [Find Pairs with a Given Sum in a DLL](pairs-with-sum-dll.md) | Intermediate | two pointers from both ends | O(n) |
| [Flatten a Multilevel Linked List](flatten-multilevel-linked-list.md) | Advanced | pairwise merge or min-heap k-way merge | Pairwise recursive merge: O(Nk) worst case; heap merge: O(N log k) |
| [Insert at a Given Position in a DLL](insert-after-position-dll.md) | Intermediate | four-link insertion | O(p) |
| [Remove Duplicates from a Sorted DLL](remove-duplicates-sorted-dll.md) | Intermediate | adjacent duplicate removal | O(n) |
| [Reverse a Doubly Linked List](reverse-doubly-linked-list.md) | Intermediate | swap next and prev links | O(n) |

Return to the [repository home](../README.md).
