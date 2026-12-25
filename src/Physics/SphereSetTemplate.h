#pragma once

#include <BBLibc/array.h>
#include <AnalyticGeometry/Matrix.h>
#include <AnalyticGeometry/BoundingBox.h>
#include <Physics/PhysicsTemplate.h>


class B_SphereSetTemplate : public B_PhysicsTemplateBase
{
public:
    B_SphereSetTemplate(array_t<B_Sphere> *spheres);

    /*
    * Module:                 Blade.exe
    * Entry point:            0x004B84C0
    * VC++ mangling:          ?ClassId@B_SphereSetTemplate@@UAEHXZ
    */
    virtual int ClassId()
    {
        return B_PHYSICS_TEMPLATE_CID_SPHERE_SET;
    }

    virtual ~B_SphereSetTemplate();
    virtual int unknown_method008(B_PhysicsTemplateBase *other);
    virtual int DetectCollisions(
        array_t<B_MapSector *> *sectors,
        int unknown2,
        int unknown3
    );
    virtual int unknown_method010(int unknown);
    virtual int BindConstraints();
    virtual const B_BoundingBox &GetBoundingBox();
    virtual void SetPose(const B_Matrix *pose);
    virtual B_Matrix &GetPose();
    virtual int IntersectSegment(
        const B_Vector &start,
        const B_Vector &end,
        B_Vector &hit
    );
    double unknown_004B8031(
        unsigned int index,
        const B_Vector &start,
        const B_Vector &direction
    );

    B_Matrix pose;
    B_BoundingBox boundingBox;
    array_t<B_Sphere> *spheres;
};

#ifdef __cplusplus
extern "C" {
#endif

/*
* Module:                 Blade.exe
* Data address:           0x00747DE8
*/
extern B_Vector gbl_sphere_centers[16];

#ifdef __cplusplus
}
#endif
