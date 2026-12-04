---
id: "skip-and-sum-groups"
title: "Append Nodes (Skip M, Sum N)"
category: "advanced-patterns"
pattern: "alternating skip and aggregate groups"
difficulty: "Intermediate"
time_complexity: "O(L)"
auxiliary_space: "O(1)"
review_status: "needs-local-validation"
tags: "custom-traversal, grouping, aggregation"
---
***Problem:***
```
Starting from the head of a singly linked list, skip M nodes, then take the next N nodes, calculate their sum, and insert a new node containing that sum after the group. Repeat this skip-and-sum pattern through the list. This description is inferred from the function name, parameters, and implementation; the original source file did not include a full problem statement.
```


***Complexity:***
```
Time Complexity: O(L)
Space Complexity: O(1)
(Based on the implementation; L is the number of nodes.)
```


***Code:***
```cpp
/*

    Time Complexity : O(N)
    Space Complexity : O(1)
    
    Where N denotes the length of linked list.
    
*/

Node *addNodes(Node *head, int n, int m) {

    // If the linked list is empty then return head as it is.
    if (head == NULL) {  
        return head;
    }

    // Variable tempsum to store the temporary sum.
    int tempsum = 0; 

    // Declaring temp node by which we will iterate through the linked list.
    Node *temp = head;
    bool turnN = false;
    int countN = 0, countM = 0; 

    // Iterating through the linked list till the end.  
    while (temp->next != NULL) {  

        // If turnN is true then increment N as at that time N iterations are made for sum calculation.
        if (turnN) {  

            // Add the value of the current node to the tempsum and increment the value of countN.
            tempsum += temp->data;
            countN++;

            // Append sum of N nodes to the linked list if N nodes are iterated and set turnN as false as now M iterations are to be made.
            if (countN == n) {  
                Node *newnode = new Node(tempsum);
                newnode->next = temp->next;
                temp->next = newnode;
                tempsum = 0;
                countN = 0;
                temp = temp->next;
                turnN = false;
            }
        } 
        else {  
            // Increment countM if currently M iterations for skipping the nodes are made.
            countM++;

            // If countM reaches M then set again turnN to true and make countM as zero.
            if (countM == m) {
                turnN = true;
                countM = 0;
            }
        }
        temp = temp->next;
    }

    // If after iterating the linked list, at last N iterations for sum were to be made then append the temporary sum to end of the linked list.
    if (turnN) { 
        countN++;
    }
    if (countN != 0) { 
        tempsum += temp->data;
        Node *newnode = new Node(tempsum);
        temp->next = newnode;
    }
    // Return the head of the linked list.
    return head; 
}
```


***Testcases:***
```
Not provided in the source file.
```


> **Repository note:** The original source did not provide a complete problem statement or test cases. The statement above is an interpretation of the implementation. Confirm the platform prompt and the meaning/constraints of `n` and `m` before treating this as a canonical solution.
