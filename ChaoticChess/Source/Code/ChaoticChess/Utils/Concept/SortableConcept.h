#pragma once
#include <concepts>

#include "IsDerreferenceable.h"

namespace Utils::Concept
{
    template<typename T>
    concept SortableConcept = requires(const T& lhs, const T& rhs)
    {
        {lhs < rhs} -> std::convertible_to<bool>;
        {lhs == rhs} -> std::convertible_to<bool>;
        {lhs > rhs} -> std::convertible_to<bool>;
    }
    &&
    (!IsDerreferenceable<T> || requires(const T& lhs, const T& rhs)
    {
       {*lhs < *rhs} -> std::convertible_to<bool>;
       {*lhs == *rhs} -> std::convertible_to<bool>;
       {*lhs > *rhs} -> std::convertible_to<bool>;
    });
}
