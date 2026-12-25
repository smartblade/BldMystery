#pragma once

#include <BBLibc/array.h>
#include <BBLibc/IDataFile.h>
#include <AnalyticGeometry/BoundingBox.h>
#include <BWorld/Surface.h>
#include <Math/BLights.h>

struct PyObject;
class B_Entity;
class B_MapSector;
class B_ViewPose;

class B_HitInfo
{
public:
    B_HitInfo();

    B_MapSector *sector;
    B_Surface *surface;
    B_Entity *entity;
};

class B_SectorWater
{
public:
    virtual void unknown000();
    virtual void unknown004();
    virtual void unknown008();
    virtual void unknown00C();
    virtual int unknown010();

    double level;
    char unknownFields00C[0x8];
    B_Entity *entity;
};

class B_SectorEntityLink
{
public:
    char unknownFields000[0x4];
    B_SectorEntityLink *next;
    char unknownFields008[0x4];
    B_Entity *entity;
};

class unknown204
{
public:
    int InsideAA(int AA);

    B_MapSector *sector;
};

class unknown018_element
{
public:
    virtual void unknown000(void *arg) = 0;
};

class B_SectorLights
{
public:
    int unknownField000;
    double unknownField004;
    B_AmbientLight ambient;
    B_FlatLight flat;
    char unknownFields0128[0x010];
};

B_IDataFile &operator >>(B_IDataFile &file, B_SectorLights &lights);
B_ODataFile &operator <<(B_ODataFile &file, B_SectorLights &lights);

typedef int (*SectorEntityFunc)(int sectorIndex, const B_Entity &entity);
typedef int (*SectorHitFunc)(
    int sectorIndex,
    B_Entity *source,
    const B_Vector *point
);

class B_SectorFuncs
{
public:
    B_SectorFuncs(int sectorIndex);
    ~B_SectorFuncs();
    int SetOnEnterFunc(PyObject *_OnEnterFunc);
    PyObject *GetOnEnterFunc();
    int SetOnWalkOnFunc(PyObject *_OnWalkOnFunc);
    PyObject *GetOnWalkOnFunc();
    int SetOnWalkOutFunc(PyObject *_OnWalkOutFunc);
    PyObject *GetOnWalkOutFunc();
    int SetOnEnterFunc(SectorEntityFunc _OnEnterFunc);
    int ClearOnEnterFunc();
    int ClearOnWalkOnFunc();
    int ClearOnWalkOutFunc();
    int SetOnLeaveFunc(PyObject *_OnLeaveFunc);
    PyObject *GetOnLeaveFunc();
    int SetOnLeaveFunc(SectorEntityFunc _OnLeaveFunc);
    int ClearOnLeaveFunc();
    int SetOnHitFunc(PyObject *_OnHitFunc);
    PyObject *GetOnHitFunc();
    int SetOnHitFunc(SectorHitFunc _OnHitFunc);
    int ClearOnHitFunc();
    int CallOnHit(
        B_Entity *source,
        const B_Vector *point,
        const B_Vector *direction,
        const B_Vector *normal,
        const char *materialName
    );
    int CallOnEnter(const B_Entity &entity);
    int CallOnWalkOn(const B_Entity &entity);
    int CallOnWalkOut(const B_Entity &entity);
    int CallOnLeave(const B_Entity &entity);
    int IsEmpty();

    PyObject *pyOnEnter;
    SectorEntityFunc onEnter;
    PyObject *pyOnLeave;
    SectorEntityFunc onLeave;
    PyObject *pyOnHit;
    SectorHitFunc onHit;
    PyObject *pyOnWalkOn;
    PyObject *pyOnWalkOut;
    int sectorIndex;
};

class B_BreakSectorAux
{
public:
    B_BreakSectorAux();
    ~B_BreakSectorAux();
    void FindTextures(
        B_MapSector *sector,
        const B_Vector *direction,
        B_Texture *frontTexture,
        B_Texture *rearTexture,
        int *surfaceIndex
    );
    void FindFrontTexture(
        B_MapSector *sector,
        const B_Vector *direction,
        B_Texture *texture
    );
    void BreakSector(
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
    );
    int DoBreak(
        const B_Vector *impulse,
        const B_Vector *hitPoint,
        const B_Vector *origin
    );
    int GetNumPieces();
    const char *GetPieceName(int index);
    B_Vector *GetPiecePosition(int index);
    void SetNumPieces(unsigned int numPieces);
    int SetPieceName(int index, const char *name);
    int SetPiecePosition(int index, const B_Vector *position);

    array_t<B_Vector> positions;
    B_Array<B_Name> *names;
};

