# Lab 03: Counting IDs with a Given Digit Sum (Dynamic Programming)

**University:** Green University of Bangladesh
**Course:** CSE 208 (Algorithms Lab) | **Section:** 250-D2
**Name:** Most: Anni Akther | **ID:** 223002124

## Problem
Given L, R and S, count how many integers in the range [L, R] have a digit sum equal to S,
without checking each ID one by one (1 <= L <= R <= 10^9, 1 <= S <= 81).

## Approach
- Answer = count(R) - count(L - 1), where count(X) counts the integers in [0, X] with digit sum S.
- **Tabulation (bottom-up):** `dp[i][s]` = number of ways to fill `i` free digits (0-9 each) so that their sum is `s`.
  - Base case: `dp[0][0] = 1`
  - Transition: `dp[i][s] = dp[i-1][s] + dp[i-1][s-1] + ... + dp[i-1][s-9]`
- `count(X)` walks through the digits of X from the most significant one. For every smaller digit at a position, it adds the matching `dp` value for the remaining free digits.
- **Memoization** (top-down, `f(pos, sum, tight)`) is explained in the report and is not implemented.

## Complexity
| Part | Time | Space |
|---|---|---|
| Building the table | O(D * S * 10) | O(D * S) |
| One query count(X) | O(D * 10) | O(D) |

Here D <= 10 digits and S <= 81, so the work is constant compared with 10^9 steps for brute force.

## Files
| File | Description |
|---|---|
| `digitsum.c` | Source code |
| `input1.txt` | Sample input 1 |
| `input2.txt` | Sample input 2 |

## How to Compile and Run
```
gcc digitsum.c -o digitsum
./digitsum input1.txt          # Windows: digitsum.exe input1.txt
./digitsum input2.txt
```
If no file is given, the program tries `input.txt`, and if that is missing it reads from standard input.

## Sample Input and Output
| Input | Output |
|---|---|
| `1 30 5` | `Count: 3` |
| `10 50 4` | `Count: 4` |
