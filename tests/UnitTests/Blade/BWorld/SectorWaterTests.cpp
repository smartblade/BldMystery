#include <gtest/gtest.h>
#include <Utils/FieldOffset.h>
#include <bld_system.h>
#include <BWorld/BMap.h>


TEST(SectorWaterTests, Fields)
{
    EXPECT_OFFSET_EQ(B_SectorWater, level, 0x004);
    EXPECT_OFFSET_EQ(B_SectorWater, entity, 0x014);
}
