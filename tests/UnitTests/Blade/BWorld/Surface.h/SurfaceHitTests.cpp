#include <gtest/gtest.h>
#include <Utils/FieldOffset.h>
#include <bld_system.h>
#include <BWorld/Surface.h>


TEST(SurfaceHitTests, SizeOf)
{
    EXPECT_EQ(sizeof(B_SurfaceHit), 0x03C);
}

TEST(SurfaceHitTests, Fields)
{
    EXPECT_OFFSET_EQ(B_SurfaceHit, nextSector, 0x000);
    EXPECT_OFFSET_EQ(B_SurfaceHit, texture, 0x004);
    EXPECT_OFFSET_EQ(B_SurfaceHit, edgeCount, 0x008);
    EXPECT_OFFSET_EQ(B_SurfaceHit, edges, 0x00C);
}
