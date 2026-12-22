#pragma once

#include <Alka/Core/FixedString.hpp>
#include <Alka/Core/NameOf.hpp>

#include <array>
#include <concepts>
#include <cstddef>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>

namespace Alka {

template <class T> struct DisableAggregate : std::false_type {};

namespace Detail {

template <class T> struct FakeAggregateHolder {
    T mValue;
};

#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wundefined-internal"
#pragma clang diagnostic ignored "-Wundefined-var-template"
#endif
template <class T> extern const FakeAggregateHolder<T> kFakeAggregate;
#if defined(__clang__)
#pragma clang diagnostic pop
#endif

template <class T, std::size_t> struct AggregateProbeFirst {
    template <class U>
        requires(!std::same_as<std::remove_cvref_t<U>, std::remove_cvref_t<T>> &&
                 !std::derived_from<std::remove_cvref_t<U>, std::remove_cvref_t<T>>)
    // NOLINTNEXTLINE(google-explicit-constructor)
    operator U() const noexcept;
};

struct AggregateProbeAny {
    template <class U>
    // NOLINTNEXTLINE(google-explicit-constructor)
    operator U() const noexcept;
};

template <class T, std::size_t... Is>
[[nodiscard]] consteval bool canAggregateInitArity(std::index_sequence<Is...>) noexcept {
    if constexpr (sizeof...(Is) == 0) {
        return requires { T{}; };
    } else if constexpr (sizeof...(Is) == 1) {
        return requires { T{AggregateProbeFirst<T, 0>{}}; };
    } else {
        return requires { T{(static_cast<void>(Is), AggregateProbeAny{})...}; };
    }
}

inline constexpr std::size_t kMaxAggregateArity = 64;

template <class T, std::size_t N = kMaxAggregateArity>
[[nodiscard]] consteval auto detectAggregateArity() noexcept -> std::size_t {
    if constexpr (canAggregateInitArity<T>(std::make_index_sequence<N>{})) {
        return N;
    } else if constexpr (N == 0) {
        return 0;
    } else {
        return detectAggregateArity<T, N - 1>();
    }
}

#define ALKA_TIE_AGGREGATE_CASE(N, ...)                                                            \
    else if constexpr (Arity == (N)) {                                                             \
        auto& [__VA_ARGS__] = obj;                                                                 \
        return std::tie(__VA_ARGS__);                                                              \
    }

#define ALKA_F1 f0
#define ALKA_F2 ALKA_F1, f1
#define ALKA_F3 ALKA_F2, f2
#define ALKA_F4 ALKA_F3, f3
#define ALKA_F5 ALKA_F4, f4
#define ALKA_F6 ALKA_F5, f5
#define ALKA_F7 ALKA_F6, f6
#define ALKA_F8 ALKA_F7, f7
#define ALKA_F9 ALKA_F8, f8
#define ALKA_F10 ALKA_F9, f9
#define ALKA_F11 ALKA_F10, f10
#define ALKA_F12 ALKA_F11, f11
#define ALKA_F13 ALKA_F12, f12
#define ALKA_F14 ALKA_F13, f13
#define ALKA_F15 ALKA_F14, f14
#define ALKA_F16 ALKA_F15, f15
#define ALKA_F17 ALKA_F16, f16
#define ALKA_F18 ALKA_F17, f17
#define ALKA_F19 ALKA_F18, f18
#define ALKA_F20 ALKA_F19, f19
#define ALKA_F21 ALKA_F20, f20
#define ALKA_F22 ALKA_F21, f21
#define ALKA_F23 ALKA_F22, f22
#define ALKA_F24 ALKA_F23, f23
#define ALKA_F25 ALKA_F24, f24
#define ALKA_F26 ALKA_F25, f25
#define ALKA_F27 ALKA_F26, f26
#define ALKA_F28 ALKA_F27, f27
#define ALKA_F29 ALKA_F28, f28
#define ALKA_F30 ALKA_F29, f29
#define ALKA_F31 ALKA_F30, f30
#define ALKA_F32 ALKA_F31, f31
#define ALKA_F33 ALKA_F32, f32
#define ALKA_F34 ALKA_F33, f33
#define ALKA_F35 ALKA_F34, f34
#define ALKA_F36 ALKA_F35, f35
#define ALKA_F37 ALKA_F36, f36
#define ALKA_F38 ALKA_F37, f37
#define ALKA_F39 ALKA_F38, f38
#define ALKA_F40 ALKA_F39, f39
#define ALKA_F41 ALKA_F40, f40
#define ALKA_F42 ALKA_F41, f41
#define ALKA_F43 ALKA_F42, f42
#define ALKA_F44 ALKA_F43, f43
#define ALKA_F45 ALKA_F44, f44
#define ALKA_F46 ALKA_F45, f45
#define ALKA_F47 ALKA_F46, f46
#define ALKA_F48 ALKA_F47, f47
#define ALKA_F49 ALKA_F48, f48
#define ALKA_F50 ALKA_F49, f49
#define ALKA_F51 ALKA_F50, f50
#define ALKA_F52 ALKA_F51, f51
#define ALKA_F53 ALKA_F52, f52
#define ALKA_F54 ALKA_F53, f53
#define ALKA_F55 ALKA_F54, f54
#define ALKA_F56 ALKA_F55, f55
#define ALKA_F57 ALKA_F56, f56
#define ALKA_F58 ALKA_F57, f57
#define ALKA_F59 ALKA_F58, f58
#define ALKA_F60 ALKA_F59, f59
#define ALKA_F61 ALKA_F60, f60
#define ALKA_F62 ALKA_F61, f61
#define ALKA_F63 ALKA_F62, f62
#define ALKA_F64 ALKA_F63, f63

template <class T, std::size_t Arity> constexpr auto tieAggregateImpl(T& obj) noexcept {
    if constexpr (Arity == 0) {
        return std::tuple<>{};
    }
    ALKA_TIE_AGGREGATE_CASE(1, ALKA_F1)
    ALKA_TIE_AGGREGATE_CASE(2, ALKA_F2)
    ALKA_TIE_AGGREGATE_CASE(3, ALKA_F3)
    ALKA_TIE_AGGREGATE_CASE(4, ALKA_F4)
    ALKA_TIE_AGGREGATE_CASE(5, ALKA_F5)
    ALKA_TIE_AGGREGATE_CASE(6, ALKA_F6)
    ALKA_TIE_AGGREGATE_CASE(7, ALKA_F7)
    ALKA_TIE_AGGREGATE_CASE(8, ALKA_F8)
    ALKA_TIE_AGGREGATE_CASE(9, ALKA_F9)
    ALKA_TIE_AGGREGATE_CASE(10, ALKA_F10)
    ALKA_TIE_AGGREGATE_CASE(11, ALKA_F11)
    ALKA_TIE_AGGREGATE_CASE(12, ALKA_F12)
    ALKA_TIE_AGGREGATE_CASE(13, ALKA_F13)
    ALKA_TIE_AGGREGATE_CASE(14, ALKA_F14)
    ALKA_TIE_AGGREGATE_CASE(15, ALKA_F15)
    ALKA_TIE_AGGREGATE_CASE(16, ALKA_F16)
    ALKA_TIE_AGGREGATE_CASE(17, ALKA_F17)
    ALKA_TIE_AGGREGATE_CASE(18, ALKA_F18)
    ALKA_TIE_AGGREGATE_CASE(19, ALKA_F19)
    ALKA_TIE_AGGREGATE_CASE(20, ALKA_F20)
    ALKA_TIE_AGGREGATE_CASE(21, ALKA_F21)
    ALKA_TIE_AGGREGATE_CASE(22, ALKA_F22)
    ALKA_TIE_AGGREGATE_CASE(23, ALKA_F23)
    ALKA_TIE_AGGREGATE_CASE(24, ALKA_F24)
    ALKA_TIE_AGGREGATE_CASE(25, ALKA_F25)
    ALKA_TIE_AGGREGATE_CASE(26, ALKA_F26)
    ALKA_TIE_AGGREGATE_CASE(27, ALKA_F27)
    ALKA_TIE_AGGREGATE_CASE(28, ALKA_F28)
    ALKA_TIE_AGGREGATE_CASE(29, ALKA_F29)
    ALKA_TIE_AGGREGATE_CASE(30, ALKA_F30)
    ALKA_TIE_AGGREGATE_CASE(31, ALKA_F31)
    ALKA_TIE_AGGREGATE_CASE(32, ALKA_F32)
    ALKA_TIE_AGGREGATE_CASE(33, ALKA_F33)
    ALKA_TIE_AGGREGATE_CASE(34, ALKA_F34)
    ALKA_TIE_AGGREGATE_CASE(35, ALKA_F35)
    ALKA_TIE_AGGREGATE_CASE(36, ALKA_F36)
    ALKA_TIE_AGGREGATE_CASE(37, ALKA_F37)
    ALKA_TIE_AGGREGATE_CASE(38, ALKA_F38)
    ALKA_TIE_AGGREGATE_CASE(39, ALKA_F39)
    ALKA_TIE_AGGREGATE_CASE(40, ALKA_F40)
    ALKA_TIE_AGGREGATE_CASE(41, ALKA_F41)
    ALKA_TIE_AGGREGATE_CASE(42, ALKA_F42)
    ALKA_TIE_AGGREGATE_CASE(43, ALKA_F43)
    ALKA_TIE_AGGREGATE_CASE(44, ALKA_F44)
    ALKA_TIE_AGGREGATE_CASE(45, ALKA_F45)
    ALKA_TIE_AGGREGATE_CASE(46, ALKA_F46)
    ALKA_TIE_AGGREGATE_CASE(47, ALKA_F47)
    ALKA_TIE_AGGREGATE_CASE(48, ALKA_F48)
    ALKA_TIE_AGGREGATE_CASE(49, ALKA_F49)
    ALKA_TIE_AGGREGATE_CASE(50, ALKA_F50)
    ALKA_TIE_AGGREGATE_CASE(51, ALKA_F51)
    ALKA_TIE_AGGREGATE_CASE(52, ALKA_F52)
    ALKA_TIE_AGGREGATE_CASE(53, ALKA_F53)
    ALKA_TIE_AGGREGATE_CASE(54, ALKA_F54)
    ALKA_TIE_AGGREGATE_CASE(55, ALKA_F55)
    ALKA_TIE_AGGREGATE_CASE(56, ALKA_F56)
    ALKA_TIE_AGGREGATE_CASE(57, ALKA_F57)
    ALKA_TIE_AGGREGATE_CASE(58, ALKA_F58)
    ALKA_TIE_AGGREGATE_CASE(59, ALKA_F59)
    ALKA_TIE_AGGREGATE_CASE(60, ALKA_F60)
    ALKA_TIE_AGGREGATE_CASE(61, ALKA_F61)
    ALKA_TIE_AGGREGATE_CASE(62, ALKA_F62)
    ALKA_TIE_AGGREGATE_CASE(63, ALKA_F63)
    ALKA_TIE_AGGREGATE_CASE(64, ALKA_F64)
    else {
        static_assert(Arity <= kMaxAggregateArity, "Alka: aggregate exceeds 64 fields");
    }
}

#undef ALKA_F64
#undef ALKA_F63
#undef ALKA_F62
#undef ALKA_F61
#undef ALKA_F60
#undef ALKA_F59
#undef ALKA_F58
#undef ALKA_F57
#undef ALKA_F56
#undef ALKA_F55
#undef ALKA_F54
#undef ALKA_F53
#undef ALKA_F52
#undef ALKA_F51
#undef ALKA_F50
#undef ALKA_F49
#undef ALKA_F48
#undef ALKA_F47
#undef ALKA_F46
#undef ALKA_F45
#undef ALKA_F44
#undef ALKA_F43
#undef ALKA_F42
#undef ALKA_F41
#undef ALKA_F40
#undef ALKA_F39
#undef ALKA_F38
#undef ALKA_F37
#undef ALKA_F36
#undef ALKA_F35
#undef ALKA_F34
#undef ALKA_F33
#undef ALKA_F32
#undef ALKA_F31
#undef ALKA_F30
#undef ALKA_F29
#undef ALKA_F28
#undef ALKA_F27
#undef ALKA_F26
#undef ALKA_F25
#undef ALKA_F24
#undef ALKA_F23
#undef ALKA_F22
#undef ALKA_F21
#undef ALKA_F20
#undef ALKA_F19
#undef ALKA_F18
#undef ALKA_F17
#undef ALKA_F16
#undef ALKA_F15
#undef ALKA_F14
#undef ALKA_F13
#undef ALKA_F12
#undef ALKA_F11
#undef ALKA_F10
#undef ALKA_F9
#undef ALKA_F8
#undef ALKA_F7
#undef ALKA_F6
#undef ALKA_F5
#undef ALKA_F4
#undef ALKA_F3
#undef ALKA_F2
#undef ALKA_F1
#undef ALKA_TIE_AGGREGATE_CASE

template <auto Ptr>
[[nodiscard]] consteval auto extractSubobjectFieldName() noexcept -> std::string_view {
    std::string_view payload = valuePayload<Ptr>();
    while (!payload.empty() && !isIdentifierChar(payload.back())) {
        payload.remove_suffix(1);
    }
    std::size_t start = payload.size();
    while (start > 0 && isIdentifierChar(payload[start - 1])) {
        --start;
    }
    return payload.substr(start);
}

#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wundefined-var-template"
#endif
template <class T, std::size_t Arity, std::size_t I>
inline constexpr auto aggregateFieldNameStorage = [] {
    constexpr std::string_view text = extractSubobjectFieldName<
        &std::get<I>(tieAggregateImpl<const T, Arity>(kFakeAggregate<T>.mValue))>();
    static_assert(!text.empty(), "Alka: failed to extract aggregate field name");
    return FixedString<text.size()>::from(text);
}();
#if defined(__clang__)
#pragma clang diagnostic pop
#endif

template <class T> struct IsStdTupleLike : std::false_type {};
template <class T, std::size_t N> struct IsStdTupleLike<std::array<T, N>> : std::true_type {};
template <class A, class B> struct IsStdTupleLike<std::pair<A, B>> : std::true_type {};
template <class... Ts> struct IsStdTupleLike<std::tuple<Ts...>> : std::true_type {};

} // namespace Detail

template <class T>
concept AggregateRecord =
    std::is_class_v<std::remove_cvref_t<T>> && std::is_aggregate_v<std::remove_cvref_t<T>> &&
    !std::is_polymorphic_v<std::remove_cvref_t<T>> &&
    !DisableAggregate<std::remove_cvref_t<T>>::value &&
    !Detail::IsStdTupleLike<std::remove_cvref_t<T>>::value &&
    requires(std::remove_cvref_t<T>& v) {
        Detail::tieAggregateImpl<std::remove_cvref_t<T>,
                                 Detail::detectAggregateArity<std::remove_cvref_t<T>>()>(v);
    };

template <AggregateRecord T>
inline constexpr std::size_t aggregateArity =
    Detail::detectAggregateArity<std::remove_cvref_t<T>>();

template <AggregateRecord T> [[nodiscard]] constexpr auto tieAggregate(T& obj) noexcept {
    return Detail::tieAggregateImpl<T, aggregateArity<T>>(obj);
}

template <AggregateRecord T, std::size_t I>
    requires(I < aggregateArity<T>)
inline constexpr auto aggregateFieldFixedName =
    Detail::aggregateFieldNameStorage<std::remove_cvref_t<T>, aggregateArity<T>, I>;

template <AggregateRecord T, std::size_t I>
    requires(I < aggregateArity<T>)
inline constexpr std::string_view aggregateFieldName = aggregateFieldFixedName<T, I>.view();

template <AggregateRecord T, std::size_t I>
    requires(I < aggregateArity<T>)
using AggregateFieldType = std::remove_reference_t<
    std::tuple_element_t<I, decltype(tieAggregate(std::declval<std::remove_cvref_t<T>&>()))>>;

} // namespace Alka
