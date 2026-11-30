/* DC 8C076B20, 23 functions. PSX: src/Game/FONT.c */
#include "Game/FONT.h"

INCLUDE_ASM("asm/nonmatchings/Game/FONT", func_8C076B20);
INCLUDE_ASM("asm/nonmatchings/Game/FONT", func_8C076BC0);

void func_8C076C00(void)
{
}

INCLUDE_ASM("asm/nonmatchings/Game/FONT", FONT_DrawChar);
INCLUDE_ASM("asm/nonmatchings/Game/FONT", FONT_Get2DImageIndex);
INCLUDE_ASM("asm/nonmatchings/Game/FONT", func_8C076C80);
INCLUDE_ASM("asm/nonmatchings/Game/FONT", drawChar2DPoly);
INCLUDE_ASM("asm/nonmatchings/Game/FONT", FONT_DrawChar2D);
INCLUDE_ASM("asm/nonmatchings/Game/FONT", FONT_CharSpacing);

void func_8C077200(void)
{
}

INCLUDE_ASM("asm/nonmatchings/Game/FONT", FONT_AddCharToBuffer);
INCLUDE_ASM("asm/nonmatchings/Game/FONT", func_8C0772A0);
INCLUDE_ASM("asm/nonmatchings/Game/FONT", FONT_Print);
INCLUDE_ASM("asm/nonmatchings/Game/FONT", FONT_Print2);
INCLUDE_ASM("asm/nonmatchings/Game/FONT", func_8C077380);
INCLUDE_ASM("asm/nonmatchings/Game/FONT", FONT_GetStringWidth);
INCLUDE_ASM("asm/nonmatchings/Game/FONT", func_8C077500);
INCLUDE_ASM("asm/nonmatchings/Game/FONT", FONT_Flush);
INCLUDE_ASM("asm/nonmatchings/Game/FONT", FONT_SetCursor);
INCLUDE_ASM("asm/nonmatchings/Game/FONT", func_8C077680);

void func_8C0776C0(void)
{
}

INCLUDE_ASM("asm/nonmatchings/Game/FONT", func_8C0776E0);

INCLUDE_ASM("asm/nonmatchings/Game/FONT", FONT_VaReallyPrint);
INCLUDE_ASM("asm/nonmatchings/Game/FONT", FONT_FontPrintCentered);
INCLUDE_ASM("asm/nonmatchings/Game/FONT", FONT_SetColorIndex);
INCLUDE_ASM("asm/nonmatchings/Game/FONT", FONT_SetColorIndexCol);
