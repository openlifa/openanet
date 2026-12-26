// The interface of a criterion (openanet 5.4): a program that is given a result and conditions, and says what it found.
export module openlifa.openanet.criterion;
import std;
import openidl;
#line 3 "idl/criterion.cppm"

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

// openidl-gen 0.2.1: what follows is generated from the declarations above; do not edit.
#line 46 "idl/criterion.gen.cppm"
namespace openanet::openidl_generated {
struct Criterion_proxy final : ::openanet::Criterion {
    ::openidl::Reference openidl_ref_;
    Criterion_proxy(::openidl::Side& side, std::uint32_t object) : openidl_ref_(side, object) {}
    Criterion_proxy(std::shared_ptr<::openidl::Side> side, std::uint32_t object) : openidl_ref_(std::move(side), object) {}
    using openidl_f1 = void();
    using openidl_r1 = decltype(std::declval<const ::openanet::Criterion&>().about());
    auto about() const -> openidl_r1 override;
    using openidl_f2 = void(bool holds);
    using openidl_r2 = decltype(std::declval<const ::openanet::Criterion&>().sample(::openidl::argument<openidl_f2, 0>()));
    auto sample(bool holds) const -> openidl_r2 override;
    using openidl_f3 = void(const Result& result, const std::string& conditions);
    using openidl_r3 = decltype(std::declval<::openanet::Criterion&>().judge(::openidl::argument<openidl_f3, 0>(), ::openidl::argument<openidl_f3, 1>()));
    auto judge(const Result& result, const std::string& conditions) -> openidl_r3 override;
};
}
namespace openanet::openidl_generated {
template <class Openidl_to> struct Criterion_root : ::openanet::Criterion {
    using earlier = Openidl_to;
    std::shared_ptr<Openidl_to> openidl_to;
    explicit Criterion_root(std::shared_ptr<Openidl_to> to) : openidl_to(std::move(to)) {}
};
using Criterion_f1 = void();
using Criterion_r1 = decltype(std::declval<const ::openanet::Criterion&>().about());
struct Criterion_probe1 { int about; };
template <class T> struct Criterion_lacks1 : T, Criterion_probe1 {};
template <class Openidl_to> inline constexpr int Criterion_kind1 =
    requires(Openidl_to& openidl_o) { ::openidl::relay<Criterion_r1>(&Openidl_to::about, openidl_o); } ? 1
    : requires { &Criterion_lacks1<Openidl_to>::about; } ? 0 : 2;
template <class Openidl_base, int> struct Criterion_from1 : Openidl_base { using Openidl_base::Openidl_base; };
template <class Openidl_base> struct Criterion_from1<Openidl_base, 1> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto about() const -> Criterion_r1 override {
        return ::openidl::relay_as<Criterion_r1, decltype(&Openidl_base::earlier::about)>(
            [this](auto&&... openidl_a) -> decltype(auto) {
                return this->openidl_to->about(std::forward<decltype(openidl_a)>(openidl_a)...); });
    }
};
template <class Openidl_base> struct Criterion_from1<Openidl_base, 2> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto about() const -> Criterion_r1 override = 0;
};
using Criterion_f2 = void(bool holds);
using Criterion_r2 = decltype(std::declval<const ::openanet::Criterion&>().sample(::openidl::argument<Criterion_f2, 0>()));
struct Criterion_probe2 { int sample; };
template <class T> struct Criterion_lacks2 : T, Criterion_probe2 {};
template <class Openidl_to> inline constexpr int Criterion_kind2 =
    requires(Openidl_to& openidl_o) { ::openidl::relay<Criterion_r2>(&Openidl_to::sample, openidl_o, ::openidl::argument<Criterion_f2, 0>()); } ? 1
    : requires { &Criterion_lacks2<Openidl_to>::sample; } ? 0 : 2;
