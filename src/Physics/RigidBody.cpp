#include <Physics/RigidBody.h>
#include <Physics/PhysicsTemplate.h>
#include <BBLibc/NDataBase.h>
#include <BBLibc/ObjDscr.h>
#include <math.h>


/*
* Module:                 Blade.exe
* Entry point:            0x004AAF00
* VC++ mangling:          ??0B_RigidBody@@QAE@PAVB_PhysicsTemplate@@@Z
*/

B_RigidBody::B_RigidBody(B_PhysicsTemplate *solid)
:
    solid(solid),
    timeStep(0.04),
    gravity(0.0, 9800.0, 0.0)
{
    this->mass =
        solid->resource->mass * solid->scale * solid->scale * solid->scale;
    B_ElementCSV *csv = B_csvs.Find(solid->resource->name);
    if (csv != nullptr)
    {
        this->materialId = B_RIGID_BODY_MATERIAL_STONE;
        if (csv->material == "Metal")
        {
            this->materialId = B_RIGID_BODY_MATERIAL_METAL;
        }
        else if (csv->material == "Madera")
        {
            this->materialId = B_RIGID_BODY_MATERIAL_WOOD;
        }
        else if (csv->material == "Piedra")
        {
            this->materialId = B_RIGID_BODY_MATERIAL_STONE;
        }
        else if (csv->material == "Cristal")
        {
            this->materialId = B_RIGID_BODY_MATERIAL_GLASS;
        }
    }
    else
    {
        this->materialId = B_RIGID_BODY_MATERIAL_METAL;
    }
    this->ResetForcesAndPose(0.0);
}


/*
* Module:                 Blade.exe
* Entry point:            0x004AB1E0
* VC++ mangling:          ??1B_RigidBody@@UAE@XZ
*/

B_RigidBody::~B_RigidBody()
{
}


/*
* Module:                 Blade.exe
* Entry point:            0x004AB1FD
* VC++ mangling:          ?RemoveFromWorld@B_RigidBody@@UAEXXZ
*/

void B_RigidBody::RemoveFromWorld()
{
}


/*
* Module:                 Blade.exe
* Entry point:            0x004AB208
* VC++ mangling:          ?PutToWorld@B_RigidBody@@UAEXXZ
*/

void B_RigidBody::PutToWorld()
{
}


/*
* Module:                 Blade.exe
* Entry point:            0x004AB213
* VC++ mangling:          ?GetSolid@B_RigidBody@@UAEPAVB_PhysicsTemplateBase@@XZ
*/

