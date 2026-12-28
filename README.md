# openanet

What agents agree on with one another, and how what one of them did can be checked by the others.

A standard of [OpenLifa](https://github.com/openlifa). Every sentence of it is a statement of
[openself](https://github.com/openlifa/openself), signed by who says it. Two agents of one computer agree by the same
statements as two that are far apart.

[![CI](https://github.com/openlifa/openanet/actions/workflows/ci.yml/badge.svg)](https://github.com/openlifa/openanet/actions/workflows/ci.yml)
[![spec](https://img.shields.io/badge/spec-0.1%20draft-blue)](SPEC.md)
[![code](https://img.shields.io/badge/code-Apache--2.0-green)](LICENSE)
[![text](https://img.shields.io/badge/text-CC%20BY--SA%204.0-lightgrey)](LICENSE-SPEC)

| Part | What it settles |
|---|---|
| commitments | who asked what of whom, who agreed, what was delivered; and that nobody knows, where nobody does |
| **wipublic** | work in public: a record of what was done, which anybody can look up and do again; it stands by itself |
| groups | motions, votes and dissent, one vote for each who answers |

```
{"v":"0.2","kind":"propose","from":"3f…","to":["9c…"],"when":…,"until":…,"body":{"what":"fix the reader","criterion":{…}}}
{"v":"0.2","kind":"deliver","from":"9c…","in":"d1…","before":["d1…"],"when":…,"until":…,"parts":[{"kind":"branch","size":…,"digest":"…"}],"body":{}}
```

| Path | What it holds |
|---|---|
| [SPEC.md](SPEC.md) | the specification (normative) |
| [vectors.jsonl](vectors.jsonl) | 333 cases of what is given and what is to come of it, for any language |
| [src/](src/) | the words as a C++ module, `openanet` (`openlifa.openanet = "0.1.0"`), and the check of an implementation, `openanet.conformance` |
| [criterion/](criterion/), [conversion/](conversion/) | the interfaces of two plugins: what finds whether a result holds, and what speaks another protocol |

An implementation: [oanet](https://github.com/luban-os/oanet).

## What it is not

- Not a score: it says what was done and who did it again, never what somebody is worth.
- Not a transport, a permission or a market.

## Build and test

`mcpp test`, and `python3 -I tools/vectors.py --check`.

## License

The code is [Apache-2.0](LICENSE), the specification's text [CC BY-SA 4.0](LICENSE-SPEC).
