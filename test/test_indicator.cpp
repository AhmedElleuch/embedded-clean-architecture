#include <gtest/gtest.h>
#include "Indicator.hpp"

/* ── stub ─────────────────────────────────────────────────────────────── */

class GpioStub : public IGpioOutput {
public:
    void set(bool state) override { lastState = state; setCount++; }
    void toggle()        override { toggleCount++; }
    void reset()         { lastState = false; setCount = 0; toggleCount = 0; }

    bool lastState  = false;
    int  setCount   = 0;
    int  toggleCount = 0;
};

/* ── fixture ──────────────────────────────────────────────────────────── */

class IndicatorTest : public ::testing::Test {
protected:
    GpioStub  led;
    Indicator ind{led};

    void SetUp() override { led.reset(); }

    void tickN(int n) { for (int i = 0; i < n; i++) ind.tick(); }
};

/* ── fault ────────────────────────────────────────────────────────────── */

TEST_F(IndicatorTest, FaultLedsOnAfterOneTick)
{
    ind.setState(Indicator::State::Fault);
    tickN(1);
    EXPECT_TRUE(led.lastState);
}

TEST_F(IndicatorTest, FaultNeverToggles)
{
    ind.setState(Indicator::State::Fault);
    tickN(20);
    EXPECT_TRUE(led.lastState);
    EXPECT_EQ(led.toggleCount, 0);
}

/* ── working (slow blink) ─────────────────────────────────────────────── */

TEST_F(IndicatorTest, WorkingNoToggleBeforeSlowTicks)
{
    ind.setState(Indicator::State::Working);
    tickN(Indicator::kSlowTicks - 1);
    EXPECT_EQ(led.toggleCount, 0);
}

TEST_F(IndicatorTest, WorkingTogglesAtSlowTick)
{
    ind.setState(Indicator::State::Working);
    tickN(Indicator::kSlowTicks);
    EXPECT_EQ(led.toggleCount, 1);
}

TEST_F(IndicatorTest, WorkingToggleCountMatchesPeriods)
{
    ind.setState(Indicator::State::Working);
    tickN(Indicator::kSlowTicks * 3);
    EXPECT_EQ(led.toggleCount, 3);
}

/* ── connected (fast blink) ───────────────────────────────────────────── */

TEST_F(IndicatorTest, ConnectedTogglesEveryTick)
{
    ind.setState(Indicator::State::Connected);
    tickN(5);
    EXPECT_EQ(led.toggleCount, 5);
}

/* ── state transitions ────────────────────────────────────────────────── */

TEST_F(IndicatorTest, SameStateDoesNotResetTicks)
{
    ind.setState(Indicator::State::Working);
    tickN(Indicator::kSlowTicks - 1);
    ind.setState(Indicator::State::Working);  /* same state */
    tickN(1);
    EXPECT_EQ(led.toggleCount, 1);            /* ticks preserved → triggers */
}

TEST_F(IndicatorTest, NewStateResetsTicks)
{
    ind.setState(Indicator::State::Working);
    tickN(Indicator::kSlowTicks - 1);
    ind.setState(Indicator::State::Connected);
    led.reset();
    tickN(1);
    EXPECT_EQ(led.toggleCount, 1);            /* fast: fires on first tick */
}

TEST_F(IndicatorTest, FaultToWorkingResumesBlink)
{
    ind.setState(Indicator::State::Fault);
    tickN(10);
    ind.setState(Indicator::State::Working);
    led.reset();
    tickN(Indicator::kSlowTicks);
    EXPECT_EQ(led.toggleCount, 1);
}

TEST_F(IndicatorTest, InitSetsLedOff)
{
    /* SetUp() already reset led after construction, check setCount from ctor */
    GpioStub freshLed;
    Indicator freshInd(freshLed);
    EXPECT_FALSE(freshLed.lastState);
    EXPECT_EQ(freshLed.setCount, 1);
}
