#!/usr/bin/env python3
"""tools/vectors.py [--check]: writes the vectors of openanet's conformance (SPEC.md §8) into vectors.jsonl, for any
language, and into src/vectors.cppm, for `openanet.conformance`; --check: says whether both are what this writes.

What is to come of each is worked out here by the rules of the specification, written once more and sharing no code with an
implementation; beside the cases with a name there are many made by chance, from a fixed beginning.
"""
import hashlib, heapq, json, pathlib, random, sys

ORDER = ['accept', 'decline', 'report', 'deliver', 'close', 'withdraw']
OVER = {'closed', 'failed', 'declined', 'withdrawn'}
T = 1_790_000_000_000


def digest(text):
    return hashlib.sha256(text.encode()).hexdigest()


def name(word):
    return digest('openanet vectors: ' + word)


def line(kind, by, when=T, **more):
    body = more.pop('body', {})
    return json.dumps({'v': '0.2', 'kind': kind, 'from': by, **more, 'when': when, 'body': body}, ensure_ascii=False, separators=(',', ':'))


def in_order(lines):
    said = {digest(l): json.loads(l) for l in lines}
    waits = {d: {b for b in s.get('before', []) if b in said} for d, s in said.items()}
    missing = {b for s in said.values() for b in s.get('before', []) if b not in said}
    rank = lambda d: (ORDER.index(said[d]['kind']) if said[d]['kind'] in ORDER else -1, d)
    ready = [rank(d) for d, w in waits.items() if not w]
    heapq.heapify(ready)
    out = []
    while ready:
        d = heapq.heappop(ready)[1]
        out.append((d, said[d]))
        for other, w in waits.items():
            if d in w:
                w.discard(d)
                if not w:
                    heapq.heappush(ready, rank(other))
    return out, len(missing)


def state(lines, taker, now):
    ordered, missing = in_order(lines)
    first = next(s for _, s in ordered if s['kind'] == 'propose')
    matter = next(d for d, s in ordered if s['kind'] == 'propose')
    missing -= sum(b not in {d for d, _ in ordered} for b in first.get('before', []))
    giver, arbiter, is_, out = first['from'], first['body'].get('arbiter'), 'proposed', 0
    for _, s in ordered:
        if s['kind'] == 'propose':
            continue
        who, body, new = s['from'], s['body'], None
        if s.get('in') != matter:
            out += 1
            continue
        match s['kind']:
            case 'accept' if who == taker and is_ == 'proposed': new = 'working'
            case 'decline' if who == taker and is_ == 'proposed': new = 'declined'
            case 'report' if who == taker and is_ in ('working', 'waiting'): new = {'working': 'working', 'waits': 'waiting'}.get(body.get('state'))
            case 'deliver' if who == taker and is_ in ('proposed', 'working', 'waiting', 'disputed'): new = 'delivered'
            case 'close' if who == giver and is_ == 'delivered': new = {'accepted': 'closed', 'disputed': 'disputed', 'failed': 'failed'}.get(body.get('outcome'))
            case 'close' if arbiter and who == arbiter and is_ == 'disputed': new = {'accepted': 'closed', 'failed': 'failed'}.get(body.get('outcome'))
            case 'withdraw' if who in (giver, taker) and is_ not in OVER: new = 'withdrawn'
        if new is None:
            out += 1
        else:
            is_ = new
    if now > first['until'] and is_ in ('proposed', 'working', 'waiting'):
        is_ = 'unknown'
    return f'{is_} {out} {missing}'


def record(lines):
    works = {digest(l): json.loads(l) for l in lines}
    numbers = [w['body']['n'] for w in works.values()]
    if len(set(numbers)) != len(numbers):
        return 'split'
    by, before, n = {w['body']['n']: d for d, w in works.items()}, None, 0
    while n + 1 in by:
        if works[by[n + 1]].get('before') != ([before] if before else None):
            break
        n, before = n + 1, by[n + 1]
    return f'whole {n}' if n == len(numbers) else f'broken {n}'


def standing(work, attests, answers, gave):
    w = json.loads(work)
    if w['body'].get('private'):
        return 'private'
    who = lambda one: answers.get(one, one)
    words = {}
    for l in sorted(attests, key=lambda l: (json.loads(l)['when'], digest(l))):
        a = json.loads(l)
        by = who(a['from'])
        if a['body']['work'] != digest(work) or a['body']['says'] != 'redone' or by == who(w['from']) or by in gave:
            continue
        words[by] = a['body'].get('found')
    good, bad = (sum(f == word for f in words.values()) for word in ('pass', 'fail'))
    if bad >= 3 and bad > good:
        return 'overturned'
    return 'in conflict' if bad else 'held' if good else 'stated'


