#include "Game/INSTANCE.h"
#include "Game/G2/ANIMG2.h"
#include "Game/GAMELOOP.h"
#include "Game/LIST.h"
#include "Game/SAVEINFO.h"
#include "Game/STREAM.h"

void INSTANCE_ClearTfaces(Instance *instance)
{
    instance->oldWaterFace     = NULL;
    instance->waterFace        = NULL;
    instance->waterFaceTerrain = NULL;

    instance->tface      = NULL;
    instance->oldTFace   = NULL;
    instance->tfaceLevel = NULL;

    instance->cachedTFace      = -1;
    instance->cachedBSPTree    = 0;
    instance->cachedTFaceLevel = NULL;
}

void INSTANCE_Deactivate(Instance *instance)
{
    Object *object = instance->object;

    if (!(gameTrackerX.streamFlags & 0x2000000))
    {
        instance->flags2 |= 0x1;

        if (instance->flags2 & 0x20000000)
        {
            instance->flags  |=  0x40000;
        }
        else
        {
            instance->flags  &= ~0x40000;
            instance->flags2 |=  0x20000000;
        }

        if ((object->animList != NULL) && !(object->oflags2 & 0x40000000))
        {
            G2Anim_Free(&instance->anim);
        }

        INSTANCE_ClearTfaces(instance);
    }
}

void INSTANCE_Reactivate(Instance *instance)
{
    Object *object = instance->object;

    instance->flags2 &= ~0x1;

    if (instance->flags & 0x40000)
    {
        instance->flags  &= ~0x40000;
        instance->flags2 |=  0x20000000;
    }
    else
    {
        instance->flags2 &= ~0x20000000;
    }

    if ((object->animList != NULL) && !(object->oflags2 & 0x40000000))
    {
        G2Anim_Restore(&instance->anim);
    }
}

void INSTANCE_ForceActive(Instance *instance)
{
    if (instance->flags2 & 0x1)
    {
        INSTANCE_Reactivate(instance);
    }
}

void INSTANCE_DeactivatedProcess()
{

}

INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", INSTANCE_DeactivateFarInstances);
INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", INSTANCE_InitInstanceList);
INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", INSTANCE_NewInstance);
INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", INSTANCE_InstanceGroupNumber);

void INSTANCE_InsertInstanceGroup(InstanceList *list, Instance *instance)
{
    LIST_InsertFunc(&list->group[INSTANCE_InstanceGroupNumber(instance)], &instance->node);
}

INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", func_8C08B020);
INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", INSTANCE_ReallyRemoveInstance);

