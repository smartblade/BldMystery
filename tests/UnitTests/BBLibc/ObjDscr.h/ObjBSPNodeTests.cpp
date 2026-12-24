#include <gtest/gtest.h>
#include <Utils/FieldOffset.h>
#include <bld_system.h>
#include <BBLibc/ObjDscr.h>


TEST(ObjBSPNodeTests, SizeOf)
{
    EXPECT_EQ(sizeof(B_ObjBSPNode), 0x14);
}

TEST(ObjBSPNodeTests, Fields)
{
    EXPECT_OFFSET_EQ(B_ObjBSPNode, face, 0x000);
    EXPECT_OFFSET_EQ(B_ObjBSPNode, unknownField004, 0x004);
    EXPECT_OFFSET_EQ(B_ObjBSPNode, front, 0x00C);
    EXPECT_OFFSET_EQ(B_ObjBSPNode, back, 0x010);
}
