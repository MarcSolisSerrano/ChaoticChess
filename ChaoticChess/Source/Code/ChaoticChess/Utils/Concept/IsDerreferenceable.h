#pragma once

namespace Utils::Concept
{
    template<typename T>
    concept IsDerreferenceable = requires(const T& ptr)
    {
        *ptr;
        ptr == nullptr;
        static_cast<bool>(ptr);
    };

    template<typename T>
    decltype(auto) GetValue(const T& value)
    {
        if constexpr(IsDerreferenceable<T>)
        {
            return *value;
        }
        else
        {
            return value;
        }
    }
}