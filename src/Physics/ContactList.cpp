#include <Physics/ContactList.h>


/*
* Module:                 Blade.exe
* Data address:           0x005D1C44
*/
static int gbl_last_exclusion_group_id = 1;


#ifndef BLD_NATIVE

#ifdef __cplusplus
extern "C" {
#endif

B_ContactPointPool gbl_contact_point_pool;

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
* Entry point:            0x004ABE5C
* VC++ mangling:          ??0B_ContactList@@QAE@XZ
*/

B_ContactList::B_ContactList()
:
    type(0)
{
}


/*
* Module:                 Blade.exe
* Entry point:            0x004ABF07
* VC++ mangling:          ??1B_ContactList@@QAE@XZ
*/

B_ContactList::~B_ContactList()
{
    this->Clear();
}


/*
* Module:                 Blade.exe
* Entry point:            0x004AC1B9
* VC++ mangling:          ?Clear@B_ContactList@@QAEXXZ
*/

void B_ContactList::Clear()
{
    this->sectors.Clear(false);
    for (unsigned int i = 0; i < this->points.size; i++)
    {
        gbl_contact_point_pool.Free(this->points[i]);
    }
    this->points.Clear(false);
}


/*
* Module:                 Blade.exe
* Entry point:            0x004AC327
* VC++ mangling:          ?AddPoint@B_ContactList@@QAEXABVB_Vector@@0HPAX@Z
*/

void B_ContactList::AddPoint(
    const B_Vector &position,
    const B_Vector &normal,
    int kind,
    void *source
)
{
    for (unsigned int i = 0; i < this->points.size; i++)
    {
        if (
            (this->points[i]->position - position).Length() < 20.0 &&
            this->points[i]->normal * normal > 0.999999
        )
        {
            return;
        }
    }
    B_ContactPoint *newPoint = gbl_contact_point_pool.Allocate();
    newPoint->position = position;
    newPoint->normal = normal;
    newPoint->kind = kind;
    newPoint->source = source;
    this->points.Append(newPoint);
}


/*
................................................................................
................................................................................
................................................................................
................................................................................
*/


/*
* Module:                 Blade.exe
* Entry point:            0x004AC6C2
*/

int newExclusionGroupId()
{
    return ++gbl_last_exclusion_group_id;
}
