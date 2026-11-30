/* DC 8C0A4E60, 57 functions. PSX: src/Game/SOUND.c */
#include "Game/SOUND.h"

INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SndOpenSfxChannel);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SndCloseSfxChannel);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SndGetSfxChannel);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_ProcessInstanceSounds);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_EndInstanceSounds);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", isOkayToPlaySound);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", setPeriodicSoundStateOff);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", processPeriodicSound);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", processEventSound);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_StartInstanceSound);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_StopInstanceSound);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_IsInstanceSoundLoaded);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_SetInstanceSoundPitch);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_SetInstanceSoundVolume);

void func_8C0A5EA0(void)
{
}

INCLUDE_ASM("asm/nonmatchings/Game/SOUND", processOneShotSound);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_Play3dSound);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_Update3dSound);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", func_8C0A6680);

void func_8C0A66E0(void)
{
}

INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_Init);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_Free);

void func_8C0A6820(void)
{
}

INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_SetMusicVariable);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", func_8C0A6860);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_SetMusicVolume);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_SetSfxVolume);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_SetVoiceVolume);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", func_8C0A6940);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", func_8C0A6960);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_PauseAllSound);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_ResumeAllSound);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_StopAllSound);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_ResetAllSound);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_MusicOff);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_MusicOn);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_SfxOff);

void SOUND_SfxOn(void)
{
}

INCLUDE_ASM("asm/nonmatchings/Game/SOUND", func_8C0A6BC0);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", func_8C0A6BE0);

INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SndIsPlaying);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SndIsPlayingOrRequested);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", func_8C0A6C40);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SndTypeIsPlayingOrRequested);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", func_8C0A6C80);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SndPlay);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SndEndLoop);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SndPlayVolPan);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", func_8C0A6D40);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SndUpdateVolPanPitch);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", musicLoadReturnFunc);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", musicFadeoutReturnFunc);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", musicEndCallbackFunc);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_PutMusicCommand);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_MusicInit);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_IsMusicLoading);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_ProcessMusicLoad);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_UpdateSound);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_PlaneShift);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_ShutdownMusic);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_SetMusicModifier);
INCLUDE_ASM("asm/nonmatchings/Game/SOUND", SOUND_ResetMusicModifier);
