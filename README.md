# push_swap

`push_swap` sorts unique signed 32-bit integers using the two-stack operations
`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, and `rrr`.

## Build

```sh
make
```

## Usage

```sh
./push_swap 3 2 1
./push_swap "3 2 1"
./push_swap --simple 3 2 1
./push_swap --medium 3 2 1
./push_swap --complex 3 2 1
./push_swap --adaptive --bench 3 2 1
```

The default adaptive strategy uses a dedicated routine for up to five values
and an LIS-preserving greedy insertion strategy for larger lists. `--simple`,
`--medium`, and `--complex` select selection sort, LIS insertion, and binary
radix sorting. `--bench` writes the selected strategy, initial disorder ratio,
and operation count to standard error. Standard output stays suitable for a
checker.

Invalid integers, values outside the `int` range, duplicate values, unknown
options, and conflicting strategy options print `Error` to standard error.
