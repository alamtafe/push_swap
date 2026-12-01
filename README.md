*This project has been created as partof the 42 curriculum by alamtafe, malouazz.*

# push_swap

## Description

`push_swap` is a 42/1337 algorithm project. Its goal is to sort a list of unique integers using two stacks, named **A** and **B**, and a restricted set of stack instructions.

The program receives integers as arguments and prints a sequence of instructions to standard output. When those instructions are applied to the initial stacks, stack A must be sorted in ascending order and stack B must be empty.

The project includes several sorting strategies:

- **Simple:** selection sort using the two stacks.
- **Medium:** chunk-based sorting.
- **Complex:** binary least-significant-digit (LSD) radix sort.
- **Adaptive:** chooses a strategy according to the measured disorder of the input.

The repository also contains a `checker` bonus program. It reads instructions from standard input, applies them to the stacks, and reports whether the resulting state is correctly sorted.

## Instructions

### Requirements

- A C compiler (`cc` or `clang`).
- `make`.
- A Unix-like environment.

### Compilation

Build the mandatory program:

```sh
make
```

Build the bonus checker:

```sh
make bonus
```

Remove object files:

```sh
make clean
```

Remove object files and executables:

```sh
make fclean
```

Rebuild from scratch:

```sh
make re
```

The project is compiled with:

```text
-Wall -Wextra -Werror
```

### Execution

Run the default adaptive strategy:

```sh
./push_swap 4 2 5 1 3
```

Select a strategy explicitly:

```sh
./push_swap --simple 4 2 5 1 3
./push_swap --medium 4 2 5 1 3
./push_swap --complex 4 2 5 1 3
./push_swap --adaptive 4 2 5 1 3
```

The strategy flag is optional. Without one, the program uses the adaptive strategy.

Enable benchmark information:

```sh
./push_swap --bench 4 2 5 1 3
./push_swap --adaptive --bench 4 2 5 1 3
```

Benchmark information is written to **standard error** so that the instruction stream on standard output can be piped directly into the checker.

Check the generated instructions:

```sh
./push_swap 4 2 5 1 3 | ./checker 4 2 5 1 3
```

The checker reads the instruction sequence from standard input and prints `OK` if A is sorted and B is empty; otherwise it prints `KO`. Invalid instructions produce `Error`.

### Input rules

Arguments may be provided as separate integers or as a space-separated string:

```sh
./push_swap 3 1 2
./push_swap "3 1 2"
```

The input must contain valid, unique integers within the range of a signed 32-bit integer. Invalid numbers, overflow, and duplicate values are rejected.

## Available operations

| Instruction | Effect |
|---|---|
| `sa` | Swap the first two elements of A. |
| `sb` | Swap the first two elements of B. |
| `ss` | Apply `sa` and `sb` together. |
| `pa` | Push the top element of B onto A. |
| `pb` | Push the top element of A onto B. |
| `ra` | Rotate A upward: its first element becomes its last. |
| `rb` | Rotate B upward: its first element becomes its last. |
| `rr` | Apply `ra` and `rb` together. |
| `rra` | Reverse-rotate A: its last element becomes its first. |
| `rrb` | Reverse-rotate B: its last element becomes its first. |
| `rrr` | Apply `rra` and `rrb` together. |

An operation that cannot change a stack leaves that stack unchanged.

## Algorithm design

### Rank indexing

Before sorting, each value is assigned a rank in the range `0` to `n - 1`. The rank is the number of input values smaller than that value.

For example, the values `40, -7, 12` receive ranks `2, 0, 1`.

The algorithms can therefore work with compact non-negative indices instead of the original integer values. This is especially useful for radix sort and avoids having to process the sign or magnitude of the original numbers during sorting.

The current `set_index` implementation compares each element with every other element. Its preprocessing cost is **O(n²) time** and **O(1) auxiliary space** beyond the stack.

### Disorder measurement and adaptive thresholds

The adaptive strategy measures disorder using the inversion ratio:

```text
disorder = inverted_pairs / all_pairs
```

A pair is inverted when an earlier element is greater than a later element. The ratio is between `0` (already sorted) and `1` (reverse sorted).

The current dispatch thresholds are:

| Disorder ratio | Adaptive choice | Reason for the heuristic |
|---|---|---|
| `0` | No sorting instructions | The input is already sorted. |
| Greater than `0` and less than `0.20` | Simple selection strategy | A low inversion ratio means relatively few pairs are out of order; the simple strategy is used for this low-disorder regime. |
| `0.20` to less than `0.50` | Chunk strategy | Dividing the rank range into groups provides a middle-ground approach between repeatedly selecting the minimum and processing every bit. |
| `0.50` or greater | Binary radix strategy | Radix sorting is independent of the original value distribution and gives a predictable instruction-count upper bound. |

These values (`0.20` and `0.50`) are **implementation heuristics**, not universal mathematical cut-offs. They are intended to separate low-, medium-, and high-disorder inputs. Their practical quality should be evaluated by running the benchmark on representative random, sorted, nearly sorted, and reverse-sorted inputs.

The disorder calculation itself examines every pair, so it costs **O(n²) time** and **O(1) auxiliary space**.

### Simple strategy: selection sort

The simple strategy repeatedly finds the smallest value remaining in A, rotates it to the top, and pushes it to B. Once the remaining part of A is ordered, the elements stored in B are pushed back to A.

This approach is easy to reason about and works naturally with the two-stack instruction set. Finding the minimum and moving it to the top may require a linear number of operations for each selected value.

- **Push_swap instruction complexity:** O(n²).
- **Auxiliary stack space:** O(n).

The quadratic instruction count comes from repeatedly processing the remaining elements. In the worst case, each selection can require rotations proportional to the size of the unsorted part of A.

### Medium Strategy: Chunk-Based Sort — 

For medium-complexity inputs (`--medium`), this project implements a **Chunk Sort** algorithm (`chunk_sort` in `medium.c`) with an overall complexity of **`O(n√n)`** (`O(n * sqrt(n))`).

#### 1. Chunk Partitioning (`calculate_chunk`)
The input of size `n` is divided into `k ≈ √n` contiguous index chunks (tuned to `k = 5` for `n = 100` and `k = 10` for `n = 500`), so each chunk contains roughly `chunk_size ≈ √n` elements.

#### 2. Pushing Chunks from Stack A to Stack B (`push_chunks`)
In `push_chunks`, Stack A is scanned once per chunk to push all elements within the current `[min, max]` index window. Elements below the chunk midpoint (`index <= mid`) are rotated to the bottom of Stack B (`rb` or `rr`), keeping larger values near the top of B and smaller values near the bottom.

- **Cost per single element in a chunk:** When chunk elements are spread across Stack A, there are `(n - √n) / √n = √n - 1` non-chunk elements between targets, requiring about `√n - 1` rotations per element.
- **Cost for one entire chunk range:** Pushing all `√n` elements of a chunk takes `√n * (√n - 1) = n - √n` rotations (or roughly `(n - chunk_size) / 2` to `n` rotations depending on clustering), which is `O(n)` operations per chunk.
- **Total Phase 1 cost:** Across all `√n` chunks, pushing every element to Stack B takes `√n * O(n) = O(n√n)` operations.

#### 3. Retrieving Elements from Stack B to Stack A (`back_to_a`)
In `back_to_a`, elements are returned to Stack A in descending index order (`max` down to `0`).

- Because each chunk of size `≈ √n` was split around its median in Stack B, the target maximum element sits near either the top or the bottom of Stack B.
- `mov_max_to_top_index` selects the shorter rotation direction (`rb` vs. `rrb`), so the worst-case retrieval distance for **one element** is `(√n) / 2`.
- *(If `max - 1` is encountered before `max`, it is pushed early and swapped in Stack A using `sa`, saving an extra rotation pass.)*
- **Total Phase 2 cost:** Retrieving all `n` elements takes `n * (√n / 2) = O(n√n)` operations.

#### 4. Total Complexity Justification
In Big-O notation, constant factors are dropped (`2 * n√n` simplifies to `O(n√n)`):
- **Phase 1 (A -> B):** `O(n√n)`
- **Phase 2 (B -> A):** `O(n√n)`
- **Overall Complexity:** `O(n√n) + O(n√n) = O(n√n)`


### Complexity summary

- **Push_swap instruction complexity:** O(n√n).
- **Auxiliary stack space:** O(n), because elements are temporarily stored in B.

**Complexity justification (Push_swap instruction model):**

For general input sizes, the number of chunks is approximately √n.

During chunk processing, the algorithm may need to rotate through A to find values belonging to the active chunk. A scan can require up to O(n) rotations. Repeating this work across approximately √n chunks gives an O(n√n) upper bound for the chunk-processing phase.

