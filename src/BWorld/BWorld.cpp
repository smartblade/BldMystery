
#include <bld_system.h>
#include <Raster/RasterDevice.h>
#include <BWorld/BWorld.h>
#include <BWorld/BMap.h>
#include <BWorld/light.h>
#include <BBLibc/MessageManager.h>
#include <BBLibc/PythonCall.h>
#include <BBLibc/Vararg.h>
#include "bld_misc_funcs.h"


/*
* Module:                 Blade.exe
* Entry point:            0x004394B0
* VC++ mangling:          ??0B_SubscriptionList@@QAE@XZ
*/

B_SubscriptionList::B_SubscriptionList()
:
    B_Array<B_Entity>(16, false)
{
}


/*
* Module:                 Blade.exe
* Entry point:            0x00439518
* VC++ mangling:          ??0B_SubscriptionList@@QAE@ABVB_Name@@@Z
*/

B_SubscriptionList::B_SubscriptionList(const B_Name &name)
:
    B_Array<B_Entity>(16, false),
    B_NamedObj(name)
{
}


/*
* Module:                 Blade.exe
* Entry point:            0x00439586
* VC++ mangling:          ??0B_TimerList@@QAE@ABVB_Name@@N@Z
*/

B_TimerList::B_TimerList(const B_Name &name, double period)
:
    B_SubscriptionList(name)
{
    if (period > 0.0)
    {
        this->period = period;
    }
    else
    {
        this->period = 1.0;
    }
    this->lastTime = 0.0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004395F8
* VC++ mangling:          ?SetPeriod@B_TimerList@@QAEXN@Z
*/

void B_TimerList::SetPeriod(double period)
{
    if (period > 0.0)
    {
        this->period = period;
    }
    else
    {
        this->period = 1.0;
    }
}


/*
* Module:                 Blade.exe
* Entry point:            0x00439637
* VC++ mangling:          ??0B_FrameList@@QAE@ABVB_Name@@H@Z
*/

B_FrameList::B_FrameList(const B_Name &name, int period)
:
    B_SubscriptionList(name)
{
    if (period >= 0)
    {
        this->period = period;
    }
    else
    {
        this->period = 0;
    }
    this->lastFrame = 0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043968B
* VC++ mangling:          ?SetPeriod@B_FrameList@@QAEXH@Z
*/

void B_FrameList::SetPeriod(int period)
{
    if (period >= 0)
    {
        this->period = period;
    }
    else
    {
        this->period = 0;
    }
}


/*
* Module:                 Blade.exe
* Entry point:            0x004396B3
* VC++ mangling:          ??0B_ScheduledFunc@@QAE@PBDNPAUPyObject@@1@Z
*/

B_ScheduledFunc::B_ScheduledFunc(
    const char *name,
    double time,
    PyObject *func,
    PyObject *args
)
:
    B_NamedObj(name),
    time(time),
    func(func),
    args(args),
    nativeFunc(nullptr),
    nativeArg(nullptr)
{
    Py_XINCREF(func);
    Py_XINCREF(args);
}


/*
* Module:                 Blade.exe
* Entry point:            0x00439750
* VC++ mangling:          ??0B_ScheduledFunc@@QAE@PBDNP6AHPAX@Z1@Z
*/

B_ScheduledFunc::B_ScheduledFunc(
    const char *name,
    double time,
    ScheduledNativeFunc nativeFunc,
    void *nativeArg
)
:
    B_NamedObj(name),
    time(time),
    func(nullptr),
    args(nullptr),
    nativeFunc(nativeFunc),
    nativeArg(nativeArg)
{
}


/*
* Module:                 Blade.exe
* Entry point:            0x004397C3
* VC++ mangling:          ??1B_ScheduledFunc@@UAE@XZ
*/

B_ScheduledFunc::~B_ScheduledFunc()
{
    if (this->func != nullptr)
    {
        Py_DECREF(this->func);
        Py_DECREF(this->args);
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
* Entry point:            0x004398A5
* VC++ mangling:          ??0B_World@@QAE@N@Z
*/

B_World::B_World(double lastTime)
:
    timeStep(0.015625),
    currentTick(0),
    lastTime(lastTime),
    physicsMgr(0.0166666666),
    unknown1938(0),
    unknown1984(1),
    unknown1988(0),
    unknown198C(0)
{
    this->InitLogic();
    this->unknown1858 = 2;
}


/*
* Module:                 Blade.exe
* Entry point:            0x00439B9A
* VC++ mangling:          ??1B_World@@QAE@XZ
*/

B_World::~B_World()
{
    this->ClearWorld(0);
}


/*
* Module:                 Blade.exe
* Entry point:            0x00439F5D
* VC++ mangling:          ?InitLogic@B_World@@QAEXXZ
*/

void B_World::InitLogic()
{
    this->CreateList("Pin");
    this->CreateList("Listeners");
    this->CreateTimer("Timer", 0.25);
    this->CreateFrameList("Frame", 0);
    this->CreateList("Slot");
    this->nextEntitySuffix = 0;
    this->physicsMgr.time = 0.0;
    this->currentTick = 0;
    this->unknown1938 = 0;
    this->unknown198C = 0;
    this->lastTime = 0.0;
    this->unknown1988 = 0;
    this->timeStep = 0.015625;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043A0A8
* VC++ mangling:          ?ReinitLogic@B_World@@QAEXXZ
*/

void B_World::ReinitLogic()
{
    B_world.CreateList("Pin");
    B_world.CreateList("Listeners");
    B_world.CreateTimer("Timer", 0.25);
    B_world.CreateFrameList("Frame", 0);
    B_world.CreateList("Slot");
    this->unknown1938 = 0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043A184
* VC++ mangling:          ?ClearWorld@B_World@@QAEXH@Z
*/
#ifndef BLD_NATIVE
void B_World::ClearWorld(int mode)
{
}
#endif

/*
* Module:                 Blade.exe
* Entry point:            0x0043A6A4
* VC++ mangling:          ?GetTime@B_World@@QAENXZ
*/
#ifndef BLD_NATIVE
double B_World::GetTime()
{
    return 0.0;
}
#endif

/*
* Module:                 Blade.exe
* Entry point:            0x0043A6B8
* VC++ mangling:          ?SetTime@B_World@@QAEHN@Z
*/
#ifndef BLD_NATIVE
int B_World::SetTime(double time)
{
    return true;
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
* Entry point:            0x0043AC07
* VC++ mangling:          ?GoToTime@B_World@@QAEXN@Z
*/
#ifndef BLD_NATIVE
void B_World::GoToTime(double time)
{
}
#endif

/*
* Module:                 Blade.exe
* Entry point:            0x0043AC3D
* VC++ mangling:          ?UpdateTimers@B_World@@QAEXN@Z
*/

void B_World::UpdateTimers(double time)
{
    B_Entity *entity = nullptr;
    for (unsigned int i = 0; i < this->subscriptions.size; i++)
    {
        if (this->subscriptions[i]->ClassId() == B_SUBSCRIPTION_LIST_CID_TIMER)
        {
            B_TimerList *timer =
                static_cast<B_TimerList *>(this->subscriptions.elements[i]);
            if (timer->GetPeriod() + timer->lastTime < time)
            {
                for (unsigned int j = 0; j < timer->size; j++)
                {
                    entity = timer->elements[j];
                    entity->OnTimer(timer->GetPeriod() + timer->lastTime);
                }
                timer->lastTime = timer->GetPeriod() + timer->lastTime;
            }
        }
        else
        {
            B_SubscriptionList *list = this->subscriptions.elements[i];
            if (list->name == "Pin")
            {
                for (unsigned int j = 0; j < list->size; j++)
                {
                    entity = list->elements[j];
                    list->elements[j] = nullptr;
                    this->RemoveEntity(entity->name, true);
                }
                list->Clear(false);
            }
        }
    }
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043AFD4
* VC++ mangling:          ?NumLists@B_World@@QAEIXZ
*/

unsigned int B_World::NumLists()
{
    return this->subscriptions.size;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043AFE8
* VC++ mangling:          ?NumTimers@B_World@@QAEIXZ
*/

unsigned int B_World::NumTimers()
{
    unsigned int count = 0;
    for (unsigned int i = 0; i < this->subscriptions.size; i++)
    {
        if (this->subscriptions[i]->ClassId() == B_SUBSCRIPTION_LIST_CID_TIMER)
        {
            count++;
        }
    }
    return count;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043B052
* VC++ mangling:          ?GetTimerInfo@B_World@@QAEHHPAPBDPAN@Z
*/

int B_World::GetTimerInfo(int index, const char **name, double *period)
{
    int timerIndex = 0;
    for (unsigned int i = 0; i < this->subscriptions.size; i++)
    {
        if (this->subscriptions[i]->ClassId() == B_SUBSCRIPTION_LIST_CID_TIMER)
        {
            if (index == timerIndex)
            {
                B_TimerList *timer =
                    static_cast<B_TimerList *>(this->subscriptions.elements[i]);
                *name = timer->name.String();
                *period = timer->GetPeriod();
                return true;
            }
            timerIndex++;
        }
    }
    return false;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043B113
* VC++ mangling:          ?NumFrameLists@B_World@@QAEIXZ
*/

unsigned int B_World::NumFrameLists()
{
    unsigned int count = 0;
    for (unsigned int i = 0; i < this->subscriptions.size; i++)
    {
        if (this->subscriptions[i]->ClassId() == B_SUBSCRIPTION_LIST_CID_FRAME)
        {
            count++;
        }
    }
    return count;
}


/*
................................................................................
................................................................................
................................................................................
................................................................................
*/


/*
* Module:                 Blade.exe
* Entry point:            0x0043B8E6
* VC++ mangling:          ?AddScheduledFunc@B_World@@QAEXNPAUPyObject@@0PBD@Z
*/

void B_World::AddScheduledFunc(
    double time,
    PyObject *func,
    PyObject *args,
    const char *name
)
{
    if (PyCallable_Check(func))
    {
        this->scheduledFuncs.Append(
            new B_ScheduledFunc(name, time, func, args)
        );
    }
    else
    {
        mout << vararg(
            "Warning: AddScheduledFunc() called for %s with uncalleable "
            "function.\n",
            name
        );
    }
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043BA73
* VC++ mangling:          ?AddScheduledFunc@B_World@@QAEXNP6AHPAX@Z0PBD@Z
*/

void B_World::AddScheduledFunc(
    double time,
    ScheduledNativeFunc nativeFunc,
    void *nativeArg,
    const char *name
)
{
    this->scheduledFuncs.Append(
        new B_ScheduledFunc(name, time, nativeFunc, nativeArg)
    );
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043BBC8
* VC++ mangling:          ?RemoveScheduledFunc@B_World@@QAEXPBD@Z
*/

void B_World::RemoveScheduledFunc(const char *name)
{
    for (unsigned int i = 0; i < this->scheduledFuncs.size; i++)
    {
        B_ScheduledFunc *scheduledFunc = this->scheduledFuncs.elements[i];
        if (scheduledFunc->name == name)
        {
            this->scheduledFuncs.Remove(i, true);
            return;
        }
    }
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043BDE1
* VC++ mangling:          ?ClearScheduledFuncs@B_World@@QAEXXZ
*/

void B_World::ClearScheduledFuncs()
{
    this->scheduledFuncs.Clear(true);
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043BE95
* VC++ mangling:          ?RunScheduledFuncs@B_World@@QAEXN@Z
*/

void B_World::RunScheduledFuncs(double time)
{
    unsigned int i = 0;
    while (i < this->scheduledFuncs.size)
    {
        if (this->scheduledFuncs[i]->time < time)
        {
            B_ScheduledFunc *scheduledFunc =
                this->scheduledFuncs.elements[i];
            this->scheduledFuncs.Remove(i, false);
            if (scheduledFunc->func != nullptr)
            {
                PyObject *result = CallPythonObject(
                    scheduledFunc->func,
                    scheduledFunc->args
                );
                if (result != nullptr)
                {
                    Py_DECREF(result);
                }
            }
            else if (scheduledFunc->nativeFunc != nullptr)
            {
                int result =
                    scheduledFunc->nativeFunc(scheduledFunc->nativeArg);
            }
            delete scheduledFunc;
        }
        else
        {
            i++;
        }
    }
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043C14F
* VC++ mangling:          ?NumScheduledFuncs@B_World@@QAEIXZ
*/

unsigned int B_World::NumScheduledFuncs()
{
    return this->scheduledFuncs.size;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043C163
* VC++ mangling:          ?GetScheduledFunc@B_World@@QAEHHPAPAUPyObject@@0PAPBDPAN@Z
*/

int B_World::GetScheduledFunc(
    int index,
    PyObject **func,
    PyObject **args,
    const char **name,
    double *time
)
{
    if (
        index >= 0 &&
        static_cast<unsigned int>(index) < this->scheduledFuncs.size
    )
    {
        B_ScheduledFunc *scheduledFunc = this->scheduledFuncs.elements[index];
        *func = scheduledFunc->func;
        *args = scheduledFunc->args;
        *name = scheduledFunc->name.String();
        if (*func != nullptr && *args != nullptr && *name != nullptr)
        {
            *time = scheduledFunc->time;
            Py_XINCREF(*func);
            Py_XINCREF(*args);
            return true;
        }
    }
    *func = nullptr;
    *args = nullptr;
    *name = nullptr;
    return false;
}


/*
................................................................................
................................................................................
................................................................................
................................................................................
*/


/*
* Module:                 Blade.exe
* Entry point:            0x0043C5FD
* VC++ mangling:          ?Update@B_World@@QAEXPAVB_ViewPose@@PAXNH@Z
*/
#ifndef BLD_NATIVE
void B_World::Update(
    B_ViewPose *viewPose,
    void *cameraView,
    double time,
    int updateRaster
)
{
}
#endif

/*
* Module:                 Blade.exe
* Entry point:            0x0043C8B2
* VC++ mangling:          ?SetSun@B_World@@QAEXHABVB_Vector@@@Z
*/

#ifndef BLD_NATIVE

void B_World::SetSun(int exists, const B_Vector &position)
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
* Entry point:            0x0043D434
* VC++ mangling:          ?GetEnemiesVisibleFrom@B_World@@QAEXABVB_Vector@@N0NPAV?$B_Array@VB_Entity@@@@@Z
*/
#ifndef BLD_NATIVE
void B_World::GetEnemiesVisibleFrom(
    const B_Vector &position,
    double radius,
    const B_Vector &direction,
    double angle,
    B_Array<B_Entity> *enemies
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
* Entry point:            0x0043DBBE
* VC++ mangling:          ?FindSectorIndex@B_World@@QAEHABVB_Vector@@@Z
*/

#ifndef BLD_NATIVE

int B_World::FindSectorIndex(const B_Vector &point)
{
    return -1;
}

#endif

/*
* Module:                 Blade.exe
* Entry point:            0x0043DC20
* VC++ mangling:          ?IntersectSegment@B_World@@QAEHABVB_Vector@@00HHPAX@Z
*/
#ifndef BLD_NATIVE
int B_World::IntersectSegment(
    const B_Vector &startPoint,
    const B_Vector &endPoint,
    const B_Vector &intersection,
    int flags,
    int,
    void *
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
* Entry point:            0x0043DCE1
* VC++ mangling:          ?CreateList@B_World@@QAE_NABVB_Name@@@Z
*/

bool B_World::CreateList(const B_Name &name)
{
    B_SubscriptionList *list = new B_SubscriptionList(name);
    if (list != nullptr)
    {
        this->subscriptions.Append(list);
        return true;
    }
    return false;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043DE3C
* VC++ mangling:          ?CreateTimer@B_World@@QAE_NABVB_Name@@N@Z
*/

bool B_World::CreateTimer(const B_Name &name, double period)
{
    int index = this->subscriptions.FindItemIndex(name);
    if (index != -1)
    {
        return false;
    }
    B_TimerList *timer = new B_TimerList(name, period);
    if (timer != nullptr)
    {
        timer->lastTime = this->GetTime();
        this->subscriptions.Append(timer);
        return true;
    }
    return false;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043E016
* VC++ mangling:          ?CreateFrameList@B_World@@QAE_NABVB_Name@@H@Z
*/

bool B_World::CreateFrameList(const B_Name &name, int period)
{
    B_FrameList *frameList = new B_FrameList(name, period);
    if (frameList != nullptr)
    {
        frameList->lastFrame = this->map.unknown030;
        this->subscriptions.Append(frameList);
        return true;
    }
    return false;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043E183
* VC++ mangling:          ?ClearLists@B_World@@QAEXXZ
*/

void B_World::ClearLists()
{
    this->subscriptions.Clear(true);
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043E237
* VC++ mangling:          ?DeleteList@B_World@@QAE_NABVB_Name@@@Z
*/

bool B_World::DeleteList(const B_Name &name)
{
    mout << "B_World::DeleteList() not implemented!\n";
    return false;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043E25A
* VC++ mangling:          ?SubscribeToList@B_World@@QAE_NABVB_Name@@PAVB_Entity@@@Z
*/

bool B_World::SubscribeToList(const B_Name &name, B_Entity *entity)
{
    B_SubscriptionList *list = this->subscriptions.Find(name);
    if (list == nullptr)
    {
        return false;
    }
    if (list->FindItemIndex(entity) != -1)
    {
        return false;
    }
    list->Append(entity);
    return true;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043E428
* VC++ mangling:          ?RemoveFromList@B_World@@QAE_NABVB_Name@@PAVB_Entity@@@Z
*/

bool B_World::RemoveFromList(const B_Name &name, B_Entity *entity)
{
    int position;
    B_SubscriptionList *list = this->subscriptions.Find(name);
    if (list == nullptr)
    {
        return false;
    }
    position = list->FindItemIndex(entity);
    if (position == -1)
    {
        return false;
    }
    list->Remove(position, false);
    return true;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043E69D
* VC++ mangling:          ?RemoveFromAllLists@B_World@@QAEXPAVB_Entity@@@Z
*/

void B_World::RemoveFromAllLists(B_Entity *entity)
{
    for (unsigned int i = 0; i < this->subscriptions.size; i++)
    {
        int index = this->subscriptions[i]->FindItemIndex(entity);
        if (index != -1)
        {
            this->subscriptions[i]->Remove(index, false);
        }
    }
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043E8E8
* VC++ mangling:          ?GenerateEntityName@B_World@@QAEPBDPBD@Z
*/
#ifndef BLD_NATIVE
const char *B_World::GenerateEntityName(const char *prefix)
{
    return NULL;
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
* Entry point:            0x0043EF43
* VC++ mangling:          ?SetTriggerSectorFunc@B_World@@QAEHPBD0PAUPyObject@@@Z
*/

int B_World::SetTriggerSectorFunc(
    const char *trigger_sector_name,
    const char *func_type,
    PyObject *func
)
{
    B_TriggerSector *triggerSector =
        this->triggerSectors.Find(trigger_sector_name);
    if (triggerSector != nullptr)
    {
        if (strcmp(func_type, "OnEnter") == 0)
        {
            if (func != nullptr)
            {
                Py_XDECREF(triggerSector->onEnter);
                Py_XINCREF(func);
                triggerSector->onEnter = func;
            }
            else
            {
                Py_XDECREF(triggerSector->onEnter);
                triggerSector->onEnter = nullptr;
            }
            return 1;
        }
        if (strcmp(func_type, "OnLeave") == 0)
        {
            if (func != nullptr)
            {
                Py_XDECREF(triggerSector->onLeave);
                Py_XINCREF(func);
                triggerSector->onLeave = func;
            }
            else
            {
                Py_XDECREF(triggerSector->onLeave);
                triggerSector->onLeave = nullptr;
            }
            return 1;
        }
    }
    return 0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043F172
* VC++ mangling:          ?GetTriggerSectorFloorHeight@B_World@@QAEHPBD@Z
*/

int B_World::GetTriggerSectorFloorHeight(const char *trigger_sector_name)
{
    B_TriggerSector *triggerSector =
        this->triggerSectors.Find(trigger_sector_name);
    if (triggerSector != nullptr)
    {
        float floorHeight = triggerSector->floorHeight;
        return static_cast<int>(floorHeight);
    }
    return 0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043F209
* VC++ mangling:          ?GetTriggerSectorRoofHeight@B_World@@QAEHPBD@Z
*/

int B_World::GetTriggerSectorRoofHeight(const char *trigger_sector_name)
{
    B_TriggerSector *triggerSector =
        this->triggerSectors.Find(trigger_sector_name);
    if (triggerSector != nullptr)
    {
        float roofHeight = triggerSector->roofHeight;
        return static_cast<int>(roofHeight);
    }
    return 0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043F2A0
* VC++ mangling:          ?GetTriggerSectorGroup@B_World@@QAEPBDPBD@Z
*/

const char *B_World::GetTriggerSectorGroup(const char *trigger_sector_name)
{
    B_TriggerSector *triggerSector =
        this->triggerSectors.Find(trigger_sector_name);
    if (triggerSector != nullptr)
    {
        return triggerSector->groupName.String();
    }
    return nullptr;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043F332
* VC++ mangling:          ?GetTriggerSectorPoints@B_World@@QAEPANPBD@Z
*/

double *B_World::GetTriggerSectorPoints(const char *trigger_sector_name)
{
    B_TriggerSector *triggerSector =
        this->triggerSectors.Find(trigger_sector_name);
    if (triggerSector != nullptr)
    {
        array_t<B_Vector> &points = triggerSector->points;
        int numPoints = static_cast<int>(points.size);
        double *coords = new double[2 * numPoints + 1];
        double *coord = coords + 1;
        *coords = static_cast<double>(numPoints);
        for (int i = 0; i < numPoints; i++)
        {
            *coord = points[i].x;
            coord++;
            *coord = points[i].z;
            coord++;
        }
        return coords;
    }
    return nullptr;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043F467
* VC++ mangling:          ?GetTriggerSectorFunc@B_World@@QAEPAUPyObject@@PBD0@Z
*/

PyObject *B_World::GetTriggerSectorFunc(
    const char *trigger_sector_name,
    const char *func_type
)
{
    B_TriggerSector *triggerSector =
        this->triggerSectors.Find(trigger_sector_name);
    if (triggerSector != nullptr)
    {
        if (strcmp(func_type, "OnEnter") == 0)
        {
            Py_XINCREF(triggerSector->onEnter);
            PyObject *onEnter = triggerSector->onEnter;
            return onEnter;
        }
        if (strcmp(func_type, "OnLeave") == 0)
        {
            Py_XINCREF(triggerSector->onLeave);
            PyObject *onLeave = triggerSector->onLeave;
            return onLeave;
        }
    }
    return nullptr;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043F56D
* VC++ mangling:          ?SetTriggerSectorData@B_World@@QAEHPBDPAUPyObject@@@Z
*/

int B_World::SetTriggerSectorData(
    const char *trigger_sector_name,
    PyObject *data
)
{
    B_TriggerSector *triggerSector =
        this->triggerSectors.Find(trigger_sector_name);
    if (triggerSector != nullptr && data != nullptr)
    {
        Py_XDECREF(triggerSector->data);
        Py_XINCREF(data);
        triggerSector->data = data;
        return 1;
    }
    return 0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x0043F65D
* VC++ mangling:          ?GetTriggerSectorData@B_World@@QAEPAUPyObject@@PBD@Z
*/

PyObject *B_World::GetTriggerSectorData(const char *trigger_sector_name)
{
    B_TriggerSector *triggerSector =
        this->triggerSectors.Find(trigger_sector_name);
    if (triggerSector != nullptr)
    {
        Py_XINCREF(triggerSector->data);
        PyObject *data = triggerSector->data;
        return data;
    }
    return nullptr;
}


/*
................................................................................
................................................................................
................................................................................
................................................................................
*/

/*
* Module:                 Blade.exe
* Entry point:            0x0043F98A
* VC++ mangling:          ?LoadEntitiesData@B_World@@QAEHPBD@Z
*/

#ifndef BLD_NATIVE

int B_World::LoadEntitiesData(const char *filename)
{
    return 0;
}

#endif

/*
* Module:                 Blade.exe
* Entry point:            0x0043FD82
* VC++ mangling:          ?SaveEntitiesData@B_World@@QAEHPBD@Z
*/

#ifndef BLD_NATIVE

int B_World::SaveEntitiesData(const char *filename)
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
* Entry point:            0x0044008F
* VC++ mangling:          ?AddPoint@B_TriggerSector@@QAEXABVB_Vector@@H@Z
*/
#ifndef BLD_NATIVE
void B_TriggerSector::AddPoint(const B_Vector &point, int numPoints)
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
* Entry point:            0x00440A19
* VC++ mangling:          ?GetTriggerSectorName@B_World@@QAEPBDH@Z
*/

const char *B_World::GetTriggerSectorName(int index)
{
    if (
        index < 0 ||
        static_cast<unsigned int>(index) >= this->triggerSectors.size
    )
    {
        return nullptr;
    }
    B_TriggerSector *triggerSector = this->triggerSectors.elements[index];
    return triggerSector->Id().String();
}


/*
* Module:                 Blade.exe
* Entry point:            0x00440A5D
* VC++ mangling:          ??5@YAAAVB_IDataFile@@AAV0@PAVB_World@@@Z
*/

B_IDataFile &operator >>(B_IDataFile &file, B_World *world)
{
    unsigned int num_lights;
    unsigned int i;

    world->lastTime = 0;
    B_Array<atmosphere_t> *atms = &world->atmospheres;
    if (atms->num_alloc != 0)
    {
        for (i = 0; i < atms->size; i++)
        {
            atmosphere_t *atm = atms->elements[i];
            delete atm;
        }
        delete(atms->elements);
        atms->elements = NULL;
        atms->size = 0;
        atms->num_alloc = 0;
    }
    file >> atms->size;
    atms->num_alloc = ((atms->increment + atms->size - 1) / atms->increment) * atms->increment;
    if (atms->num_alloc != 0)
    {
        atms->elements = new atmosphere_t *[atms->num_alloc];
        for(i = 0; i < atms->size; i++)
        {
            atms->elements[i] = new atmosphere_t();
            file >> atms->elements[i];
        }
    }

    if (B_3D_raster_device)
        B_3D_raster_device->unknown084();

    for(i = 0; i < atms->size; i++)
    {
        atmosphere_t *atm = (atmosphere_t *)atms->elements[i];
        B_3D_raster_device->AddAtmosphere(atm->Id(), atm->color, atm->intensity);
    }

    file >> gbl_world_points;
    file >> world->map;

    B_Array<light_t> *lights = &world->lights;
    if (lights->num_alloc != 0)
    {
        for (i = 0; i < lights->size; i++)
        {
            light_t *light = (light_t *)lights->elements[i];
            delete light;
        }
        delete(lights->elements);
        lights->elements = NULL;
        lights->size = 0;
        lights->num_alloc = 0;
    }

    file >> num_lights;

    for(i = 0; i < num_lights; i++)
    {
        light_t *light = read_light(&file);
        B_Array<light_t> *lights = &world->lights;
        if (lights->num_alloc <= lights->size)
        {
            lights->num_alloc += lights->increment;
            if (lights->size != 0)
            {
                light_t **elements = new light_t *[lights->num_alloc];
                for(unsigned int j = 0; j < lights->size; j++)
                {
                    elements[j] = lights->elements[j];
                }
                delete lights->elements;
                lights->elements = elements;
            }
            else
            {
                lights->elements = new light_t *[lights->num_alloc];
            }
        }
        lights->elements[i] = light;
        lights->size++;
    }

    for(i = 0; i < num_lights; i++)
    {
        light_t *light = world->lights.elements[i];
        light->unknown008();
    }

    file >> world->initial_point_position >> world->initial_point_orientation;

    for(i = 0; i < world->map.size; i++)
    {
        B_MapSector *sector = world->map.elements[i];
        file >> sector->groupId;
    }

    world->octTree.Build(world->map, 5000.0);

    return file;
}

/*
................................................................................
................................................................................
................................................................................
................................................................................
*/
