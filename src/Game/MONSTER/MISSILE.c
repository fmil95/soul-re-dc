#include "Game/MONSTER/MISSILE.h"

INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/MISSILE", MISSILE_Process);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/MISSILE", MISSILE_Collide);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/MISSILE", MISSILE_Find);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/MISSILE", MISSILE_Birth);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/MISSILE", MISSILE_Fire);

Instance *MISSILE_FireAtInstance(Instance *instance, MonsterMissile *missiledef, Instance *target)
{
    return MISSILE_Fire(instance, missiledef, target, THROW_TYPE_TARGET);
}

INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/MISSILE", func_8C0F87C0);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/MISSILE", func_8C0F87E0);
