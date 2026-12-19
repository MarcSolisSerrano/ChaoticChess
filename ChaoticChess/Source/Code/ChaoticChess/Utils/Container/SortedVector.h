#pragma once
#include <vector>

#include "ChaoticChess/Utils/Concept/SortableConcept.h"
#include "ChaoticChess/Utils/Algorithm/BinarySearch.h"

namespace Utils::Container
{
    template<Concept::SortableConcept T>
    class SortedVector
    {
    public:

        std::vector<T>::iterator begin() const;
        std::vector<T>::iterator end() const;

        void Push(T newValue);

    private:

        std::vector<T> _container;
    };

    template <Concept::SortableConcept T>
    typename std::vector<T>::iterator SortedVector<T>::begin() const
    {
        return _container.begin();
    }

    template <Concept::SortableConcept T>
    typename std::vector<T>::iterator SortedVector<T>::end() const
    {
        return _container.end();
    }

    template <Concept::SortableConcept T>
    void SortedVector<T>::Push(T newValue)
    {
        decltype(std::vector<T>::const_iterator) index {Algorithm::BinarySearch(_container, newValue)};

        if (index == _container.cend())
        {
            return;
        }

        _container.insert(index, newValue);
    }
}