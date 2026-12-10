import json, re
exec(open('rank.py').read().split('rows = []')[0])        # reuse bound()
S = json.load(open('sun.json'))
expo = r'2\^|3\^|4\^|5\^|6\^|8\^|10\^[a-z]|Fibonacci|tribonacci|Lucas|Pell|Catalan|binomial\(2|C\(2|factorial|[a-z]!|Bell|A000045|A000073|A000032|A000129|A000108|A000984|A000079|A000244|A000302|A001045|A000110|A000142|A000225|A000051'
for s in S:
    if s['bench']: continue
    c, n = s['comments'], s['name']
    if re.search(r'is false|counterexample|disprove|is not true|fails for', c, re.I): continue
    if not re.search(r'a\(n\)\s*>\s*0|a\(n\)\s*>=\s*1|a\(n\) is positive', c): continue
    if not re.search(r'number of|ways', n, re.I): continue
    if not re.search(expo, n): continue
    b = bound(c)
    print(f"{s['A']} bound={(b or 0):8.2g} | {n[:170]}")
