#pragma once

#include "ChaoticChess/Utils/Notification/NotificationDefinitions.h"

namespace Utils::Notification
{
    template<typename T>
    class NotificationHandler
    {
    public:

        NotificationHandler() = default;
        NotificationHandler(T value, TEvent* action);

        NotificationHandler(const NotificationHandler& other) = delete;
        NotificationHandler& operator=(const NotificationHandler& other) = delete;
        NotificationHandler(NotificationHandler&& other) noexcept;
        NotificationHandler& operator=(NotificationHandler&& other) noexcept;

        ~NotificationHandler();

    private:

        void Unsubscribe();

        T _value {};
        TEvent* _action {nullptr};

    };

    template <typename T>
    NotificationHandler<T>::NotificationHandler(T value, TEvent* action) : _value(value), _action(action)
    {}

    template <typename T>
    NotificationHandler<T>::NotificationHandler(NotificationHandler&& other) noexcept : _value(std::move(other._value)),
        _action(std::move(other._action))
    {
        other._action = nullptr;
    }

    template <typename T>
    NotificationHandler<T>& NotificationHandler<T>::operator=(NotificationHandler&& other) noexcept
    {
        if (this != &other)
        {
            _value = std::move(other._value);
            _action = std::move(other._action);

            other._action = nullptr;
        }

        return *this;
    }

    template <typename T>
    NotificationHandler<T>::~NotificationHandler()
    {
        if (_action != nullptr)
        {
            Unsubscribe();
        }
    }

    template <typename T>
    void NotificationHandler<T>::Unsubscribe()
    {
        //TurnManager::GetInstance().UnsubscribeToTurn(_value, _action);
    }
}
