#include <gtest/gtest.h>
#include <Utils/FieldOffset.h>
#include <bld_system.h>
#include <Physics/PhysicsState.h>


TEST(PhysicsFaceStateTests, SizeOf)
{
    EXPECT_EQ(sizeof(B_PhysicsFaceState), 0x2C);
}

TEST(PhysicsFaceStateTests, Fields)
{
    EXPECT_OFFSET_EQ(B_PhysicsFaceState, unknownField020, 0x020);
}
