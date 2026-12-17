*This activity has been created as part of the 42 curriculum by lalbatai, aal-mata*

----------------------------------------------------------------------------------
# Push Swap Project

## Description

Push_swap is an algorithmic optimization project in C designed to sort a stack of unique integers in ascending order using a restricted set of stack operations (sa, sb, ss, pa, pb, ra, rb, rr, rra, rrb, rrr) and an auxiliary stack (b), while minimizing the total number of moves.

Unlike classic sorting implementations, this version integrates four distinct runtime strategies (--simple, --medium, --complex, and --adaptive), measures initial stack disorder before sorting, and includes an optional benchmark mode (--bench) that outputs performance metrics and operation counts to stderr.

---------------------------------------------------------------------------------

## Instructions

### Prerequisites
To compile and use this library, you need a Unix-like environment (Linux or macOS) with the following tools installed:
*   **`cc` compiler**
*   `make` utility

### Compilation & Installation
All source files are compiled strictly using the standard 42 flags: `-Wall -Wextra -Werror`. 

Navigate to your project directory and run one of the following commands:
*   `make` or `make all` – Compiles all compulsory source files and builds the `push_swap` executable.
*   `make clean` – Deletes all temporary object files (`.o`) from the directory.
*   `make fclean` – Deletes all object files and the compiled `lpush_swap` executable.
*   `make re` – Triggers a clean re-compilation of the entire project (`fclean` + `all`).

### Execution & Usage
Run push_swap with a list of unique integers passed as separate arguments, quoted strings, or a mixed combination.
For example :

* ./push_swap 4 67 3 87 23
* ./push_swap "4 67 3 87 23"


### Available Strategy & Benchmark Flags

* --adaptive (default) – Automatically selects the optimal sorting strategy based on stack size and initial disorder.
* --simple – Forces the use of the `(O(n^2)) sorting strategy`.
* --medium – Forces the use of the `(O(n sqrt{n})) sorting strategy`.
* --complex – Forces the use of the `(O(n \log n)) sorting strategy`.
* --bench – Displays disorder percentage, strategy name, total operations, and individual operation counts on stderr.

### Verification & Benchmark Example

* ./push_swap --bench --simple 4 67 3 87 23
* ./push_swap --bench --adaptive 4 67 3 87 23
* ./push_swap --bench  4 67 3 87 23  "USE --adaptive BY DEFAULT"

* ARG=$(shuf -i 0-999 -n 500 | tr '\n' ' ') ./push_swap --bench $ARG 2> bench.txt | ./checker_linux $ARG && cat bench.txt

------------------------------------------------------------------------------

## Algorithms & Complexity Justification

**All complexity claims below are evaluated within the Push_swap operation model (measuring generated stack instructions) alongside auxiliary memory usage:**

1. **Small Input Hardcoded Strategy — (O(1))**

• Rationale: For stacks of size (n <= 5) in adaptive mode (run_cases), dedicated minimal-move routines (sort_two, sort_three, sort_five) avoid algorithmic overhead.

