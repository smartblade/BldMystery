#include <gtest/gtest.h>
#include <Utils/FieldOffset.h>
#include <bld_system.h>
#include <BWorld/BMap.h>


TEST(SectorEntityLinkTests, Fields)
{
    EXPECT_OFFSET_EQ(B_SectorEntityLink, next, 0x004);
    EXPECT_OFFSET_EQ(B_SectorEntityLink, entity, 0x00C);
}