def draw(nonce, result, names, one_in):
    h = hashlib.sha256((nonce + result).encode()).digest()
    if int.from_bytes(h[:8], 'big') % one_in:
        return '-'
    return names[int.from_bytes(h[8:16], 'big') % len(names)]


def tally(charter, votes, answers):
    c, last = json.loads(charter)['body'], {}
    for l in sorted(votes, key=lambda l: (json.loads(l)['when'], digest(l))):
        v = json.loads(l)
        if v['from'] in c['members'] and v['body'].get('for') in ('yes', 'no', 'abstain'):
            last[answers.get(v['from'], v['from'])] = v['body']['for']
    yes, no, abstain = (sum(v == word for v in last.values()) for word in ('yes', 'no', 'abstain'))
    enough = {'majority': yes > no, 'two-thirds': 3 * yes >= 2 * (yes + no) and yes > 0, 'all': yes > 0 and no == 0}[c['passes']]
    return f"{'passed' if enough and yes + no + abstain >= c.get('quorum', 1) else 'not passed'} {yes} {no} {abstain}"


def vectors():
    out, giver, taker, arbiter, other = [], name('giver'), name('taker'), name('arbiter'), name('other')
    HOUR = 3_600_000

    def matter(id, *said, arbiter_=None, now=T + HOUR, open_=False):
        """Each of `said`: (kind, who, body) after the one before it, or with a fourth member: after those (by their place)."""
        body = {'what': 'fix it', **({'arbiter': arbiter_} if arbiter_ else {})}
        lines = [line('propose', giver, until=T + 24 * HOUR, body=body, **({} if open_ else {'to': [taker]}))]
        first = digest(lines[0])
        for k, (kind, who, more, *after) in enumerate(said, 1):
            before = [digest(lines[a]) if isinstance(a, int) else a for a in after[0]] if after else [digest(lines[-1])]
            lines.append(line(kind, who, when=T + k, until=T + 48 * HOUR, **{'in': first}, before=before, body=more))
        out.append({'id': 'state.' + id, 'what': 'state', 'lines': lines, 'who': taker, 'now': now, 'expected': state(lines, taker, now)})

    ok, waits, works = {'outcome': 'accepted'}, {'state': 'waits', 'for': 'grant'}, {'state': 'working'}
    no, bad = {'outcome': 'disputed', 'why': 'a case fails'}, {'outcome': 'failed', 'why': 'taken'}
    late = T + 25 * HOUR
    matter('proposed')
    matter('too-late', now=late)
    matter('whole-way', ('accept', taker, {}), ('report', taker, works), ('report', taker, waits), ('deliver', taker, {}), ('close', giver, ok))
    matter('waiting', ('accept', taker, {}), ('report', taker, waits))
    matter('nobody-knows', ('accept', taker, {}), ('report', taker, waits), now=late)
    matter('delivered-stays', ('accept', taker, {}), ('deliver', taker, {}), now=late)
    matter('declined', ('decline', taker, {'why': 'no time'}), ('accept', taker, {}))
    matter('without-accept', ('deliver', taker, {}), ('close', giver, ok), open_=True)
    matter('of-another', ('accept', other, {}), ('deliver', other, {}))
    matter('giver-does-not-accept', ('accept', giver, {}))
    matter('taker-does-not-close', ('deliver', taker, {}), ('close', taker, ok))
    matter('dispute', ('deliver', taker, {}), ('close', giver, no), ('close', arbiter, ok), arbiter_=arbiter)
    matter('dispute-again', ('deliver', taker, {}), ('close', giver, no), ('deliver', taker, {}), ('close', giver, ok), arbiter_=arbiter)
    matter('arbiter-too-early', ('deliver', taker, {}), ('close', arbiter, ok), arbiter_=arbiter)
    matter('no-arbiter', ('deliver', taker, {}), ('close', giver, no), ('close', arbiter, ok))
    matter('withdrawn-by-the-giver', ('accept', taker, {}), ('withdraw', giver, {}))
    matter('withdrawn-after-the-end', ('deliver', taker, {}), ('close', giver, ok), ('withdraw', taker, {}))
    matter('crossed', ('accept', taker, {}, [0]), ('withdraw', giver, {}, [0]))
    matter('crossed-deliver-withdraw', ('accept', taker, {}), ('deliver', taker, {}, [1]), ('withdraw', giver, {}, [1]), ('close', giver, ok, [2]))
    matter('something-missing', ('accept', taker, {}), ('deliver', taker, {}, ['9' * 64]))
    matter('of-another-matter', ('say', taker, {}))
    chance = random.Random(20261227)
    for k in range(120):
        said, bodies = [], {'report': [works, waits, {'state': 'odd'}], 'close': [ok, no, bad, {'outcome': 'odd'}]}
        for at in range(1, chance.randrange(2, 9)):
            # Mostly what goes on from what was said last, by whoever may say it.
            last = said[-1][0] if said else 'propose'
            likely = {'propose': 'accept', 'accept': 'deliver', 'report': 'deliver', 'deliver': 'close', 'close': 'deliver'}.get(last, 'close')
            kind = likely if chance.random() < .6 else chance.choice(ORDER)
            whose = giver if kind == 'close' else taker
            by    = whose if chance.random() < .8 else chance.choice([giver, taker, arbiter, other])
            after = [at - 1] if chance.random() < .7 else [chance.randrange(at) for _ in range(2)]
            said.append((kind, by, chance.choice(bodies.get(kind, [{}])), sorted(set(after))))
        matter(f'chance-{k}', *said, arbiter_=arbiter if chance.random() < .5 else None, now=late if chance.random() < .3 else T + HOUR)

    def work(n, before, by=taker, **more):
        body = {'n': n, 'what': f'work {n}', 'outcome': 'completed', 'result': name(f'result {n}'), 'criterion': None, 'environment': None, **more}
        return line('work', by, when=T + n, body=body, **({'before': [before]} if before else {}))

    record_, before = [], None
    for n in range(1, 6):
        record_.append(work(n, before))
        before = digest(record_[-1])
    for id, lines in {'whole': record_, 'in-any-order': record_[::-1], 'none': [], 'missing': record_[:2] + record_[3:], 'without-the-first': record_[1:],
                      'two-of-one-number': record_ + [work(5, digest(record_[3]), what='another')], 'does-not-follow': record_[:4] + [work(5, digest(record_[2]))]}.items():
        out.append({'id': 'record.' + id, 'what': 'record', 'lines': lines, 'expected': record(lines)})

    did = work(1, None)

    def attest(by, says='redone', found='pass', when=T + 9, of=did):
        return line('attest', by, when=when, body={'work': digest(of), 'says': says, **({'found': found} if says == 'redone' else {})})

    a, b, c, d = (name(w) for w in 'abcd')

    def stands(id, attests, answers=None, gave=(), of=did):
        out.append({'id': 'standing.' + id, 'what': 'standing', 'lines': [of, *attests], 'answers': answers or {}, 'names': list(gave), 'expected': standing(of, attests, answers or {}, gave)})

    stands('stated', [])
    stands('vouched-is-no-proof', [attest(a, 'vouched'), attest(b, 'seen')])
    stands('held', [attest(a)])
    stands('unclear', [attest(a, found='unclear')])
    stands('by-itself', [attest(taker)])
    stands('by-its-own-side', [attest(a)], {a: 'x', taker: 'x'})
    stands('for-one-another', [attest(a)], gave=[a])
    stands('conflict', [attest(a), attest(b, found='fail')])
    stands('two-against', [attest(a, found='fail'), attest(b, found='fail')])
    stands('overturned', [attest(a, found='fail'), attest(b, found='fail'), attest(c, found='fail'), attest(d)])
    stands('three-of-one', [attest(a, found='fail'), attest(b, found='fail'), attest(c, found='fail')], {a: 'x', b: 'x', c: 'x'})
    stands('changed-its-word', [attest(a, found='fail'), attest(a, when=T + 10)])
    stands('of-another-work', [attest(a, of=work(2, None))])
    stands('private', [attest(a)], of=line('work', taker, body={'n': 1, 'private': True, 'of': name('told')}))
    for k in range(80):
        names = [taker, a, b, c, d, other, giver]
        attests = [attest(chance.choice(names), chance.choice(['redone'] * 4 + ['seen', 'vouched']), chance.choice(['pass', 'fail', 'fail', 'unclear']), T + chance.randrange(5)) for _ in range(chance.randrange(9))]
        stands(f'chance-{k}', attests, {n: chance.choice([n, n, 'x', 'y']) for n in names}, [n for n in names[1:] if chance.random() < .15])

    for k in range(40):
        nonce, result, names, one_in = name(f'nonce {k}'), name(f'result {k}'), [name(f'who {i}') for i in range(chance.randrange(1, 6))], chance.choice([1, 2, 10])
        out.append({'id': f'draw.{k}', 'what': 'draw', 'lines': [nonce, result], 'names': names, 'now': one_in, 'expected': draw(nonce, result, names, one_in)})

    members = [a, b, c, d, other]

    def vote(id, votes, passes='majority', quorum=1, answers=None):
        charter = line('charter', name('group'), body={'called': 'circle', 'members': members, 'joins': 'asked', 'moves': 'members', 'passes': passes, 'quorum': quorum, 'answers': a})
        lines = [line('vote', by, when=T + k, body={'for': word}) for k, (by, word) in enumerate(votes)]
        out.append({'id': 'votes.' + id, 'what': 'votes', 'lines': [charter, *lines], 'answers': answers or {}, 'expected': tally(charter, lines, answers or {})})

    vote('none', [])
    vote('majority', [(a, 'yes'), (b, 'no'), (c, 'yes')])
    vote('even', [(a, 'yes'), (b, 'no')])
    vote('two-thirds', [(a, 'yes'), (b, 'no'), (c, 'yes')], 'two-thirds')
    vote('less-than-two-thirds', [(a, 'yes'), (b, 'no'), (c, 'yes'), (d, 'no'), (other, 'yes')], 'two-thirds')
    vote('all', [(a, 'yes'), (b, 'abstain')], 'all')
    vote('not-all', [(a, 'yes'), (b, 'no')], 'all')
    vote('too-few', [(a, 'yes'), (b, 'yes')], quorum=3)
    vote('nobody-else', [(a, 'no'), (taker, 'yes'), (giver, 'yes')])
    vote('copies-of-one', [(a, 'no'), (b, 'yes'), (c, 'yes'), (d, 'yes')], answers={b: 'x', c: 'x', d: 'x'})
    vote('the-later', [(a, 'no'), (a, 'yes')])
    for k in range(40):
        vote(f'chance-{k}', [(chance.choice([*members, taker]), chance.choice(['yes', 'no', 'abstain', 'odd'])) for _ in range(chance.randrange(10))], chance.choice(['majority', 'two-thirds', 'all']),
             chance.randrange(1, 5), {m: chance.choice([m, m, 'x']) for m in members})
    return out


