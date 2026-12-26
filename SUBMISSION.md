# Submission: Erdős problem #109 — exact finite sumset-free maxima

David Balsa <davidbp87@gmail.com>

Problem #109 (Erdős sumset conjecture) is solved: every set of positive
upper density contains B+C with B,C infinite (Moreira–Richter–Robertson,
Annals 2019). This is a finite partial result only, not a new solution
and not prize-eligible.

For k=2,3 let F_k(N) be the largest |A|, A ⊆ {1,…,N}, containing no
B+C ⊆ A with |B|=|C|=k, B,C sets of positive integers. Exactly:
F_2(N) for N=4..26 is 3,4,4,4,5,5,5,5,5,6,6,6,6,6,6,7,7,7,7,7,7,7,7;
F_3(N) for N=4..22 is 4,5,5,6,7,7,8,8,9,9,9,10,10,11,11,11,12,12,12.
Maximiser counts and witnesses are tabulated (e.g. F_2(26)=7, 3380
maximisers; F_3(22)=12, 1454 maximisers).

Method: C branch-and-bound over forbidden-configuration bitmasks;
independent Python brute force over all subsets for N≤18 agrees on values
and maximiser counts; witnesses and configuration counts rechecked for
all rows; negative controls pass (logs/verify.log).

Intended repository (not yet created): erdos-109-finite-sumset-maxima.
Reproduce with ./run.sh.

Novelty caveat: searches on 26 December 2026 (OEIS by description and
value sequence incl. b-files/Links; Zenodo/DataCite; Erdős Problem a Day)
located no matching finite table and no December 2026 submission on #109.
Dated search only, not a proof of priority.

Disclosure: produced with Muse Spark 1.3 (AI), authorised by David
Balsa, who did not personally check the mathematics. Not peer reviewed.
David Balsa consents to publication. Finite partial result only.

Signed: David Balsa
