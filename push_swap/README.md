*This project has been created as part of the 42 curriculum by ahailu.*

# push_swap

## Description

`push_swap` sorts unique signed integers using two stacks and 11 permitted operations. The first integer starts at the top of A. B starts empty. The program prints the operations that leave A sorted in ascending order and B empty.

## Instructions

Build with `make`. The Makefile uses `cc -Wall -Wextra -Werror`.

```sh
./push_swap 12 -5 7
./push_swap --simple 12 -5 7
./push_swap --medium 12 -5 7
./push_swap --complex 12 -5 7
./push_swap --bench --adaptive 12 -5 7
```

Pass one integer per argument. Duplicate values, malformed integers, values outside the `int` range, and invalid flags produce `Error` on stderr. With no arguments the program is silent. Sorted input emits no moves. `--bench` reports the initial disorder, selected method, complexity, and move counts on stderr. The move stream stays on stdout.

With the 42-provided checker available for your platform, replay the operations from the same input:

```sh
./push_swap --bench 12 -5 7 | ./checker_linux 12 -5 7
```

The checker should print `OK`. Use `make clean` to remove objects, `make fclean` to remove the executable too, and `make re` to rebuild.

## Algorithms

Disorder is the number of inversions divided by the number of pairs. An inversion occurs when a larger value appears before a smaller one. The program measures disorder before emitting a move. Empty and single-element stacks have disorder zero.

| Strategy | Method | Stack moves |
| --- | --- | --- |
| Simple | Move the cheapest candidate from A into its place in circular descending order in B. Combine rotations when possible, align B at its maximum, and push everything back to A. | O(n²) |
| Medium | Assign ranks and move successive chunks of width ceil(√n) to B. Rotate lower-half ranks to the bottom of B as they arrive. Pull ranks from B in descending order using the shorter rotation direction. | O(n√n) |
| Complex | Assign ranks and partition by each bit from least significant to most significant. Push zeros to B, rotate ones in A, then push zeros back to A. | O(n log n) |
| Adaptive | Use Simple below 20% disorder, Medium from 20% up to 50%, and Complex at 50% or above. | Depends on the selected method |

Simple can always choose the top of A, which costs at most half a turn of B plus one push. Summed over all pushes, this gives O(n²) emitted moves. Scanning candidate positions costs O(n³) CPU time in the worst case. Medium collects O(√n) chunks, with at most a linear number of moves to collect each chunk. Each incoming chunk forms a contiguous block in the circular order of B, with its upper half at the top and lower half at the bottom. Pulling the largest rank from the current block and keeping the new top at its successor keeps each extraction within O(√n) rotations. Complex uses at most 2n moves per bit and O(log n) bits. The two linked stacks use O(n) storage in total. Rank assignment and disorder measurement scan pairs without emitting moves. The thresholds follow the subject's prescribed regimes, progressing from the baseline at low disorder to radix sorting at high disorder.

For inputs of up to five numbers, all strategies share a small sort. Two numbers need at most one swap. Three numbers need at most one rotation and one swap. For four or five numbers, the small sort temporarily moves minima to B and returns them after sorting the remainder. The benchmark labels the selected strategy even when it uses this shared base case.

## Author

Personal GitHub copy maintained by **ahailu**.

## Resources

- 42 `push_swap` subject, version 1.2, for stack operations, strategy requirements, and benchmarks.
- [42 Norminette](https://github.com/42School/norminette) for style checks.
- For C pointer basics and dereferencing, see [W3Schools C Pointers](https://www.w3schools.com/c/c_pointers.php).
- For grouping fields in stack and node types, see [W3Schools C Structures](https://www.w3schools.com/c/c_structs.php).
- For a worked example of stable, least-significant-digit passes, see [NIST’s radix sort reference](https://xlinux.nist.gov/dads/HTML/radixsort.html).
- To replay and inspect stack moves in a browser, use the [Push Swap Visualizer](https://push-swap-visualizer.vercel.app/).

AI tools helped me understand C pointers, linked lists, and sorting strategies. They also assisted with implementation, review, testing, and documentation.
