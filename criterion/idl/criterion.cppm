// The interface of a criterion (openanet 5.4): a program that is given a result and conditions, and says what it found.
export module openlifa.openanet.criterion;

import std;

export namespace openanet {

struct File {
    std::string               name;     // with `/` between its parts, beneath the result
    std::vector<std::uint8_t> bytes;
};

struct Result { std::vector<File> files; };

struct Sample {
    Result      result;
    std::string conditions;
};

enum class Finding : std::int32_t { pass, fail, unclear };

struct Judged {
    Finding     found = Finding::unclear;
    std::string why;                    // in a line, for a person
};

// It reads what it is given and nothing else: the same result and conditions give the same finding wherever it runs.
struct Criterion {
    virtual ~Criterion() = default;
    // What it finds out, and the conditions it takes, in words.
    virtual std::string about() const = 0;
    // A small result that holds, or one that does not, with the conditions in it: whoever is given a criterion tries it
    // on both before it relies on what it finds.
    virtual Sample sample(bool holds) const = 0;
    // `conditions`: the text of `criterion.with` of the work, a JSON value.
    virtual Judged judge(const Result& result, const std::string& conditions) = 0;
};

}  // namespace openanet
