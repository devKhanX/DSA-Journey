# Implement Stack using Queues

A C++ solution to [LeetCode 225 – Implement Stack using Queues](https://leetcode.com/problems/implement-stack-using-queues/) using **two queues**, where `push` is O(N) and `pop`, `top` and `empty` are O(1).

## Problem

Implement a last-in-first-out (LIFO) stack using only two queues. The stack should support all the functions of a normal stack:

| Function | Description |
|---|---|
| `void push(int x)` | Pushes element `x` to the top of the stack. |
| `int pop()` | Removes the element on the top of the stack and returns it. |
| `int top()` | Returns the element on the top of the stack. |
| `bool empty()` | Returns `true` if the stack is empty, `false` otherwise. |

Only the standard queue operations are allowed: `push to back`, `peek/pop from front`, `size` and `is empty`.

### Example

```
MyStack myStack = new MyStack();
myStack.push(1);
myStack.push(2);
myStack.top();    // returns 2
myStack.pop();    // returns 2
myStack.empty();  // returns false
```

## Approach

A queue is first in, first out, while a stack is last in, first out. To make a queue behave like a stack, keep the **newest element at the front** of `q1` at all times. Then `pop` and `top` simply take the front.

To push `x`:

1. Move every element from `q1` into `q2` (this empties `q1`).
2. Push `x` into the now empty `q1`, so it is at the front.
3. Move everything back from `q2` into `q1`, so the older elements sit behind `x`.

After a push, `q1` holds the elements in stack order, newest first.

### Example trace

| Operation | q1 (front to back) | q2 |
|---|---|---|
| `push(1)` | 1 | empty |
| `push(2)`: move 1 to `q2`, push 2, move 1 back | 2, 1 | empty |
| `push(3)`: move 2, 1 to `q2`, push 3, move back | 3, 2, 1 | empty |
| `pop()` returns 3 | 2, 1 | empty |

## Solution

```cpp
class MyStack {
public:
    queue<int> q1;
    queue<int> q2;

    MyStack() {}

    void push(int x) {
        while (!q1.empty()) {
            q2.push(q1.front());
            q1.pop();
        }
        q1.push(x);
        while (!q2.empty()) {
            q1.push(q2.front());
            q2.pop();
        }
    }

    int pop() {
        int ans = q1.front();
        q1.pop();
        return ans;
    }

    int top() {
        return q1.front();
    }

    bool empty() {
        return q1.empty();
    }
};

/**
 * Your MyStack object will be instantiated and called as such:
 * MyStack* obj = new MyStack();
 * obj->push(x);
 * int param_2 = obj->pop();
 * int param_3 = obj->top();
 * bool param_4 = obj->empty();
 */
```

## Complexity

| Operation | Time | Space |
|---|---|---|
| `push` | O(N) | O(N) in total for the stored elements |
| `pop` | O(1) | O(1) |
| `top` | O(1) | O(1) |
| `empty` | O(1) | O(1) |

### Alternative

You can also do this with a **single queue**: push `x` to the back, then rotate the queue `size - 1` times (move the front to the back) so `x` ends up at the front. This has the same complexity and uses one queue instead of two.

## Running Locally

```cpp
#include <iostream>
#include <queue>
using namespace std;

// paste the MyStack class here

int main() {
    MyStack s;
    s.push(1);
    s.push(2);
    cout << s.top() << endl;    // 2
    cout << s.pop() << endl;    // 2
    cout << boolalpha << s.empty() << endl;  // false
    return 0;
}
```

Compile and run:

```bash
g++ -std=c++17 main.cpp -o main
./main
```

## Constraints

- `1 <= x <= 9`
- At most 100 calls will be made to `push`, `pop`, `top` and `empty`.
- All calls to `pop` and `top` are valid.
