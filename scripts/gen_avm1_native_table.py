#!/usr/bin/env python3
"""Generate the AVM1 native-object table from the FP32 decls golden.

Input: a `global_proto_decls`-format dump (ruffle-tests/tests/swfs/avm1/global_proto_decls/output.txt,
which is byte-identical to a pinned FP32 32,0,0,465 LNX capture; s30 pre-launch-oracles/native-table).
Each `Testing PATH` section lists, in Flash for..in order, every member visible after
ASSetPropFlags(obj, null, 0, 1): `  key[, own][, DONT_ENUM][, READ_ONLY], type=[t]`.

Only OWN members are facts about PATH's object (inherited ones belong to its __proto__). The flags
are those of the object's FIRST visit: the test unhides own props as it walks, and one object can
be reached through several paths (System.security.__constructor__.prototype IS Object.prototype),
so the runtime applies entries in golden order and skips an object it has already reconciled.

Output: a C include (static tables) consumed by avm1NativeTableApply() in action.c.

Usage: gen_avm1_native_table.py GOLDEN OUT.inc [--only REGEX] [--exclude REGEX]

Regenerate the committed table (byte-identical, checked s30 w2-native-table-land):
  python3 scripts/gen_avm1_native_table.py \
      ruffle-tests/tests/swfs/avm1/global_proto_decls/output.txt \
      SWFModernRuntime/include/actionmodern/avm1_native_table.inc \
      --delete-golden ruffle-tests/tests/swfs/avm1/global_proto_decls_delete/output.txt

Add the min_swf column (a second include, so the member table above does not change). D is the
SWFRecomp-CC-history dir SWFRecompDocs/plans/session30-fanout-reports/w1-local-oracles/w1-native-table:
      --min-swf-out SWFModernRuntime/include/actionmodern/avm1_native_min_swf.inc \\
      --version-dump 6=D/global_proto_decls.v6.lnx.txt --version-dump 7=D/global_proto_decls.v7.lnx.txt \\
      --version-dump 8=D/global_proto_decls.v8.lnx.txt \\
      --presence 5=C/presence.v5.lnx.pin.txt --presence 6=C/presence.v6.lnx.pin.txt \\
      --presence 9=C/presence.v9.lnx.pin.txt --presence 10=C/presence.v10.lnx.pin.txt
C is SWFRecompDocs/plans/session31-fanout-reports/w1-local-oracles/w1-version-gating in the same repo.
"""
import re, sys, argparse

# The test's `enumerated = {}` inherits Object.prototype, so `enumerated[k]` is truthy for these
# names whatever k's real attribute is: DONT_ENUM is UNOBSERVABLE for them in the golden (attr 4).
OBJ_PROTO_NAMES = {'watch', 'unwatch', 'addProperty', 'valueOf', 'toString', 'hasOwnProperty',
                   'isPrototypeOf', 'isPropertyEnumerable', 'toLocaleString', 'constructor', '__proto__'}

# READ_ONLY in the golden means "a write of 'OTHER' did not read back". For a primitive member that is
# either a real constant (Math.E) or a coercing native accessor (System.exactSettings: 'OTHER' -> true),
# and on a prototype it is a native getter whose setter no-ops for this=prototype (MovieClip.prototype.
# blendMode). Only numbers are taken as constants; the other primitive types are UNOBSERVABLE (attr 32).
RO_AMBIGUOUS_TYPES = {'boolean', 'string', 'undefined', 'null'}

TYPES = ['object', 'function', 'function with prototype', 'number', 'string', 'boolean',
         'null', 'undefined', 'movieclip']

def parse(path):
    secs, order, cur = {}, [], None
    for line in open(path, encoding='utf-8').read().split('\n'):
        if line.startswith('Testing '):
            name = line[8:]
            cur = None if name in secs else name
            if cur is not None:
                secs[cur] = []; order.append(cur)
            continue
        m = re.match(r'  (.*?)((?:, own)?(?:, DONT_ENUM)?(?:, READ_ONLY)?), type=\[(.*)\]$', line)
        if m and cur is not None:
            key, fl, t = m.group(1), m.group(2), m.group(3)
            if ', own' in fl:
                secs[cur].append((key, 'DONT_ENUM' in fl, 'READ_ONLY' in fl, t))
    return order, secs

def parse_delete(path):
    """`Testing PATH` + `  key, DONT_DELETE` lines: the members that survived `delete`."""
    out, cur = {}, None
    for line in open(path, encoding='utf-8').read().split('\n'):
        if line.startswith('Testing '):
            cur = line[8:]
            out.setdefault(cur, set())
        elif line.startswith('  ') and line.endswith(', DONT_DELETE') and cur is not None:
            out[cur].add(line[2:-len(', DONT_DELETE')])
    return out

def cstr(s):
    return '"' + s.replace('\\', '\\\\').replace('"', '\\"') + '"'

