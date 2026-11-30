# Middle of the Linked List

A C++ solution to [LeetCode 876 – Middle of the Linked List](https://leetcode.com/problems/middle-of-the-linked-list/) using the **slow and fast pointer technique** in a single pass, O(N) time and O(1) space.

## Problem

Given the `head` of a singly linked list, return the middle node of the linked list.

If there are two middle nodes, return the **second** middle node.

### Examples

| Input | Output | Explanation |
|---|---|---|
| `head = [1,2,3,4,5]` | `[3,4,5]` | The list has 5 nodes, so the middle node is the one with value 3. |
| `head = [1,2,3,4,5,6]` | `[4,5,6]` | The list has 6 nodes, so there are two middle nodes (3 and 4). The second one, 4, is returned. |

## Approach

Use two pointers that both start at `head`:

- `slow` moves **one** step at a time.
- `fast` moves **two** steps at a time.

When `fast` reaches the end of the list, `slow` is exactly halfway, because it has moved half as many steps. This finds the middle in one pass, without counting the length first.

1. Set `slow = head` and `fast = head`.
2. While `fast` is not null and `fast->next` is not null, move `slow` one node and `fast` two nodes.
3. Return `slow`.

### Odd and even lengths

- **Odd length:** `fast` stops on the last node, and `slow` is on the single middle node.
- **Even length:** `fast` becomes null, and `slow` is on the second of the two middle nodes, which is what the problem asks for.

## Solution

```cpp
/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    ListNode* middleNode(ListNode* head) {
        ListNode* slow = head;
        ListNode* fast = head;
        while (fast != NULL && fast->next != NULL) {
            slow = slow->next;
            fast = fast->next->next;
        }
        return slow;
    }
};
```

## Complexity

| | Complexity | Reason |
|---|---|---|
| Time | O(N) | `fast` visits each node at most once, and `slow` moves half as far. |
| Space | O(1) | Only two pointers are used. |

The two-pass approach (count the nodes, then walk to the middle) is also O(N) time and O(1) space, but it traverses the list one and a half times instead of once.

## Walkthrough

For `head = [1,2,3,4,5]`:

| Step | slow | fast |
|---|---|---|
| Start | 1 | 1 |
| 1 | 2 | 3 |
| 2 | 3 | 5 |

`fast->next` is null, so the loop stops and `slow` points to **3**.

For `head = [1,2,3,4,5,6]`:

| Step | slow | fast |
|---|---|---|
| Start | 1 | 1 |
| 1 | 2 | 3 |
| 2 | 3 | 5 |
| 3 | 4 | null |

`fast` is null, so the loop stops and `slow` points to **4**, the second middle node.

## Running Locally

The solution is written in LeetCode format. To run it on your machine, add the node definition and a `main`:

```cpp
#include <iostream>
using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

// paste the Solution class here

int main() {
    ListNode* head = new ListNode(1);
    head->next = new ListNode(2);
    head->next->next = new ListNode(3);
    head->next->next->next = new ListNode(4);
    head->next->next->next->next = new ListNode(5);

    Solution sol;
    ListNode* mid = sol.middleNode(head);
    cout << mid->val << endl;   // 3
    return 0;
}
```

Compile and run:

```bash
g++ -std=c++17 main.cpp -o main
./main
```

## Constraints

- The number of nodes in the list is in the range `[1, 100]`.
- `1 <= Node.val <= 100`
