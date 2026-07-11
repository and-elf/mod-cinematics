#include "timeline/Scheduler.h"
#include <gtest/gtest.h>

using namespace Cinematics;

namespace
{
    // Helper: a scene of DespawnActor commands tagged by name so we can read back ordering.
    TimedCommand tick(uint64_t at, std::string name)
    {
        return TimedCommand{at, DespawnActor{std::move(name)}};
    }

    std::string nameOf(Command const& c)
    {
        return std::get<DespawnActor>(c).id;
    }
}

TEST(SchedulerTest, EmitsNothingBeforeDue)
{
    Scheduler s;
    s.Load({tick(1000, "a")});
    EXPECT_TRUE(s.Advance(999).empty());
    EXPECT_FALSE(s.Finished());
}

TEST(SchedulerTest, EmitsAtExactTimestampInclusive)
{
    Scheduler s;
    s.Load({tick(1000, "a")});
    auto due = s.Advance(1000);
    ASSERT_EQ(due.size(), 1u);
    EXPECT_EQ(nameOf(due[0]), "a");
    EXPECT_TRUE(s.Finished());
}

TEST(SchedulerTest, DoesNotReEmit)
{
    Scheduler s;
    s.Load({tick(1000, "a")});
    s.Advance(1000);
    EXPECT_TRUE(s.Advance(2000).empty());
}

// A laggy tick that jumps past several commands must still emit all of them, in order — the
// timeline never drops a beat.
TEST(SchedulerTest, CatchesUpAcrossAGap)
{
    Scheduler s;
    s.Load({tick(100, "a"), tick(200, "b"), tick(300, "c")});
    auto due = s.Advance(1000);
    ASSERT_EQ(due.size(), 3u);
    EXPECT_EQ(nameOf(due[0]), "a");
    EXPECT_EQ(nameOf(due[1]), "b");
    EXPECT_EQ(nameOf(due[2]), "c");
}

TEST(SchedulerTest, SortsOnLoad)
{
    Scheduler s;
    s.Load({tick(300, "c"), tick(100, "a"), tick(200, "b")});
    auto due = s.Advance(300);
    ASSERT_EQ(due.size(), 3u);
    EXPECT_EQ(nameOf(due[0]), "a");
    EXPECT_EQ(nameOf(due[2]), "c");
}

TEST(SchedulerTest, RewindReplays)
{
    Scheduler s;
    s.Load({tick(100, "a")});
    EXPECT_EQ(s.Advance(100).size(), 1u);
    s.Rewind();
    EXPECT_FALSE(s.Finished());
    EXPECT_EQ(s.Advance(100).size(), 1u);
}
