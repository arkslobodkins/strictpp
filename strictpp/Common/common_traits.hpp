// Copyright (c) Arkadijs Slobodkins.
// All rights reserved. See the project's LICENSE file for permitted uses.


/// @file
/// @brief Common type traits and argument-pack utilities.


#pragma once


#include <concepts>
#include <cstddef>
#include <tuple>
#include <type_traits>
#include <utility>


namespace spp {


/// @brief Concept wrapper for `std::is_base_of_v<B, D>`.
template <typename B, typename D> concept BaseOf = std::is_base_of_v<B, D>;


/// @brief Alias for `std::same_as<T, U>`.
template <typename T, typename U> concept SameAs = std::same_as<T, U>;


/// @brief Concept wrapper for `std::is_const_v<T>`.
/// @note References are not `const`. Use `IsConst<RemoveRef<T>>` to inspect the referred-to type.
template <typename T> concept IsConst = std::is_const_v<T>;


/// @brief Alias for `std::add_const_t<T>`.
/// @note Reference types are unchanged: `AddConst<int&>` is `int&`.
template <typename T>
using AddConst = std::add_const_t<T>;


/// @brief Alias for `std::remove_reference_t<T>`.
template <typename T>
using RemoveRef = std::remove_reference_t<T>;


/// @brief Alias for `std::remove_cvref_t<T>`.
template <typename T>
using RemoveCVRef = std::remove_cvref_t<T>;


/// @brief Alias for the nested `value_type` of `T`, with references removed.
template <typename T>
using ValueTypeOf = RemoveRef<T>::value_type;


/// @brief Adds `spp` to the associated namespaces of wrapper types defined in `spp::detail`.
struct WrapperADLTag;


/// @brief Wrapper for implementing constructor overloads that leave objects uninitialized.
struct [[maybe_unused]] Uninitialized {};


namespace detail {


// Requires clause ensures a valid tuple index.
template <std::size_t offset, typename... Args>
   requires(offset > 0) && (sizeof...(Args) >= offset)
struct LastPackTraits {
   using type = std::tuple_element_t<sizeof...(Args) - offset, std::tuple<Args...>>;
};


/// @brief Selects the last type in a parameter pack.
template <typename... Args>
using LastTypeOf = LastPackTraits<1, Args...>::type;


/// @brief Selects the second-to-last type in a parameter pack.
template <typename... Args>
using SecondLastTypeOf = LastPackTraits<2, Args...>::type;


/// @return The last argument by value, constructed by forwarding the selected argument.
template <typename... Args>
   requires(sizeof...(Args) >= 1)
[[nodiscard]] constexpr auto last_value_of(Args&&... args) {
   return std::get<sizeof...(Args) - 1>(std::forward_as_tuple(std::forward<Args>(args)...));
}


/// @return The second-to-last argument by value, constructed by forwarding the selected argument.
template <typename... Args>
   requires(sizeof...(Args) >= 2)
[[nodiscard]] constexpr auto second_last_value_of(Args&&... args) {
   return std::get<sizeof...(Args) - 2>(std::forward_as_tuple(std::forward<Args>(args)...));
}


} // namespace detail


} // namespace spp
