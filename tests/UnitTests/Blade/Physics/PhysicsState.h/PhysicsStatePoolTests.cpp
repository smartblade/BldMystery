#include <gtest/gtest.h>
#include <Utils/FieldOffset.h>
#include <bld_system.h>
#include <Physics/PhysicsState.h>


TEST(PhysicsStatePoolTests, SizeOf)
{
    EXPECT_EQ(sizeof(B_PhysicsStatePool), 0x1C);
}

TEST(PhysicsStatePoolTests, Fields)
{
    EXPECT_OFFSET_EQ(B_PhysicsStatePool, next, 0x018);
}
