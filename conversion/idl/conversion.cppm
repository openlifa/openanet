// The interface of a conversion (openanet 7): another protocol's messages as statements, and the other way.
export module openlifa.openanet.conversion;

import std;

export namespace openanet {

// What a statement would say. Who signs it, when, and what it follows is for whoever keeps the matter.
struct Said {
    std::string kind;     // of openanet
    std::string body;     // a JSON object
    std::string matter;   // the other protocol's name for it, by which the next message is found to belong to it
    std::string lost;     // in a line: what the other form had and this one has not; empty: nothing
};

struct Conversion {
    virtual ~Conversion() = default;
    virtual std::string protocol() const = 0;    // `a2a 1.0`
    // A message of the other protocol; nothing where it says nothing here.
    virtual std::vector<Said> read(const std::string& message) = 0;
    // A statement as a message of the other protocol; empty where it has no such thing.
    virtual std::string write(const Said& said) = 0;
};

}  // namespace openanet