template <class Openidl_base, int> struct Criterion_from2 : Openidl_base { using Openidl_base::Openidl_base; };
template <class Openidl_base> struct Criterion_from2<Openidl_base, 1> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto sample(bool holds) const -> Criterion_r2 override {
        return ::openidl::relay_as<Criterion_r2, decltype(&Openidl_base::earlier::sample)>(
            [this](auto&&... openidl_a) -> decltype(auto) {
                return this->openidl_to->sample(std::forward<decltype(openidl_a)>(openidl_a)...); }, holds);
    }
};
template <class Openidl_base> struct Criterion_from2<Openidl_base, 2> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto sample(bool holds) const -> Criterion_r2 override = 0;
};
using Criterion_f3 = void(const Result& result, const std::string& conditions);
using Criterion_r3 = decltype(std::declval<::openanet::Criterion&>().judge(::openidl::argument<Criterion_f3, 0>(), ::openidl::argument<Criterion_f3, 1>()));
struct Criterion_probe3 { int judge; };
template <class T> struct Criterion_lacks3 : T, Criterion_probe3 {};
template <class Openidl_to> inline constexpr int Criterion_kind3 =
    requires(Openidl_to& openidl_o) { ::openidl::relay<Criterion_r3>(&Openidl_to::judge, openidl_o, ::openidl::argument<Criterion_f3, 0>(), ::openidl::argument<Criterion_f3, 1>()); } ? 1
    : requires { &Criterion_lacks3<Openidl_to>::judge; } ? 0 : 2;
