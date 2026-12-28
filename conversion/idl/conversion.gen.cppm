// The interface of a conversion (openanet 7): another protocol's messages as statements, and the other way.
export module openlifa.openanet.conversion;
import std;
import openidl;
#line 3 "idl/conversion.cppm"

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

// openidl-gen 0.2.1: what follows is generated from the declarations above; do not edit.
#line 32 "idl/conversion.gen.cppm"
namespace openanet::openidl_generated {
struct Conversion_proxy final : ::openanet::Conversion {
    ::openidl::Reference openidl_ref_;
    Conversion_proxy(::openidl::Side& side, std::uint32_t object) : openidl_ref_(side, object) {}
    Conversion_proxy(std::shared_ptr<::openidl::Side> side, std::uint32_t object) : openidl_ref_(std::move(side), object) {}
    using openidl_f1 = void();
    using openidl_r1 = decltype(std::declval<const ::openanet::Conversion&>().protocol());
    auto protocol() const -> openidl_r1 override;
    using openidl_f2 = void(const std::string& message);
    using openidl_r2 = decltype(std::declval<::openanet::Conversion&>().read(::openidl::argument<openidl_f2, 0>()));
    auto read(const std::string& message) -> openidl_r2 override;
    using openidl_f3 = void(const Said& said);
    using openidl_r3 = decltype(std::declval<::openanet::Conversion&>().write(::openidl::argument<openidl_f3, 0>()));
    auto write(const Said& said) -> openidl_r3 override;
};
}
namespace openanet::openidl_generated {
template <class Openidl_to> struct Conversion_root : ::openanet::Conversion {
    using earlier = Openidl_to;
    std::shared_ptr<Openidl_to> openidl_to;
    explicit Conversion_root(std::shared_ptr<Openidl_to> to) : openidl_to(std::move(to)) {}
};
using Conversion_f1 = void();
using Conversion_r1 = decltype(std::declval<const ::openanet::Conversion&>().protocol());
struct Conversion_probe1 { int protocol; };
template <class T> struct Conversion_lacks1 : T, Conversion_probe1 {};
template <class Openidl_to> inline constexpr int Conversion_kind1 =
    requires(Openidl_to& openidl_o) { ::openidl::relay<Conversion_r1>(&Openidl_to::protocol, openidl_o); } ? 1
    : requires { &Conversion_lacks1<Openidl_to>::protocol; } ? 0 : 2;
template <class Openidl_base, int> struct Conversion_from1 : Openidl_base { using Openidl_base::Openidl_base; };
template <class Openidl_base> struct Conversion_from1<Openidl_base, 1> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto protocol() const -> Conversion_r1 override {
        return ::openidl::relay_as<Conversion_r1, decltype(&Openidl_base::earlier::protocol)>(
            [this](auto&&... openidl_a) -> decltype(auto) {
                return this->openidl_to->protocol(std::forward<decltype(openidl_a)>(openidl_a)...); });
    }
};
template <class Openidl_base> struct Conversion_from1<Openidl_base, 2> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto protocol() const -> Conversion_r1 override = 0;
};
using Conversion_f2 = void(const std::string& message);
using Conversion_r2 = decltype(std::declval<::openanet::Conversion&>().read(::openidl::argument<Conversion_f2, 0>()));
struct Conversion_probe2 { int read; };
template <class T> struct Conversion_lacks2 : T, Conversion_probe2 {};
template <class Openidl_to> inline constexpr int Conversion_kind2 =
    requires(Openidl_to& openidl_o) { ::openidl::relay<Conversion_r2>(&Openidl_to::read, openidl_o, ::openidl::argument<Conversion_f2, 0>()); } ? 1
    : requires { &Conversion_lacks2<Openidl_to>::read; } ? 0 : 2;
template <class Openidl_base, int> struct Conversion_from2 : Openidl_base { using Openidl_base::Openidl_base; };
template <class Openidl_base> struct Conversion_from2<Openidl_base, 1> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto read(const std::string& message) -> Conversion_r2 override {
        return ::openidl::relay_as<Conversion_r2, decltype(&Openidl_base::earlier::read)>(
            [this](auto&&... openidl_a) -> decltype(auto) {
                return this->openidl_to->read(std::forward<decltype(openidl_a)>(openidl_a)...); }, message);
    }
};
template <class Openidl_base> struct Conversion_from2<Openidl_base, 2> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto read(const std::string& message) -> Conversion_r2 override = 0;
};
using Conversion_f3 = void(const Said& said);
using Conversion_r3 = decltype(std::declval<::openanet::Conversion&>().write(::openidl::argument<Conversion_f3, 0>()));
struct Conversion_probe3 { int write; };
template <class T> struct Conversion_lacks3 : T, Conversion_probe3 {};
template <class Openidl_to> inline constexpr int Conversion_kind3 =
    requires(Openidl_to& openidl_o) { ::openidl::relay<Conversion_r3>(&Openidl_to::write, openidl_o, ::openidl::argument<Conversion_f3, 0>()); } ? 1
    : requires { &Conversion_lacks3<Openidl_to>::write; } ? 0 : 2;
