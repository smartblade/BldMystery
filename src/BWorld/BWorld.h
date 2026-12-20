#pragma once

#include <BBLibc/array.h>
#include <BBLibc/Name.h>
#include <BBLibc/NDataBase.h>
#include <BBLibc/IDataFile.h>
#include <Entities/Entity.h>
#include <BWorld/atmosphere.h>
#include <BWorld/BMap.h>
#include <BWorld/light.h>
#include <BWorld/OctTree.h>
#include <Hash.h>
#include <Physics/PhysicsManager.h>
#include <AnalyticGeometry/Vector.h>
#include <bld_python.h>


class B_ViewPose;

#define B_SUBSCRIPTION_LIST_CID_LIST   0
#define B_SUBSCRIPTION_LIST_CID_TIMER  1
#define B_SUBSCRIPTION_LIST_CID_FRAME  2

class B_SubscriptionList : public B_Array<B_Entity>, public B_NamedObj
{
public:
    B_SubscriptionList();
    B_SubscriptionList(const B_Name &name);

    virtual ~B_SubscriptionList()
    {
    }


/*
* Module:                 Blade.exe
* Entry point:            0x00441920
* VC++ mangling:          ?ClassId@B_SubscriptionList@@UAEHXZ
*/

    virtual int ClassId()
    {
        return B_SUBSCRIPTION_LIST_CID_LIST;
    }
};

class B_TimerList : public B_SubscriptionList
{
public:
    B_TimerList(const B_Name &name, double period);


/*
* Module:                 Blade.exe
* Entry point:            0x00441A60
* VC++ mangling:          ?ClassId@B_TimerList@@UAEHXZ
*/

    virtual int ClassId()
    {
        return B_SUBSCRIPTION_LIST_CID_TIMER;
    }

    double GetPeriod()
    {
        return this->period;
    }

    void SetPeriod(double period);

    double period;
    double lastTime;
};

class B_FrameList : public B_SubscriptionList
{
public:
    B_FrameList(const B_Name &name, int period);


/*
* Module:                 Blade.exe
* Entry point:            0x00441A70
* VC++ mangling:          ?ClassId@B_FrameList@@UAEHXZ
*/

    virtual int ClassId()
    {
        return B_SUBSCRIPTION_LIST_CID_FRAME;
    }

    void SetPeriod(int period);

    int period;
    int lastFrame;
};

typedef int (*ScheduledNativeFunc)(void *arg);

class B_ScheduledFunc : public B_NamedObj
{
public:
    B_ScheduledFunc(
        const char *name,
        double time,
        PyObject *func,
        PyObject *args
    );
    B_ScheduledFunc(
        const char *name,
        double time,
        ScheduledNativeFunc nativeFunc,
        void *nativeArg
    );
    virtual ~B_ScheduledFunc();

    double time;
    PyObject *func;
    PyObject *args;
    ScheduledNativeFunc nativeFunc;
    void *nativeArg;
};

class B_TriggerSector : public B_NamedObj
{
public:
    B_TriggerSector(
        const char *trigger_sector_name,
        const char *group_name,
        float floor_height,
        float roof_height
    )
    :
    B_NamedObj(trigger_sector_name)
    {
        this->floorHeight = floor_height;
        this->minH = floor_height;
        this->roofHeight = roof_height;
        this->maxH = roof_height;
        this->onEnter = NULL;
        this->onLeave = NULL;
        this->data = NULL;
        this->groupName = group_name;
    }
    void AddPoint(const B_Vector &point, int numPoints);

    float minX;
    float minY;
    float maxX;
    float maxY;
    float maxH;
    float minH;
    float floorHeight;
    float roofHeight;
    array_t<B_Vector> points;
    array_t<B_Vector> a040;
    B_Array<void> a054;
    PyObject *onEnter;
    PyObject *onLeave;
    PyObject *data;
    B_Name groupName;
};

