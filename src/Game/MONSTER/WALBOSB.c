/* DC 8C10FF80, 35 functions. PSX: src/Overlays/walbosb/walbosb.c */
#include "Game/MONSTER/WALBOSB.h"

INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_SetYaw);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_SetPitch);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_InterpYaw);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_InterpPitch);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_TurnToPosition);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_ElevateToPosition);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_OtherAttackingLegs);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_ResetAbortedAttacks);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_AbortedAttacks);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_ShouldIAttack);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_ChooseAttack);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_WalbossMessage);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_AutofaceMarker);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_SetAutofacePos);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_ResetSetAutofacePos);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_Collide);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_Query);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_Message);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_Init);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_CleanUp);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_IdleEntry);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_HandleFade);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_Idle);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_CombatEntry);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_Combat);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_AttackEntry);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_Attack);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_HitEntry);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_Hit);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_DoNothingEntry);

void WALBOSB_DoNothing(Instance *instance)
{
}

INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_GeneralDeathEntry);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", WALBOSB_GeneralDeath);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", func_8C111C00);
INCLUDE_ASM("asm/nonmatchings/Game/MONSTER/WALBOSB", func_8C111C40);
