# Conjecture project: status and handoff

> **IMPORTANT (16 Dec 2026): DO NOT SUBMIT THE CURRENT GRAFFITI PAPER.** The AI Village project (gitlab.com/ai-village-agents/village/graffiti-verification; their README was checked on 16 Dec) refuted 768, 770, 842, 848, 849, 850, 855, 858, 862, 876, 886 and 878 in Aug–Sep 2026, before us. **Genuinely new graph results: WOWII 402, WoW 859 (IPR C140; they scanned it clean to C80) and WoW 777 (20-vertex counterexample plus a proved infinite family; they judged it 'probably true').** A short paper on 777 + 859 would be honest and new. **Before any new Graffiti/WoW target, check their README first (Benjamin has a downloaded copy).**

*Last updated: 16 Dec 2026. Owner: Benjamin Senk (UL FMF). The work was done with Claude (Anthropic) in one long chat.*

Use this file to resume the project in a new chat, or to remember where everything stands. The resume prompt is at the bottom.

---

## 1. Results: 19 disproved conjectures

Each is in its own folder in this repo, with a README, code, data and an independent certification script.

### Number theory: Zhi-Wei Sun's OEIS conjectures (7)

| Sequence | Result | Folder |
|---|---|---|
| A302982 | false; smallest counterexample 558556427 (200 counterexamples ≤ 4·10^10) | chapter-07-fragile-families |
| A302984 | false; 9 counterexamples ≤ 4·10^10, all ≡ 79 (mod 400) | chapter-07-fragile-families |
| A262985 | false at 4570188846 and 17923456860 | chapter-08-shape-scan |
| A231555 (claim in comments) | x + F(y) prime is false at n = 2500 | chapter-09-cubic-families |
| A263020 | false at 2933100 and 127857339; the a(n) = 1 list is incomplete | chapter-10-prime-counting-pairs |
| A263107 | false at 5 values ≤ 10^9; the a(n) = 1 list is incomplete | chapter-10-prime-counting-pairs |
| A263100 (iii) | false at 4 values ≤ 10^9 | chapter-10-prime-counting-pairs |

There are also two small errata (A390795: a(78) = 1; A232174: a(66) = 1) and many verification bounds (chapters 1–6 and 11).

### Graph theory (12)

| Conjecture | Smallest counterexample | Folder |
|---|---|---|
| WOWII 402 (Graffiti.pc) | 11 vertices; infinite family with an unbounded gap | graph-theory/chapter-01-wowii-402 |
| WoW 842 (fullerenes) | tetrahedral C28 | graph-theory/chapter-02-graffiti-fullerenes |
| WoW 848 | C102 (a unique IPR isomer) | 〃 |
| WoW 849 | C76 (C54 under the lenient reading) | 〃 |
| WoW 850 (cubic, girth 5) | 18 vertices | 〃 |
| WoW 855 | C54 | 〃 |
| WoW 858 | C50 | 〃 |
| WoW 859 | IPR C140 | 〃 |
| WoW 862 (IPR) | IPR C84 | 〃 |
| WoW 770 (cubic) | 18 vertices | graph-theory/chapter-03-regular-triangle-free |
| WoW 768 (cubic) | 16 vertices (α = 7 < 29/4) | graph-theory/chapter-04-cubic-horizontal |
| WoW 876 (regular triangle-free) | 15 vertices (Fajtlowicz suspected it false for d = 4) | 〃 |
| WoW 886 (regular triangle-free) | 13 vertices | 〃 |

"WoW" means Fajtlowicz's *Written on the Wall* (July 2004 version) and "WOWII" means DeLaViña's *Written on the Wall II*. A draft paper on the fullerene and regular-graph results (11 conjectures: 842, 848, 849, 850, 855, 858, 859, 862, 770, 876, 886) is in `graph-theory/chapter-02-graffiti-fullerenes/paper/` (LaTeX + PDF).

---

## 2. Pending, and what to do

| Item | Status | Next action |
|---|---|---|
| **OEIS A302982** | Submitted, under review (editors Joerg Arndt and Michel Marcus commented; the link order was fixed) | Wait for approval |
| **OEIS: the other 6 disproofs + 3 optional corrections** | Texts ready in `OEIS_submissions.md` (sent in the chat) | Submit one at a time as the draft limit allows. Order: A302984, A262985, A263020, A263107, A263100, A231555, then A390795, A232174, A157237 |
| **Formal Conjectures PR #10214** (WOWII 402 refuted; issue #10209) | All checks pass (Lean build OK); approved by contributor bocowgill; "formal-proof" label added | Waiting for a maintainer with write access. If nothing happens by about 28 Dec, post a short polite comment asking whether anything else is needed. Don't push new commits |
| **Email to E. DeLaViña** (WOWII 402) | Sent 11 Dec; auto-reply said she would be back 14 Dec | Wait. If she replies, bring the reply to Claude |
| **Email to P. W. Fowler** (Sheffield; fullerenes) | **Replied 14 Dec: "I am not aware of any other work on the three conjectures 858, 855, 849."** (Strong evidence of novelty; he co-wrote the 2001 chapter.) Benjamin sent a short thank-you; thread closed | He is not cited in the paper (no permission asked). Don't email him again unless there is a real reason |
| **Paper** | Draft ready, 11 conjectures (770, 876, 886 added 14 Dec), 4 pages | (a) Add your email (TODO in the .tex). (b) Show it to a graph-theory professor at FMF for feedback and an arXiv endorsement (math.CO), and ask about a journal (e.g. *Ars Mathematica Contemporanea*). Disclose the AI assistance |