def module(cases):
    def raw(text):
        return f'R"~~({text})~~"'
    # Pieces: some compilers take no literal of the whole.
    rows = []
    for c in cases:
        members = [f'.id = {raw(c["id"])}', f'.what = {raw(c["what"])}', '.lines = ' + ' "\\n" '.join(raw(l) for l in c['lines']) if c['lines'] else '.lines = ""']
        if 'names' in c:
            members.append(f'.names = {raw(" ".join(c["names"]))}')
        if 'who' in c:
            members.append(f'.who = {raw(c["who"])}')
        if 'answers' in c:
            members.append(f'.answers = {raw(" ".join(f"{k}={v}" for k, v in c["answers"].items()))}')
        if 'now' in c:
            members.append(f'.now = {c["now"]}')
        rows.append('    {' + ', '.join(members) + f', .expected = {raw(c["expected"])}}},\n')
    return f'''// Written by tools/vectors.py: what is given and what is to come of it (SPEC.md §8). Not to be edited.
export module openanet.vectors;

import std;

export namespace openanet {{

struct Vector {{
    std::string_view id, what;
    std::string_view lines;       // first lines of statements, one a line
    std::string_view names;       // with a space between them
    std::string_view who;
    std::string_view answers;     // `<name>=<who answers for it>`, with a space between them
    std::int64_t     now {{ 0 }};    // of a draw: one in so many
    std::string_view expected;
}};

inline constexpr Vector vectors[] = {{
{''.join(rows)}}};

}}  // namespace openanet
'''


def main():
    here = pathlib.Path(__file__).resolve().parent.parent
    cases = vectors()
    files = {here / 'vectors.jsonl': ''.join(json.dumps(c, ensure_ascii=False) + '\n' for c in cases), here / 'src/vectors.cppm': module(cases)}
    stale = [f.name for f, text in files.items() if not f.exists() or f.read_text(encoding='utf-8') != text]
    if '--check' in sys.argv[1:]:
        sys.exit(f"stale: {', '.join(stale)}: run tools/vectors.py" if stale else 0)
    for file, text in files.items():
        file.write_text(text, encoding='utf-8', newline='\n')
    print(f'{len(cases)} vectors')


main()