# ---- min_swf column (s31 w1-version-gating) -------------------------------------------------------
# FP32 lists a native member at every SWF version, but below the version its native table tags it with
# the member carries version-hide bits: it reads `undefined`, stays own, and a write replaces it.
# State of one member in one dump: 'live' (typeof != undefined), 'undef-rw' (undefined, a write reads
# back), 'undef-ro' (undefined, a write does not read back), 'absent' (section dumped, member not
# listed), 'n/a' (section not dumped, or its object is itself undefined at that version).
def member_states(dumps, path, key):
    out = {}
    for v, (secs, idx) in dumps.items():
        if not secs.get(path):
            out[v] = 'n/a'
        elif key not in idx[path]:
            out[v] = 'absent'
        else:
            ro, t = idx[path][key]
            out[v] = 'live' if t != 'undefined' else ('undef-ro' if ro else 'undef-rw')
    return out

def min_swf_of(st):
    """First version where the member is no longer hidden; 0 = never seen hidden.

    Hidden = `undefined` below a version where it is live, or (native accessor, `undefined` on the
    prototype at every version) writable below a version where it is not. The READ_ONLY half needs the
    accessor to be visible, so undef-ro -> undef-ro says nothing."""
    vs = sorted(v for v in st if st[v] not in ('n/a', 'absent'))
    for i, v in enumerate(vs[1:], 1):
        prev = vs[i - 1]
        if st[prev].startswith('undef') and st[v] == 'live': return prev, v
        if st[prev] == 'undef-rw' and st[v] == 'undef-ro': return prev, v
    return 0, 0

def parse_presence(path):
    """{(path, member): typeof} from a mk_gating_probe.py `presence` capture."""
    out = {}
    for line in open(path):
        m = re.match(r'\S+ (\S+): (.*)', line.rstrip('\n'))
        if not m: continue
        p = '_global' if m.group(1) == '(top)' else '_global.' + m.group(1)
        for kv in m.group(2).split(' '):
            if '=' in kv:
                k, t = kv.split('=', 1)
                out[(p, k)] = t
    return out

OBJ_MEMBERS = {'watch', 'unwatch', 'addProperty', 'valueOf', 'toString', 'hasOwnProperty', 'isPrototypeOf',
               'isPropertyEnumerable', 'toLocaleString'}

def hidden_at_5(pres, p, key):
    """Undefined at SWF5, live at SWF6, and hidden by its own tag. The members a class only inherits are
    left out: FP32 hides those through Function.prototype.__proto__ and Object.prototype."""
    if 5 not in pres or 6 not in pres or p == '_global' or p.startswith('_global.Object.'): return False
    if key in OBJ_MEMBERS and p != '_global.LoadVars.prototype': return False
    q = p[:-len('.prototype')] if p.endswith('.prototype') else p
    # `X.member` / `X.member.prototype`: a function member, reachable only where the member itself is.
    if q.split('.')[-1] in OBJ_MEMBERS | {'_listeners', 'addListener', 'removeListener'}: return False
    return pres[5].get((p, key)) == 'undefined' and pres[6].get((p, key), 'undefined') != 'undefined'