B_PhysicsTemplateBase *B_RigidBody::GetSolid()
{
    return this->solid;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004AB224
* VC++ mangling:          ?unknown_method010@B_RigidBody@@UAEHXZ
*/

int B_RigidBody::unknown_method010()
{
    return this->unknownField0D8 - this->unknownField0E0 > 1.0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004AB257
* VC++ mangling:          ?ResetForcesAndPose@B_RigidBody@@UAEXN@Z
*/

void B_RigidBody::ResetForcesAndPose(double time)
{
    this->unknownField0C0 = time;
    this->unknownField0D8 = time;
    this->unknownField0C8 = time;
    this->unknownField0E0 = time;
    this->pose = this->solid->pose;
    this->solid->contacts.Clear();
    B_Vector zero;
    this->linearImpulse = this->angularImpulse = zero;
    this->unknown_method020();
}


/*
* Module:                 Blade.exe
* Entry point:            0x004AB33E
* VC++ mangling:          ?unknown_method018@B_RigidBody@@UAENXZ
*/

double B_RigidBody::unknown_method018()
{
    return this->unknownField0C0;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004AB352
* VC++ mangling:          ?unknown_method020@B_RigidBody@@UAEXXZ
*/

void B_RigidBody::unknown_method020()
{
    int steps = static_cast<int>(
        floor(
            (this->unknownField0D8 - this->unknownField0C8) / this->timeStep
        )
    );
    this->unknownField0C8 += this->timeStep * steps;
    this->linearImpulse += steps * this->timeStep * this->gravity;
    this->pose = this->solid->pose;
    this->unknownField0C0 = this->unknownField0D8;
    this->pose.InvertRigid(this->inverseInertiaWorld);
    this->inverseInertiaWorld =
        this->inverseInertiaWorld *
        this->solid->resource->unknownField1B0 *
        this->pose *
        B_Matrix(
            1.0 / (this->mass * (this->solid->scale * this->solid->scale))
        );
    this->worldCenterOfMass =
        this->solid->resource->centerOfMass * this->pose;
    if (this->solid->pairs.size != 0)
    {
        for (int i = this->solid->pairs.size - 1; i >= 0; i--)
        {
            if (this->solid->pairs.elements[i].active == 0)
            {
                this->solid->pairs.Remove(i);
            }
        }
    }
}


/*
* Module:                 Blade.exe
* Entry point:            0x004AB7D9
* VC++ mangling:          ?unknown_method01C@B_RigidBody@@UAEXN@Z
*/

void B_RigidBody::unknown_method01C(double unknown)
{
    this->unknownField0D8 = unknown;
    this->unknown_method020();
}


/*
* Module:                 Blade.exe
* Entry point:            0x004AB806
* VC++ mangling:          ?unknown_method024@B_RigidBody@@UAEHN@Z
*/

int B_RigidBody::unknown_method024(double time)
{
    if (time == this->unknownField0D8)
    {
        return 0;
    }
    B_Vector delta = this->worldCenterOfMass - this->previousCenterOfMass;
    if (delta * delta > 10000.0)
    {
        this->previousCenterOfMass = this->worldCenterOfMass;
        this->unknownField0E0 = time;
    }
    this->solid->contacts.Clear();
    this->unknownField0D8 = time;
    double deltaTime = this->unknownField0D8 - this->unknownField0C0;
    int steps = static_cast<int>(
        floor((time - this->unknownField0C8) / this->timeStep - 1.0)
    );
    double partial = 0.0;
    double gravityTime = 0.0;
    if (steps >= 0)
    {
        // the binary declares new variables here, gravityTime stays 0
        double partial =
            this->unknownField0D8 - this->unknownField0C8 -
            (steps + 1) * this->timeStep;
        double gravityTime =
            (steps + 1) * (steps * this->timeStep + partial + partial) * 0.5;
    }
    double rotationSpeed = this->angularImpulse.Length();
    if (rotationSpeed > 1e-06)
    {
        this->solid->SetPose(
            &(
                this->pose *
                B_Matrix(-this->worldCenterOfMass) *
                B_Matrix(
                    this->angularImpulse / rotationSpeed,
                    rotationSpeed * deltaTime
                ) *
                B_Matrix(
                    this->worldCenterOfMass +
                    this->linearImpulse * deltaTime +
                    gravityTime * this->gravity
                )
            )
        );
    }
    else
    {
        this->solid->SetPose(
            &(
                this->pose *
                B_Matrix(
                    this->linearImpulse * deltaTime +
                    gravityTime * this->gravity
                )
            )
        );
    }
    return 1;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004ABB97
* VC++ mangling:          ?GetWorldCenterOfMass@B_RigidBody@@UAE?AVB_Vector@@XZ
*/

B_Vector B_RigidBody::GetWorldCenterOfMass()
{
    return this->worldCenterOfMass;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004ABBBE
* VC++ mangling:          ?CalculateImpulseDeltas@B_RigidBody@@UAEXABVB_Vector@@0AAV2@11@Z
*/

void B_RigidBody::CalculateImpulseDeltas(
    const B_Vector &worldPoint,
    const B_Vector &worldImpulse,
    B_Vector &linearDelta,
    B_Vector &angularDelta,
    B_Vector &centerOfMass
)
{
    centerOfMass = this->worldCenterOfMass;
    angularDelta = Rotate(
        (worldPoint - this->worldCenterOfMass) ^ worldImpulse,
        this->inverseInertiaWorld
    );
    linearDelta = worldImpulse / this->mass;
}


/*
* Module:                 Blade.exe
* Entry point:            0x004ABC53
* VC++ mangling:          ?ApplyImpulseAtPoint@B_RigidBody@@UAEABVB_Vector@@ABV2@0@Z
*/

const B_Vector &B_RigidBody::ApplyImpulseAtPoint(
    const B_Vector &worldPoint,
    const B_Vector &worldImpulse
)
{
    this->linearImpulse += worldImpulse / this->mass;
    return this->angularImpulse += Rotate(
        (worldPoint - this->worldCenterOfMass) ^ worldImpulse,
        this->inverseInertiaWorld
    );
}


/*
................................................................................
................................................................................
................................................................................
................................................................................
*/
