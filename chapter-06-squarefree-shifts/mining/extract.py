import os, re, json, glob
bench = {v['oeis_id'] for v in json.load(open('LeanOpenProblems-results/metadata/oeis/conjectures.json')).values()}
out = []
for f in glob.glob('oeisdata/seq/A*/A*.seq'):
    t = open(f, encoding='utf-8', errors='replace').read()
    if not re.search(r'^%A A\d+ _Zhi-Wei Sun_', t, re.M): continue
    A = os.path.basename(f)[:-4]
    lines = t.splitlines()
    g = lambda k: [l[len(A)+4:] for l in lines if l.startswith('%' + k + ' ')]
    name = ' '.join(g('N')); com = '\n'.join(g('C')); kw = ' '.join(g('K'))
    if not re.search(r'onjecture', com + name): continue
    out.append(dict(A=A, name=name, comments=com, keywords=kw, bench=A in bench,
                    data=','.join(x.strip() for k in 'STU' for x in g(k)), offset=' '.join(g('O')), prog='\n'.join(g('t')+g('o'))))
json.dump(out, open('sun.json', 'w'))
print(len(out), 'Sun conjecture sequences;', sum(o['bench'] for o in out), 'in the 492-list')
