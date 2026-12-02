# Pow(x, n)

A C++ solution to [LeetCode 50 – Pow(x, n)](https://leetcode.com/problems/powx-n/) using **binary exponentiation** (exponentiation by squaring) in O(log N) time and O(1) space.

## Problem

Implement `pow(x, n)`, which calculates `x` raised to the power `n` (that is, `x^n`).

### Examples

| Input | Output | Explanation |
|---|---|---|
| `x = 2.00000, n = 10` | `1024.00000` | 2^10 = 1024. |
| `x = 2.10000, n = 3` | `9.26100` | 2.1 × 2.1 × 2.1 = 9.261. |
| `x = 2.00000, n = -2` | `0.25000` | 2^-2 = 1 / 2^2 = 1 / 4 = 0.25. |

## Approach

Multiplying `x` by itself `n` times is O(N) and too slow for `n` up to about 2 billion. Instead, use the binary representation of `n`.

For example, `x^13`, and 13 in binary is `1101`:

```
x^13 = x^8 * x^4 * x^1
```

1. Keep a running `ans = 1`.
2. Look at the lowest bit of `n`. If it is `1` (the exponent is odd), multiply `ans` by the current `x`.
3. Square `x` (`x = x * x`) and halve `n` (`n = n / 2`).
4. Repeat until `n` becomes 0.
5. If the original `n` was negative, return `1 / ans`.

Since `n` is halved each time, the loop runs only about `log2(N)` times (at most 31 for a 32-bit integer).

### Handling negative exponents and `INT_MIN`

The exponent is copied into a `long long` before it is negated. This matters because `-INT_MIN` does not fit in a 32-bit `int` (it overflows), but it fits easily in a `long long`.

## Solution

```cpp
class Solution {
public:
    double myPow(double x, int n) {
        if (n == 0)
            return 1.0;
        long long binaryForm = n;
        double ans = 1;
        bool negative = false;
        if (n < 0) {
            negative = true;
            binaryForm = -binaryForm;
        }
        while (binaryForm > 0) {
            if (binaryForm % 2 == 1) {
                ans *= x;
            }
            x *= x;
            binaryForm /= 2;
        }
        if (negative) {
            ans = 1 / ans;
        }
        return ans;
    }
};
```

## Complexity

| | Complexity | Reason |
|---|---|---|
| Time | O(log N) | The exponent is halved on every iteration. |
| Space | O(1) | Only a few variables are used. |

The naive loop that multiplies `x` by itself `n` times is O(N).

## Walkthrough

For `x = 2`, `n = 10` (binary `1010`):

| binaryForm | Bit | ans | x after squaring |
|---|---|---|---|
| 10 | 0 (even) | 1 | 4 |
| 5 | 1 (odd) | 1 × 4 = 4 | 16 |
| 2 | 0 (even) | 4 | 256 |
| 1 | 1 (odd) | 4 × 256 = 1024 | 65536 |

The exponent reaches 0, so the answer is **1024**.

For `x = 2`, `n = -2`: the code works with `2`, gets `ans = 4`, and then returns `1 / 4 = 0.25`.

## Running Locally

```cpp
#include <iostream>
using namespace std;

// paste the Solution class here

int main() {
    Solution s;
    cout << s.myPow(2.0, 10) << endl;    // 1024
    cout << s.myPow(2.1, 3) << endl;     // 9.261
    cout << s.myPow(2.0, -2) << endl;    // 0.25
    return 0;
}
```

Compile and run:

```bash
g++ -std=c++17 main.cpp -o main
./main
```

## Constraints

- `-100.0 < x < 100.0`
- `-2^31 <= n <= 2^31 - 1`
- `n` is an integer.
- Either `x` is not zero or `n > 0`.
- `-10^4 <= x^n <= 10^4`
