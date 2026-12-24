#include <Physics/PhysicsTemplate.h>
#include <Physics/PhysicsState.h>
#include <AnalyticGeometry/BoundingBox.h>
#include <BBLibc/ObjDscr.h>
#include <BBLibc/ResourceManager.h>
#include <math.h>
#include <float.h>


/*
................................................................................
................................................................................
................................................................................
................................................................................
*/


/*
* Module:                 Blade.exe
* Entry point:            0x004ACE39
* VC++ mangling:          ??0B_PhysicsTemplate@@QAE@ABVB_Name@@@Z
*/

B_PhysicsTemplate::B_PhysicsTemplate(const B_Name &name)
{
    this->resource = static_cast<B_ObjDscr *>(
        B_resource_manager.GetResource(B_CID_OBJDSCR, name)
    );
    if (this->resource == nullptr)
    {
        this->resource = static_cast<B_ObjDscr *>(
            B_resource_manager.GetResource(B_CID_AUTO_OBJDSCR, name)
        );
    }
    this->scale = 1.0;
    this->invScale = 1.0 / this->scale;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004ACF58
* VC++ mangling:          ??0B_PhysicsTemplate@@QAE@PAVB_ObjDscr@@@Z
*/

B_PhysicsTemplate::B_PhysicsTemplate(B_ObjDscr *resource)
:
    resource(resource)
{
    this->scale = 1.0;
    this->invScale = 1.0 / this->scale;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004AD047
* VC++ mangling:          ??1B_PhysicsTemplate@@UAE@XZ
*/

B_PhysicsTemplate::~B_PhysicsTemplate()
{
    this->stateCache.state = nullptr;
    B_resource_manager.FreeResource(this->resource);
}


/*
* Module:                 Blade.exe
* Entry point:            0x004AD0E7
* VC++ mangling:          ?Update@B_PhysicsTemplate@@QAEXXZ
*/

void B_PhysicsTemplate::Update()
{
    if (gbl_physics_state_pool.Acquire(this->stateCache))
    {
        return;
    }
    this->stateCache.state->unknown_004A5D67(
        this->resource->vertices.size,
        this->resource->faces.size
    );
    this->stateCache.state->boundingBox.minCoords =
        B_Vector(DBL_MAX, DBL_MAX, DBL_MAX);
    this->stateCache.state->boundingBox.maxCoords =
        B_Vector(-DBL_MAX, -DBL_MAX, -DBL_MAX);
    B_Vector *point = this->stateCache.state->vertices.elements;
    B_ObjVertex *modelVertex = this->resource->vertices.elements;
    unsigned int i;
    for (i = 0; i < this->resource->vertices.size; i++)
    {
        TransformPoint(*point, modelVertex->position, this->pose);
        this->stateCache.state->boundingBox.minCoords.x = min(
            this->stateCache.state->boundingBox.minCoords.x,
            point->x
        );
        this->stateCache.state->boundingBox.minCoords.y = min(
            this->stateCache.state->boundingBox.minCoords.y,
            point->y
        );
        this->stateCache.state->boundingBox.minCoords.z = min(
            this->stateCache.state->boundingBox.minCoords.z,
            point->z
        );
        this->stateCache.state->boundingBox.maxCoords.x = max(
            this->stateCache.state->boundingBox.maxCoords.x,
            point->x
        );
        this->stateCache.state->boundingBox.maxCoords.y = max(
            this->stateCache.state->boundingBox.maxCoords.y,
            point->y
        );
        this->stateCache.state->boundingBox.maxCoords.z = max(
            this->stateCache.state->boundingBox.maxCoords.z,
            point->z
        );
        point++;
        modelVertex++;
    }
    for (i = 0; i < this->resource->faces.size; i++)
    {
        this->stateCache.state->faces.elements[i].unknownField020 = 0;
    }
    this->stateCache.state->boundingBox.minCoords -=
        B_Vector(10.0, 10.0, 10.0);
    this->stateCache.state->boundingBox.maxCoords +=
        B_Vector(10.0, 10.0, 10.0);
}


/*
* Module:                 Blade.exe
* Entry point:            0x004AD615
* VC++ mangling:          ?SetPose@B_PhysicsTemplate@@UAEXPBVB_Matrix@@@Z
*/

void B_PhysicsTemplate::SetPose(const B_Matrix *pose)
{
    this->stateCache.state = nullptr;
    this->pose = *pose;
    double previousScale = this->scale;
    this->scale = static_cast<float>(
        sqrt(
            this->pose.m[0][0] * this->pose.m[0][0] +
                this->pose.m[0][1] * this->pose.m[0][1] +
                this->pose.m[0][2] * this->pose.m[0][2]
        )
    );
    if (fabs(this->scale - previousScale) < 0.001)
    {
        this->scale = previousScale;
    }
    this->invScale = 1.0 / this->scale;
}


/*
................................................................................
................................................................................
................................................................................
................................................................................
*/


/*
* Module:                 Blade.exe
* Entry point:            0x004B1203
* VC++ mangling:          ?DetectCollisions@B_PhysicsTemplate@@UAEHPAV?$array_t@PAVB_MapSector@@@@HH@Z
*/
#ifndef BLD_NATIVE
int B_PhysicsTemplate::DetectCollisions(
    array_t<B_MapSector *> *sectors,
    int unknown2,
    int unknown3
)
{
    return 0;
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
* Entry point:            0x004B1AB8
* VC++ mangling:          ?unknown_004B1AB8@B_PhysicsTemplate@@QAEHHHH@Z
*/
#ifndef BLD_NATIVE
int B_PhysicsTemplate::unknown_004B1AB8(
    int unknown1,
    int unknown2,
    int unknown3
)
{
    return 0;
}
#endif

/*
* Module:                 Blade.exe
* Entry point:            0x004B1E05
* VC++ mangling:          ?unknown_004B1E05@B_PhysicsTemplate@@QAEHHHH@Z
*/
#ifndef BLD_NATIVE
int B_PhysicsTemplate::unknown_004B1E05(
    int unknown1,
    int unknown2,
    int unknown3
)
{
    return 0;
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
* Entry point:            0x004B2B98
* VC++ mangling:          ?unknown_004B2B98@B_PhysicsTemplate@@QAEHH@Z
*/
#ifndef BLD_NATIVE
int B_PhysicsTemplate::unknown_004B2B98(int unknown)
{
    return 0;
}
#endif

/*
* Module:                 Blade.exe
* Entry point:            0x004B2E51
* VC++ mangling:          ?unknown_004B2E51@B_PhysicsTemplate@@QAEHH@Z
*/
#ifndef BLD_NATIVE
int B_PhysicsTemplate::unknown_004B2E51(int unknown)
{
    return 0;
}
#endif

/*
* Module:                 Blade.exe
* Entry point:            0x004B3000
* VC++ mangling:          ?BindConstraints@B_PhysicsTemplate@@UAEHXZ
*/

int B_PhysicsTemplate::BindConstraints()
{
    switch (this->contacts.type)
    {
        case 1:
            return this->unknown_004B2B98(this->unknownField038);
        case 2:
            return this->unknown_004B2E51(this->unknownField038);
        case 3:
            return this->unknown_004B1AB8(
                this->unknownField03C,
                this->unknownField038,
                this->unknownField040
            );
        case 4:
            return this->unknown_004B1E05(
                this->unknownField040,
                this->unknownField038,
                this->unknownField03C
            );
        default:
            return 2;
    }
}


/*
* Module:                 Blade.exe
* Entry point:            0x004B30A4
* VC++ mangling:          ?unknown_method008@B_PhysicsTemplate@@UAEHPAVB_PhysicsTemplateBase@@@Z
*/

int B_PhysicsTemplate::unknown_method008(B_PhysicsTemplateBase *other)
{
    return 0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004B30B3
* VC++ mangling:          ?unknown_method010@B_PhysicsTemplate@@UAEHH@Z
*/

int B_PhysicsTemplate::unknown_method010(int unknown)
{
    return 2;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004B30C5
* VC++ mangling:          ?unknown_004B30C5@B_PhysicsTemplate@@QAEXABVB_Vector@@0PAVB_ObjBSPNode@@PAN@Z
*/
#ifndef BLD_NATIVE
void B_PhysicsTemplate::unknown_004B30C5(
    const B_Vector &start,
    const B_Vector &end,
    B_ObjBSPNode *node,
    double *ratio
)
{
}
#endif

/*
* Module:                 Blade.exe
* Entry point:            0x004B34AF
* VC++ mangling:          ?IntersectSegment@B_PhysicsTemplate@@UAEHABVB_Vector@@0AAV2@@Z
*/

int B_PhysicsTemplate::IntersectSegment(
    const B_Vector &start,
    const B_Vector &end,
    B_Vector &hit
)
{
    if (this->group == 1)
    {
        return 0;
    }
    double ratio = 0.0;
    this->Update();
    const B_Vector &minCorner = this->stateCache.state->boundingBox.minCoords;
    const B_Vector &maxCorner = this->stateCache.state->boundingBox.maxCoords;
    if (
        (start.x > minCorner.x || end.x > minCorner.x) &&
        (start.y > minCorner.y || end.y > minCorner.y) &&
        (start.z > minCorner.z || end.z > minCorner.z) &&
        (start.x < maxCorner.x || end.x < maxCorner.x) &&
        (start.y < maxCorner.y || end.y < maxCorner.y) &&
        (start.z < maxCorner.z || end.z < maxCorner.z) &&
        (
            this->resource->bsp.front != nullptr ||
            this->resource->bsp.back != nullptr
        )
    )
    {
        this->unknown_004B30C5(start, end, &this->resource->bsp, &ratio);
        if (ratio > 0.0)
        {
            hit = start * ratio + end * (1.0 - ratio);
            return 1;
        }
    }
    return 0;
}


/*
................................................................................
................................................................................
................................................................................
................................................................................
*/


/*
* Module:                 Blade.exe
* Entry point:            0x004B3978
* VC++ mangling:          ?GetBoundingBox@B_PhysicsTemplate@@UAEABVB_BoundingBox@@XZ
*/

const B_BoundingBox &B_PhysicsTemplate::GetBoundingBox()
{
    this->Update();
    return this->stateCache.state->boundingBox;
}


/*
................................................................................
................................................................................
................................................................................
................................................................................
*/
