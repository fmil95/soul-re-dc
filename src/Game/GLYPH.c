#include "Game/GLYPH.h"
#include "Game/STATE.h"

INCLUDE_ASM("asm/nonmatchings/Game/GLYPH", GlyphInit);

void GlyphCollide(Instance *instance, GameTracker *gameTracker)
{
    (void)instance;
    (void)gameTracker;
}

INCLUDE_ASM("asm/nonmatchings/Game/GLYPH", GlyphProcess);

unsigned long GlyphQuery(Instance *instance, unsigned long query)
{
    (void)instance;

    switch (query)
    {
    case 24:
        return 0;
    case 1:
        break;
    }

    return 0;
}

void GlyphPost(Instance *instance, unsigned long message, unsigned long messageData)
{
    GlyphData *data = (GlyphData *)instance->extraData;

    if (message != 0x100007)
    {
        EnMessageQueueData(&data->messages, message, messageData);
    }
}

INCLUDE_ASM("asm/nonmatchings/Game/GLYPH", _GlyphSwitchProcess);

int GlyphIsGlyphOpen(Instance *instance)
{
    GlyphData *data = (GlyphData *)instance->extraData;

    return data->glyph_open;
}

INCLUDE_ASM("asm/nonmatchings/Game/GLYPH", _GlyphIsGlyphSet);
INCLUDE_ASM("asm/nonmatchings/Game/GLYPH", _GlyphIsGlyphUsable);
INCLUDE_ASM("asm/nonmatchings/Game/GLYPH", _GlyphIsAnyGlyphSet);

int _GlyphCost(GlyphTuneData *glyphtunedata, int glyphNum)
{
    return glyphtunedata->glyph_costs[glyphNum - 1];
}

INCLUDE_ASM("asm/nonmatchings/Game/GLYPH", func_8C0889E0);
INCLUDE_ASM("asm/nonmatchings/Game/GLYPH", _GlyphDefaultProcess);
INCLUDE_ASM("asm/nonmatchings/Game/GLYPH", HUD_GetPlayerScreenPt);
INCLUDE_ASM("asm/nonmatchings/Game/GLYPH", GlyphDrawMenu);
INCLUDE_ASM("asm/nonmatchings/Game/GLYPH", GlyphTime);
INCLUDE_ASM("asm/nonmatchings/Game/GLYPH", ShrinkGlyphMenu);
INCLUDE_ASM("asm/nonmatchings/Game/GLYPH", EnlargeGlyphMenu);
INCLUDE_ASM("asm/nonmatchings/Game/GLYPH", _GlyphOffProcess);
INCLUDE_ASM("asm/nonmatchings/Game/GLYPH", _GlyphSelectProcess);
INCLUDE_ASM("asm/nonmatchings/Game/GLYPH", Glyph_StartSpell);
INCLUDE_ASM("asm/nonmatchings/Game/GLYPH", Glyph_Broadcast);
INCLUDE_ASM("asm/nonmatchings/Game/GLYPH", Glyph_DoSpell);
INCLUDE_ASM("asm/nonmatchings/Game/GLYPH", Glyph_EndFX);
INCLUDE_ASM("asm/nonmatchings/Game/GLYPH", Glyph_DoFX);
INCLUDE_ASM("asm/nonmatchings/Game/GLYPH", _GlyphGenericProcess);
INCLUDE_ASM("asm/nonmatchings/Game/GLYPH", GlyphTrigger);
INCLUDE_ASM("asm/nonmatchings/Game/GLYPH", MANNA_Pickup);
INCLUDE_ASM("asm/nonmatchings/Game/GLYPH", HEALTHU_Pickup);
INCLUDE_ASM("asm/nonmatchings/Game/GLYPH", HUD_Damp);
INCLUDE_ASM("asm/nonmatchings/Game/GLYPH", HUD_Init);
INCLUDE_ASM("asm/nonmatchings/Game/GLYPH", HUD_Setup_Chit_Count);
INCLUDE_ASM("asm/nonmatchings/Game/GLYPH", HUD_Update);
INCLUDE_ASM("asm/nonmatchings/Game/GLYPH", HUD_Draw);
