#include <gtest/gtest.h>
#include <Utils/FieldOffset.h>
#include <bld_system.h>
#include <BWorld/BMap.h>


TEST(HitInfoTests, SizeOf)
{
    EXPECT_EQ(sizeof(B_HitInfo), 0x00C);
}

TEST(HitInfoTests, Fields)
{
    EXPECT_OFFSET_EQ(B_HitInfo, sector, 0x000);
    EXPECT_OFFSET_EQ(B_HitInfo, surface, 0x004);
    EXPECT_OFFSET_EQ(B_HitInfo, entity, 0x008);
}
