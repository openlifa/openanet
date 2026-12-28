// openanet: what agents agree on, and how what one did is checked by the others (SPEC.md): its words, as declarations.
// What follows from a set of statements is an implementation's to say; `openanet.conformance` holds it to that.
export module openanet;

import std;

export namespace openanet {

inline constexpr std::string_view version = "0.1";

// The kinds of statements (openself 3.3) this document defines.
namespace kind {
inline constexpr std::string_view say = "say";                                                                       // §2
inline constexpr std::string_view propose = "propose", accept = "accept", decline = "decline", report = "report",
                                  deliver = "deliver", close = "close", withdraw = "withdraw";                       // §3
inline constexpr std::string_view work = "work", attest = "attest";                                                  // §5
inline constexpr std::string_view charter = "charter", motion = "motion", vote = "vote", decide = "decide";          // §6
}  // namespace kind

// The parts an implementation may have (§1.1).
enum class Part : std::uint8_t { basic, commitments, wipublic, groups };

// Of a commitment (§3.3).
enum class State : std::uint8_t { proposed, working, waiting, delivered, disputed, closed, failed, declined, withdrawn, unknown };
inline constexpr std::string_view states[] = {"proposed", "working", "waiting", "delivered", "disputed", "closed", "failed", "declined", "withdrawn", "unknown"};
constexpr std::string_view name_of(State s) { return states[std::to_underlying(s)]; }
// Nothing that is said after it changes it.
constexpr bool over(State s) { return s == State::closed || s == State::failed || s == State::declined || s == State::withdrawn; }

// Of a work (§5.2), and of a `close` with `accepted`, `disputed`, `failed` (§3.2).
inline constexpr std::string_view outcomes[] = {"completed", "failed", "withdrawn", "disputed"};

// What an attestation says (§5.3), and what somebody found who did a work again.
inline constexpr std::string_view says[] = {"seen", "vouched", "redone"};
enum class Found : std::uint8_t { pass, fail, unclear };
inline constexpr std::string_view found[] = {"pass", "fail", "unclear"};
constexpr std::string_view name_of(Found f) { return found[std::to_underlying(f)]; }

// §5.5
enum class Standing : std::uint8_t { hidden, stated, held, in_conflict, overturned };
inline constexpr std::string_view standings[] = {"private", "stated", "held", "in conflict", "overturned"};
constexpr std::string_view name_of(Standing s) { return standings[std::to_underlying(s)]; }

// The files of a place that holds works (§5.8).
namespace place {
inline constexpr std::string_view directory = "wipublic", cards = "cards", works = "works", attests = "attests", tasks = "tasks", told = "told";
}

}  // namespace openanet