class B_MapSector : public B_Array<B_Surface>
{
public:
    B_MapSector();
    virtual ~B_MapSector();
    void CalculateBoundingBox();
    int ContainsPoint(const B_Vector &point);
    int ContainsPoint(const B_Vector &point, double *minDistance);
    int CollectNearSurfaces(
        const B_Vector &point,
        B_Array<B_Surface> *surfaces,
        double maxDistance
    );
    int IntersectSegment(
        const B_Vector &start,
        const B_Vector &end,
        B_Vector *intersection,
        int flags,
        int checkEntities,
        B_HitInfo *hitInfo
    );
    double IntersectTrajectory(
        const B_Vector &position,
        const B_Vector &velocity,
        const B_Vector &acceleration,
        B_Vector *point,
        double startTime,
        int flags,
        int checkEntities,
        B_HitInfo *hitInfo
    );
    int SetOnEnterFunc(PyObject *func, int sectorIndex);
    int SetOnWalkOnFunc(PyObject *func, int sectorIndex);
    int SetOnWalkOutFunc(PyObject *func, int sectorIndex);
    int SetOnEnterFunc(SectorEntityFunc func, int sectorIndex);
    int ClearOnEnterFunc();
    int ClearOnWalkOnFunc();
    int ClearOnWalkOutFunc();
    int SetOnLeaveFunc(PyObject *func, int sectorIndex);
    int SetOnLeaveFunc(SectorEntityFunc func, int sectorIndex);
    int ClearOnLeaveFunc();
    int SetOnHitFunc(PyObject *func, int sectorIndex);
    int SetOnHitFunc(SectorHitFunc func, int sectorIndex);
    int ClearOnHitFunc();
    int CallOnEnter(const B_Entity &entity);
    int CallOnWalkOn(const B_Entity &entity);
    int CallOnWalkOut(const B_Entity &entity);
    int CallOnLeave(const B_Entity &entity);
    int SetActiveSurface(const B_Vector &normal);
    B_Vector GetActiveSurface();
    int CallOnHit(
        B_Entity *source,
        const B_Vector *point,
        const B_Vector *direction,
        const B_Vector *normal,
        const char *materialName
    );
    PyObject *GetOnEnterFunc();
    PyObject *GetOnWalkOnFunc();
    PyObject *GetOnWalkOutFunc();
    PyObject *GetOnLeaveFunc();
    PyObject *GetOnHitFunc();
    B_BreakSectorAux *GetBreakData();
    int InitBreak(int numPieces);
    int InitBreak(
        const B_Vector *vec1,
        const B_Vector *vec2,
        const B_Vector *vec3,
        const char *s_unknown,
        double d_unknown,
        int i_unknown
    );
    int DoBreak(
        const B_Vector *impulse,
        const B_Vector *hitPoint,
        const B_Vector *origin
    );
    void Reset();

    B_SectorFuncs *funcs;
    B_BreakSectorAux *breakData;
    unsigned long groupId;
    double unknownField24;
    B_Plane unknown02C;
    char unknownFields4C[0x4];
    unsigned int lastQueryId;
    int isActive;
    B_BoundingBox boundingBox;
    double unknownField08C;
    char padding[0x10];
    int atmosphere;
    B_Surface *activeSurface;
    B_Surface *unknownField0AC;
    double ambientIntensity;
    B_SectorWater *water;
    B_SectorLights lights;
    char unknownFields1F4[0x4];
    B_SectorEntityLink *entities;
    char unknownFields1FC[0x8];
    unknown204 unknown204;
    char unknownFields208[24];
};

B_IDataFile &operator >>(B_IDataFile &file, B_MapSector &sector);
B_ODataFile &operator <<(B_ODataFile &file, B_MapSector &sector);

class B_Map : public B_Array<B_MapSector>
{
public:
    B_Map();
    virtual ~B_Map();
    void DeleteMap(int mode);
    virtual void unknown004(B_ViewPose *viewPose, void *cameraView);
    int SetSectorOnEnterFunc(PyObject *func, unsigned int sectorIndex);
    int SetSectorOnLeaveFunc(PyObject *func, unsigned int sectorIndex);
    int SetSectorOnHitFunc(PyObject *func, unsigned int sectorIndex);
    int ClearSectorOnEnterFunc(unsigned int sectorIndex);
    int ClearSectorOnLeaveFunc(unsigned int sectorIndex);
    int ClearSectorOnHitFunc(unsigned int sectorIndex);
    int InitBreakSector(
        unsigned int sectorIndex,
        const B_Vector *vec1,
        const B_Vector *vec2,
        const B_Vector *vec3,
        const char *s_unknown,
        double d_unknown,
        int i_unknown
    );
    int DoBreakSector(
        unsigned int sectorIndex,
        const B_Vector *impulse,
        const B_Vector *hitPoint,
        const B_Vector *origin
    );

private:
    B_Array<unknown018_element> unknown018;
    int unknown030;
};

B_IDataFile &operator >>(B_IDataFile &file, B_Map &map);
B_ODataFile &operator <<(B_ODataFile &file, B_Map &map);
