#include <gtest/gtest.h>
#include <Utils/FieldOffset.h>
#include <bld_system.h>
#include <BBLibc/RDataTriangle.h>


TEST(MeshTriangleDataTests, SizeOf)
{
    EXPECT_EQ(sizeof(B_MeshTriangleData), 0x1C);
}

TEST(MeshTriangleDataTests, Fields)
{
    EXPECT_OFFSET_EQ(B_MeshTriangleData, bmpHandle, 0x000);
    EXPECT_OFFSET_EQ(B_MeshTriangleData, u, 0x004);
    EXPECT_OFFSET_EQ(B_MeshTriangleData, v, 0x010);
}
