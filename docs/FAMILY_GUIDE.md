# Functional guide

Bitvanta's 30 public functions form these practical groups:

## Bit fields and bitsets

Bit insertion, bit-plane extraction/insertion, width queries, run masks,
first-bit searches, and compare/swap operations support compact flags and
packed records. See the corresponding `bit_*`, `bitplane_*`, `block_*`,
`mask_*`, `bitset_*`, and `compare_swap_*` headers.

## Binary transforms and coding

Bit reversal, Gray-pointer conversion, permutation/parity, Hamming distance
and similarity, transition patterns, and bit stuffing support encoding and
data inspection. See `bitreversal_*`, `cdc_gray_pointer_*`,
`permutation_*`, `distance_hamming_*`, `hamming_*`, `bit_transition.h`, and
`bitstuff_*`.

## Word summaries

Byte sum, byte XOR, and nibble sum provide small fixed-width summaries. These
are not cryptographic integrity primitives.

## Pseudorandom state transitions

The PRBS and xorshift functions advance caller-supplied state. They do not
provide cryptographic security. See `prbs*` and `xorshift*` headers.

## Watchdog masks

`watchdog_task_missing_mask_u32.h` computes a missing-task mask according to
the parameters documented by its public header.

Function names above are file stems; use the `bitvanta_` prefixed callable
names in the public headers. Header contracts are authoritative for exact
input ranges and failure behavior.
