# First Unique Character in a String

A C++ solution to [LeetCode 387 – First Unique Character in a String](https://leetcode.com/problems/first-unique-character-in-a-string/) using a **hash map and a queue** in a single pass, O(N) time.

## Problem

Given a string `s`, find the first non-repeating character in it and return its index. If it does not exist, return `-1`.

### Examples

| Input | Output | Explanation |
|---|---|---|
| `s = "leetcode"` | `0` | `'l'` appears once and comes first. |
| `s = "loveleetcode"` | `2` | `'l'` and `'o'` repeat, so `'v'` at index 2 is the first unique character. |
| `s = "aabb"` | `-1` | Every character repeats. |

## Approach

The idea is to keep a queue of candidate indices, in the order the characters first appeared, and a hash map that counts each character.

1. Go through the string from left to right.
2. If the character has not been seen before, push its **index** into the queue.
3. Increase the character's count in the map.
4. While the character at the **front** of the queue now has a count greater than 1, pop it (it is no longer unique).
5. After the loop, the front of the queue is the first unique character. If the queue is empty, return `-1`.

### Why the lazy popping works

A repeated character that is not at the front stays in the queue for a while, but it is removed as soon as it reaches the front. Since only the front is ever returned, the front always holds the earliest index whose character is still unique.

## Solution

```cpp
class Solution {
public:
    int firstUniqChar(string s) {
        unordered_map<char,int> m;
        queue<int> q;
        for (int i = 0; i < s.size(); i++) {
            if (m.find(s[i]) == m.end()) {
                q.push(i);
            }
            m[s[i]]++;
            while (q.size() > 0 && m[s[q.front()]] > 1) {
                q.pop();
            }
        }
        return q.empty() ? -1 : q.front();
    }
};
```

## Complexity

| | Complexity | Reason |
|---|---|---|
| Time | O(N) | Each index is pushed once and popped at most once. |
| Space | O(1) | The map holds at most 26 lowercase letters (O(K) for an alphabet of size K), and the queue holds at most that many indices at once. |

The brute-force approach, which counts occurrences for every character, is O(N²). The common two-pass approach (count first, then scan again) is also O(N), but this version needs only one pass.

## Walkthrough

For `s = "loveleetcode"`:

| i | char | Action | Queue (indices) |
|---|---|---|---|
| 0 | l | first time, push 0 | 0 |
| 1 | o | first time, push 1 | 0, 1 |
| 2 | v | first time, push 2 | 0, 1, 2 |
| 3 | e | first time, push 3 | 0, 1, 2, 3 |
| 4 | l | count of `l` is 2, front 0 is popped | 1, 2, 3 |
| 5 | e | count of `e` is 2, nothing at front to pop | 1, 2, 3 |
| 6 | e | count of `e` is 3 | 1, 2, 3 |
| 7 | t | first time, push 7 | 1, 2, 3, 7 |
| 8 | c | first time, push 8 | 1, 2, 3, 7, 8 |
| 9 | o | count of `o` is 2, front 1 is popped | 2, 3, 7, 8 |
| 10 | d | first time, push 10 | 2, 3, 7, 8, 10 |
| 11 | e | count of `e` is 4, but the front (index 2) is still unique, so nothing is popped | 2, 3, 7, 8, 10 |

The front of the queue is `2`, so the answer is **2** (`'v'`).

## Running Locally

The solution is written in LeetCode format. To run it on your machine, wrap it in a `main`:

```cpp
#include <iostream>
#include <string>
#include <queue>
#include <unordered_map>
using namespace std;

// paste the Solution class here

int main() {
    Solution sol;
    cout << sol.firstUniqChar("loveleetcode") << endl;   // 2
    cout << sol.firstUniqChar("aabb") << endl;           // -1
    return 0;
}
```

Compile and run:

```bash
g++ -std=c++17 main.cpp -o main
./main
```

## Constraints

- `1 <= s.length <= 10^5`
- `s` consists of only lowercase English letters.
