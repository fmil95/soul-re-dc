/* DC 8C10AB40, 38 functions. PSX: src/Overlays/skinbos/skinbos.c */
#include "Game/MONSTER/SKINBOS.h"

INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_Turn);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_GateDrop);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_CheckPointInsideMasher);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_CheckInsideMasher);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_DoPhaseFade);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_HandleOneShotAnims);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_DoPhasingOutInit);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_CheckPhaseIn);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_ShouldEscapeJail);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_ProcessGateHitBlood);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_StartVertexBlood);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_Collide);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_DamageEffect);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_Message);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_Query);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_Init);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_CleanUp);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_IdleEntry);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_Idle);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_FindRandomNodeInUnit);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_WanderEntry);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_Wander);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_PursueEntry);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_Pursue);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_HitEntry);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_Hit);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_CombatEntry);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_Combat);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_StunnedEntry);

void SKINBOS_Stunned(Instance *instance)
{
}

INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_AttackEntry);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_Attack);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_DeadEntry);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_Dead);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_FleeEntry);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", SKINBOS_Flee);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/SKINBOS", func_8C10D600);

void func_8C10D660(void)
{
}
