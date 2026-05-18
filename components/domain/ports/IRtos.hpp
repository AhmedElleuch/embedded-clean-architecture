#pragma once

#include <cstdint>

class IRtos {
public:
    using TaskFn = void (*)(void *arg);

    virtual ~IRtos() = default;
    virtual void delayMs    (uint32_t ms)                                                    = 0;
    virtual void taskCreate (const char *name, TaskFn fn, void *arg,
                             uint32_t stackWords, int priority)                              = 0;
    virtual void *mutexCreate ()                                                             = 0;
    virtual void  mutexLock   (void *mutex)                                                  = 0;
    virtual void  mutexUnlock (void *mutex)                                                  = 0;
};
