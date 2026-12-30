#!/usr/bin/env python3
"""Validator audit Gemini/Claude: UCLASS, Slot, redeclare, Bind, NativeOnInitialized."""
import pathlib, re, sys
root = pathlib.Path(__file__).resolve().parents[1]
errs = []
seen_class, seen_defs = {}, {}
for p in sorted((root / 'Source').rglob('*')):
    if p.suffix not in ('.h', '.cpp'):
        continue
    t = p.read_text(errors='ignore')
    rel = str(p.relative_to(root))
    if p.suffix == '.h':
        ls = [l.strip() for l in t.splitlines() if l.strip()]
        for i, l in enumerate(ls):
            if l.startswith('UCLASS') and not any((' class ' in x or x.startswith('class ')) for x in ls[i:i + 4]):
                errs.append(f'UCLASS tidak langsung sebelum class: {rel}')
        for m in re.finditer(r'class\s+(?:\w+_API\s+)?(U\w+|A\w+)\s*:', t):
            if m.group(1) in seen_class:
                errs.append(f'redeclare class {m.group(1)}: {rel} & {seen_class[m.group(1)]}')
            seen_class[m.group(1)] = rel
        if 'UCLASS' in t and 'GENERATED_BODY()' not in t:
            errs.append(f'UCLASS tanpa GENERATED_BODY: {rel}')
        inc = re.findall(r'#include\s+"([^"]+)"', t)
        if inc and any(i.endswith('.generated.h') for i in inc) and not inc[-1].endswith('.generated.h'):
            errs.append(f'generated.h bukan include terakhir: {rel}')
    if re.search(r'\bUCanvasPanelSlot\*\s+Slot\b', t):
        errs.append(f'variabel Slot men-shadow UWidget::Slot: {rel}')
    if '.AddDynamic(' in t or '->AddDynamic(' in t:
        errs.append(f'AddDynamic rawan bind ganda, pakai AddUniqueDynamic: {rel}')
    if 'WidgetTree->ConstructWidget' in t and 'NativeOnInitialized' not in t:
        errs.append(f'bangun WidgetTree tanpa NativeOnInitialized: {rel}')
    for m in re.finditer(r'^\s*(?:void|bool|int32|float|FString|FText)\s+(\w+::\w+)\s*\(([^)]*)\)\s*\{', t, re.M):
        sig = m.group(1) + '(' + re.sub(r'\s+', ' ', m.group(2).strip()) + ')'
        if sig in seen_defs:
            errs.append(f'redeclare definisi {sig}: {rel} & {seen_defs[sig]}')
        seen_defs[sig] = rel
print('AUDIT ERROR:', errs if errs else 'tidak ada')
sys.exit(1 if errs else 0)