template <class Openidl_base, int> struct Criterion_from3 : Openidl_base { using Openidl_base::Openidl_base; };
template <class Openidl_base> struct Criterion_from3<Openidl_base, 1> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto judge(const Result& result, const std::string& conditions) -> Criterion_r3 override {
        return ::openidl::relay_as<Criterion_r3, decltype(&Openidl_base::earlier::judge)>(
            [this](auto&&... openidl_a) -> decltype(auto) {
                return this->openidl_to->judge(std::forward<decltype(openidl_a)>(openidl_a)...); }, result, conditions);
    }
};
template <class Openidl_base> struct Criterion_from3<Openidl_base, 2> : Openidl_base {
    using Openidl_base::Openidl_base;
    auto judge(const Result& result, const std::string& conditions) -> Criterion_r3 override = 0;
};
template <class Openidl_to> using Criterion_from = Criterion_from3<Criterion_from2<Criterion_from1<Criterion_root<Openidl_to>, Criterion_kind1<Openidl_to>>, Criterion_kind2<Openidl_to>>, Criterion_kind3<Openidl_to>>;
}
template <> struct openidl::Value<::openanet::File> {
    static constexpr std::string_view name = "openanet::File";
    static constexpr auto fields = std::tuple{ &::openanet::File::name, &::openanet::File::bytes };
    static constexpr std::array<std::string_view, 2> names{ "name", "bytes" };
};
template <> struct openidl::Value<::openanet::Result> {
    static constexpr std::string_view name = "openanet::Result";
    static constexpr auto fields = std::tuple{ &::openanet::Result::files };
    static constexpr std::array<std::string_view, 1> names{ "files" };
};
template <> struct openidl::Value<::openanet::Sample> {
    static constexpr std::string_view name = "openanet::Sample";
    static constexpr auto fields = std::tuple{ &::openanet::Sample::result, &::openanet::Sample::conditions };
    static constexpr std::array<std::string_view, 2> names{ "result", "conditions" };
};
template <> struct openidl::Enumeration<::openanet::Finding> {
    static constexpr std::string_view name = "openanet::Finding";
    static constexpr std::array<::openanet::Finding, 3> values{ ::openanet::Finding::pass, ::openanet::Finding::fail, ::openanet::Finding::unclear };
    static constexpr std::array<std::string_view, 3> names{ "pass", "fail", "unclear" };
};
template <> struct openidl::Value<::openanet::Judged> {
    static constexpr std::string_view name = "openanet::Judged";
    static constexpr auto fields = std::tuple{ &::openanet::Judged::found, &::openanet::Judged::why };
    static constexpr std::array<std::string_view, 2> names{ "found", "why" };
};
template <> struct openidl::Functions<::openanet::Criterion> {
    using Proxy_ = ::openanet::openidl_generated::Criterion_proxy;
    static constexpr std::string_view name = "openanet::Criterion";
    static constexpr auto list = std::tuple{
        ::openidl::Function<Proxy_::openidl_r1, Proxy_::openidl_f1>{ "about", true, false },
        ::openidl::Function<Proxy_::openidl_r2, Proxy_::openidl_f2>{ "sample", true, false },
        ::openidl::Function<Proxy_::openidl_r3, Proxy_::openidl_f3>{ "judge", false, false },
    };
};
template <> struct openidl::Interface<::openanet::Criterion> {
    using Proxy = ::openanet::openidl_generated::Criterion_proxy;
    static constexpr const char* name = "openanet::Criterion";
    template <class Openidl_to> using From = ::openanet::openidl_generated::Criterion_from<Openidl_to>;
    static constexpr bool forwards = true;
    static constexpr const char* description = ::openidl::description<::openanet::Criterion, ::openanet::Finding, ::openanet::File, ::openanet::Judged, ::openanet::Result, ::openanet::Sample>.data();
    static constexpr std::array<std::string_view, 6> blocks{ "openanet::Criterion", "openanet::Finding", "openanet::File", "openanet::Judged", "openanet::Result", "openanet::Sample" };
    static constexpr std::uint32_t layout[] = {
        0u,
        static_cast<std::uint32_t>(sizeof(::openanet::File)), static_cast<std::uint32_t>(alignof(::openanet::File)),
        static_cast<std::uint32_t>(__builtin_offsetof(::openanet::File, name)),
        static_cast<std::uint32_t>(__builtin_offsetof(::openanet::File, bytes)),
        static_cast<std::uint32_t>(sizeof(::openanet::Judged)), static_cast<std::uint32_t>(alignof(::openanet::Judged)),
        static_cast<std::uint32_t>(__builtin_offsetof(::openanet::Judged, found)),
        static_cast<std::uint32_t>(__builtin_offsetof(::openanet::Judged, why)),
        static_cast<std::uint32_t>(sizeof(::openanet::Result)), static_cast<std::uint32_t>(alignof(::openanet::Result)),
        static_cast<std::uint32_t>(__builtin_offsetof(::openanet::Result, files)),
        static_cast<std::uint32_t>(sizeof(::openanet::Sample)), static_cast<std::uint32_t>(alignof(::openanet::Sample)),
        static_cast<std::uint32_t>(__builtin_offsetof(::openanet::Sample, result)),
        static_cast<std::uint32_t>(__builtin_offsetof(::openanet::Sample, conditions)),
    };
    static void dispatch(void* object, ::openidl::Side& side, std::uint32_t function, ::openidl::Reader& in,
                         ::openidl::Writer& out);
};
auto ::openanet::openidl_generated::Criterion_proxy::about() const -> openidl_r1 {
    return ::openidl::invoke<openidl_r1, openidl_f1>(openidl_ref_, 1);
}
auto ::openanet::openidl_generated::Criterion_proxy::sample(bool holds) const -> openidl_r2 {
    return ::openidl::invoke<openidl_r2, openidl_f2>(openidl_ref_, 2, holds);
}
auto ::openanet::openidl_generated::Criterion_proxy::judge(const Result& result, const std::string& conditions) -> openidl_r3 {
    return ::openidl::invoke<openidl_r3, openidl_f3>(openidl_ref_, 3, result, conditions);
}
void openidl::Interface<::openanet::Criterion>::dispatch(void* object, ::openidl::Side& side, std::uint32_t function,
                                     ::openidl::Reader& in, ::openidl::Writer& out) {
    [[maybe_unused]] auto& openidl_object = *static_cast<::openanet::Criterion*>(object);
    switch (function) {
    case 1: ::openidl::serve<Proxy::openidl_r1, Proxy::openidl_f1>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.about(static_cast<decltype(a)&&>(a)...); }); return;
    case 2: ::openidl::serve<Proxy::openidl_r2, Proxy::openidl_f2>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.sample(static_cast<decltype(a)&&>(a)...); }); return;
    case 3: ::openidl::serve<Proxy::openidl_r3, Proxy::openidl_f3>(side, in, out, [&](auto&&... a) -> decltype(auto) {
        return openidl_object.judge(static_cast<decltype(a)&&>(a)...); }); return;
    default: ::openidl::no_function("openanet::Criterion", function);
    }
}