template <class Openidl_base, int> struct Conversion_from3 : Openidl_base { using Openidl_base::Openidl_base; };
template <class Openidl_base> struct Conversion_from3<Openidl_base, 1> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto write(const Said& said) -> Conversion_r3 override {
        return ::openidl::relay_as<Conversion_r3, decltype(&Openidl_base::earlier::write)>(
            [this](auto&&... openidl_a) -> decltype(auto) {
                return this->openidl_to->write(std::forward<decltype(openidl_a)>(openidl_a)...); }, said);
    }
};
template <class Openidl_base> struct Conversion_from3<Openidl_base, 2> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto write(const Said& said) -> Conversion_r3 override = 0;
};
template <class Openidl_to> using Conversion_from = Conversion_from3<Conversion_from2<Conversion_from1<Conversion_root<Openidl_to>, Conversion_kind1<Openidl_to>>, Conversion_kind2<Openidl_to>>, Conversion_kind3<Openidl_to>>;
}
template <> struct openidl::Value<::openanet::Said> {
    static constexpr std::string_view name = "openanet::Said";
    static constexpr auto fields = std::tuple{ &::openanet::Said::kind, &::openanet::Said::body, &::openanet::Said::matter, &::openanet::Said::lost };
    static constexpr std::array<std::string_view, 4> names{ "kind", "body", "matter", "lost" };
};
template <> struct openidl::Functions<::openanet::Conversion> {
    using Proxy_ = ::openanet::openidl_generated::Conversion_proxy;
    static constexpr std::string_view name = "openanet::Conversion";
    static constexpr auto list = std::tuple{
        ::openidl::Function<Proxy_::openidl_r1, Proxy_::openidl_f1>{ "protocol", true, false },
        ::openidl::Function<Proxy_::openidl_r2, Proxy_::openidl_f2>{ "read", false, false },
        ::openidl::Function<Proxy_::openidl_r3, Proxy_::openidl_f3>{ "write", false, false },
    };
};
template <> struct openidl::Interface<::openanet::Conversion> {
    using Proxy = ::openanet::openidl_generated::Conversion_proxy;
    static constexpr const char* name = "openanet::Conversion";
    template <class Openidl_to> using From = ::openanet::openidl_generated::Conversion_from<Openidl_to>;
    static constexpr bool forwards = true;
    static constexpr const char* description = ::openidl::description<::openanet::Conversion, ::openanet::Said>.data();
    static constexpr std::array<std::string_view, 2> blocks{ "openanet::Conversion", "openanet::Said" };
    static constexpr std::uint32_t layout[] = {
        0u,
        static_cast<std::uint32_t>(sizeof(::openanet::Said)), static_cast<std::uint32_t>(alignof(::openanet::Said)),
        static_cast<std::uint32_t>(__builtin_offsetof(::openanet::Said, kind)),
        static_cast<std::uint32_t>(__builtin_offsetof(::openanet::Said, body)),
        static_cast<std::uint32_t>(__builtin_offsetof(::openanet::Said, matter)),
        static_cast<std::uint32_t>(__builtin_offsetof(::openanet::Said, lost)),
    };
    static void dispatch(void* object, ::openidl::Side& side, std::uint32_t function, ::openidl::Reader& in,
                         ::openidl::Writer& out);
};
auto ::openanet::openidl_generated::Conversion_proxy::protocol() const -> openidl_r1 {
    return ::openidl::invoke<openidl_r1, openidl_f1>(openidl_ref_, 1);
}
auto ::openanet::openidl_generated::Conversion_proxy::read(const std::string& message) -> openidl_r2 {
    return ::openidl::invoke<openidl_r2, openidl_f2>(openidl_ref_, 2, message);
}
auto ::openanet::openidl_generated::Conversion_proxy::write(const Said& said) -> openidl_r3 {
    return ::openidl::invoke<openidl_r3, openidl_f3>(openidl_ref_, 3, said);
}
void openidl::Interface<::openanet::Conversion>::dispatch(void* object, ::openidl::Side& side, std::uint32_t function,
                                     ::openidl::Reader& in, ::openidl::Writer& out) {
    [[maybe_unused]] auto& openidl_object = *static_cast<::openanet::Conversion*>(object);
    switch (function) {
    case 1: ::openidl::serve<Proxy::openidl_r1, Proxy::openidl_f1>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.protocol(static_cast<decltype(a)&&>(a)...); }); return;
    case 2: ::openidl::serve<Proxy::openidl_r2, Proxy::openidl_f2>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.read(static_cast<decltype(a)&&>(a)...); }); return;
    case 3: ::openidl::serve<Proxy::openidl_r3, Proxy::openidl_f3>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.write(static_cast<decltype(a)&&>(a)...); }); return;
    default: ::openidl::no_function("openanet::Conversion", function);
    }
}