• Upper Bounds: Time (Operations): O(1) (maximum 2 moves for n=3, and <=12 moves for n=5. | Space: O(1) auxiliary memory.

*******************************************

2. **Simple Strategy (--simple) — (O(n^2))**

• Internal Technique: Selection-based minimum extraction. Repeatedly locates the minimum node in stack a, brings it to the top via shortest-path rotations (ra or rra), and pushes it to stack b (pb) until stack a is completely empty, then pushes all elements back to a (pa) in ascending order.

• Upper Bounds: Time (Operations): (O(n^2)) (up to (n/2) rotations per element across [n]⁠ passes) | Space: (O(n)) across stacks a and b.

*******************************************

3. **Medium Strategy (--medium) — (O(n √n))**

• Internal Technique: K-Sort (Sliding Window / Butterfly Distribution). 
  * Elements are normalized to indices [0 - (n-1)] and pushed to b using a sliding window of width (K = 1.4 * √n).
  * Elements with index <= i are pushed and rotated (pb + rb).
  * Elements with index <= i + K are pushed directly (pb), forming an hourglass distribution in b.
  * Maximum elements are then extracted back to a via shortest-path rotations.

• Justification for (K = 1.4 * √n): 
  Setting (K ∝ √n) balances the O(n^2 / K) rotation cost in stack (a) against the  O(n.K) extraction cost in stack b, yielding an overall operation complexity of O(n √n).

• Upper Bounds: Time (Operations): O(n √n) | Space: O(n) across stacks a and b.

*******************************************

4. **Complex Strategy (--complex) — (O(n log n))**

• Internal Technique: Turk Algorithm (Cost-Based Greedy Insertion). 
  * Initial elements are pushed from stack a to stack b to establish descending bounds in b.
  * For every remaining node in a, the algorithm finds its exact target position in b and calculates the combined rotation cost using simultaneous double rotations (rr and rrr) whenever both stacks move in the same  direction.
  * The node with the lowest total move cost is greedily selected and pushed to b (pb), repeating until 3 elements remain in a.
  * The remaining 3 elements in a are sorted (sort_three), and all nodes in b are reinserted into their ascending target positions in a (pa), ending with a final shortest-path rotation to place the minimum element on top.

• Upper Bounds: Time (Operations): (O(n \log n)) within the Push_swap benchmark model | Space: (O(n)) across stacks a and b.

*******************************************

5. **Adaptive Strategy (--adaptive) — Threshold Rationale**

Before executing any moves, compute_disorder inspects all element pairs ((i, j)) where (i < j) to compute the inversion ratio (∈ [0, 1]):

• (n <= 5  => O(1)) (run_cases): Eliminates unnecessary setup overhead on tiny inputs.
• (disorder < 0.2 => O(n^2)) (sort_simple): Nearly sorted inputs contain very few inversions and are resolved efficiently by direct minimum extraction.
• (0.2 <= disorder < 0.5 => O(n √n) (sort_medium): Moderately disordered stacks benefit from K-Sort's range partitioning without full greedy cost calculation.
• (disorder >= 0.5 =>  O(n log n)) (sort_complex): Highly shuffled or reversed stacks require global cost optimization and double rotations (rr/rrr) to stay well below strict operation limits.

------------------------------------------------------------------------------
## Resources

### References

* [Push Swap — A Journey to Find Most Efficient Sorting Algorithm (Complex)](https://medium.com/@ayogun/push-swap-c1f5d2d41e97) – Detailed guide on the Turk greedy cost-optimization algorithm and simultaneous double rotations (`rr` / `rrr`).
* [K-Distribution Sort Applied to the Push_swap Problem (Medium)](https://medium.com/@brakebein42/k-distribution-sort-applied-to-the-push-swap-problem-ae2d96d68376) – Algorithmic breakdown of K-Sort / sliding-window distribution across two stacks.
* [Analysis of Algorithms | Big-O Analysis (GeeksforGeeks)](https://geeksforgeeks.org) – Comprehensive reference on asymptotic time/space complexity classes and upper-bound analysis.
* [42 Cursus Push_swap Visual Guide & Strategy Overview (YouTube)](https://www.youtube.com/watch?v=4dMsuxfqufg) – Visual walkthrough of two-stack sorting mechanics and operation optimization.


Artificial Intelligence (AI) was utilized in the following capacity to complete this documentation and learning activity:

*   **Tasks performed:**
    *   Explaining mathematical trade-offs and empirical Big-O growth for the implemented algorithms `(Turk and K-Sort with (K = 1.4√n))` across varying input sizes.
    *   Reviewing our written C code to verify algorithmic correctness, check edge cases, and assist in debugging logic issues.
    *   Generating Bash stress-testing one-liners and interpreting `Valgrind` memory summaries across normal and error execution paths.
    *   Structuring and formatting this `README.md` file to meet all requirements.

*   **Parts affected:** 
    Documentation layout assistance, educational descriptions, Code edge-case debugging assistance, complexity explanations, testing command generation.

------------------------------------------------------------------------------
## Team Contributions

* **lalbatai**
	• Designed core data structures `(t_node, t_stack, t_data, t_bench)` and all 11 stack operations `(push, swap, rotate, rev_rotate)`.
    • Implemented argument/flag parsing `(parse_args.c, parse_numbers.c)`, index normalization `(indexing.c)`, and disorder/benchmark reporting `(metrics.c)`.
    • Implemented the Complex strategy `(sort_complex.c, complex_utils1.c, complex_utils2.c)`, small-case sorting routines `(simple_utils.c: sort_two, sort_three, sort_five)`, and the initial strategy dispatcher `(apply_strategy.c)`.
    • Wrote the `README` file.

* **aal-mata**
	• Implemented the Simple strategy `(sort_simple.c)` and the Medium strategy `(sort_medium.c)`.
    • Wrote the `Makefile` and the `main.c` entry point, and updated `apply_strategy.c` to integrate all sorting regimes.
    • Conducted edge-case testing, multi-size benchmark validation, Valgrind memory verification, and Norminette compliance checks.

------------------------------------------------------------------------------              

