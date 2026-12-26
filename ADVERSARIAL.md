# Adversarial review — #109
- Definition trap: B,C positive integers, not required ⊆A, only B+C⊆A.
  Code generates B,C ⊆[1,N-1] (sums ≤N forces this) and deduplicates
  configurations; verifier regenerates identically by combinations.
- Branch-and-bound pruning: include-branch rejected only if a config
  containing the new element completes; bound sz+pos<best is safe
  (pos elements remain). Maximiser counting: leaves counted once;
  brute force N≤18 confirms counts, not just values.
- Witness in table is the last maximiser found (descending order), checked
  configuration-free independently.
- Negative controls: full interval contains a config; tampered F rejected.
- Residual risk: rows N>18 (k=2) / N>18 (k=3) rely on C code + witness +
  config-count regeneration, not full brute force. Declared in README.
