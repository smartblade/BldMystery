#pragma once

#include <BBLibc/array.h>
#include <AnalyticGeometry/Vector.h>

class B_MapSector;

class B_Sphere
{
public:
    B_Sphere();

    B_Vector center;
    double radius;
};

class B_BoundingBox
{
public:
    B_BoundingBox();
    B_BoundingBox(const B_Vector &minCoords, const B_Vector &maxCoords);

    void CollectIntersectingSectors(
        const B_Array<B_MapSector> &sectors,
        B_Array<B_MapSector> &outBuffer
    );
    unsigned int Intersects(const B_MapSector *sector) const;

    B_Vector minCoords;
    B_Vector maxCoords;
};
