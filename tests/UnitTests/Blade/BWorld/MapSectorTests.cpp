#include <gtest/gtest.h>
#include <Utils/FieldOffset.h>
#include <bld_system.h>
#include <BWorld/BMap.h>


TEST(MapSectorTests, SizeOf)
{
    EXPECT_EQ(sizeof(B_MapSector), 0x220);
}

TEST(MapSectorTests, Fields)
{
    EXPECT_OFFSET_EQ(B_MapSector, funcs, 0x018);
    EXPECT_OFFSET_EQ(B_MapSector, breakData, 0x01C);
    EXPECT_OFFSET_EQ(B_MapSector, groupId, 0x020);
    EXPECT_OFFSET_EQ(B_MapSector, lastQueryId, 0x054);
    EXPECT_OFFSET_EQ(B_MapSector, isActive, 0x058);
    EXPECT_OFFSET_EQ(B_MapSector, boundingBox, 0x05C);
    EXPECT_OFFSET_EQ(B_MapSector, unknownField08C, 0x08C);
    EXPECT_OFFSET_EQ(B_MapSector, atmosphere, 0x0A4);
    EXPECT_OFFSET_EQ(B_MapSector, activeSurface, 0x0A8);
    EXPECT_OFFSET_EQ(B_MapSector, unknownField0AC, 0x0AC);
    EXPECT_OFFSET_EQ(B_MapSector, water, 0x0B8);
    EXPECT_OFFSET_EQ(B_MapSector, lights, 0x0BC);
    EXPECT_OFFSET_EQ(B_MapSector, entities, 0x1F8);
    EXPECT_OFFSET_EQ(B_MapSector, unknown204, 0x204);
}