void INSTANCE_CleanUpInstanceList(InstanceList *list, long reset)
{
    Instance *instance, *next;

    for (instance = list->first; instance != NULL; instance = next)
    {
        next = instance->next;

        if (!(instance->flags & 0x400))
        {
            if (instance->flags & 0x20)
            {
                instance->flags |= 0x20;
            }
        }
        else if (instance->flags & 0x20)
        {
            instance->flags &= ~0x20;
        }
    }

    for (instance = list->first; instance != NULL; instance = next)
    {
        next = instance->next;

        if (instance->flags & 0x20)
        {
            INSTANCE_ReallyRemoveInstance(list, instance, reset);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", func_8C08B2C0);

long INSTANCE_Introduced(Intro *intro, short streamUnitID)
{
    Instance *instance, *next;
    long ret = 0;

    for (instance = gameTrackerX.instanceList->first; instance != NULL; instance = next)
    {
        next = instance->next;

        if (intro->UniqueID == instance->introUniqueID)
        {
            ret = 1;

            intro->flags |= 0x8;
            break;
        }
    }

    if (ret == 0)
    {
        if (SAVE_HasSavedIntro(intro, streamUnitID) != 0)
        {
            intro->flags |= 0x8;

            ret = 1;
        }
        else if (SAVE_IsIntroDeadDead(intro) != 0)
        {
            intro->flags |= 0x8;

            ret = 1;
        }
    }

    return ret;
}

INICommand *INSTANCE_GetIntroCommand(INICommand *command, int cmd)
{
    if (command != NULL)
    {
        while (command->command != 0)
        {
            if (command->command != cmd)
            {
                command += command->numParameters + 1;
            }
            else
            {
                return command;
            }
        }
    }

    return 0;
}

INICommand *INSTANCE_FindIntroCommand(Instance *instance, int cmd)
{
    return INSTANCE_GetIntroCommand((INICommand *)instance->introData, cmd);
}

INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", func_8C08B4E0);
INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", func_8C08B540);
INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", func_8C08B5C0);
INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", func_8C08BBA0);
INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", INSTANCE_GetSplineFrameNumber);
INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", INSTANCE_ProcessFunctions);
INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", INSTANCE_BirthObject);
INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", func_8C08C620);

void INSTANCE_BuildStaticShadow(Instance *instance)
{
    (void)instance;
}

INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", INSTANCE_DefaultInit);
INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", INSTANCE_PlainDeath);

void INSTANCE_KillInstance(Instance *instance)
{
    if (!(instance->flags & 0x20))
    {
        INSTANCE_PlainDeath(instance);
    }
}

void func_8C08CAC0()
{

}

INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", INSTANCE_Query);
INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", INSTANCE_Post);
INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", INSTANCE_Broadcast);

int INSTANCE_InPlane(Instance *instance, int plane)
{
    int ret = 0;

    if (instance->object != NULL)
    {
        if (!(instance->object->oflags2 & 0x2000000))
        {
            ret = 1;
        }
        else if (!(instance->flags2 & 0x8000000))
        {
            if (plane == 0)
            {
                ret = 1;
            }
        }
        else if (plane != 0)
        {
            ret = 1;
        }
    }

    return ret;
}

INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", func_8C08CC60);

long INSTANCE_FindWithID(long uniqueID)
{
    Instance *instance, *next;
    long ret = 0;

    for (instance = gameTrackerX.instanceList->first; instance != NULL; instance = next)
    {
        next = instance->next;

        if (instance->introUniqueID == uniqueID)
        {
            ret = 1;
            break;
        }
    }

    return ret;
}

INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", func_8C08CCE0);
INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", INSTANCE_FindWithName);
INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", func_8C08CE80);

Intro *INSTANCE_FindIntro(long areaID, long introUniqueID)
{
    Intro *ret = NULL;
    long i;
    Level *level = STREAM_GetLevelWithID(areaID);

    if (level != NULL)
    {
        for (i = 0; i < level->numIntros; i++)
        {
            if (introUniqueID == level->introList[i].UniqueID)
            {
                ret = &level->introList[i];
                break;
            }
        }
    }

    return ret;
}

Instance *INSTANCE_Find(long introUniqueID)
{
    Instance *instance;

    for (instance = gameTrackerX.instanceList->first; instance != NULL; instance = instance->next)
    {
        if (instance->introUniqueID == introUniqueID)
        {
            break;
        }
    }

    return instance;
}

INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", INSTANCE_IntroduceSavedInstance);
INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", INSTANCE_IntroduceSavedInstanceWithIntro);
INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", func_8C08D820);
INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", func_8C08D840);
INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", func_8C08D860);
INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", INSTANCE_SpatialRelationships);
INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", INSTANCE_SetStatsData);
INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", INSTANCE_LinkToParent);
INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", INSTANCE_UnlinkFromParent);

void INSTANCE_UnlinkChildren(Instance *instance)
{
    Instance *child, *sibling;

    for (child = instance->LinkChild; child != NULL; child = sibling)
    {
        sibling = child->LinkSibling;

        INSTANCE_Post(instance, 0x100013, (long)child);

        child->LinkParent  = NULL;
        child->LinkSibling = NULL;
    }

    instance->LinkChild = NULL;
}

void INSTANCE_UpdateFamilyStreamUnitID(Instance *instance)
{
    Instance *child;

    for (child = instance->LinkChild; child != NULL; child = child->LinkSibling)
    {
        child->currentStreamUnitID = instance->currentStreamUnitID;

        INSTANCE_UpdateFamilyStreamUnitID(child);
    }
}

void INSTANCE_ReallyRemoveAllChildren(Instance *instance)
{
    Instance *child, *sibling;

    for (child = instance->LinkChild; child != NULL; child = sibling)
    {
        sibling = child->LinkSibling;

        INSTANCE_ReallyRemoveAllChildren(child);
        INSTANCE_ReallyRemoveInstance(gameTrackerX.instanceList, child, 0);
    }
}

Instance *INSTANCE_GetChildLinkedToSegment(Instance *instance, int segment)
{
    Instance *child;

    for (child = instance->LinkChild; child != NULL; child = child->LinkSibling)
    {
        if (child->ParentLinkNode == segment)
        {
            break;
        }
    }

    return child;
}

int INSTANCE_Linked(Instance *instance1, Instance *instance2)
{
    while (instance1->LinkParent != NULL)
    {
        instance1 = instance1->LinkParent;
    }

    while (instance2->LinkParent != NULL)
    {
        instance2 = instance2->LinkParent;
    }

    return instance1 == instance2;
}

INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", INSTANCE_GetFadeValue);
INCLUDE_ASM("asm/nonmatchings/Game/INSTANCE", INSTANCE_DefaultAnimCallback);
