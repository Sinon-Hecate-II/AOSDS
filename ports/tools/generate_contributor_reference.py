#!/usr/bin/env python3
"""Generate navigable, lexical C source references for the contributor guides.

Not a C parser: no macro expansion, conditional compilation or semantic inference.
Preserve physical line numbers, report definitions and selected declarations.
Only source files explicitly listed in docs/contributors/reference-files.json are read.
"""
import bisect
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
DOCS = ROOT / 'docs/contributors'
OUT = DOCS / 'source'
MASK = re.compile(r'//[^\n]*|/\*[\s\S]*?\*/|"(?:\\[\s\S]|[^"\\])*"|\'(?:\\[\s\S]|[^\'\\])*\'|^[ \t]*#[^\n]*(?:\\\n[^\n]*)*', re.M)
# Recognise conventional C declarations at the start of a statement. Deliberately
# exclude control flow, assignments and return expressions; unknown typedefs may
# still be missed. Static arrays with initialisers are summarised, not reproduced.
TYPE = r'(?:const\s+|volatile\s+|static\s+|extern\s+|register\s+|inline\s+|_Thread_local\s+)*(?:unsigned(?:\s+(?:int|long|short|char))?|signed(?:\s+(?:int|long|short|char))?|(?:struct|enum|union)\s+\w+|(?:void|char|short|long|int|float|double|bool|size_t|ssize_t|intptr_t|uintptr_t|FILE|[us](?:8|16|32|64)|u?int(?:8|16|32|64)_t|[A-Z]\w*))'
FUNC = re.compile(r'(?m)^[ \t]*(' + TYPE + r'(?:\s|\*)+)([A-Za-z_]\w*)\s*\(([^;{}]*?)\)\s*\{')
DECL = re.compile(r'(?m)(?<!\w)(?:^|(?<=[;{]))[ \t]*(' + TYPE + r'(?:\s|\*)+)([A-Za-z_]\w*)\s*(?=[\[=,;:])')
CALL = re.compile(r'\b([A-Za-z_]\w*)\s*\(')
KEYWORDS = {'if','for','while','switch','sizeof','return','defined','_Static_assert','do','assert'}

def mask_source(text):
    return MASK.sub(lambda m: re.sub(r'[^\n]', ' ', m.group()), text)

def compact(s, limit=155):
    s = ' '.join(s.split()).replace('|', '\\|').replace('`', "'")
    return s if len(s) <= limit else s[:limit-1] + '…'

def scan(path):
    text = (ROOT/path).read_text(encoding='utf-8', errors='replace')
    masked = mask_source(text)
    offsets = [0] + [m.end() for m in re.finditer('\n', text)]
    def line(i): return bisect.bisect_right(offsets, i)
    # Track curly nesting; initialisers, structs and function bodies all count.
    depths = [0] * (len(masked)+1)
    stack=[]; pairs={}
    for i,ch in enumerate(masked):
        depths[i+1]=depths[i]
        if ch=='{': stack.append(i); depths[i+1]+=1
        elif ch=='}':
            if stack: pairs[stack.pop()]=i
            depths[i+1]=max(0,depths[i+1]-1)
    funcs=[]
    for m in FUNC.finditer(masked):
        start=m.start(1); op=m.end()-1
        if depths[start]!=0 or op not in pairs: continue
        end=pairs[op]; body=masked[op+1:end]
        calls=list(dict.fromkeys(n for n in CALL.findall(body) if n not in KEYWORDS and n!=m.group(2)))
        funcs.append({'name':m.group(2),'start':line(start),'end':line(end),'signature':compact(text[start:op]),'calls':calls[:18],'op':op,'endpos':end})
    state=[]; locals_by={f['name']:[] for f in funcs}; seen=set()
    # Declaration snippets stop at '=' or '{', avoiding bulk original tables.
    for m in DECL.finditer(masked):
        start=m.start(1); name=m.group(2); depth=depths[start]
        if (line(start),name) in seen: continue
        seen.add((line(start),name))
        end=m.end(2)
        # Include array dimensions where present.
        arr=re.match(r'(?:\s*\[[^\]\n]*\])+',masked[end:])
        if arr: end+=arr.end()
        snippet=compact(text[start:end])
        if depth==0:
            # Record all declarators on the same physical line when reasonable.
            # Initialisers may contain commas, so retain only the source excerpt;
            # don't invent a symbol list from expressions.
            excerpt=text[start:text.find('\n',start) if '\n' in text[start:] else len(text)]
            state.append((line(start),snippet,compact(excerpt)))
        else:
            for f in funcs:
                if f['op']<start<f['endpos']:
                    locals_by[f['name']].append((line(start),snippet));break
    return funcs,state,locals_by,len(text.splitlines())

