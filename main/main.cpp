#include "EspLogger.hpp"
#include "EspGpioOutput.hpp"
#include "FreeRtosAdapter.hpp"
#include "Indicator.hpp"

#define LED_PIN         GPIO_NUM_2
#define INDICATOR_PRIO  5
#define INDICATOR_STACK 2048

static EspLogger        logger;
static EspGpioOutput    ledGpio;
static FreeRtosAdapter  rtos;
static Indicator        indicator(ledGpio);

struct IndicatorTaskCtx { Indicator *ind; IRtos *rtos; };
static IndicatorTaskCtx ctx;

static void halt(const char *msg)
{
    logger.error("main", msg);
    while (true) {}
}

static void indicatorTask(void *arg)
{
    auto *c = static_cast<IndicatorTaskCtx *>(arg);
    while (true) {
        c->ind->tick();
        c->rtos->delayMs(Indicator::kTickMs);
    }
}

extern "C" void app_main()
{
    if (ledGpio.init(LED_PIN) != Err::Ok)
        halt("LED GPIO init failed");

    indicator.setState(Indicator::State::Working);

    ctx = { &indicator, &rtos };
    rtos.taskCreate("indicator", indicatorTask, &ctx, INDICATOR_STACK, INDICATOR_PRIO);
}
