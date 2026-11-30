/* DC 8C111CA0, 39 functions. PSX: src/Overlays/walboss/walboss.c */
#include "Game/MONSTER/WALBOSS.h"

INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_SetSegmentYaw);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_InterpSegmentYaw);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_TurnToPosition);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_ChooseAttack);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_ShouldIAttack);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_MessageToLegs);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_LivingLegs);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_FindEgg);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_CreateEgg);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_EjectEgg);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_BirthEggEntry);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_BirthEgg);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_CorrectLookAT);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_LegHurtEntry);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_LegHurt);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_HitByEggEntry);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_HitByEgg);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_HandleThorn);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_Collide);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_Message);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_Query);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_Init);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_CleanUp);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_DamageEffect);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_HandleFade);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_IdleEntry);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_Idle);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_NoticeEntry);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_Notice);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_CombatEntry);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_Combat);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_AttackEntry);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_Attack);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_HitEntry);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_Hit);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_DoNothingEntry);

void WALBOSS_DoNothing(void)
{
}

INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", WALBOSS_DeadEntry);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSS", func_8C113C00);
