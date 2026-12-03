#include "Game/SPLINE.h"

INCLUDE_ASM("asm/nonmatchings/Game/SPLINE", _SplineS2Pos);
INCLUDE_ASM("asm/nonmatchings/Game/SPLINE", func_8C0A7AE0);
INCLUDE_ASM("asm/nonmatchings/Game/SPLINE", SplineSetDefDenom);
INCLUDE_ASM("asm/nonmatchings/Game/SPLINE", func_8C0A7C00);
INCLUDE_ASM("asm/nonmatchings/Game/SPLINE", SplineGetFrameNumber);
INCLUDE_ASM("asm/nonmatchings/Game/SPLINE", SplineSetDef2FrameNumber);
INCLUDE_ASM("asm/nonmatchings/Game/SPLINE", SplineIsWhere);
INCLUDE_ASM("asm/nonmatchings/Game/SPLINE", SplineMultiIsWhere);
INCLUDE_ASM("asm/nonmatchings/Game/SPLINE", func_8C0A8020);

G2Quat *SplineGetFirstRot(RSpline *rspline, SplineDef *def)
{
    if (rspline == NULL)
    {
        return NULL;
    }

    def->fracCurr = 0;

    def->currkey = 0;

    def->denomFlag = 0;

    return &rspline->key->q;
}

INCLUDE_ASM("asm/nonmatchings/Game/SPLINE", SplineGetFirstPoint);
INCLUDE_ASM("asm/nonmatchings/Game/SPLINE", func_8C0A80E0);
INCLUDE_ASM("asm/nonmatchings/Game/SPLINE", func_8C0A8140);
INCLUDE_ASM("asm/nonmatchings/Game/SPLINE", func_8C0A8180);
INCLUDE_ASM("asm/nonmatchings/Game/SPLINE", SplineGetNextPoint);
INCLUDE_ASM("asm/nonmatchings/Game/SPLINE", SplineGetPreviousPoint);
INCLUDE_ASM("asm/nonmatchings/Game/SPLINE", SplineGetNearestPoint);
INCLUDE_ASM("asm/nonmatchings/Game/SPLINE", func_8C0A85C0);
INCLUDE_ASM("asm/nonmatchings/Game/SPLINE", SplineGetData);
INCLUDE_ASM("asm/nonmatchings/Game/SPLINE", SplineGetQuatData);
INCLUDE_ASM("asm/nonmatchings/Game/SPLINE", SplineGetNext);
INCLUDE_ASM("asm/nonmatchings/Game/SPLINE", SplineGetPrev);
INCLUDE_ASM("asm/nonmatchings/Game/SPLINE", SplineGetOffsetNext);
INCLUDE_ASM("asm/nonmatchings/Game/SPLINE", SplineGetOffsetPrev);
INCLUDE_ASM("asm/nonmatchings/Game/SPLINE", SplineGetOffsetNextPoint);
INCLUDE_ASM("asm/nonmatchings/Game/SPLINE", SplineGetOffsetPreviousPoint);
