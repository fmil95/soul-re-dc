/* DC 8C0C5300, 195 functions. PSX: src/Game/RAZIEL/RAZIEL.c */
#include "Game/RAZIEL/RAZIEL.h"

INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerPuppetShow);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerMoveToPosition);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", DefaultPuppetStateHandler);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerWarpGate);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerForcedGlide);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerDecodeHold);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerAttack2);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerCannedReaction);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerStumble);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", func_8C0C8160);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerHitReaction);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", func_8C0C8420);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerThrow2);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", PointAt);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", ThrowSetFocusPoint);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", LimitRotation);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerGrab);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerInitSwim);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", func_8C0C9F00);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerSwimCoil);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerSwimTread);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerSwimDiveIn);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerSwim);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerWallGrab);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerWallIdle);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerWallDismount);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", InitAlgorithmicWings);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", DeInitAlgorithmicWings);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", AlgorithmicWings);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", AlgorithmicNeck);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", UpdateZoneDelta);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", GetControllerInput);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", DecodeDirection);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", func_8C0CD420);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", ProcessMovement);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", SteerTurn);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", func_8C0CDC60);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", SteerMove);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", SteerAutoFace);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", SteerSwim);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", SteerWallcrawling);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", SteerDisableAutoFace);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", SteerSwitchMode);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razInitWallCrawlSteering);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razDeinitWallCrawlSteering);

void DebugProcess(void)
{
}

INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", SetEngagedInstance);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", UpdateEngagementList);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", UpdateAutoFaceAngle);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", InitHealthSystem);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", GainHealth);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", LoseHealth);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", DrainHealth);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", BumpUpHealth);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", GetMaxHealth);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", func_8C0CFB60);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", ProcessHealth);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", HealthCheckForLowHealth);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", DrainMana);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", SetMana);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", HealthInstantDeath);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", RAZIEL_DebugHealthSetScale);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", RAZIEL_DebugManaSetMax);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", RAZIEL_DebugHealthFillUp);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", RAZIEL_DebugManaFillUp);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razPlayUnderworldSounds);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razAlignYMoveRot);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razAlignYRotMove);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razAlignYRotMoveInterp);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razAlignYRotInterp);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", func_8C0D0600);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", func_8C0D0740);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", func_8C0D07E0);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razConstrictAngle);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razRotateUpperBody);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razSetFadeEffect);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razPlaneShift);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razSpectralShift);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razMaterialShift);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", RAZIEL_OkToShift);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razPickupAndGrab);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razZeroAxis);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razAdjustSpeed);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razLaunchForce);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razGetHeldItem);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razGetHeldWeapon);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razReaverBladeOff);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razReaverBladeOn);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razReaverOff);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razReaverOn);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razReaverPickup);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razReaverImbue);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razGetReaverFromMask);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razReaverScale);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razGetForwardNormal);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razGetRotFromNormal);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razCenterWithBlock);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razSetPauseTranslation);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razResetPauseTranslation);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razSelectMotionAnim);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razApplyMotion);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razResetMotion);

void func_8C0D2280(void)
{
}

void func_8C0D22A0(void)
{
}

INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razSetDampingPhysics);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razEnterWater);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razSetSwimVelocity);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razSetWallCrawlNodes);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razSwitchVAnimCharacterGroup);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razSwitchVAnimGroup);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razSwitchVAnimCharacterSingle);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razSwitchVAnimSingle);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razSwitchVAnim);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razProcessSAnim);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razSwitchStringAnimation);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", CheckStringAnimation);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", func_8C0D2BE0);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", func_8C0D2C80);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razLaunchBubbles);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razSetCowlNoDraw);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razAttachControllers);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razSetPlayerEvent);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razClearPlayerEvent);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razSetPlayerEventHistory);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razSideMoveSpiderCheck);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", RAZIEL_QueryEngagedInstance);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razUpdateSoundRamp);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razSetupSoundRamp);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", RAZIEL_SetInteractiveMusic);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", RAZIEL_DebugHurtRaziel);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", RAZIEL_StartNewGame);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razInBaseArea);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", razPrepGlyph);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", InitStates);

void func_8C0D37C0(void)
{
}

INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateInitIdle);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", func_8C0D3B60);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerIdle);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerLookAround);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerCrouch);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerDropAction);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerSoulSuck);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerStartTurn);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateInitStartMove);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerStartMove);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateInitMove);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerMove);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerStopMove);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerCompression);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerJump);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerFall);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerSlide);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerBlock);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerDeCompression);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerGlide);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerHang);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerPushObject);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerBreakOff);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerPullSwitch);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerDragObject);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerPickupObject);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerAutoFace);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", StateHandlerGlyphs);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", DefaultStateHandler);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", RazielAnimCallback);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", RazielAnimCallbackDuringPause);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", func_8C0DCC80);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", func_8C0DCD40);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", func_8C0DCD60);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", RazielQuery);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", RazielPost);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", SetStates);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", ProcessConstrict);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", RelocateConstrict);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", ProcessEffects);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", ProcessHints);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", ProcessInteractiveMusic);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", ProcessTimers);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", SetTimer);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", ProcessSpecialAbilities);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", GetControllerMessages);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", RazielAdditionalCollide);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", GetEngageEvent);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", SetupReaction);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", CheckHolding);

void DisableWristCollision(Instance *instance, int Side)
{
    if (Side & 0x1)
    {
        COLLIDE_SegmentCollisionOff(instance, 31);
    }

    if (Side & 0x2)
    {
        COLLIDE_SegmentCollisionOff(instance, 41);
    }
}

void EnableWristCollision(Instance *instance, int Side)
{
    if (Side & 0x1)
    {
        COLLIDE_SegmentCollisionOn(instance, 31);
    }

    if (Side & 0x2)
    {
        COLLIDE_SegmentCollisionOn(instance, 41);
    }
}

INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", GetCollisionType);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", InitGlyphSystem);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", mdRazielProcess);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", RazielProcess);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", RazielInit);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", RazielCollide);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", RAZIEL_TurnHead);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", RAZIEL_SetLookAround);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", RAZIEL_ResetLookAround);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", RAZIEL_OkToLookAround);
INCLUDE_ASM("asm/nonmatchings/Game/RAZIEL/RAZIEL", TrailWaterFX);
