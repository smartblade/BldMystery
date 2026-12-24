#include <Physics/SphereSetTemplate.h>
#include <float.h>


#ifndef BLD_NATIVE

#ifdef __cplusplus
extern "C" {
#endif

B_Vector gbl_sphere_centers[16];

#ifdef __cplusplus
}
#endif

#endif


/*
................................................................................
................................................................................
................................................................................
................................................................................
*/


/*
* Module:                 Blade.exe
* Entry point:            0x004B483E
* VC++ mangling:          ??0B_SphereSetTemplate@@QAE@PAV?$array_t@VB_Sphere@@@@@Z
*/

B_SphereSetTemplate::B_SphereSetTemplate(array_t<B_Sphere> *spheres)
:
    spheres(spheres)
{
}


/*
* Module:                 Blade.exe
* Entry point:            0x004B48F3
* VC++ mangling:          ??1B_SphereSetTemplate@@UAE@XZ
*/

B_SphereSetTemplate::~B_SphereSetTemplate()
{
}


/*
................................................................................
................................................................................
................................................................................
................................................................................
*/


/*
* Module:                 Blade.exe
* Entry point:            0x004B4E76
* VC++ mangling:          ?DetectCollisions@B_SphereSetTemplate@@UAEHPAV?$array_t@PAVB_MapSector@@@@HH@Z
*/
#ifndef BLD_NATIVE
int B_SphereSetTemplate::DetectCollisions(
    array_t<B_MapSector *> *sectors,
    int unknown2,
    int unknown3
)
{
    return 0;
}
#endif

/*
* Module:                 Blade.exe
* Entry point:            0x004B550A
* VC++ mangling:          ?BindConstraints@B_SphereSetTemplate@@UAEHXZ
*/

int B_SphereSetTemplate::BindConstraints()
{
    return 2;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004B551A
* VC++ mangling:          ?unknown_method008@B_SphereSetTemplate@@UAEHPAVB_PhysicsTemplateBase@@@Z
*/

int B_SphereSetTemplate::unknown_method008(B_PhysicsTemplateBase *other)
{
    return 0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004B5529
* VC++ mangling:          ?unknown_method010@B_SphereSetTemplate@@UAEHH@Z
*/

int B_SphereSetTemplate::unknown_method010(int unknown)
{
    return 2;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004B553B
* VC++ mangling:          ?GetBoundingBox@B_SphereSetTemplate@@UAEABVB_BoundingBox@@XZ
*/

const B_BoundingBox &B_SphereSetTemplate::GetBoundingBox()
{
    return this->boundingBox;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004B554E
* VC++ mangling:          ?SetPose@B_SphereSetTemplate@@UAEXPBVB_Matrix@@@Z
*/

void B_SphereSetTemplate::SetPose(const B_Matrix *pose)
{
    this->pose = *pose;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004B556F
* VC++ mangling:          ?GetPose@B_SphereSetTemplate@@UAEAAVB_Matrix@@XZ
*/

B_Matrix &B_SphereSetTemplate::GetPose()
{
    return this->pose;
}


/*
................................................................................
................................................................................
................................................................................
................................................................................
*/


/*
* Module:                 Blade.exe
* Entry point:            0x004B8031
* VC++ mangling:          ?unknown_004B8031@B_SphereSetTemplate@@QAENIABVB_Vector@@0@Z
*/
#ifndef BLD_NATIVE
double B_SphereSetTemplate::unknown_004B8031(
    unsigned int index,
    const B_Vector &start,
    const B_Vector &direction
)
{
    return 0.0;
}
#endif

/*
................................................................................
................................................................................
................................................................................
................................................................................
*/


/*
* Module:                 Blade.exe
* Entry point:            0x004B8202
* VC++ mangling:          ?IntersectSegment@B_SphereSetTemplate@@UAEHABVB_Vector@@0AAV2@@Z
*/

int B_SphereSetTemplate::IntersectSegment(
    const B_Vector &start,
    const B_Vector &end,
    B_Vector &hit
)
{
    if (this->group == 1)
    {
        return 0;
    }
    unsigned int i;
    for (i = 0; i < this->spheres->size; i++)
    {
        gbl_sphere_centers[i] = this->spheres->elements[i].center * this->pose;
    }
    double minRatio = DBL_MAX;
    for (i = 0; i < this->spheres->size; i++)
    {
        minRatio = min(
            minRatio,
            this->unknown_004B8031(i, start, end - start)
        );
    }
    if (minRatio < 1.0)
    {
        hit = start + minRatio * (end - start);
        return 1;
    }
    return 0;
}


/*
................................................................................
................................................................................
................................................................................
................................................................................
*/
