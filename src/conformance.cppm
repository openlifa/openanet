// openanet.conformance: what an implementation of openanet makes of the vectors of the specification (SPEC.md §8).
export module openanet.conformance;

import std;
import openanet;

export namespace openanet::conformance {

using Lines   = std::span<const std::string_view>;                       // first lines of statements that are good
using Answers = std::map<std::string, std::string, std::less<>>;         // who answers for whom; one that is not in it answers itself

struct Matter {
    State       state { State::proposed };
    std::size_t out_of_turn { 0 };    // statements nobody could say then
    std::size_t missing { 0 };        // that `before` names and that are not there
};
struct Record {
    std::uint64_t whole { 0 };        // so many works follow one another from the first
    bool          all { false };      // and there are no others
    bool          split { false };    // two are of one number
};
struct Votes {
    bool        passed { false };
    std::size_t yes { 0 }, no { 0 }, abstain { 0 };
};

class Implementation {
public:
    virtual ~Implementation() = default;
    virtual bool has(Part part) const = 0;
    // The commitment of a `propose` and what was said in it (§3), as it is with this taker.
    virtual Matter   matter(Lines lines, std::string_view taker, std::int64_t now) = 0;
    virtual Record   record(Lines works) = 0;
    // `gave`: who answers for those the doer's side attested a work of.
    virtual Standing standing(std::string_view work, Lines attests, const Answers& answers, Lines gave) = 0;
    // Who does a work again; empty: nobody (§5.7).
    virtual std::string draw(std::string_view nonce, std::string_view result, Lines from, std::uint64_t one_in) = 0;
    virtual Votes    votes(std::string_view charter, Lines votes, const Answers& answers) = 0;
};

struct Report {
    int                      held { 0 }, left_out { 0 };
    std::vector<std::string> failed;

    bool ok() const { return failed.empty(); }
};

Report check(Implementation& it);

}  // namespace openanet::conformance

module :private;

import openanet.vectors;

namespace openanet::conformance {

namespace {

std::vector<std::string_view> parts_of(std::string_view text, char between) {
    std::vector<std::string_view> out;
    while (!text.empty()) {
        const auto at = text.find(between);
        out.push_back(text.substr(0, at));
        text.remove_prefix(at == text.npos ? text.size() : at + 1);
    }
    return out;
}

Answers answers_of(std::string_view text) {
    Answers out;
    for (const auto one : parts_of(text, ' ')) out.emplace(one.substr(0, one.find('=')), one.substr(one.find('=') + 1));
    return out;
}

Part part_of(const Vector& v) { return v.what == "state" ? Part::commitments : v.what == "votes" ? Part::groups : Part::wipublic; }

std::string answer(Implementation& it, const Vector& v) {
    const auto lines = parts_of(v.lines, '\n'), names = parts_of(v.names, ' ');
    if (v.what == "state") {
        const auto m = it.matter(lines, v.who, v.now);
        return std::format("{} {} {}", name_of(m.state), m.out_of_turn, m.missing);
    }
    if (v.what == "record") {
        const auto r = it.record(lines);
        return r.split ? "split" : std::format("{} {}", r.all ? "whole" : "broken", r.whole);
    }
    if (v.what == "standing") return std::string{name_of(it.standing(lines.front(), std::span{lines}.subspan(1), answers_of(v.answers), names))};
    if (v.what == "draw") {
        const auto who = it.draw(lines[0], lines[1], names, static_cast<std::uint64_t>(v.now));
        return who.empty() ? "-" : who;
    }
    const auto t = it.votes(lines.front(), std::span{lines}.subspan(1), answers_of(v.answers));
    return std::format("{} {} {} {}", t.passed ? "passed" : "not passed", t.yes, t.no, t.abstain);
}

}  // namespace

Report check(Implementation& it) {
    Report out;
    for (const auto& v : vectors) {
        if (!it.has(part_of(v))) {
            ++out.left_out;
            continue;
        }
        if (const auto came = answer(it, v); came == v.expected) ++out.held;
        else out.failed.push_back(std::format("{}: `{}` was to come of it, and `{}` did", v.id, v.expected, came));
    }
    return out;
}

}  // namespace openanet::conformance
