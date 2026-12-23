#pragma once

#include <BBLibc/NamedObj.h>


class B_Entity;

typedef int (*EventFn)(B_Entity *entity, unsigned int eventIndex);

struct B_EventFuncC : public B_NamedObj
{
    EventFn func;
};
