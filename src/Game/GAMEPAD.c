/* DC 8C087640, 20 functions. PSX: src/Game/GAMEPAD.c */
#include "Game/GAMEPAD.h"

INCLUDE_ASM("asm/nonmatchings/Game/GAMEPAD", GAMEPAD_Commands);
INCLUDE_ASM("asm/nonmatchings/Game/GAMEPAD", func_8C087900);
INCLUDE_ASM("asm/nonmatchings/Game/GAMEPAD", GAMEPAD_DualShockEnabled);
INCLUDE_ASM("asm/nonmatchings/Game/GAMEPAD", GAMEPAD_DisableDualShock);
INCLUDE_ASM("asm/nonmatchings/Game/GAMEPAD", GAMEPAD_EnableDualShock);
INCLUDE_ASM("asm/nonmatchings/Game/GAMEPAD", GAMEPAD_HandleDualShock);
INCLUDE_ASM("asm/nonmatchings/Game/GAMEPAD", GAMEPAD_Shock);
INCLUDE_ASM("asm/nonmatchings/Game/GAMEPAD", GAMEPAD_Shock0);
INCLUDE_ASM("asm/nonmatchings/Game/GAMEPAD", GAMEPAD_Shock1);

void GAMEPAD_Detect(void)
{
}

INCLUDE_ASM("asm/nonmatchings/Game/GAMEPAD", GAMEPAD_Init);
INCLUDE_ASM("asm/nonmatchings/Game/GAMEPAD", PSXPAD_TranslateData);
INCLUDE_ASM("asm/nonmatchings/Game/GAMEPAD", GAMEPAD_RemapAnalogueButtons);
INCLUDE_ASM("asm/nonmatchings/Game/GAMEPAD", GAMEPAD_DetectInit);
INCLUDE_ASM("asm/nonmatchings/Game/GAMEPAD", func_8C087D20);
INCLUDE_ASM("asm/nonmatchings/Game/GAMEPAD", func_8C087D60);
INCLUDE_ASM("asm/nonmatchings/Game/GAMEPAD", GAMEPAD_GetData);
INCLUDE_ASM("asm/nonmatchings/Game/GAMEPAD", func_8C087F00);
INCLUDE_ASM("asm/nonmatchings/Game/GAMEPAD", GAMEPAD_Process);
INCLUDE_ASM("asm/nonmatchings/Game/GAMEPAD", func_8C087FC0);
INCLUDE_ASM("asm/nonmatchings/Game/GAMEPAD", func_8C088060);
