#pragma once

#include "ports/IRtos.hpp"

class FreeRtosAdapter : public IRtos {
public:
    void  delayMs    (uint32_t ms)                                              override;
    void  taskCreate (const char *name, TaskFn fn, void *arg,
                      uint32_t stackWords, int priority)                        override;
    void *mutexCreate()                                                         override;
    void  mutexLock  (void *mutex)                                              override;
    void  mutexUnlock(void *mutex)                                              override;
};
