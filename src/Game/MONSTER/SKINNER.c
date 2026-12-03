#include "Game/MONSTER/SKINNER.h"
#include "Game/MONSTER/MONLIB.h"
#include "Game/MONSTER/MONSENSE.h"
#include "Game/MONSTER/MONSTER.h"

INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINNER", func_8C10D680);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINNER", func_8C10D860);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINNER", func_8C10D8A0);

void FX_StopInstanceBurrow(Instance *instance)
{
    instance->halvePlane.flags = 0;
}

INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINNER", SKINNER_BurrowInEntry);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINNER", SKINNER_BurrowIn);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINNER", SKINNER_GetBurrowDest);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINNER", SKINNER_CalcBurrowingMove);

void SKINNER_PupateEntry(Instance *instance)
{
    MonsterVars *mv = (MonsterVars *)instance->extraData; // not from debug symbols

    MON_PupateEntry(instance);

    MON_TurnOffBodySpheres(instance);

    mv->auxFlags |= 0x4;
}

void SKINNER_Pupate(Instance *instance)
{
    MON_Pupate(instance);

    if (!(instance->flags & 0x800))
    {
        MON_OnGround(instance);

        MON_SwitchState(instance, MONSTER_STATE_SURPRISEATTACK);
    }
}

INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINNER", SKINNER_PursueEntry);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINNER", SKINNER_Pursue);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINNER", SKINNER_HideEntry);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINNER", SKINNER_Hide);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINNER", SKINNER_SurpriseAttackEntry);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINNER", SKINNER_SurpriseAttack);
