// The words of the specification, and that its check finds what is wrong with an implementation. That the vectors say
// what the specification does is held by tools/vectors.py, which works them out, and by luban-os/oanet.
import std;
import openanet;
import openanet.conformance;
import openanet.vectors;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace openanet::conformance;

namespace {

// One that has no part but those it is told, and is wrong in all it says.
struct Wrong final : Implementation {
    std::set<openanet::Part> parts;
    bool        has(openanet::Part part) const override { return parts.contains(part); }
    Matter      matter(Lines, std::string_view, std::int64_t) override { return {.state = openanet::State::proposed, .out_of_turn = 1000}; }
    Record      record(Lines works) override { return {.whole = works.size() + 1}; }
    openanet::Standing standing(std::string_view, Lines, const Answers&, Lines) override { return openanet::Standing::hidden; }
    std::string draw(std::string_view, std::string_view, Lines, std::uint64_t) override { return "nobody"; }
    Votes       votes(std::string_view, Lines votes, const Answers&) override { return {.yes = votes.size() + 1}; }
};

}  // namespace

UTest Openanet__TheCheckFindsWhatIsWrongInThePartsThereAre{"Openanet.TheCheckFindsWhatIsWrongInThePartsThereAre", [] {
    const auto all = std::size(openanet::vectors);
    Wrong      it;
    const auto none = check(it);
    expect(none.ok() && eq(static_cast<std::size_t>(none.left_out), all)) << "what one has not is no fault";
    it.parts = {openanet::Part::commitments, openanet::Part::wipublic, openanet::Part::groups};
    const auto report = check(it);
    // One private work is told as it is even by this one.
    expect(eq(report.failed.size(), all - 1) && eq(report.held, 1) && eq(report.left_out, 0));
    it.parts = {openanet::Part::wipublic};
    const auto part = check(it);
    expect(gt(part.left_out, 0) && gt(part.failed.size(), 0u) && lt(part.failed.size(), report.failed.size()));
}};

UTest Openanet__AWordIsWhatItSays{"Openanet.AWordIsWhatItSays", [] {
    expect(openanet::name_of(openanet::State::unknown) == "unknown" && openanet::name_of(openanet::Standing::hidden) == "private" && openanet::name_of(openanet::Found::unclear) == "unclear");
    for (const auto s : {openanet::State::closed, openanet::State::failed, openanet::State::declined, openanet::State::withdrawn}) expect(openanet::over(s));
    for (const auto s : {openanet::State::unknown, openanet::State::delivered, openanet::State::disputed}) expect(!openanet::over(s)) << "that nobody knows is not that it is over";
}};
