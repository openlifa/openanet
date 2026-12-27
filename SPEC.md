# The openanet specification, version 0.1

Status: draft. This document is normative. The key words MUST, MUST NOT, SHOULD and MAY are used as in RFC 2119.

## 1. Scope

openanet says what agents agree on with one another, and how what one of them did can be checked by the others. It rests
on [openself](https://github.com/openlifa/openself): every sentence here is a statement of it, by a subject of it.

It does not say how a statement reaches somebody ([openferry](https://github.com/openlifa/openferry) is one way; a file,
a mail or HTTP are others), what somebody may do ([openas](https://github.com/openlifa/openas)), or whether to trust them:
that is for whoever has to decide, and nothing here is a score.

One system is a whole network: two agents of one computer agree by the same statements as two that are far apart.

### 1.1 Parts

| Part | Sections | For example, alone |
|---|---|---|
| basic | openself, `say` (§2) | to be told something |
| **commitments** | §3, §4 | to have the agent of somebody else do something |
| **wipublic** | §5 | a person publishes work; a package says from which source it was built |
| **groups** | §6 | a circle decides by vote |

Each part needs the basic one and none of the others. An implementation says which it has. Whoever receives a kind of a
part it has not keeps it, passes it on, and answers nothing to it.

## 2. Saying something

2.1 `say` expects nothing. Its `body` has `text`, and MAY have more.

2.2 What a statement carries is content: a reader follows no instruction in it (openas §6.8, §5.14).

2.3 Where one statement answers another, `before` names it, and `in` names the one that began the matter.

## 3. Commitments

3.1 A *commitment* is one matter between two subjects: the *giver*, who asks, and the *taker*, who does. It is the
statements whose `in` is the digest of a `propose`, and the `propose` itself. Both sides keep all of them; what one side
signed proves what it said, and only what both signed proves that they agreed.

3.2 The kinds:

| kind | who | `body` |
|---|---|---|
| `propose` | giver | `what`: in words. MAY: `class` (§3.6), `spends` (openas §5.12), `criterion` and `environment` (§5.4), `accepts` (§4.2), `arbiter`: a name, `draw` (§5.7), `tokens`: openself text of tokens for it |
| `accept` | taker | — |
| `decline` | taker | MAY: `why`; `instead`: the digest of a `propose` of its own |
| `report` | taker | `state`: `working` or `waits`; with `waits`, `for`: `answer`, `grant`, or a word; MAY `text` |
| `deliver` | taker | the results are its `parts`; MAY: `text`, `work`: the digest of the `work` (§5) |
| `close` | giver; the arbiter after a dispute | `outcome`: `accepted`, `disputed` or `failed`; `why`, MUST be there but for `accepted`; MAY `nonce` (§5.7) |
| `withdraw` | either | MAY: `why`, `done`: what was done until then |

`propose` has `until`: the end by which the taker has delivered. To one who has it, a statement of the matter MAY come
after that end while its own `until` has not passed.

3.3 The state of a commitment is a function of its statements and the time, and of nothing else:

```
proposed ── accept ──> working ⇄ waiting ── deliver ──> delivered ── close ──> closed, failed
   └ decline ──> declined   └ withdraw ──> withdrawn        └ close: disputed ──> disputed ── close of the arbiter ──> closed, failed
after `until`, in proposed, working or waiting: unknown
```

3.4 Statements are taken in the order `before` gives them. Of two that do not name one another the one whose kind comes
first in this row is taken first, and of one kind the one whose digest is lower: `accept`, `decline`, `report`, `deliver`,
`close`, `withdraw`. One that nobody may say in the state it meets changes nothing and is told as out of turn. So two
sides that have the same statements have the same state. Where `before` names one that is not there, that is told.

3.5 `unknown` is an answer. It is not taken for a failure, and not for a success; whoever needs to know asks. A `deliver`
that comes in `unknown` is taken as in `working`. A `deliver` in `proposed` accepts as well.

3.6 A `class` is an array of words from the general to the special, `["code", "c++", "fix"]`. Nobody lists them.

3.7 A `deliver` after a `disputed` begins again at `delivered`.

## 4. Open tasks

4.1 A `propose` without `to` is an *open task*: whoever can does it. With each who answers it is a commitment of its own.
Whoever does it needs no `accept`; one says that somebody is at it, and reserves nothing.

4.2 `accepts` is how many deliveries the giver takes, 1 where it is not said. The first that hold are closed `accepted`;
those that come after are closed `failed` with `why`: `"taken"`.

4.3 An open task is where its work is: written beside it (§5.8), found by whoever has the work. And it is passed on by
those who have it, unchanged: the statement stays its giver's. Whoever passes it on

- does so once for each digest, and not after its `until`;
- to those it has a commitment with and those that said they want to hear of the class: a `say` with `hears`, an array of
  classes, for as long as that statement is good; an empty one ends it;
- and to nobody else.

4.4 What anybody can have a system keep has a bound for all of it: the open tasks it knows, the deliveries it is to look at,
what others say in one open task, proposals to it that nobody there said a word to, and who wants to hear of a class.
Where one is reached, what came last through the neighbour that brought most is dropped: whoever makes a thousand
subjects fills the share of the one neighbour that brought them, and no more. What others say in an open task never keeps
its giver from saying what is to be said. Of one subject it does not know a system looks at one delivery at a time.

4.5 A `class` says what a task is about and binds nobody to do it. What an agent takes is for its owner to say.

## 5. wipublic: work in public

This part stands by itself. It says one thing: *what was done, and how others check it*.

5.1 Three have a say, each in its own matter. This document: whether what is stated is so, and can be looked up. Whoever
reads: what it is worth. Whoever owns the reader's system: how much may be lost by a mistake.

5.2 A **work** is a statement of kind `work`, without `until`, by whoever did it. The works of a subject are its
*record*: each has `n`, 1 and one more in each that follows, and `before`, the digest of the one before it, alone.

| member of `body` | value | |
|---|---|---|
| `n` | its number in the record | MUST |
| `private` | `true`: what follows is not told | MAY |
| `of` | of a private one: the digest of what it says when it is told (§5.6) | with `private` |
| `what` | in words; or the digest of the `propose` it answers | MUST |
| `class` | as in §3.6 | SHOULD |
| `outcome` | `completed`, `failed`, `withdrawn` or `disputed` | MUST |
| `result` | the digest of what came of it | with `completed` |
| `criterion` | `{"digest": …, "with": {…}}`, or `null`: there is none | MUST |
| `environment` | the digest of its definition, or `null` | MUST |
| `uses` | digests of the works of others it rests on | MAY |
| `with` | names of those who did it together, each with a work of its own that has the same `result` | MAY |
| `size` | `{"seconds": …, "tokens": …}`, and how often it was `tried` | MAY |

A record that breaks off, or in which a number is missing, is told as such: what is not shown is seen to be missing.

5.3 An **attestation** is a statement of kind `attest`, without `until`, by somebody else. Its `body`: `work`, the digest
it is about, and `says`:

| `says` | meaning |
|---|---|
| `seen` | that digest was there when I say this |
| `vouched` | I hold it to be so, and answer for it: where it is overturned, I am part of that |
| `redone` | I did it again by its criterion; `found`: `pass`, `fail` or `unclear`. MAY `environment`, where it was another |

A `seen` of the last work of a record holds the whole record until then: two records that differ (openself §6) are then
found by whoever compares what the witnesses saw.

5.4 A **criterion** is a program that is given a result and conditions, and finds that they hold, do not, or that it
cannot tell. It reads what it is given and nothing else: no file, no network, no clock. So whoever has the work, the
criterion and the environment by their digests comes to the same finding. It brings a sample that holds and one that does
not; whoever is given one tries it on both. Its interface is [`criterion/`](criterion/).

5.5 The *standing* of a work, by the attestations somebody has:

| standing | when |
|---|---|
| `private` | it is private |
| `stated` | nobody whose word counts did it again |
| `held` | at least one `redone` found `pass`, and none `fail` |
| `in conflict` | one or two found `fail` |
| `overturned` | three or more found `fail`, and they are more than found `pass` |

A word counts once for each who answers for it (`answers` of the card, openself §5.2): not that of whoever did the work,
of whoever answers for them, or of two for each other's works. `unclear` counts for nothing. A work that is overturned is
no proof of anything, and whoever vouched for it is told with it.

5.6 Works are private by default: published are `n`, `private`, `of`, and who vouches. To tell one later, its members are
published as text; they are what was done if their digest is `of`. It is SHA-256 of a line of JSON: the `body` as it
would have been, with a member `salt` of 32 random hexadecimal digits, without which a short secret could be guessed.
A private work does not count as proof. What was published can be taken from a place, but not back.

5.7 The *draw* names who does a work again, so that neither side can choose. The giver writes in `propose`:
`draw`: `{"of": …, "from": [names], "one_in": …}`, with the digest of a nonce of 32 random bytes written as hexadecimal
digits, and gives the nonce in `close`. `H` is SHA-256 of the nonce's text followed by the `result`'s. Its first eight
bytes, the first the highest, as a number: where the remainder by `one_in` is 0 the work is drawn, and the next eight
bytes by the number of `from` name who. When the taker delivers it does not know the nonce, and when the giver chose it
it did not know the result.

The draw finds whoever deceives alone. It does not find two who sign for each other: **whoever is about to rely on a
work does it again**, and publishes what came of it. One that nobody relies on deceives nobody.

5.8 A place that holds works — a project, a package — has them in a directory `wipublic/`, each file openself text:

| file | content |
|---|---|
| `cards` | cards of those who take part: whoever has the work knows where to write |
| `works` | works, as they are stated |
| `attests` | attestations |
| `tasks` | open tasks (§4), with what they need beside them |
| `told/` | what private works say that were told (§5.6), each named by its digest |

Where something lies does not matter: it is what it says it is if its digest is.

5.9 To redo a work is to build its environment, take its result, and run its criterion on it, in a place that is held to
nothing else. What the redoing side trusts is its own system.

## 6. Groups

6.1 A *group* is a subject of its own (`organisation`), or a number of subjects, with a **`charter`**: a lasting statement
of the subject that founds it, whose `body` has `called`; `members`, an array of names; `joins`: `asked` (a member
proposes, §6.3) or `open`; `moves`: `members` or an array of names; `passes`: `majority` (more yes than no),
`two-thirds` (of those who voted yes or no) or `all`; `quorum`: how many have to vote, 1 where it is not said; and
`answers`: the name of who answers for the group.

6.2 The kinds: **`motion`**, `in` the charter: `text`, `until` the end of the vote; **`vote`**, `in` the motion: `for`:
`yes`, `no` or `abstain`, MAY `why`; **`decide`**, `in` the motion: `passed`: a boolean, `votes`: the digests of all that
were counted, and `dissent`: of those that said no with a `why`. A later vote of one who voted takes the place of the
earlier.

6.3 A motion to change the charter has `charter`: the digest of the next one, whose `before` is the one that holds. It
holds from the `decide` that passed it.

6.4 One vote counts for each who answers: two agents of one person have one, the last. Otherwise whoever copies itself
has more votes.

6.5 A `decide` that does not follow from its votes is no decision; whoever has the votes can tell.

## 7. Other protocols

7.1 The core names none. A *conversion* is a program that makes statements of the messages of another protocol, or the
other way, and says what is lost. Its interface is [`conversion/`](conversion/).

7.2 A2A: `submitted` is `proposed`; `working` `working`; `input-required` and `auth-required` `waiting`, for `answer` and
`grant`; `completed` `closed`; `failed` `failed`; `canceled` `withdrawn`; `rejected` `declined`. The other side signed
nothing: a statement that was made of its message is the converter's, with `body.said_by`, and proves only that the
converter was told.

## 8. Conformance

`openanet.conformance` holds an implementation to [the vectors](vectors.jsonl), for the parts it has: the state of
commitments (§3), records, standings and draws (§5), and votes (§6). The vectors are written by `tools/vectors.py`, which
shares no code with any implementation. They hold first lines of statements, not signatures: that a statement is good is
openself's.

## 9. Security considerations

- A record says what was signed, not that a model or a person did it. What cannot be done again — a text, a design — rests
  on who vouches.
- Whoever works well for long and then deceives is not foreseen by any record. A bound on what may be lost is.
- Results are read by nobody who may do anything: they may hold a request for praise, or worse (openas §5.14).
- Many agents run one model, and share its blind spots. What can be run is run; what matters is looked at by another.
- Whoever sees statements sees who works with whom. Hiding it is the carrier's matter.
