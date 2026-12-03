#include "Game/PHYSICS.h"

INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", SetNoPtCollideInFamily);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", ResetNoPtCollideInFamily);

void PHYSICS_CheckLineInWorld(Instance *instance, PCollideInfo *pcollideInfo)
{
    pcollideInfo->collideType = 63;

    PHYSICS_CheckLineInWorldMask(instance, pcollideInfo);
}

INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", PHYSICS_CheckLineInWorldMask);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", PhysicsCheckLinkedMove);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", PhysicsDefaultLinkedMoveResponse);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", PhysicsCheckGravity);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", PhysicsDefaultGravityResponse);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", PhysicsCheckEdgeGrabbing);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", PhysicsDefaultEdgeGrabResponse);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", func_8C0945E0);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", func_8C094620);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", PhysicsCheckSliding);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", PhysicsUpdateTface);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", PhysicsCheckBlockers);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", PhysicsCheckSwim);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", PhysicsDefaultCheckSwimResponse);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", PhysicsForceSetWater);

int PhysicsCheckLOS(Instance *instance, long Data, int Mode)
{
    PCollideInfo CInfo;

    (void)Mode;

    CInfo.oldPoint = (SVECTOR*)&((evPhysicsLOSData *)Data)->origin;
    CInfo.newPoint = (SVECTOR*)&((evPhysicsLOSData *)Data)->destination;

    PHYSICS_CheckLineInWorld(instance, &CInfo);

    return CInfo.type == 0;
}

INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", PhysicsCheckDropHeight);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", PhysicsCheckDropOff);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", func_8C0957C0);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", PhysicsFollowWall);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", func_8C095E60);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", PhysicsMoveLocalZClamp);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", PhysicsMove);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", PhysicsSetVelFromZRot);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", PhysicsSetVelFromRot);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", PHYSICS_SetVAndAFromRot);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", PHYSICS_FindAFromDAndT);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", PHYSICS_FindVFromAAndD);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", PHYSICS_StopIfCloseToTarget);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", PHYSICS_CheckForTerrainCollide);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", PHYSICS_CheckForObjectCollide);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", PHYSICS_CheckForValidMove);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", PHYSICS_CheckFaceStick);
INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", PHYSICS_CheckDontGrabEdge);

void PHYSICS_GenericLineCheckSetup(short x, short y, short z, SVECTOR *inVec)
{
    inVec->vx = x;
    inVec->vy = y;
    inVec->vz = z;
}

void PHYSICS_GenericLineCheck(Instance *instance, MATRIX *transMat, MATRIX *rotMat, PCollideInfo *cInfo)
{
    cInfo->collideType = 63;

    PHYSICS_GenericLineCheckMask(instance, transMat, rotMat, cInfo);
}

INCLUDE_ASM("asm/nonmatchings/Game/PHYSICS", PHYSICS_GenericLineCheckMask);
