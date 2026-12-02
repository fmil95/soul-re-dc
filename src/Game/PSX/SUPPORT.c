#include "Game/PSX/SUPPORT.h"

INCLUDE_ASM("asm/nonmatchings/Game/PSX/SUPPORT", func_8C0B4400);
INCLUDE_ASM("asm/nonmatchings/Game/PSX/SUPPORT", func_8C0B44A0);
INCLUDE_ASM("asm/nonmatchings/Game/PSX/SUPPORT", printf);
INCLUDE_ASM("asm/nonmatchings/Game/PSX/SUPPORT", sprintf);
INCLUDE_ASM("asm/nonmatchings/Game/PSX/SUPPORT", func_8C0B4560);
INCLUDE_ASM("asm/nonmatchings/Game/PSX/SUPPORT", vsprintf);
INCLUDE_ASM("asm/nonmatchings/Game/PSX/SUPPORT", func_8C0B4820);
INCLUDE_ASM("asm/nonmatchings/Game/PSX/SUPPORT", func_8C0B4900);

int mytolower(int c)
{
    if (c >= 'A' && c <= 'Z')
    {
        c += 32;
    }

    return c;
}

INCLUDE_ASM("asm/nonmatchings/Game/PSX/SUPPORT", strcmpi);
INCLUDE_ASM("asm/nonmatchings/Game/PSX/SUPPORT", func_8C0B49C0);
