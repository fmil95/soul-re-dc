/* DC 8C0A3D00, 44 functions. PSX: src/Game/SIGNAL.c */
#include "Game/SIGNAL.h"

INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", func_8C0A3D00);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_HandleCameraAdjust);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_HandleCamera);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_RelocateCamera);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_HandleCameraMode);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_HandleCameraLock);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_HandleCameraUnlock);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_HandleCameraSmooth);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_HandleCameraTimer);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_HandleCameraSave);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_HandleCameraRestore);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_HandleCameraValue);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_HandleStreamLevel);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_HandleFogNear);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_HandleFogFar);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", func_8C0A4320);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_HandleCameraShake);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_HandleCallSignal);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_HandleStopPlayerControl);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_HandleStartPlayerControl);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", func_8C0A4400);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", func_8C0A4480);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", func_8C0A44A0);

int func_8C0A44E0(void)
{
    return 1;
}

int func_8C0A4500(void)
{
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", func_8C0A4520);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", func_8C0A4560);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", func_8C0A45A0);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", func_8C0A4720);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_RelocateCameraSpline);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_HandleCameraSpline);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_HandleScreenWipe);

int SIGNAL_HandleBlendStart(void)
{
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_HandleScreenWipeColor);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_HandleSetSlideAngle);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_HandleResetSlideAngle);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_HandleSetCameraTilt);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_HandleSetCameraDistance);

int SIGNAL_HandleEnd(void)
{
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", COLLIDE_HandleSignal);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_IsThisStreamAWarpGate);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_IsStreamSignal);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_HandleSignal);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_RelocateSignal);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_FindSignal);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_OutOfWater);
INCLUDE_ASM("asm/nonmatchings/Game/SIGNAL", SIGNAL_InWater);
