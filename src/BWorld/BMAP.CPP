#include <BWorld/BMap.h>

#include <Raster/RasterDevice.h>
#include <AnalyticGeometry/Polygon.h>
#include <Entities/Entity.h>
#include <BBLibc/MessageManager.h>
#include <BBLibc/ODataFile.h>
#include <BBLibc/PythonCall.h>
#include <BBLibc/Vararg.h>
#include <Python.h>
#include <math.h>
#include "bld_misc_funcs.h"


/*
................................................................................
................................................................................
................................................................................
................................................................................
*/


/*
* Module:                 Blade.exe
* Entry point:            0x0042D26A
* VC++ mangling:          ??0B_HitInfo@@QAE@XZ
*/

B_HitInfo::B_HitInfo()
:
    sector(nullptr),
    surface(nullptr),
    entity(nullptr)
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
* Entry point:            0x0042E011
* VC++ mangling:          ??5@YAAAVB_IDataFile@@AAV0@AAVB_SectorLights@@@Z
*/

B_IDataFile &operator >>(B_IDataFile &file, B_SectorLights &lights)
{
    file >> lights.ambient >> lights.flat;
    return file;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0042E03E
* VC++ mangling:          ??6@YAAAVB_ODataFile@@AAV0@AAVB_SectorLights@@@Z
*/

B_ODataFile &operator <<(B_ODataFile &file, B_SectorLights &lights)
{
    file << lights.ambient << lights.flat;
    return file;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0042E06B
* VC++ mangling:          ??0B_MapSector@@QAE@XZ
*/
#ifndef BLD_NATIVE
B_MapSector::B_MapSector()
{
}
#endif


/*
* Module:                 Blade.exe
* Entry point:            0x0042E26F
* VC++ mangling:          ??1B_MapSector@@UAE@XZ
*/
#ifndef BLD_NATIVE
B_MapSector::~B_MapSector()
{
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
* Entry point:            0x0042E464
* VC++ mangling:          ?CalculateBoundingBox@B_MapSector@@QAEXXZ
*/
#ifndef BLD_NATIVE
void B_MapSector::CalculateBoundingBox()
{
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
* Entry point:            0x0042EA77
* VC++ mangling:          ?ContainsPoint@B_MapSector@@QAEHABVB_Vector@@@Z
*/

int B_MapSector::ContainsPoint(const B_Vector &point)
{
    for (unsigned int i = 0; i < this->size; i++)
    {
        if (this->elements[i]->Distance(point) < -0.5)
        {
            return false;
        }
    }
    return true;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0042EAF7
* VC++ mangling:          ?ContainsPoint@B_MapSector@@QAEHABVB_Vector@@PAN@Z
*/

int B_MapSector::ContainsPoint(const B_Vector &point, double *minDistance)
{
    double distance;
    for (unsigned int i = 0; i < this->size; i++)
    {
        distance = this->elements[i]->Distance(point);
        if (this->elements[i]->Distance(point) < -0.5)
        {
            return false;
        }
        *minDistance = min(distance, *minDistance);
    }
    return true;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0042EBF6
* VC++ mangling:          ?CollectNearSurfaces@B_MapSector@@QAEHABVB_Vector@@PAV?$B_Array@VB_Surface@@@@N@Z
*/

int B_MapSector::CollectNearSurfaces(
    const B_Vector &point,
    B_Array<B_Surface> *surfaces,
    double maxDistance
)
{
    if (this->size == 0)
    {
        return true;
    }
    for (unsigned int i = 0; i < this->size; i++)
    {
        double distance = this->elements[i]->Distance(point);
        if (distance < 0.0)
        {
            surfaces->Clear(false);
            return false;
        }
        if (distance < maxDistance)
        {
            surfaces->Append(this->elements[i]);
        }
    }
    return true;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0042EE55
* VC++ mangling:          ?IntersectSegment@B_MapSector@@QAEHABVB_Vector@@0PAV2@HHPAVB_HitInfo@@@Z
*/

int B_MapSector::IntersectSegment(
    const B_Vector &start,
    const B_Vector &end,
    B_Vector *intersection,
    int flags,
    int checkEntities,
    B_HitInfo *hitInfo
)
{
    unsigned int i;
    double endDistance;
    double startDistance;
    double ratio;
    double maxT = 0.0;
    B_SurfaceHit hitData;
    B_Surface *exitSurface = nullptr;
    for (i = 0; i < this->size; i++)
    {
        endDistance = this->elements[i]->Distance(end);
        startDistance = this->elements[i]->Distance(start);
        if (endDistance < 0.0 && startDistance >= 0.0)
        {
            ratio = -endDistance / (startDistance - endDistance);
            if (maxT < ratio)
            {
                maxT = ratio;
                exitSurface = this->elements[i];
            }
        }
    }
    if (exitSurface != nullptr)
    {
        *intersection = start * maxT + (1.0 - maxT) * end;
    }
    else
    {
        *intersection = end;
    }
    int crossesWater = false;
    if (this->water != nullptr && (flags & 0x14) != 0)
    {
        endDistance = this->water->level - intersection->y;
        startDistance = this->water->level - start.y;
        if (endDistance < 0.0 && startDistance >= 0.0)
        {
            ratio = -endDistance / (startDistance - endDistance);
            *intersection = start * ratio + (1.0 - ratio) * *intersection;
            crossesWater = true;
        }
    }
    B_SectorEntityLink *entityNode = this->entities;
    int hitEntity = false;
    if (checkEntities != 0)
    {
        while (entityNode != nullptr)
        {
            if (
                entityNode->entity->unknown_method07C(
                    start,
                    *intersection,
                    intersection,
                    flags
                )
            )
            {
                if (hitInfo != nullptr)
                {
                    hitInfo->entity = entityNode->entity;
                }
                hitEntity = true;
            }
            entityNode = entityNode->next;
        }
    }
    if (hitEntity)
    {
        if (hitInfo != nullptr)
        {
            hitInfo->sector = this;
            hitInfo->surface = nullptr;
        }
        return true;
    }
    if (crossesWater)
    {
        if (hitInfo != nullptr)
        {
            hitInfo->entity = this->water->entity;
            hitInfo->sector = this;
            hitInfo->surface = nullptr;
        }
        return true;
    }
    if (exitSurface != nullptr)
    {
        if (exitSurface->unknown018(intersection, &hitData))
        {
            if (hitInfo != nullptr)
            {
                hitInfo->sector = this;
                hitInfo->surface = exitSurface;
                hitInfo->entity = nullptr;
            }
            return true;
        }
        if (hitData.nextSector != nullptr)
        {
            return hitData.nextSector->IntersectSegment(
                start,
                end,
                intersection,
                flags,
                checkEntities,
                hitInfo
            );
        }
        if (hitInfo != nullptr)
        {
            hitInfo->sector = this;
            hitInfo->surface = exitSurface;
            hitInfo->entity = nullptr;
        }
        return true;
    }
    return false;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0042F2F0
* VC++ mangling:          ?GetPlaneHitTime@@YANABVB_Vector@@00PBVB_Plane@@@Z
*/

double GetPlaneHitTime(
    const B_Vector &position,
    const B_Vector &velocity,
    const B_Vector &acceleration,
    const B_Plane *plane
)
{
    double a;
    double b;
    double c;
    double d;
    double t;
    a = acceleration * plane->normal * 0.5;
    b = velocity * plane->normal;
    c = plane->Distance(position);
    if (fabs(a) > 1e-6)
    {
        d = b * b - 4.0 * a * c;
        if (d < 0.0)
        {
            return -1.0;
        }
        d = sqrt(d);
        t = (-b - d) / (2.0 * a);
        if (t >= 0.0)
        {
            return t;
        }
        return (-b + d) / (2.0 * a);
    }
    return -c / b;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0042F3E8
* VC++ mangling:          ?IntersectTrajectory@B_MapSector@@QAENABVB_Vector@@00PAV2@NHHPAVB_HitInfo@@@Z
*/

double B_MapSector::IntersectTrajectory(
    const B_Vector &position,
    const B_Vector &velocity,
    const B_Vector &acceleration,
    B_Vector *point,
    double startTime,
    int flags,
    int checkEntities,
    B_HitInfo *hitInfo
)
{
    unsigned int i;
    double hitTime;
    double minTime = BLD_MAX_DOUBLE;
    B_SurfaceHit hitData;
    B_Surface *exitSurface = nullptr;
    for (i = 0; i < this->size; i++)
    {
        hitTime = GetPlaneHitTime(
            position,
            velocity,
            acceleration,
            this->elements[i]
        );
        if (startTime + 1e-6 < hitTime)
        {
            if (minTime > hitTime)
            {
                minTime = hitTime;
                exitSurface = this->elements[i];
            }
        }
        else if (
            this->unknownField0AC == this->elements[i] &&
            hitTime + 1e-6 > startTime &&
            (
                this->unknownField0AC->normal *
                (velocity + acceleration * hitTime)
            ) < 0.0 &&
            minTime > hitTime
        )
        {
            minTime = hitTime;
            exitSurface = this->elements[i];
        }
    }
    B_SectorEntityLink *entityNode = this->entities;
    int hitEntity = false;
    if (checkEntities != 0)
    {
        while (entityNode != nullptr)
        {
            if (
                (hitTime = entityNode->entity->unknown_method080(
                    position,
                    velocity,
                    acceleration,
                    point,
                    flags
                )) > 0.0 &&
                minTime > hitTime &&
                startTime + 1e-6 < hitTime
            )
            {
                if (hitInfo != nullptr)
                {
                    hitInfo->entity = entityNode->entity;
                }
                hitEntity = true;
                minTime = hitTime;
            }
            entityNode = entityNode->next;
        }
    }
    if (hitEntity)
    {
        if (hitInfo != nullptr)
        {
            hitInfo->sector = this;
            hitInfo->surface = nullptr;
        }
        return minTime;
    }
    if (exitSurface != nullptr)
    {
        *point =
            position +
            velocity * minTime +
            0.5 * acceleration * (minTime * minTime);
        if (exitSurface->unknown018(point, &hitData))
        {
            if (hitInfo != nullptr)
            {
                hitInfo->sector = this;
                hitInfo->surface = exitSurface;
                hitInfo->entity = nullptr;
            }
            return minTime;
        }
        if (hitData.nextSector != nullptr)
        {
            return hitData.nextSector->IntersectTrajectory(
                position,
                velocity,
                acceleration,
                point,
                minTime,
                flags,
                checkEntities,
                hitInfo
            );
        }
        if (hitInfo != nullptr)
        {
            hitInfo->sector = this;
            hitInfo->surface = exitSurface;
            hitInfo->entity = nullptr;
        }
        return minTime;
    }
    return -1.0;
}


/*
................................................................................
................................................................................
................................................................................
................................................................................
*/


/*
* Module:                 Blade.exe
* Entry point:            0x0042FFDC
* VC++ mangling:          ??5@YAAAVB_IDataFile@@AAV0@AAVB_MapSector@@@Z
*/

B_IDataFile &operator >>(B_IDataFile &file, B_MapSector &sector)
{
    unsigned int numSurfaces;
    B_Name atmosphereName;

    file >> atmosphereName;
    sector.atmosphere = B_3D_raster_device->GetAtmosphere(atmosphereName);
    file >> sector.lights;
    file >> numSurfaces;
    for (unsigned int i = 0; i < numSurfaces; i++)
    {
        B_Surface *surface = ReadSurface(file);
        if (surface->GetPolygon()->numVertices < 3)
        {
            delete surface;
        }
        else
        {
            sector.Append(surface);
        }
    }
    sector.CalculateBoundingBox();
    return file;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004301D3
* VC++ mangling:          ??6@YAAAVB_ODataFile@@AAV0@AAVB_MapSector@@@Z
*/

B_ODataFile &operator <<(B_ODataFile &file, B_MapSector &sector)
{
    file << B_3D_raster_device->GetAtmosphereName(sector.atmosphere);
    file << sector.lights;
    file << sector.size;
    for (unsigned int i = 0; i < sector.size; i++)
    {
        WriteSurface(file, sector[i]);
    }
    return file;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00430281
* VC++ mangling:          ??0B_Map@@QAE@XZ
*/

B_Map::B_Map()
:
    unknown030(0)
{
}


/*
* Module:                 Blade.exe
* Entry point:            0x00430323
* VC++ mangling:          ??1B_Map@@UAE@XZ
*/
#ifndef BLD_NATIVE
B_Map::~B_Map()
{
}
#endif

/*
* Module:                 Blade.exe
* Entry point:            0x0043051E
* VC++ mangling:          ?DeleteMap@B_Map@@QAEXH@Z
*/

void B_Map::DeleteMap(int mode)
{
    unsigned int i;
    switch (mode)
    {
        case 0:
            this->unknown018.Clear(false);
            this->Clear(true);
            break;
        case 1:
            this->unknown018.Clear(false);
            for (i = 0; i < this->size; i++)
            {
                this->elements[i]->Reset();
            }
            break;
        default:
            mout << vararg(
                "B_Map::DeleteMap() -> Unknown parameter %d.\n",
                mode
            );
            break;
    }
}


/*
................................................................................
................................................................................
................................................................................
................................................................................
*/


/*
* Module:                 Blade.exe
* Entry point:            0x00431B8B
* VC++ mangling:          ?unknown004@B_Map@@UAEXPAVB_ViewPose@@PAX@Z
*/
#ifndef BLD_NATIVE
void B_Map::unknown004(B_ViewPose *viewPose, void *cameraView)
{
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
* Entry point:            0x00432379
* VC++ mangling:          ??5@YAAAVB_IDataFile@@AAV0@AAVB_Map@@@Z
*/

B_IDataFile &operator >>(B_IDataFile &file, B_Map &map)
{
    return (file >> static_cast<B_Array<B_MapSector> &>(map));
}


/*
* Module:                 Blade.exe
* Entry point:            0x00432504
* VC++ mangling:          ??6@YAAAVB_ODataFile@@AAV0@AAVB_Map@@@Z
*/

B_ODataFile &operator <<(B_ODataFile &file, B_Map &map)
{
    file << map.size;
    for (unsigned int i = 0; i < map.size; i++)
    {
        file << *map.elements[i];
    }
    return file;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043255B
* VC++ mangling:          ?SetSectorOnEnterFunc@B_Map@@QAEHPAUPyObject@@I@Z
*/

int B_Map::SetSectorOnEnterFunc(PyObject *func, unsigned int sectorIndex)
{
    if (sectorIndex >= this->size || sectorIndex < 0)
    {
        return 0;
    }
    this->elements[sectorIndex]->SetOnEnterFunc(
        func,
        static_cast<int>(sectorIndex)
    );
    return 1;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043259B
* VC++ mangling:          ?SetSectorOnLeaveFunc@B_Map@@QAEHPAUPyObject@@I@Z
*/

int B_Map::SetSectorOnLeaveFunc(PyObject *func, unsigned int sectorIndex)
{
    if (sectorIndex >= this->size || sectorIndex < 0)
    {
        return 0;
    }
    this->elements[sectorIndex]->SetOnLeaveFunc(
        func,
        static_cast<int>(sectorIndex)
    );
    return 1;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004325DB
* VC++ mangling:          ?SetSectorOnHitFunc@B_Map@@QAEHPAUPyObject@@I@Z
*/

int B_Map::SetSectorOnHitFunc(PyObject *func, unsigned int sectorIndex)
{
    if (sectorIndex >= this->size || sectorIndex < 0)
    {
        return 0;
    }
    this->elements[sectorIndex]->SetOnHitFunc(
        func,
        static_cast<int>(sectorIndex)
    );
    return 1;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043261B
* VC++ mangling:          ?ClearSectorOnEnterFunc@B_Map@@QAEHI@Z
*/

int B_Map::ClearSectorOnEnterFunc(unsigned int sectorIndex)
{
    if (sectorIndex >= this->size || sectorIndex < 0)
    {
        return 0;
    }
    this->elements[sectorIndex]->ClearOnEnterFunc();
    return 1;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00432653
* VC++ mangling:          ?ClearSectorOnLeaveFunc@B_Map@@QAEHI@Z
*/

int B_Map::ClearSectorOnLeaveFunc(unsigned int sectorIndex)
{
    if (sectorIndex >= this->size || sectorIndex < 0)
    {
        return 0;
    }
    this->elements[sectorIndex]->ClearOnLeaveFunc();
    return 1;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043268B
* VC++ mangling:          ?ClearSectorOnHitFunc@B_Map@@QAEHI@Z
*/

int B_Map::ClearSectorOnHitFunc(unsigned int sectorIndex)
{
    if (sectorIndex >= this->size || sectorIndex < 0)
    {
        return 0;
    }
    this->elements[sectorIndex]->ClearOnHitFunc();
    return 1;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004326C3
* VC++ mangling:          ?SetOnEnterFunc@B_MapSector@@QAEHPAUPyObject@@H@Z
*/

int B_MapSector::SetOnEnterFunc(PyObject *func, int sectorIndex)
{
    if (this->funcs == nullptr)
    {
        this->funcs = new B_SectorFuncs(sectorIndex);
    }
    if (this->funcs == nullptr)
    {
        return 0;
    }
    this->funcs->SetOnEnterFunc(func);
    return 0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043272D
* VC++ mangling:          ?SetOnWalkOnFunc@B_MapSector@@QAEHPAUPyObject@@H@Z
*/

int B_MapSector::SetOnWalkOnFunc(PyObject *func, int sectorIndex)
{
    if (this->funcs == nullptr)
    {
        this->funcs = new B_SectorFuncs(sectorIndex);
    }
    if (this->funcs == nullptr)
    {
        return 0;
    }
    this->funcs->SetOnWalkOnFunc(func);
    return 0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00432797
* VC++ mangling:          ?SetOnWalkOutFunc@B_MapSector@@QAEHPAUPyObject@@H@Z
*/

int B_MapSector::SetOnWalkOutFunc(PyObject *func, int sectorIndex)
{
    if (this->funcs == nullptr)
    {
        this->funcs = new B_SectorFuncs(sectorIndex);
    }
    if (this->funcs == nullptr)
    {
        return 0;
    }
    this->funcs->SetOnWalkOutFunc(func);
    return 0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00432801
* VC++ mangling:          ?SetOnEnterFunc@B_MapSector@@QAEHP6AHHABVB_Entity@@@ZH@Z
*/

int B_MapSector::SetOnEnterFunc(SectorEntityFunc func, int sectorIndex)
{
    if (this->funcs == nullptr)
    {
        this->funcs = new B_SectorFuncs(sectorIndex);
    }
    if (this->funcs == nullptr)
    {
        return 0;
    }
    this->funcs->SetOnEnterFunc(func);
    return 0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043286B
* VC++ mangling:          ?ClearOnEnterFunc@B_MapSector@@QAEHXZ
*/

int B_MapSector::ClearOnEnterFunc()
{
    if (this->funcs != nullptr)
    {
        this->funcs->ClearOnEnterFunc();
        if (this->funcs->IsEmpty())
        {
            delete this->funcs;
            this->funcs = nullptr;
        }
    }
    return 1;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004328EE
* VC++ mangling:          ?ClearOnWalkOnFunc@B_MapSector@@QAEHXZ
*/

int B_MapSector::ClearOnWalkOnFunc()
{
    if (this->funcs != nullptr)
    {
        this->funcs->ClearOnWalkOnFunc();
        if (this->funcs->IsEmpty())
        {
            delete this->funcs;
            this->funcs = nullptr;
        }
    }
    return 1;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00432971
* VC++ mangling:          ?ClearOnWalkOutFunc@B_MapSector@@QAEHXZ
*/

int B_MapSector::ClearOnWalkOutFunc()
{
    if (this->funcs != nullptr)
    {
        this->funcs->ClearOnWalkOutFunc();
        if (this->funcs->IsEmpty())
        {
            delete this->funcs;
            this->funcs = nullptr;
        }
    }
    return 1;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004329F4
* VC++ mangling:          ?SetOnLeaveFunc@B_MapSector@@QAEHPAUPyObject@@H@Z
*/

int B_MapSector::SetOnLeaveFunc(PyObject *func, int sectorIndex)
{
    if (this->funcs == nullptr)
    {
        this->funcs = new B_SectorFuncs(sectorIndex);
    }
    if (this->funcs == nullptr)
    {
        return 0;
    }
    this->funcs->SetOnLeaveFunc(func);
    return 0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00432A5E
* VC++ mangling:          ?SetOnLeaveFunc@B_MapSector@@QAEHP6AHHABVB_Entity@@@ZH@Z
*/

int B_MapSector::SetOnLeaveFunc(SectorEntityFunc func, int sectorIndex)
{
    if (this->funcs == nullptr)
    {
        this->funcs = new B_SectorFuncs(sectorIndex);
    }
    if (this->funcs == nullptr)
    {
        return 0;
    }
    this->funcs->SetOnLeaveFunc(func);
    return 0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00432AC8
* VC++ mangling:          ?ClearOnLeaveFunc@B_MapSector@@QAEHXZ
*/

int B_MapSector::ClearOnLeaveFunc()
{
    if (this->funcs != nullptr)
    {
        this->funcs->ClearOnLeaveFunc();
        if (this->funcs->IsEmpty())
        {
            delete this->funcs;
            this->funcs = nullptr;
        }
    }
    return 1;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00432B4B
* VC++ mangling:          ?SetOnHitFunc@B_MapSector@@QAEHPAUPyObject@@H@Z
*/

int B_MapSector::SetOnHitFunc(PyObject *func, int sectorIndex)
{
    if (this->funcs == nullptr)
    {
        this->funcs = new B_SectorFuncs(sectorIndex);
    }
    if (this->funcs == nullptr)
    {
        return 0;
    }
    this->funcs->SetOnHitFunc(func);
    return 0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00432BB5
* VC++ mangling:          ?SetOnHitFunc@B_MapSector@@QAEHP6AHHPAVB_Entity@@PBVB_Vector@@@ZH@Z
*/

int B_MapSector::SetOnHitFunc(SectorHitFunc func, int sectorIndex)
{
    if (this->funcs == nullptr)
    {
        this->funcs = new B_SectorFuncs(sectorIndex);
    }
    if (this->funcs == nullptr)
    {
        return 0;
    }
    this->funcs->SetOnHitFunc(func);
    return 0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00432C1F
* VC++ mangling:          ?ClearOnHitFunc@B_MapSector@@QAEHXZ
*/

int B_MapSector::ClearOnHitFunc()
{
    if (this->funcs != nullptr)
    {
        this->funcs->ClearOnHitFunc();
        if (this->funcs->IsEmpty())
        {
            delete this->funcs;
            this->funcs = nullptr;
        }
    }
    return 1;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00432CA2
* VC++ mangling:          ?CallOnEnter@B_MapSector@@QAEHABVB_Entity@@@Z
*/

int B_MapSector::CallOnEnter(const B_Entity &entity)
{
    if (this->funcs != nullptr && gbl_clearing_level == 0)
    {
        return this->funcs->CallOnEnter(entity);
    }
    return 0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00432CD4
* VC++ mangling:          ?CallOnWalkOn@B_MapSector@@QAEHABVB_Entity@@@Z
*/

int B_MapSector::CallOnWalkOn(const B_Entity &entity)
{
    if (this->funcs != nullptr && gbl_clearing_level == 0)
    {
        return this->funcs->CallOnWalkOn(entity);
    }
    return 0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00432D06
* VC++ mangling:          ?CallOnWalkOut@B_MapSector@@QAEHABVB_Entity@@@Z
*/

int B_MapSector::CallOnWalkOut(const B_Entity &entity)
{
    if (this->funcs != nullptr && gbl_clearing_level == 0)
    {
        return this->funcs->CallOnWalkOut(entity);
    }
    return 0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00432D38
* VC++ mangling:          ?CallOnLeave@B_MapSector@@QAEHABVB_Entity@@@Z
*/

int B_MapSector::CallOnLeave(const B_Entity &entity)
{
    if (this->funcs != nullptr && gbl_clearing_level == 0)
    {
        return this->funcs->CallOnLeave(entity);
    }
    return 0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00432D6A
* VC++ mangling:          ?SetActiveSurface@B_MapSector@@QAEHABVB_Vector@@@Z
*/

int B_MapSector::SetActiveSurface(const B_Vector &normal)
{
    for (unsigned int i = 0; i < this->size; i++)
    {
        if (this->elements[i]->normal * normal > 0.999999)
        {
            this->activeSurface = this->elements[i];
            return 1;
        }
    }
    this->activeSurface = nullptr;
    return 0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00432DE8
* VC++ mangling:          ?GetActiveSurface@B_MapSector@@QAE?AVB_Vector@@XZ
*/

B_Vector B_MapSector::GetActiveSurface()
{
    if (this->activeSurface != nullptr)
    {
        return this->activeSurface->normal;
    }
    return B_Vector(0.0, 0.0, 0.0);
}


/*
* Module:                 Blade.exe
* Entry point:            0x00432E55
* VC++ mangling:          ?CallOnHit@B_MapSector@@QAEHPAVB_Entity@@PBVB_Vector@@11PBD@Z
*/

int B_MapSector::CallOnHit(
    B_Entity *source,
    const B_Vector *point,
    const B_Vector *direction,
    const B_Vector *normal,
    const char *materialName
)
{
    if (
        this->funcs != nullptr &&
        gbl_clearing_level == 0 &&
        (
            this->activeSurface == nullptr ||
            this->activeSurface->Distance(*point) < 10.0
        )
    )
    {
        return this->funcs->CallOnHit(
            source,
            point,
            direction,
            normal,
            materialName
        );
    }
    return 0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00432EEB
* VC++ mangling:          ??0B_SectorFuncs@@QAE@H@Z
*/

B_SectorFuncs::B_SectorFuncs(int sectorIndex)
:
    pyOnEnter(nullptr),
    onEnter(nullptr),
    pyOnLeave(nullptr),
    onLeave(nullptr),
    pyOnHit(nullptr),
    onHit(nullptr),
    pyOnWalkOn(nullptr),
    pyOnWalkOut(nullptr),
    sectorIndex(sectorIndex)
{
}


/*
* Module:                 Blade.exe
* Entry point:            0x00432F53
* VC++ mangling:          ??1B_SectorFuncs@@QAE@XZ
*/

B_SectorFuncs::~B_SectorFuncs()
{
    this->ClearOnEnterFunc();
    this->ClearOnLeaveFunc();
    this->ClearOnHitFunc();
    this->ClearOnWalkOnFunc();
    this->ClearOnWalkOutFunc();
}


/*
* Module:                 Blade.exe
* Entry point:            0x00432F86
* VC++ mangling:          ?SetOnEnterFunc@B_SectorFuncs@@QAEHPAUPyObject@@@Z
*/

int B_SectorFuncs::SetOnEnterFunc(PyObject *_OnEnterFunc)
{
    assert(_OnEnterFunc);
    Py_XDECREF(this->pyOnEnter);
    Py_INCREF(_OnEnterFunc);
    this->pyOnEnter = _OnEnterFunc;
    this->onEnter = nullptr;
    return 1;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00433010
* VC++ mangling:          ?GetOnEnterFunc@B_MapSector@@QAEPAUPyObject@@XZ
*/

PyObject *B_MapSector::GetOnEnterFunc()
{
    if (this->funcs != nullptr)
    {
        return this->funcs->GetOnEnterFunc();
    }
    return nullptr;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00433033
* VC++ mangling:          ?GetOnEnterFunc@B_SectorFuncs@@QAEPAUPyObject@@XZ
*/

PyObject *B_SectorFuncs::GetOnEnterFunc()
{
    return this->pyOnEnter;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00433043
* VC++ mangling:          ?SetOnWalkOnFunc@B_SectorFuncs@@QAEHPAUPyObject@@@Z
*/

int B_SectorFuncs::SetOnWalkOnFunc(PyObject *_OnWalkOnFunc)
{
    assert(_OnWalkOnFunc);
    Py_XDECREF(this->pyOnWalkOn);
    Py_INCREF(_OnWalkOnFunc);
    this->pyOnWalkOn = _OnWalkOnFunc;
    return 1;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004330CA
* VC++ mangling:          ?GetOnWalkOnFunc@B_SectorFuncs@@QAEPAUPyObject@@XZ
*/

PyObject *B_SectorFuncs::GetOnWalkOnFunc()
{
    return this->pyOnWalkOn;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004330DB
* VC++ mangling:          ?GetOnWalkOnFunc@B_MapSector@@QAEPAUPyObject@@XZ
*/

PyObject *B_MapSector::GetOnWalkOnFunc()
{
    if (this->funcs != nullptr)
    {
        return this->funcs->GetOnWalkOnFunc();
    }
    return nullptr;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004330FE
* VC++ mangling:          ?SetOnWalkOutFunc@B_SectorFuncs@@QAEHPAUPyObject@@@Z
*/

int B_SectorFuncs::SetOnWalkOutFunc(PyObject *_OnWalkOutFunc)
{
    assert(_OnWalkOutFunc);
    Py_XDECREF(this->pyOnWalkOut);
    Py_INCREF(_OnWalkOutFunc);
    this->pyOnWalkOut = _OnWalkOutFunc;
    return 1;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00433185
* VC++ mangling:          ?GetOnWalkOutFunc@B_MapSector@@QAEPAUPyObject@@XZ
*/

PyObject *B_MapSector::GetOnWalkOutFunc()
{
    if (this->funcs != nullptr)
    {
        return this->funcs->GetOnWalkOutFunc();
    }
    return nullptr;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004331A8
* VC++ mangling:          ?GetOnWalkOutFunc@B_SectorFuncs@@QAEPAUPyObject@@XZ
*/

PyObject *B_SectorFuncs::GetOnWalkOutFunc()
{
    return this->pyOnWalkOut;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004331B9
* VC++ mangling:          ?SetOnEnterFunc@B_SectorFuncs@@QAEHP6AHHABVB_Entity@@@Z@Z
*/

int B_SectorFuncs::SetOnEnterFunc(SectorEntityFunc _OnEnterFunc)
{
    assert(_OnEnterFunc);
    this->onEnter = _OnEnterFunc;
    Py_XDECREF(this->pyOnEnter);
    this->pyOnEnter = nullptr;
    return 1;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00433236
* VC++ mangling:          ?ClearOnEnterFunc@B_SectorFuncs@@QAEHXZ
*/

int B_SectorFuncs::ClearOnEnterFunc()
{
    if (this->onEnter != nullptr)
    {
        this->onEnter = nullptr;
    }
    else if (this->pyOnEnter != nullptr)
    {
        Py_DECREF(this->pyOnEnter);
        this->pyOnEnter = nullptr;
    }
    return 1;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043329D
* VC++ mangling:          ?ClearOnWalkOnFunc@B_SectorFuncs@@QAEHXZ
*/

int B_SectorFuncs::ClearOnWalkOnFunc()
{
    if (this->pyOnWalkOn != nullptr)
    {
        Py_DECREF(this->pyOnWalkOn);
        this->pyOnWalkOn = nullptr;
    }
    return 1;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004332F6
* VC++ mangling:          ?ClearOnWalkOutFunc@B_SectorFuncs@@QAEHXZ
*/

int B_SectorFuncs::ClearOnWalkOutFunc()
{
    if (this->pyOnWalkOut != nullptr)
    {
        Py_DECREF(this->pyOnWalkOut);
        this->pyOnWalkOut = nullptr;
    }
    return 1;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043334F
* VC++ mangling:          ?SetOnLeaveFunc@B_SectorFuncs@@QAEHPAUPyObject@@@Z
*/

int B_SectorFuncs::SetOnLeaveFunc(PyObject *_OnLeaveFunc)
{
    assert(_OnLeaveFunc);
    Py_XDECREF(this->pyOnLeave);
    Py_INCREF(_OnLeaveFunc);
    this->pyOnLeave = _OnLeaveFunc;
    this->onLeave = nullptr;
    return 1;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004333E0
* VC++ mangling:          ?GetOnLeaveFunc@B_MapSector@@QAEPAUPyObject@@XZ
*/

PyObject *B_MapSector::GetOnLeaveFunc()
{
    if (this->funcs != nullptr)
    {
        return this->funcs->GetOnLeaveFunc();
    }
    return nullptr;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00433403
* VC++ mangling:          ?GetOnLeaveFunc@B_SectorFuncs@@QAEPAUPyObject@@XZ
*/

PyObject *B_SectorFuncs::GetOnLeaveFunc()
{
    return this->pyOnLeave;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00433414
* VC++ mangling:          ?SetOnLeaveFunc@B_SectorFuncs@@QAEHP6AHHABVB_Entity@@@Z@Z
*/

int B_SectorFuncs::SetOnLeaveFunc(SectorEntityFunc _OnLeaveFunc)
{
    assert(_OnLeaveFunc);
    this->onLeave = _OnLeaveFunc;
    Py_XDECREF(this->pyOnLeave);
    this->pyOnLeave = nullptr;
    return 1;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00433498
* VC++ mangling:          ?ClearOnLeaveFunc@B_SectorFuncs@@QAEHXZ
*/

int B_SectorFuncs::ClearOnLeaveFunc()
{
    if (this->onLeave != nullptr)
    {
        this->onLeave = nullptr;
    }
    else if (this->pyOnLeave != nullptr)
    {
        Py_DECREF(this->pyOnLeave);
        this->pyOnLeave = nullptr;
    }
    return 1;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00433506
* VC++ mangling:          ?SetOnHitFunc@B_SectorFuncs@@QAEHPAUPyObject@@@Z
*/

int B_SectorFuncs::SetOnHitFunc(PyObject *_OnHitFunc)
{
    assert(_OnHitFunc);
    Py_XDECREF(this->pyOnHit);
    Py_INCREF(_OnHitFunc);
    this->pyOnHit = _OnHitFunc;
    this->onHit = nullptr;
    return 1;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00433597
* VC++ mangling:          ?GetOnHitFunc@B_MapSector@@QAEPAUPyObject@@XZ
*/

PyObject *B_MapSector::GetOnHitFunc()
{
    if (this->funcs != nullptr)
    {
        return this->funcs->GetOnHitFunc();
    }
    return nullptr;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004335BA
* VC++ mangling:          ?GetOnHitFunc@B_SectorFuncs@@QAEPAUPyObject@@XZ
*/

PyObject *B_SectorFuncs::GetOnHitFunc()
{
    return this->pyOnHit;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004335CB
* VC++ mangling:          ?SetOnHitFunc@B_SectorFuncs@@QAEHP6AHHPAVB_Entity@@PBVB_Vector@@@Z@Z
*/

int B_SectorFuncs::SetOnHitFunc(SectorHitFunc _OnHitFunc)
{
    assert(_OnHitFunc);
    this->onHit = _OnHitFunc;
    Py_XDECREF(this->pyOnHit);
    this->pyOnHit = nullptr;
    return 1;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043364F
* VC++ mangling:          ?ClearOnHitFunc@B_SectorFuncs@@QAEHXZ
*/

int B_SectorFuncs::ClearOnHitFunc()
{
    if (this->onHit != nullptr)
    {
        this->onHit = nullptr;
    }
    else if (this->pyOnHit != nullptr)
    {
        Py_DECREF(this->pyOnHit);
        this->pyOnHit = nullptr;
    }
    return 1;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004336BD
* VC++ mangling:          ?CallOnHit@B_SectorFuncs@@QAEHPAVB_Entity@@PBVB_Vector@@11PBD@Z
*/

int B_SectorFuncs::CallOnHit(
    B_Entity *source,
    const B_Vector *point,
    const B_Vector *direction,
    const B_Vector *normal,
    const char *materialName
)
{
    if (this->onHit != nullptr)
    {
        return this->onHit(this->sectorIndex, source, point);
    }
    if (this->pyOnHit != nullptr)
    {
        PyObject *args = PyTuple_New(12);
        PyObject *indexObj = PyInt_FromLong(this->sectorIndex);
        PyObject *sourceName = PyString_FromString(source->name.String());
        PyObject *pointX = PyFloat_FromDouble(point->x);
        PyObject *pointY = PyFloat_FromDouble(point->y);
        PyObject *pointZ = PyFloat_FromDouble(point->z);
        PyObject *directionX = PyFloat_FromDouble(direction->x);
        PyObject *directionY = PyFloat_FromDouble(direction->y);
        PyObject *directionZ = PyFloat_FromDouble(direction->z);
        PyObject *normalX = PyFloat_FromDouble(normal->x);
        PyObject *normalY = PyFloat_FromDouble(normal->y);
        PyObject *normalZ = PyFloat_FromDouble(normal->z);
        PyObject *material;
        if (materialName != nullptr)
        {
            material = PyString_FromString(materialName);
        }
        else
        {
            material = PyString_FromString("");
        }
        PyTuple_SET_ITEM(args, 0, indexObj);
        PyTuple_SET_ITEM(args, 1, sourceName);
        PyTuple_SET_ITEM(args, 2, pointX);
        PyTuple_SET_ITEM(args, 3, pointY);
        PyTuple_SET_ITEM(args, 4, pointZ);
        PyTuple_SET_ITEM(args, 5, directionX);
        PyTuple_SET_ITEM(args, 6, directionY);
        PyTuple_SET_ITEM(args, 7, directionZ);
        PyTuple_SET_ITEM(args, 8, normalX);
        PyTuple_SET_ITEM(args, 9, normalY);
        PyTuple_SET_ITEM(args, 10, normalZ);
        PyTuple_SET_ITEM(args, 11, material);
        PyObject *result = CallPythonObject(this->pyOnHit, args);
        Py_DECREF(args);
        if (result != nullptr)
        {
            Py_DECREF(result);
        }
        return 1;
    }
    return 0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043390E
* VC++ mangling:          ?CallOnEnter@B_SectorFuncs@@QAEHABVB_Entity@@@Z
*/

int B_SectorFuncs::CallOnEnter(const B_Entity &entity)
{
    if (this->onEnter != nullptr)
    {
        return this->onEnter(this->sectorIndex, entity);
    }
    if (this->pyOnEnter != nullptr)
    {
        PyObject *args = PyTuple_New(2);
        PyObject *indexObj = PyInt_FromLong(this->sectorIndex);
        PyObject *entityName = PyString_FromString(entity.name.String());
        PyTuple_SET_ITEM(args, 0, indexObj);
        PyTuple_SET_ITEM(args, 1, entityName);
        PyObject *result = CallPythonObject(this->pyOnEnter, args);
        Py_DECREF(args);
        if (result != nullptr)
        {
            Py_DECREF(result);
        }
        return 1;
    }
    return 0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00433A0A
* VC++ mangling:          ?CallOnWalkOn@B_SectorFuncs@@QAEHABVB_Entity@@@Z
*/

int B_SectorFuncs::CallOnWalkOn(const B_Entity &entity)
{
    if (this->pyOnWalkOn != nullptr)
    {
        PyObject *args = PyTuple_New(2);
        PyObject *indexObj = PyInt_FromLong(this->sectorIndex);
        PyObject *entityName = PyString_FromString(entity.name.String());
        PyTuple_SET_ITEM(args, 0, indexObj);
        PyTuple_SET_ITEM(args, 1, entityName);
        PyObject *result = CallPythonObject(this->pyOnWalkOn, args);
        Py_DECREF(args);
        if (result != nullptr)
        {
            Py_DECREF(result);
        }
        return 1;
    }
    return 0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00433AE6
* VC++ mangling:          ?CallOnWalkOut@B_SectorFuncs@@QAEHABVB_Entity@@@Z
*/

int B_SectorFuncs::CallOnWalkOut(const B_Entity &entity)
{
    if (this->pyOnWalkOut != nullptr)
    {
        PyObject *args = PyTuple_New(2);
        PyObject *indexObj = PyInt_FromLong(this->sectorIndex);
        PyObject *entityName = PyString_FromString(entity.name.String());
        PyTuple_SET_ITEM(args, 0, indexObj);
        PyTuple_SET_ITEM(args, 1, entityName);
        PyObject *result = CallPythonObject(this->pyOnWalkOut, args);
        Py_DECREF(args);
        if (result != nullptr)
        {
            Py_DECREF(result);
        }
        return 1;
    }
    return 0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00433BC2
* VC++ mangling:          ?CallOnLeave@B_SectorFuncs@@QAEHABVB_Entity@@@Z
*/

int B_SectorFuncs::CallOnLeave(const B_Entity &entity)
{
    if (this->onLeave != nullptr)
    {
        return this->onLeave(this->sectorIndex, entity);
    }
    if (this->pyOnLeave != nullptr)
    {
        PyObject *args = PyTuple_New(2);
        PyObject *indexObj = PyInt_FromLong(this->sectorIndex);
        PyObject *entityName = PyString_FromString(entity.name.String());
        PyTuple_SET_ITEM(args, 0, indexObj);
        PyTuple_SET_ITEM(args, 1, entityName);
        PyObject *result = CallPythonObject(this->pyOnLeave, args);
        Py_DECREF(args);
        if (result != nullptr)
        {
            Py_DECREF(result);
        }
        return 1;
    }
    return 0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00433CC0
* VC++ mangling:          ?IsEmpty@B_SectorFuncs@@QAEHXZ
*/

int B_SectorFuncs::IsEmpty()
{
    return
        this->pyOnEnter == nullptr &&
        this->pyOnLeave == nullptr &&
        this->pyOnHit == nullptr &&
        this->pyOnWalkOn == nullptr &&
        this->pyOnWalkOut == nullptr;
}


/*
................................................................................
................................................................................
................................................................................
................................................................................
*/


/*
* Module:                 Blade.exe
* Entry point:            0x00433D1D
* VC++ mangling:          ?GetBreakData@B_MapSector@@QAEPAVB_BreakSectorAux@@XZ
*/

B_BreakSectorAux *B_MapSector::GetBreakData()
{
    return this->breakData;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00433D2E
* VC++ mangling:          ??0B_BreakSectorAux@@QAE@XZ
*/

B_BreakSectorAux::B_BreakSectorAux()
:
    positions(32),
    names(new B_Array<B_Name>(32))
{
}


/*
* Module:                 Blade.exe
* Entry point:            0x00433DD5
* VC++ mangling:          ??1B_BreakSectorAux@@QAE@XZ
*/

B_BreakSectorAux::~B_BreakSectorAux()
{
    delete this->names;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00433E5F
* VC++ mangling:          ?FindTextures@B_BreakSectorAux@@QAEXPAVB_MapSector@@PBVB_Vector@@PAVB_Texture@@2PAH@Z
*/

void B_BreakSectorAux::FindTextures(
    B_MapSector *sector,
    const B_Vector *direction,
    B_Texture *frontTexture,
    B_Texture *rearTexture,
    int *surfaceIndex
)
{
    double maximumProduct = 0.0;
    double minimumProduct = 0.0;
    for (unsigned int i = 0; i < sector->size; i++)
    {
        B_Surface *candidate = sector->elements[i];
        double product = sector->elements[i]->Dot(*direction);
        if (product > maximumProduct)
        {
            maximumProduct = product;
            static_cast<B_OpaqueSurface *>(sector->elements[i])->GetTexture(
                frontTexture
            );
            *surfaceIndex = i;
        }
        else if (product < minimumProduct)
        {
            minimumProduct = product;
            static_cast<B_OpaqueSurface *>(sector->elements[i])->GetTexture(
                rearTexture
            );
        }
    }
}


/*
* Module:                 Blade.exe
* Entry point:            0x00433F5E
* VC++ mangling:          ?FindFrontTexture@B_BreakSectorAux@@QAEXPAVB_MapSector@@PBVB_Vector@@PAVB_Texture@@@Z
*/

void B_BreakSectorAux::FindFrontTexture(
    B_MapSector *sector,
    const B_Vector *direction,
    B_Texture *texture
)
{
    double maximumProduct = 0.0;
    double minimumProduct = 0.0;
    for (unsigned int i = 0; i < sector->size; i++)
    {
        B_Surface *candidate = sector->elements[i];
        double product = sector->elements[i]->Dot(*direction);
        if (product > maximumProduct)
        {
            maximumProduct = product;
            static_cast<B_OpaqueSurface *>(sector->elements[i])->GetTexture(
                texture
            );
        }
    }
}


/*
* Module:                 Blade.exe
* Entry point:            0x00434014
* VC++ mangling:          ?BreakSector@B_BreakSectorAux@@QAEXPAVB_MapSector@@PBVB_Vector@@11PAVB_Texture@@2HPBDNH@Z
*/
#ifndef BLD_NATIVE
void B_BreakSectorAux::BreakSector(
    B_MapSector *sector,
    const B_Vector *vec1,
    const B_Vector *vec2,
    const B_Vector *vec3,
    B_Texture *frontTexture,
    B_Texture *rearTexture,
    int surfaceIndex,
    const char *s_unknown,
    double d_unknown,
    int i_unknown
)
{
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
* Entry point:            0x00436F45
* VC++ mangling:          ?DoBreak@B_BreakSectorAux@@QAEHPBVB_Vector@@00@Z
*/
#ifndef BLD_NATIVE
int B_BreakSectorAux::DoBreak(
    const B_Vector *impulse,
    const B_Vector *hitPoint,
    const B_Vector *origin
)
{
    return 0;
}
#endif

/*
* Module:                 Blade.exe
* Entry point:            0x00437545
* VC++ mangling:          ?GetNumPieces@B_BreakSectorAux@@QAEHXZ
*/

int B_BreakSectorAux::GetNumPieces()
{
    if (this->names == nullptr)
    {
        return 0;
    }
    return static_cast<int>(this->names->size);
}


/*
* Module:                 Blade.exe
* Entry point:            0x00437566
* VC++ mangling:          ?GetPieceName@B_BreakSectorAux@@QAEPBDH@Z
*/

const char *B_BreakSectorAux::GetPieceName(int index)
{
    if (index < 0 || static_cast<unsigned int>(index) >= this->names->size)
    {
        return nullptr;
    }
    return this->names->elements[index]->String();
}


/*
* Module:                 Blade.exe
* Entry point:            0x004375A0
* VC++ mangling:          ?GetPiecePosition@B_BreakSectorAux@@QAEPAVB_Vector@@H@Z
*/

B_Vector *B_BreakSectorAux::GetPiecePosition(int index)
{
    if (index < 0 || static_cast<unsigned int>(index) >= this->positions.size)
    {
        return nullptr;
    }
    return &this->positions[index];
}


/*
* Module:                 Blade.exe
* Entry point:            0x004375D0
* VC++ mangling:          ?SetNumPieces@B_BreakSectorAux@@QAEXI@Z
*/

void B_BreakSectorAux::SetNumPieces(unsigned int numPieces)
{
    if (this->names == nullptr)
    {
        this->names = new B_Array<B_Name>(numPieces);
    }
    if (this->names->size == numPieces)
    {
        return;
    }
    this->names->Clear(true);
    this->positions.Clear();
    for (unsigned int i = 0; i < numPieces; i++)
    {
        this->names->Append(new B_Name(""));
    }
    this->positions.Resize(numPieces, false);
}


/*
* Module:                 Blade.exe
* Entry point:            0x00437A40
* VC++ mangling:          ?SetPieceName@B_BreakSectorAux@@QAEHHPBD@Z
*/

int B_BreakSectorAux::SetPieceName(int index, const char *name)
{
    if (this->names == nullptr)
    {
        return 0;
    }
    if (index >= 0 && static_cast<unsigned int>(index) < this->names->size)
    {
        *this->names->elements[index] = name;
        return 1;
    }
    return 0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00437AA8
* VC++ mangling:          ?SetPiecePosition@B_BreakSectorAux@@QAEHHPBVB_Vector@@@Z
*/

int B_BreakSectorAux::SetPiecePosition(int index, const B_Vector *position)
{
    if (index >= 0 && static_cast<unsigned int>(index) < this->positions.size)
    {
        this->positions[index] = *position;
        return 1;
    }
    return 0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00437AEB
* VC++ mangling:          ?InitBreak@B_MapSector@@QAEHH@Z
*/

int B_MapSector::InitBreak(int numPieces)
{
    if (this->breakData != nullptr)
    {
        mout <<
            "Error B_MapSector::InitBreak() -> Can`t reinitialize a Break.\n";
        return 0;
    }
    this->breakData = new B_BreakSectorAux();
    if (this->breakData == nullptr)
    {
        mout << "Error B_MapSector::InitBreak() -> Can`t create BreakData.\n";
        return 0;
    }
    this->breakData->SetNumPieces(static_cast<unsigned int>(numPieces));
    return 1;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00437B82
* VC++ mangling:          ?InitBreak@B_MapSector@@QAEHPBVB_Vector@@00PBDNH@Z
*/

int B_MapSector::InitBreak(
    const B_Vector *vec1,
    const B_Vector *vec2,
    const B_Vector *vec3,
    const char *s_unknown,
    double d_unknown,
    int i_unknown
)
{
    if (this->breakData != nullptr)
    {
        mout <<
            "Error B_MapSector::InitBreak() -> Can`t reinitialize a Break.\n";
        return 0;
    }
    this->breakData = new B_BreakSectorAux();
    if (this->breakData == nullptr)
    {
        mout << "Error B_MapSector::InitBreak() -> Can`t create BreakData.\n";
        return 0;
    }
    B_Texture frontTexture;
    B_Texture rearTexture;
    B_Array<void> unusedArray;
    int surfaceIndex;
    this->breakData->FindTextures(
        this,
        vec1,
        &frontTexture,
        &rearTexture,
        &surfaceIndex
    );
    if (frontTexture.handle > 200)
    {
        frontTexture.handle = 0;
    }
    if (rearTexture.handle > 200)
    {
        rearTexture.handle = 0;
    }
    this->breakData->BreakSector(
        this,
        vec1,
        vec2,
        vec3,
        &frontTexture,
        &rearTexture,
        surfaceIndex,
        s_unknown,
        d_unknown,
        i_unknown
    );
    return 1;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00437ED2
* VC++ mangling:          ?DoBreak@B_MapSector@@QAEHPBVB_Vector@@00@Z
*/

int B_MapSector::DoBreak(
    const B_Vector *impulse,
    const B_Vector *hitPoint,
    const B_Vector *origin
)
{
    if (this->breakData != nullptr)
    {
        return this->breakData->DoBreak(impulse, hitPoint, origin);
    }
    mout <<
        "Error B_MapSector::DoBreak() -> Can`t DoBreak() without "
            "InitBreak().\n";
    return 0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00437F18
* VC++ mangling:          ?InitBreakSector@B_Map@@QAEHIPBVB_Vector@@00PBDNH@Z
*/

int B_Map::InitBreakSector(
    unsigned int sectorIndex,
    const B_Vector *vec1,
    const B_Vector *vec2,
    const B_Vector *vec3,
    const char *s_unknown,
    double d_unknown,
    int i_unknown
)
{
    if (sectorIndex >= this->size || sectorIndex < 0)
    {
        return 0;
    }
    return this->elements[sectorIndex]->InitBreak(
        vec1,
        vec2,
        vec3,
        s_unknown,
        d_unknown,
        i_unknown
    );
}


/*
* Module:                 Blade.exe
* Entry point:            0x00437F67
* VC++ mangling:          ?DoBreakSector@B_Map@@QAEHIPBVB_Vector@@00@Z
*/

int B_Map::DoBreakSector(
    unsigned int sectorIndex,
    const B_Vector *impulse,
    const B_Vector *hitPoint,
    const B_Vector *origin
)
{
    if (sectorIndex >= this->size || sectorIndex < 0)
    {
        return 0;
    }
    this->elements[sectorIndex]->isActive = 1;
    return this->elements[sectorIndex]->DoBreak(impulse, hitPoint, origin);
}


/*
* Module:                 Blade.exe
* Entry point:            0x00437FB9
* VC++ mangling:          ?Reset@B_MapSector@@QAEXXZ
*/

void B_MapSector::Reset()
{
    this->isActive = 1;
    this->unknownField08C = 0.0;
    this->lights.unknownField004 = 0.0;
    if (this->breakData != nullptr)
    {
        delete this->breakData;
        this->breakData = nullptr;
    }
    if (this->funcs != nullptr)
    {
        delete this->funcs;
        this->funcs = nullptr;
    }
}


/*
................................................................................
................................................................................
................................................................................
................................................................................
*/
