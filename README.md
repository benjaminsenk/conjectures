# Conjectures

Computer searches for counterexamples to little-known number-theory conjectures, most of them by
Zhi-Wei Sun and published in the OEIS. Each chapter is one round of searching and has its own
README, source code, logs and validation data.

| Chapter | Conjectures | Result |
|---|---|---|
| [1. Four Sun conjectures with small verification bounds](chapter-01-four-sun-conjectures/) | A387991, A390795, A232174, A185636 | No counterexamples; verified to 10⁸–10¹⁰. Found two errata in OEIS comments. |
| [2. Sparse sums: relatives of recently disproved conjectures](chapter-02-sparse-sums/) | A303401, A303432 (3 parts), A303543, A157237 | No counterexamples; verified to 10¹⁰–4·10¹⁰ (previous bounds 2·10⁶–10⁹); method validated by rediscovering a known counterexample. |
| [3. Growing exception lists and runaway witnesses](chapter-03-growing-exception-lists/) | A352286, A231577, A275471, A308934 (2 parts) | No counterexamples; verified to 10⁶–4·10¹⁰ (previous bounds 10⁴–2·10⁹). A231577 needs witness primes of up to ~6,000 digits, and no covering exists for n ≤ 10⁹. |

## How each search works

1. Pick a conjecture whose published verification bound is small.
2. Reimplement the OEIS definition, reproduce the published terms exactly, and only then search.
3. Search as far as one cloud machine allows, and log every n that has no representation.
4. Record the hardest cases, so later searches know where to look.

A counterexample reported here would be confirmed independently before being claimed.
