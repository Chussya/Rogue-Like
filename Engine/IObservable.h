#pragma once

#include <algorithm>
#include <memory>
#include <vector>

namespace CustomEngine
{
    class IObserver;

    class IObservable : public std::enable_shared_from_this<IObservable>
    {
      public:
        __declspec(dllexport) void AddObserver(std::weak_ptr<IObserver> observer)
        {
            observers.push_back(observer);
        }

      protected:
        virtual void Emit()
        {
            auto self = shared_from_this();
            std::for_each(observers.begin(), observers.end(), [self](auto observer) {
                auto lockedObserver = observer.lock();
                if (lockedObserver)
                {
                    lockedObserver->Notify(self);
                }
            });
        }

      private:
        std::vector<std::weak_ptr<IObserver>> observers;
    };

    class IObserver
    {
      public:
        __declspec(dllexport) virtual void Notify(std::shared_ptr<IObservable> observable) = 0;
    };
} // namespace CustomEngine
