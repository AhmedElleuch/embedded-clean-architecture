#include "unity.h"
#include "Indicator.hpp"

/* ── stub ─────────────────────────────────────────────────────────────── */

class GpioStub : public IGpioOutput {
public:
    void set(bool state) override { lastState = state; setCount++; }
    void toggle()        override { toggleCount++; }
    void reset()         { lastState = false; setCount = 0; toggleCount = 0; }

    bool lastState   = false;
    int  setCount    = 0;
    int  toggleCount = 0;
};

static GpioStub  led;
static Indicator ind(led);

/* ── Unity hooks ──────────────────────────────────────────────────────── */

void setUp(void)
{
    led.reset();
    ind.setState(Indicator::State::Working);
    led.reset();     /* clear the set(false) from setState side-effects */
}

void tearDown(void) {}

/* ── helpers ──────────────────────────────────────────────────────────── */

static void tickN(int n)
{
    for (int i = 0; i < n; i++) ind.tick();
}

/* ── fault ────────────────────────────────────────────────────────────── */

void test_fault_led_on_after_one_tick(void)
{
    ind.setState(Indicator::State::Fault);
    led.reset();
    tickN(1);
    TEST_ASSERT_TRUE(led.lastState);
}

void test_fault_never_toggles(void)
{
    ind.setState(Indicator::State::Fault);
    led.reset();
    tickN(20);
    TEST_ASSERT_TRUE(led.lastState);
    TEST_ASSERT_EQUAL_INT(0, led.toggleCount);
}

/* ── working (slow blink) ─────────────────────────────────────────────── */

void test_working_no_toggle_before_slow_ticks(void)
{
    tickN(Indicator::kSlowTicks - 1);
    TEST_ASSERT_EQUAL_INT(0, led.toggleCount);
}

void test_working_toggles_at_slow_tick(void)
{
    tickN(Indicator::kSlowTicks);
    TEST_ASSERT_EQUAL_INT(1, led.toggleCount);
}

void test_working_toggle_count_matches_periods(void)
{
    tickN(Indicator::kSlowTicks * 3);
    TEST_ASSERT_EQUAL_INT(3, led.toggleCount);
}

/* ── connected (fast blink) ───────────────────────────────────────────── */

void test_connected_toggles_every_tick(void)
{
    ind.setState(Indicator::State::Connected);
    led.reset();
    tickN(5);
    TEST_ASSERT_EQUAL_INT(5, led.toggleCount);
}

/* ── state transitions ────────────────────────────────────────────────── */

void test_same_state_does_not_reset_ticks(void)
{
    tickN(Indicator::kSlowTicks - 1);
    ind.setState(Indicator::State::Working);
    tickN(1);
    TEST_ASSERT_EQUAL_INT(1, led.toggleCount);
}

void test_new_state_resets_ticks(void)
{
    tickN(Indicator::kSlowTicks - 1);
    ind.setState(Indicator::State::Connected);
    led.reset();
    tickN(1);
    TEST_ASSERT_EQUAL_INT(1, led.toggleCount);
}

void test_fault_to_working_resumes_blink(void)
{
    ind.setState(Indicator::State::Fault);
    tickN(10);
    ind.setState(Indicator::State::Working);
    led.reset();
    tickN(Indicator::kSlowTicks);
    TEST_ASSERT_EQUAL_INT(1, led.toggleCount);
}

void test_init_sets_led_off(void)
{
    GpioStub freshLed;
    Indicator freshInd(freshLed);
    TEST_ASSERT_FALSE(freshLed.lastState);
    TEST_ASSERT_EQUAL_INT(1, freshLed.setCount);
}

/* ── entry point ──────────────────────────────────────────────────────── */

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_fault_led_on_after_one_tick);
    RUN_TEST(test_fault_never_toggles);
    RUN_TEST(test_working_no_toggle_before_slow_ticks);
    RUN_TEST(test_working_toggles_at_slow_tick);
    RUN_TEST(test_working_toggle_count_matches_periods);
    RUN_TEST(test_connected_toggles_every_tick);
    RUN_TEST(test_same_state_does_not_reset_ticks);
    RUN_TEST(test_new_state_resets_ticks);
    RUN_TEST(test_fault_to_working_resumes_blink);
    RUN_TEST(test_init_sets_led_off);

    return UNITY_END();
}
