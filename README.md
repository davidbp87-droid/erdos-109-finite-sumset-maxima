# Erdős problem #109 — exact finite sumset-free maxima F_k(N), k=2,3

Finite partial result. Not a complete solution; nothing prize-eligible.
The problem itself is **solved**: every A ⊆ N of positive upper density
contains B+C with B,C infinite (Moreira–Richter–Robertson, Annals 2019).
This package is a finite shadow, not a new proof of that theorem, and no
priority is claimed for the finite values.

## Definition
For k ∈ {2,3} and N ≥ 4, F_k(N) is the largest |A| over A ⊆ {1,…,N}
containing no sumset B+C ⊆ A with B,C sets of positive integers,
|B|=|C|=k. (B,C need not lie in A; only B+C ⊆ A is required.)

## Result (exact, `data/table.txt`)
- k=2, N=4..26: F = 3,4,4,4,5,5,5,5,5,6,6,6,6,6,6,7,7,7,7,7,7,7,7
  (N=4 first). E.g. F_2(26)=7 with 3380 maximisers, witness
  {1,6,14,19,23,25,26}.
- k=3, N=4..22: F = 4,5,5,6,7,7,8,8,9,9,9,10,10,11,11,11,12,12,12.
  E.g. F_3(22)=12 with 1454 maximisers.
Maximiser counts and a witness for every row are in the table.

## Method
C branch-and-bound (`code/sumset109.c`, run under `nice -n 10`):
all distinct forbidden configurations B+C (bitmasks) are generated, then
elements are decided in decreasing order, pruning when a configuration
completes or the bound cannot reach the incumbent; maximisers are counted.
Independent Python verification (`code/verify.py`): brute force over all
subsets for N ≤ 18 (both k) agrees on F and maximiser counts; every table
witness is checked configuration-free and every configuration count is
regenerated; negative controls included. See `logs/verify.log`,
`ADVERSARIAL.md`.

## Novelty check (2026-12-26, before and after computing)
OEIS searched by description and by the k=2 value sequence
(3,4,4,4,5,5,5,5,5,6,…), including b-files/Links of returned sequences:
no matching sequence located. Zenodo/DataCite and Erdős Problem a Day
searched by problem number/topic for December 2026 submissions: no
submission on #109 located (the board lists #109 as proved, MRR19).
Negative searches are not a priority proof; the finite table may well be
known or derivable elsewhere.

Reproduce: `./run.sh` (compiles C, reruns table, runs Python verifier).

## Reviewer note (Erdős Problem a Day review, 2026-12-27, submission drh8hw: VERIFIED)

The reviewer notes F₂(N) = 1 + the maximum Sidon set size in N−1
consecutive integers (proof in the review), so the k = 2 table follows
from known optimal Golomb rulers (OEIS A003022) and reaches much
further; the k = 3 column is the part to extend, and the reviewer
obtained F₃(N) = 13, 13, 13, 14 for N = 23..26. The Golomb-ruler
relation and the N = 23..26 values are the reviewer's (2026-12-27),
cited here, not claimed as computed in this package. Still
finite/partial, no prize.
