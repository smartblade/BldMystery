#include <gtest/gtest.h>
#include <Utils/FieldOffset.h>
#include <bld_system.h>
#include <BBLibc/Name.h>
#include <BWorld/BMap.h>


TEST(BreakSectorAuxTests, SizeOf)
{
    EXPECT_EQ(sizeof(B_BreakSectorAux), 0x018);
}

TEST(BreakSectorAuxTests, Fields)
{
    EXPECT_OFFSET_EQ(B_BreakSectorAux, positions, 0x000);
    EXPECT_OFFSET_EQ(B_BreakSectorAux, names, 0x014);
}
