/* DC 8C06AF00, 66 functions. PSX: src/Game/DEBUG.c */
#include "Game/DEBUG.h"

INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", func_8C06AF00);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", func_8C06AF20);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", func_8C06AF40);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", func_8C06AF60);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", func_8C06AFA0);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", func_8C06B040);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", func_8C06B080);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", func_8C06B0C0);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", func_8C06B100);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", func_8C06B1A0);

void func_8C06B220(void)
{
}

INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", func_8C06B240);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", func_8C06B2A0);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", func_8C06B340);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", func_8C06B400);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", func_8C06B420);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", func_8C06B7E0);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", func_8C06B980);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", DEBUG_Draw);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", DEBUG_MenuCountLength);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", DEBUG_ExitMenus);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", get_last_menu_line);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", num_menu_items);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", maybe_change_menu_choice);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", handle_line_type_long);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", handle_line_type_bit);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", handle_line_type_action);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", handle_line_type_action_with_line);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", handle_line_type_menu);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", process_menu_line);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", pre_process_functions);

void post_process_functions(void)
{
}

INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", set_debug_leading);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", set_user_leading);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", isdigit);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", adjust_format);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", find_eol);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", draw_menu_item);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", draw_menu);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", DEBUG_Menu);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", DEBUG_DisplayStatus);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", func_8C06CCE0);

void func_8C06CD00(void)
{
}

INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", func_8C06CD20);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", func_8C06CDE0);

void func_8C06CE60(void)
{
}

void func_8C06CE80(void)
{
}

void func_8C06CEA0(void)
{
}

INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", func_8C06CEC0);

void func_8C06CEE0(void)
{
}

INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", func_8C06CF00);

INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", func_8C06CF20);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", func_8C06CF60);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", func_8C06CF80);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", DEBUG_ExitGame);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", DEBUG_ReloadCurrentLevel);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", DEBUG_LevelSelectNew);

void func_8C06D200(void)
{
}

INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", func_8C06D220);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", DEBUG_EndViewVram);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", DEBUG_ViewVram);

void DEBUG_CaptureScreen(GameTracker *gameTracker)
{
}

INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", func_8C06D3A0);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", DEBUG_PageFlip);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", func_8C06D500);
INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", DEBUG_FatalError);

void DEBUG_ProcessSecondController(GameTracker *gameTracker)
{
}

INCLUDE_ASM("asm/nonmatchings/Game/DEBUG", DEBUG_ProcessCheat);

void DEBUG_DoAreaProtection(void)
{
}
