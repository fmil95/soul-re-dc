#include "Game/COLLIDE.h"

INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", func_8C064140);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", COLLIDE_PointInTriangle);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", COLLIDE_PointInTriangle2DPub);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", COLLIDE_GetNormal);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", COLLIDE_MakeNormal);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", COLLIDE_UpdateAllTransforms);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", COLLIDE_MoveAllTransforms);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", func_8C064780);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", COLLIDE_WithinYZBounds);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", COLLIDE_WithinXZBounds);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", COLLIDE_WithinXYBounds);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", COLLIDE_LineWithBoxFace);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", COLLIDE_IntersectLineAndBox);

TFace *COLLIDE_PointAndTerrain(Terrain *terrain, PCollideInfo *pcollideInfo, LCollideInfo *lcol)
{
    return COLLIDE_PointAndTerrainFunc(terrain, pcollideInfo, 0, NULL, 0, 0, lcol);
}

INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", COLLIDE_PointAndTerrainFunc);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", COLLIDE_PointAndHFace);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", COLLIDE_PointAndInstance);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", COLLIDE_PointAndInstanceTrivialReject);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", COLLIDE_PointAndWorld);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", COLLIDE_ClosestPointInBoxToPoint);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", COLLIDE_SphereAndPoint);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", COLLIDE_SphereAndHBox);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", func_8C066BC0);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", COLLIDE_Instance1SpheresToInstance2);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", COLLIDE_Instances);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", func_8C068540);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", func_8C0686E0);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", func_8C068760);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", func_8C0688E0);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", func_8C068A40);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", func_8C068F20);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", func_8C069880);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", func_8C069940);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", func_8C069B60);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", func_8C06A1E0);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", func_8C06A3E0);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", func_8C06A680);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", func_8C06A6E0);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", func_8C06A780);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", COLLIDE_SegmentCollisionOn);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", COLLIDE_SegmentCollisionOff);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", func_8C06AA20);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", func_8C06AAC0);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", func_8C06ABC0);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", func_8C06AC00);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", func_8C06AC40);
INCLUDE_ASM("asm/nonmatchings/Game/COLLIDE", func_8C06AC80);