class B_World
{
public:
    B_World(double lastTime);
    ~B_World();
    void InitLogic();
    void ReinitLogic();
    void ClearWorld(int mode);
    double GetTime();
    int SetTime(double time);
    void GoToTime(double time);
    void UpdateTimers(double time);
    unsigned int NumLists();
    unsigned int NumTimers();
    int GetTimerInfo(int index, const char **name, double *period);
    unsigned int NumFrameLists();
    void AddScheduledFunc(
        double time,
        PyObject *func,
        PyObject *args,
        const char *name
    );
    void AddScheduledFunc(
        double time,
        ScheduledNativeFunc nativeFunc,
        void *nativeArg,
        const char *name
    );
    void RemoveScheduledFunc(const char *name);
    void ClearScheduledFuncs();
    void RunScheduledFuncs(double time);
    int NumScheduledFuncs();
    int GetScheduledFunc(
        int index,
        PyObject **func,
        PyObject **args,
        const char **name,
        double *time
    );
    void Update(
        B_ViewPose *viewPose,
        void *cameraView,
        double time,
        int updateRaster
    );
    void SetSun(int exists, const B_Vector &position);
    void GetEnemiesVisibleFrom(
        const B_Vector &position,
        double radius,
        const B_Vector &direction,
        double angle,
        B_Array<B_Entity> *enemies
    );
    int FindSectorIndex(const B_Vector &point);
    int IntersectSegment(
        const B_Vector &startPoint,
        const B_Vector &endPoint,
        const B_Vector &intersection,
        int flags,
        int,
        void *
    );
    bool CreateList(const B_Name &name);
    bool CreateTimer(const B_Name &name, double period);
    bool CreateFrameList(const B_Name &name, int period);
    void ClearLists();
    bool DeleteList(const B_Name &name);
    bool SubscribeToList(const B_Name &name, B_Entity *entity);
    bool RemoveFromList(const B_Name &name, B_Entity *entity);
    void RemoveFromAllLists(B_Entity *entity);
    const char *GenerateEntityName(const char *prefix);
    int SetTriggerSectorFunc(
        const char *trigger_sector_name,
        const char *func_type,
        PyObject *func
    );
    int GetTriggerSectorFloorHeight(const char *trigger_sector_name);
    int GetTriggerSectorRoofHeight(const char *trigger_sector_name);
    const char *GetTriggerSectorGroup(const char *trigger_sector_name);
    double *GetTriggerSectorPoints(const char *trigger_sector_name);
    PyObject *GetTriggerSectorFunc(
        const char *trigger_sector_name,
        const char *func_type
    );
    int SetTriggerSectorData(const char *trigger_sector_name, PyObject *data);
    PyObject *GetTriggerSectorData(const char *trigger_sector_name);
    int SaveEntitiesData(const char *filename);
    int LoadEntitiesData(const char *filename);
    const char *GetTriggerSectorName(int index);

    unsigned int NumEntities()
    {
        return entities.Size();
    }

    int RemoveEntity(const B_Name &name, int deleteEntity)
    {
        assert(name);
        return this->entities.Remove(name, deleteEntity);
    }

    bool RemoveEntity(const char *name, int deleteEntity)
    {
        assert(name);
        entities.Remove(name, deleteEntity);
        return true;
    }

    B_Entity *GetEntity(const char *name)
    {
        assert(name);
        return entities.Get(name);
    }

    B_Entity *GetEntity(unsigned int i)
    {
        assert(i>=0);
        return entities.Get(i);
    }

    B_DataBase<B_TriggerSector> triggerSectors;
    B_Hash<B_Entity> entities;
    int nextEntitySuffix;
    B_NDataBase<B_SubscriptionList> subscriptions;
    B_Array<B_ScheduledFunc> scheduledFuncs;
    int unknown1858;
    B_Name world_file_name;
    int unknownField1864;
    int unknownField1868;
    int unknownField186c;
    double timeStep;                // (0.015625 = 1/64 sec)
    unsigned int currentTick;
    double lastTime;
    B_PhysicsManager physicsMgr;
    B_NDataBase<atmosphere_t> atmospheres;
    B_Map map;
    B_OctTree octTree;
    B_Array<light_t> lights;
    int unknown1938;
    B_Vector sunVector;
    B_Vector initial_point_position;
    B_Vector initial_point_orientation;
    int unknown1984;
    int unknown1988;
    int unknown198C;
};

B_IDataFile &operator >>(B_IDataFile &file, B_World *gs);

#ifdef __cplusplus
extern "C" {
#endif

/*
* Module:                 Blade.exe
* Data address:           0x005E0B88
*/
extern B_World B_world;

#ifdef __cplusplus
}
#endif