def write_min_swf(a, order, secs):
    pres = {}
    for spec in a.presence:
        v, f = spec.split('=', 1)
        pres[int(v)] = parse_presence(f)
    dumps = {}
    for spec in a.version_dump:
        v, f = spec.split('=', 1)
        dumps[int(v)] = parse(f)[1]
    dumps[15] = secs
    dumps = {v: (s, {p: {k: (ro, t) for k, _, ro, t in m} for p, m in s.items()}) for v, s in dumps.items()}
    rows, tsv = [], ['path\tmember\t' + '\t'.join('v%d' % v for v in sorted(dumps)) + '\tmin_swf']
    for p in order:
        for key, _, _, _ in secs[p]:
            st = member_states(dumps, p, key)
            lo, hi = min_swf_of(st)
            # Hidden at 8 and visible at 15: the presence captures say 9 or 10. 11 = still undefined at 10,
            # so no hide bit exists for it; only the write rule is kept.
            m = hi
            if hi > 8:
                m = 11
                for v in (10, 9):
                    if pres.get(v, {}).get((p, key), 'undefined') != 'undefined': m = v
            if not m and hidden_at_5(pres, p, key): m = 6
            # a native accessor: the write is taken while hidden, though the visible one swallows it
            opens = st[lo] == 'undef-rw' if hi else False
            if m: rows.append((p, key, m, opens))
            tsv.append('\t'.join([p, key] + [st[v] for v in sorted(dumps)] + [str(m) if m else '']))
    out = ['// GENERATED by scripts/gen_avm1_native_table.py --min-swf-out from the global_proto_decls golden and',
           '// the FP32 LNX dumps of the same bytecode at SWF ' + '/'.join(str(v) for v in sorted(dumps) if v != 15) + '. DO NOT EDIT.',
           '// Members FP32 hides below min_swf (own, reads undefined). 6, 9 and 10 come from the FP32 `presence` captures.',
           '// 11 = undefined up to SWF10, so not hidden by a version bit; the row only says that a write is taken.',
           '// opens: a write while hidden replaces the member (FP32 reads it back), whatever its READ_ONLY attribute.',
           'typedef struct { const char* path; const char* name; unsigned char min_swf; unsigned char opens; } Avm1NtMinSwf;',
           'static const Avm1NtMinSwf g_avm1nt_min_swf[] = {']
    out += ['\t{%s, %s, %d, %d},' % (cstr(p), cstr(k), m, int(w)) for p, k, m, w in rows]
    out += ['\t{0, 0, 0, 0}', '};', '']
    open(a.min_swf_out, 'w').write('\n'.join(out))
    if a.states_out: open(a.states_out, 'w').write('\n'.join(tsv) + '\n')
    print('min_swf rows=%d' % len(rows), file=sys.stderr)

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('golden'); ap.add_argument('out')
    ap.add_argument('--only'); ap.add_argument('--exclude')
    ap.add_argument('--delete-golden', help='global_proto_decls_delete output.txt: adds the DONT_DELETE column')
    ap.add_argument('--version-dump', action='append', default=[], metavar='V=FILE',
                    help='global_proto_decls dump of the same bytecode at SWF V (repeatable)')
    ap.add_argument('--min-swf-out', help='write the min_swf column (needs --version-dump)')
    ap.add_argument('--presence', action='append', default=[], metavar='V=FILE',
                    help='FP32 `presence` capture at SWF V: 5 and 6 give min_swf 6, 9 and 10 split the members above 8')
    ap.add_argument('--states-out', help='with --min-swf-out: TSV of every member state per version')
    a = ap.parse_args()
    order, secs = parse(a.golden)
    dd = parse_delete(a.delete_golden) if a.delete_golden else {}
    if a.only: order = [p for p in order if re.search(a.only, p)]
    if a.exclude: order = [p for p in order if not re.search(a.exclude, p)]
    if a.min_swf_out: write_min_swf(a, order, secs)
    out = ['// GENERATED by scripts/gen_avm1_native_table.py from ' + a.golden.split('ruffle-tests/')[-1],
           '// (Ruffle test golden, tests/tests/swfs/avm1/global_proto_decls/output.txt in ruffle-rs/ruffle)',
           '// DO NOT EDIT. One object row per `Testing PATH` section (first visit), members in FP32',
           '// for..in order. attrs: 1=DONT_ENUM 2=READ_ONLY 4=DONT_ENUM unobservable (keep ours)\n// 8=DONT_DELETE known 16=DONT_DELETE 32=READ_ONLY unobservable (keep ours); type: index into AVM1NT_T_*.', '']
    for i, t in enumerate(TYPES):
        out.append('#define AVM1NT_T_%s %d' % (re.sub(r'\W', '_', t).upper(), i))
    out += ['', 'typedef struct { const char* name; unsigned char attrs; unsigned char type; } Avm1NtMember;',
            'typedef struct { const char* path; unsigned short first; unsigned short count; } Avm1NtObject;', '',
            'static const Avm1NtMember g_avm1nt_members[] = {']
    objs, n = [], 0
    # The test deletes enableDebugConsole first, so the dump has no row for it. gnash argstest places it
    # between NaN and Function (FP32 v6 and v7).
    glob = secs.get('_global')
    if glob and not any(k == 'enableDebugConsole' for k, _, _, _ in glob):
        i = [k for k, _, _, _ in glob].index('Function')
        glob.insert(i, ('enableDebugConsole', True, False, 'function'))
    for p in order:
        mem = secs[p]
        objs.append((p, n, len(mem)))
        for key, de, ro, t in mem:
            at = (1 if de else 0) | (2 if ro else 0) | (4 if key in OBJ_PROTO_NAMES else 0)
            if t in RO_AMBIGUOUS_TYPES:
                at = (at & ~2) | 32
            if p in dd:   # section present in the delete golden: DONT_DELETE is known for own members
                at |= 8 | (16 if key in dd[p] else 0)
            out.append('\t{%s, %d, %d},' % (cstr(key), at, TYPES.index(t)))
            n += 1
    out += ['\t{0, 0, 0}', '};', '', 'static const Avm1NtObject g_avm1nt_objects[] = {']
    for p, f, c in objs:
        out.append('\t{%s, %d, %d},' % (cstr(p), f, c))
    out += ['};', '#define AVM1NT_NUM_OBJECTS %d' % len(objs), '']
    open(a.out, 'w').write('\n'.join(out))
    print('objects=%d members=%d' % (len(objs), n), file=sys.stderr)

if __name__ == '__main__':
    main()
