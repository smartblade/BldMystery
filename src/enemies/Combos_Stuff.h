#pragma once

class B_PersonEntity;

class B_Combos
{
public:
    int SetNextAttack(B_PersonEntity *personEntity, const char *attack);

    char unknown_fields[0x6C];
};
