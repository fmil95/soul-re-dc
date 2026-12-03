#include "Game/MONSTER/SLUAGH.h"
#include "Game/MONSTER/MONAPI.h"
#include "Game/MONSTER/MONLIB.h"
#include "Game/MONSTER/MONMSG.h"
#include "Game/MONSTER/MONSTER.h"
#include "Game/FX.h"

INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SLUAGH", SLUAGH_Query);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SLUAGH", SLUAGH_DamageEffect);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SLUAGH", SLUAGH_Init);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SLUAGH", SLUAGH_DeathEntry);

void SLUAGH_Death(Instance *instance)
{
    if (instance->flags2 & 0x10)
    {
        MON_PlayAnim(instance, MONSTER_ANIM_GENERALDEATH, 2);
    }

    if (instance->flags2 & 0x2)
    {
        MonsterVars *mv = (MonsterVars *)instance->extraData;

        if (mv->enemy != NULL)
        {
            MON_SwitchState(instance, MONSTER_STATE_FLEE);
        }
        else
        {
            MON_SwitchState(instance, MONSTER_STATE_IDLE);
        }
    }

    MON_DefaultQueueHandler(instance);
}

void SLUAGH_AttackEntry(Instance *instance)
{
    MonsterVars *mv = (MonsterVars *)instance->extraData;

    if (mv->enemy->mirFlags & 0x8)
    {
        MON_PlayAnim(instance, MONSTER_ANIM_SOULSUCK, 1);

        mv->auxFlags |= 0x4;
        return;
    }

    MON_AttackEntry(instance);
}

INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SLUAGH", SLUAGH_Attack);