The elements are also arranged in B using rotations to make the retrieval phase more efficient. The retrieval phase is important to the total complexity: it must also stay within O(n√n) operations for the complete strategy to have an O(n√n) instruction bound.

- **Push_swap instruction complexity:** O(n√n), provided the complete retrieval phase remains within this bound.
- **Auxiliary stack space:** O(n), because elements are temporarily stored in B.

### Complex strategy: binary LSD radix sort

The complex strategy uses the ranks assigned during preprocessing and processes their binary representation from the least significant bit (LSB) to the most significant bit (MSB).

For each bit position:

1. Inspect the elements in A.
2. If the current bit is `1`, rotate the element to the bottom of A using `ra`.
3. If the current bit is `0`, push the element to B using `pb`.
4. Push all elements from B back to A using `pa`.
5. Continue with the next bit position.

The number of passes is the number of bits required to represent the largest rank, which is `ceil(log₂(n))` for `n > 1`.

**Complexity justification (Push_swap instruction model):**

Each pass processes all `n` elements. During the inspection phase, every element generates exactly one operation: either `ra` or `pb`.

After the inspection phase, all elements stored in B are pushed back to A using `pa`. This requires at most `n` additional operations.

Therefore, each bit pass generates at most `2n` operations.

Since the algorithm performs `ceil(log₂(n))` passes, the total number of operations is bounded by:

\[
2n \cdot \lceil \log_2(n) \rceil
\]

Therefore:

- **Push_swap instruction complexity:** O(n log n).
- **Auxiliary stack space:** O(n), because B can temporarily hold up to `n` elements.

### Small inputs and already-sorted inputs

The dispatcher has a dedicated three-element sorting routine. It uses rotations and a swap to sort the three possible positions in at most two instructions.

The dispatcher also invokes the selection routine when the input contains five elements. The strategy-specific dispatch follows this small-input handling in the current implementation; when changing this code, preserve the small-input instruction limits and verify every explicit strategy.

An already-sorted input is detected through the disorder ratio and returns without printing sorting instructions.

### Complexity summary

The following table describes the sorting strategies in the **Push_swap instruction model**. Complexity refers to the number of emitted stack operations, not CPU execution time.

| Technique | Push_swap instruction complexity | Auxiliary stack space |
|---|---:|---:|
| Simple selection | O(n²) | O(n) |
| Chunk strategy | O(n√n), subject to the retrieval bound described above | O(n) |
| Binary LSD radix | O(n log n) | O(n) |
| Three-element routine | O(1), at most 2 instructions | O(1) |

The preprocessing steps have separate costs and should not be confused with the number of emitted Push_swap instructions:

| Preprocessing step | Time complexity | Auxiliary space |
|---|---:|---:|
| Rank indexing (`set_index`) | O(n²) | O(1) beyond the stack |
| Disorder measurement | O(n²) | O(1) |

The linked-list representation also affects actual execution time. Finding a position or traversing a linked list can require a linear traversal, even though a generated stack instruction such as `ra` or `rb` counts as one operation in the Push_swap instruction model.

## Benchmark

The `--bench` flag reports:

- The input disorder ratio.
- The selected strategy.
- The total number of operations.
- The count of each operation (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, and `rrr`).

Benchmark output goes to standard error. This keeps standard output reserved for valid Push_swap instructions.

Example:

```sh
./push_swap --bench 4 2 5 1 3
```

## Resources

### References

- Linux manual pages: `man 2 write`, `man 3 malloc`, `man 3 free`.
- [GNU Make manual](https://www.gnu.org/software/make/manual/).
- [Radix sort](https://en.wikipedia.org/wiki/Radix_sort) — overview of least-significant-digit radix sorting.
- [Sorting algorithm](https://en.wikipedia.org/wiki/Sorting_algorithm) — background on comparison-based sorting algorithms.
- [Big O notation](https://en.wikipedia.org/wiki/Big_O_notation) — asymptotic complexity notation.

### Use of AI

AI tools were used as learning and development support during this project. They were used to:

- Explain the two-stack operations, linked-list behavior, rank indexing, inversion-based disorder measurement, chunk sorting, and radix sorting.
- Help investigate bugs and reason about test results in sorting routines, the checker, memory management, and the Makefile.
- Review the project documentation requirements and assist with drafting and organizing this README.

The project code, algorithm choices, testing, and final verification remain the responsibility of the project authors. AI suggestions were treated as assistance and were checked against the implementation and project behavior.