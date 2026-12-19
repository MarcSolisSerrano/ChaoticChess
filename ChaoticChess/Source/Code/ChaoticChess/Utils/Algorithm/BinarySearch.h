#pragma once
#include <assert.h>
#include <vector>

#include "ChaoticChess/Utils/Concept/IsDerreferenceable.h"

namespace Utils::Algorithm
{
    template <typename T>
    [[nodiscard]] decltype(std::vector<T>::const_iterator) BinarySearch(const std::vector<T>& vector, const T& target)
    {
        using typeSize = decltype(std::vector<T>::size_type);
        
        if (vector.empty())
        {
            return vector.cbegin();
        }

        typeSize firstIndex {0};

        typeSize lastIndex {vector.size() - 1};

        while (Concept::GetValue(vector.at(firstIndex)) <= Concept::GetValue(vector.at(lastIndex)))
        {
            typeSize midIndex {firstIndex + (lastIndex - firstIndex) / 2};

            T middleIndexValue {vector.at(midIndex)};

            if (Concept::GetValue(middleIndexValue) == Concept::GetValue(target))
            {
                return vector.cbegin() + midIndex;
            }

            if (Concept::GetValue(middleIndexValue) > Concept::GetValue(target))
            {
                lastIndex = midIndex - 1;
            }
            else
            {
                firstIndex = midIndex + 1;
            }
        }

        assert(false && "Non-comparable type");

        return vector.cend();
    }
}
