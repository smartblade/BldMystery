#pragma once

#include <BBLibc/array.h>
#include <AnalyticGeometry/Vector.h>
#include <AnalyticGeometry/BoundingBox.h>


#define B_PHYSICS_STATE_POOL_SIZE  24


class B_PhysicsFaceState
{
public:
    char unknownFields000[0x20];
    int unknownField020;
    char unknownFields024[0x8];
};


class B_PhysicsState
{
public:
    B_PhysicsState()
    :
        version(0)
    {
    }

    int unknown_004A5D67(int numVertices, int numFaces);

    int version;
    array_t<B_Vector> vertices;
    array_t<B_PhysicsFaceState> faces;
    B_BoundingBox boundingBox;
};


#ifdef __cplusplus
extern "C" {
#endif

/*
* Module:                 Blade.exe
* Data address:           0x007361DC
*/
extern int gbl_physics_state_version;

#ifdef __cplusplus
}
#endif


template<class TYPE>
inline void Swap(TYPE &a, TYPE &b)
{
    TYPE tmp = a;
    a = b;
    b = tmp;
}


class B_PhysicsStateCacheHandle
{
public:
    B_PhysicsStateCacheHandle()
    :
        version(0),
        state(nullptr)
    {
    }

    int version;
    int slot;
    B_PhysicsState *state;
};


class B_PhysicsStatePool : public B_Array<B_PhysicsState>
{
public:
    B_PhysicsStatePool()
    :
        next(0)
    {
        for (unsigned int i = 0; i < B_PHYSICS_STATE_POOL_SIZE; i++)
        {
            this->Append(new B_PhysicsState);
        }
    }

    int Acquire(B_PhysicsStateCacheHandle &handle)
    {
        if (handle.state != nullptr && handle.version == handle.state->version)
        {
            Swap(this->elements[this->next], this->elements[handle.slot]);
            handle.slot = this->next;
            this->next++;
            if (this->next >= this->size)
            {
                this->next = 0;
            }
            return 1;
        }
        handle.state = this->elements[this->next];
        handle.slot = this->next;
        gbl_physics_state_version++;
        handle.version = gbl_physics_state_version;
        handle.state->version = gbl_physics_state_version;
        this->next++;
        if (this->next >= this->size)
        {
            this->next = 0;
        }
        return 0;
    }

    unsigned int next;
};

#ifdef __cplusplus
extern "C" {
#endif

/*
* Module:                 Blade.exe
* Data address:           0x007361A0
*/
extern B_PhysicsStatePool gbl_physics_state_pool;

#ifdef __cplusplus
}
#endif
