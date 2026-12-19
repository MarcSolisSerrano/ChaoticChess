#pragma once

#include <vector>
#include <memory>

#include "NotificationHandler.h"
#include "ChaoticChess/Utils/Notification/NotificationDefinitions.h"

namespace Utils::Notification
{
    template<typename T>
    class NotificationBus
    {
        using TEventVector = std::vector<std::unique_ptr<TEvent>>;
        using TEventVectorIterator = typename TEventVector::iterator;
        using TEventVectorConstIterator = typename TEventVector::const_iterator;

        using TEventMap = std::unordered_map<T, TEventVector>;
        using TEventMapIterator = typename TEventMap::iterator;
        using TEventMapConstIterator = typename TEventMap::const_iterator;

    public:

        NotificationBus() = default;
        NotificationBus(TEventMap notifications);
        ~NotificationBus() noexcept;

        void AddEntry(T notification);
        void RemoveEntry(T notification);

        void TriggerNotification(T notification);

        [[nodiscard]] NotificationHandler<T> Subscribe(T notification, TEvent&& action);
        void Unsubscribe(T notification, TEvent*&& action);
        void UnsubscribeAll();

    private:

        TEventMap _notifications;
    };

    template <typename T>
    NotificationBus<T>::NotificationBus(TEventMap notifications) : _notifications(notifications)
    {}

    template <typename T>
    NotificationBus<T>::~NotificationBus() noexcept
    {
        UnsubscribeAll();
    }

    template <typename T>
    void NotificationBus<T>::AddEntry(T notification)
    {
        _notifications.emplace(notification, TEventVector{});
    }

    template <typename T>
    void NotificationBus<T>::RemoveEntry(T notification)
    {
        _notifications.erase(notification);
    }

    template <typename T>
    void NotificationBus<T>::TriggerNotification(T notification)
    {
        TEventVectorConstIterator itEnd {_notifications.at(notification).cend()};

        for (TEventVectorIterator it {_notifications.at(notification).begin()}; it != itEnd; ++it)
        {
            (**it)();
        }
    }

    template <typename T>
    NotificationHandler<T> NotificationBus<T>::Subscribe(T notification, TEvent&& action)
    {
        std::unique_ptr<TEvent> uniqueAction {std::make_unique<TEvent>(action)};
        NotificationHandler<T> handler {notification, uniqueAction.get()};
        _notifications.at(notification).push_back(std::move(uniqueAction));
        return handler;
    }

    template <typename T>
    void NotificationBus<T>::Unsubscribe(T notification, TEvent*&& action)
    {
        if (action == nullptr)
        {
            return;
        }

        TEventMapConstIterator itMapEnd {_notifications.cend()};

        for (TEventMapIterator itMap {_notifications.begin()}; itMap != itMapEnd; ++itMap)
        {
            if (itMap->first != notification)
            {
                continue;
            }

            TEventVectorConstIterator itValueEnd {itMap->second.cend()};

            for (TEventVectorIterator itValue {itMap->second.begin()}; itValue != itValueEnd; ++itValue)
            {
                if (itValue->get() != action)
                {
                    continue;
                }

                _notifications.at(itMap->first).erase(itValue);
                return;
            }
        }
    }

    template <typename T>
    void NotificationBus<T>::UnsubscribeAll()
    {
        _notifications.clear();
    }

}