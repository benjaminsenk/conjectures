import json, re, math
S = json.load(open('sun.json'))
def bound(c):
    best = None
    for m in re.finditer(r'(?:verified|checked)[^.]{0,120}?(?:<=|<|up to|below|less than|for all n =? ?[\d.]+ ?(?:\.\.|to|-)|n ?= ?\d+ ?\.\. ?|\.\.)\s*((?:\d+(?:\.\d+)?\s*\*\s*)?10\s*\^\s*\{?(\d+)\}?|\d[\d,]{3,})', c):
        txt = m.group(1).replace(',', '').replace(' ', '')
        mm = re.match(r'(?:([\d.]+)\*)?10\^\{?(\d+)', txt)
        v = (float(mm.group(1) or 1) * 10 ** int(mm.group(2))) if mm else float(txt)
        best = max(best or 0, v)
    return best
rows = []
for s in S:
    if s['bench']: continue
    c = s['comments']
    if re.search(r'is false|counterexample|disprove|is not true|fails for', c, re.I): continue
    if not re.search(r'a\(n\)\s*>\s*0|a\(n\)\s*>=\s*1|a\(n\) is positive|a\(n\) > 0', c): continue
    try: d = [int(x) for x in s['data'].split(',') if x.strip()]
    except: continue
    if len(d) < 40: continue
    tail = d[-20:]; mean = sum(tail) / 20
    b = bound(c)
    rows.append((mean, b or 0, s['A'], s['name'][:150]))
rows.sort()
print(len(rows), 'candidates (open a(n)>0 conjectures outside the 492)')
for mean, b, A, name in rows[:70]:
    print(f'{A} mean_tail={mean:5.1f} bound={b:9.2g} | {name}')