---

## 3. What was tried and came up empty (don't repeat)

* **Sun's OEIS "a(n) > 0" conjectures:** the fragile ones are exhausted. All 618 OEIS representation conjectures were scanned.
* **Empirical recurrences and closed forms in the OEIS versus their b-files:** 11,258 parsed and 1,235 checked. The only failures were already recorded.
* **TxGraffiti (4 conjectures in Davila–Brimkov–Pepper 2025):** two were already refuted by others in 2026; the other two hold up to 10 vertices.
* **WOWII (Formal Conjectures, 25 other open conjectures):** these hold up to 10 vertices. 389a and 394 broke, but others had already claimed them. Many people with AI tools are sweeping this list.
* **WoW spectral conjectures:** attacked by Roucairol (2024) and Kimura (2026).
* **WoW 105:** proved by Aouchiche–Caporossi–Hansen under the max − min reading of "range". It fails only under the distinct-values reading (a 16-vertex tree), so it is not claimed.
* **WoW 843:** follows from Faria–Klein–Stehlík (2012). **844:** garbled. **861:** fails only for C60, by 0.019, probably a rounded constant. **889:** a rounding question for K₅,₅.
* **Chemical graph theory (MATCH):** the newest conjecture (second Zagreb spectral radius of unicyclic graphs) holds up to 16 vertices; this field is resolved quickly by others.
* **Combinatorics (OEIS coincidences, 50 pairs):** all agree over their full b-files.
* **Combinatorial game theory:** Fibonachos A382814 holds to 10^8; the Bouton numbers formula A363166 holds to 20,000; .404 (A394752) was already checked to 250,000 by Irvine; the pebbling game A346401 is too expensive to extend.

---

## 4. Working standards (keep these)

* Check novelty three ways: the local or live source, the live web page, and a literature search. Never claim "new" from a cached page (an early mistake with A157225 taught this).
* Run controls first: rediscover known counterexamples or reproduce known counts.
* Certify independently, with separate code and exact arithmetic where possible (exact inertia over ℚ, brute force, explicit witnesses).
* Be explicit about readings when a statement is ambiguous, and claim nothing doubtful.
* Never move existing chapter folders, because OEIS drafts link to them.
* Disclose the AI assistance in emails and papers.

## 5. Technical notes

* Repo: github.com/benjaminsenk/conjectures. Claude pushes through the GitHub app connection (commit author "Claude"); attribution lines are in the commit messages.
* Allowed network domains include oeis.org (Settings → Capabilities). Other sites must be added there when needed.
* Tools used: nauty (geng, gentreeg, labelg; built from the pynauty source), buckygen (from the github.com/evanberkowitz/buckygen mirror; counts validated), CBC via pulp<3, numpy and networkx.
* Fajtlowicz's WoW text: `wow-july2004.pdf` in github.com/RoucairolMilo/refutation-cocoon2022. Its text layer is TeX-glyph-encoded (decode /XY as (X−'A')·36 + base36(Y)), so check unclear formulas against the rendered page images.

---

## 6. Next directions (agreed)

* A **new chat** for other fields: public record tables (codetables.de, the La Jolla Covering Repository, Packomania, the Cambridge Cluster Database). There is a separate starting prompt for it.
* Come back to **this project** when the OEIS, the pull request or the emails move.

---

## 7. Resume prompt (paste into a new chat to continue this project)

```
I'm Benjamin Senk (student, UL FMF). With Claude I disproved published conjectures: 7 number theory (Zhi-Wei Sun, OEIS) and 3 graph theory that were new (WOWII 402, WoW 777, WoW 859), plus 12 graph-theory rediscoveries of AI Village results ( from Graffiti's "Written on the Wall" lists). Everything is in my GitHub repo benjaminsenk/conjectures. Please clone it and read PROJECT_STATUS.md first: it lists all results, pending items (OEIS submissions, Formal Conjectures PR #10214, emails to DeLaViña and Fowler, a draft paper), what was already tried, and our working standards. Then help me with: <WHAT I NEED NOW, e.g. "Fowler replied, here is his email: ...">.
```
