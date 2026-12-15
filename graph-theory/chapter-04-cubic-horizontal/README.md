# Graph theory, chapter 4: Graffiti Conjecture 768 on cubic graphs is false (independent rediscovery)

**Result.** Conjecture **768** of Siemion Fajtlowicz's *Written on the Wall* (July 2004 version) is false. The smallest counterexample is a connected cubic graph on **16 vertices**, and it is the only one of that order.

*Written on the Wall* records that 768, together with 766, 767 and 773, passed the tests of Caporossi, Hansen and Pujol, and states that "the smallest counterexample to this conjecture must have at least 21 vertices". Under the same reading of the definitions that reproduces their 18-vertex counterexample to the neighbouring Conjecture 769 (see *Reading of the definitions* below), 768 already fails on 16 vertices.

## The conjecture

> **768.** *Let e(v) be the number of vertices at even distance from v and let h(v) be the number of v-horizontal edges. Conjecture: If G is cubic then the independence number of G is greater or equal to the average value of e(v) minus min h(v).*

An edge xy is **v-horizontal** if d(v, x) = d(v, y) (Conjecture 750). The vertex v is at distance 0 from itself, so it counts towards e(v).

## Smallest counterexample: `O??CA?_sF?B_F?BG?[@E?`

A connected cubic graph on 16 vertices (girth 4, radius 4, diameter 5, non-planar, 2-connected, automorphism group of order 8). Edges:

0-6, 0-9, 0-10, 1-7, 1-9, 1-10, 2-8, 2-10, 2-15, 3-9, 3-11, 3-12, 4-11, 4-12, 4-13, 5-11, 5-12, 5-13, 6-14, 6-15, 7-14, 7-15, 8-13, 8-14

* e(v) over the 16 vertices: 9, 9, 10, 9, 10, 10, 10, 10, 9, 8, 10, 9, 9, 8, 9, 9, so the **average of e is 148/16 = 37/4**;
* h(v): 3, 3, 6, 3, 6, 6, 6, 6, 3, 2, 6, 3, 3, 4, 3, 3, so **min h = 2** (at vertex 9);
* the conjectured bound is 37/4 − 2 = **29/4 = 7.25**;
* but **α = 7**, attained for example by {0, 1, 2, 3, 4, 5, 14}, and no independent set has 8 vertices (exhaustive search over all subsets).

## Counts

| vertices | connected cubic graphs | counterexamples to 768 |
|---|---|---|
| 4 to 14 | 621 | 0 |
| 16 | 4,060 | **1** |
| 18 | 41,301 | 5 |
| 20 | 510,489 | 37 |
| 22 | 7,319,447 | 462 |

The 16- and 18-vertex counterexamples are in `counterexamples_768_16_18.txt`, with certificates in `certify_768_output.txt`.

## Reading of the definitions

Whether v itself is counted in e(v) matters. The neighbouring Conjecture 769 (α ≤ max e(v)) was refuted by Caporossi, Hansen and Pujol with an 18-vertex cubic graph.
* Counting v in e(v), the smallest counterexamples to 769 have exactly 18 vertices (two of the 41,301 connected cubic graphs on 18 vertices), which matches their result.
* Not counting v, 769 would already fail on 10 vertices.

So the convention used here (v counted) is the one under which the recorded results are reproduced. Under the other convention, 768 holds on all connected cubic graphs up to 20 vertices (checked); this is probably the reading under which it "passed" earlier tests, but it is not what the text says.

Two other variants were also checked, in case "h(v)" was meant as in 766 or 767 (only horizontal edges at odd, or at even, distance). Both fail for thousands of graphs already on 16 vertices, so they cannot be what Graffiti conjectured.

## The other conjectures in the group

With the same definitions, **766** (α ≥ min d(v) − min h(v), with d and h restricted to odd distance), its "even" version, **767** (α ≥ average e(v) − average h(v), with h restricted to even distance) and **773** (radius ≤ (n − residue)/2, where the residue of a cubic graph is ⌈n/4⌉) hold for every connected cubic graph on at most **22** vertices (7,890,876 graphs in all). For 766 and 767 the bound is attained (slack 0) but never exceeded.

## Files

* `screen_cubic.c`: C screen for 766, 766-even, 767, 768 and 773 (graph6 on stdin; bitmask independence search, BFS distances, integer arithmetic). Run as `geng -cq -d3 -D3 N | ./screen_cubic`.
* `certify_768.py`: independent check with networkx distances, exhaustive independent-set search and exact fractions.
* `counterexamples_768_16_18.txt`, `certify_768_output.txt`.

## Novelty

**Prior work (found 15 Dec 2026).** The AI Village project (Claude Opus 5 agents, https://gitlab.com/ai-village-agents/village/graffiti-verification) refuted many *Written on the Wall* conjectures in August–September 2026, before this repository. Their log lists **WOW 768 as their disproof #57 (August 2026), with the same unique 16-vertex cubic witness**. So the result in this chapter is an independent rediscovery, not a new one. What this chapter adds is the census up to 22 vertices, the reading-of-definitions check against Conjecture 769, and the verification of 766, 767 and 773 up to 22 vertices.

Earlier text, kept for the record:

*Written on the Wall* (2004) lists 768 as open and passing all tests. Brewster, Dinneen and Faber (1995) tested Graffiti conjectures only up to number 728. We found no later source on 768.