def render(path):
    funcs,state,locals_by,nlines=scan(path)
    def link(a,b=None): return f'[{a}' + (f'–{b}' if b and b!=a else '') + f'](../../../{path}#L{a}' + (f'-L{b}' if b and b!=a else '') + ')'
    result=[f'# `{path}`', '', '[Source index](README.md) · [Contributor guides](../README.md)', '', f'[Open source](../../../{path}) · {nlines} lines.', '', 'Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.', '', '## Definitions', '']
    if funcs:
        result+=['| Definition | Source lines | Call names (first 18, if any) |','|---|---|---|']
        for f in funcs:
            result.append(f"| `{f['signature']}` | {link(f['start'],f['end'])} | "+ (', '.join('`'+c+'`' for c in f['calls']) or '—')+' |')
    else: result+=['No conventional function definition matched. This file may primarily contain types, macros, declarations or nonstandard syntax; open the original source.']
    result+=['','## File-scope declaration landmarks','', 'The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.','']
    if state:
        result+=['| Declaration | Line | Source excerpt |','|---|---|---|']
        for ln,s,ex in state: result.append(f'| `{s}` | {link(ln)} | `{ex}` |')
    else: result+=['No conventional file-scope declaration matched.']
    # Local landmarks are useful for the smaller menu functions; avoid dumping
    # thousands of locals for unrelated runtime sources. Limit by function, not
    # by arbitrary line count. The original source link covers every body line.
    result+=['','## Selected local variable landmarks','', 'These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.','']
    anylocal=False
    for f in funcs:
        ls=locals_by[f['name']]
        if not ls: continue
        anylocal=True
        result.append(f"- `{f['name']}` ({link(f['start'],f['end'])}): "+'; '.join(f'`{s}` ({link(ln)})' for ln,s in ls[:18])+ (f'; +{len(ls)-18} more candidates in source' if len(ls)>18 else ''))
    if not anylocal: result+=['No local declaration candidates matched.']
    return '\n'.join(result)+'\n',len(funcs),len(state),sum(map(len,locals_by.values()))

def main():
    paths=json.loads((DOCS/'reference-files.json').read_text())
    OUT.mkdir(exist_ok=True)
    entries=[]; totals=[0,0,0]
    for p in paths:
        path=Path(p)
        if path.is_absolute() or '..' in path.parts or not (ROOT/path).is_file(): raise SystemExit(f'Invalid reference source: {p}')
        name=p.replace('/','__')+'.md'
        output,*counts=render(p)
        (OUT/name).write_text(output, encoding='utf-8')
        entries.append(f'| [`{p}`]({name}) | {counts[0]} | {counts[1]} | {counts[2]} |')
        totals=[a+b for a,b in zip(totals,counts)]
    idx=['# Generated source reference index','','[Contributor guides](../README.md)','','Regenerate with `python3 ports/tools/generate_contributor_reference.py`. Counts are lexical matches, not verified function totals; preprocessor branches and unusual formatting may be missed. Read the original source for semantics.','','| Source file | Definition landmarks | File-scope landmarks | Local declaration candidates |','|---|---:|---:|---:|',*entries,'',f'Total: {len(paths)} files; {totals[0]} definition landmarks; {totals[1]} file-scope landmarks; {totals[2]} local declaration candidates.','']
    (OUT/'README.md').write_text('\n'.join(idx),encoding='utf-8')
    print(f'{len(paths)} files, {totals} landmarks')
if __name__=='__main__': main()
