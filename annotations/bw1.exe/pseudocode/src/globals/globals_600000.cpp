#include "nocturne.h"

// =============================================================================
// GLOBAL VARIABLE DEFINITIONS - Range 0x600000
// =============================================================================

// CCharacter_full_vtable
CCharacter_full_vtable g_CHiramVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_hiram_cpp_CHiram_setup_FUN_004ed290,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_hiram_cpp_CHiram_process_FUN_004ed2b0,
        .renderOpaque = (CDemonActor_renderOpaque *)core_npc_cpp_CNPC_renderOpaque_FUN_00531b10,
        .renderTransparent = (CDemonActor_renderTransparent *)core_npc_cpp_CNPC_renderTransparent_FUN_00531ba0,
        .renderBackground = (CDemonActor_renderBackground *)core_npc_cpp_CNPC_renderBackground_FUN_00531ae0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_charactr_cpp_CCharacter_getCollisionType_FUN_004310b0,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_charactr_cpp_CCharacter_isInMotion_FUN_00433cd0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_npc_cpp_CNPC_getPathMap_FUN_00531ea0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_hiram_cpp_CHiram_getActorType_FUN_004ed180,
        .dtor = (CDemonActor_dtor *)core_hiram_cpp_CHiram_dtor_FUN_004ed1f0,
        .archive = (CDemonActor_archive *)core_hiram_cpp_CHiram_archive_FUN_004ed3f0
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_charactr_cpp_CCharacter_kill_FUN_0042d5f0,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_npc_cpp_CNPC_isInvulnerable_FUN_00531e80,
        .isGrabbable = (CCharacter_isGrabbable *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getGrabbed = (CCharacter_getGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_charactr_cpp_CCharacter_releaseFromGrab_FUN_00431440,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_charactr_cpp_CCharacter_doNothing_FUN_00431470,
        .onVictimLost = (CCharacter_onVictimLost *)core_charactr_cpp_CCharacter_doNothing_FUN_00431470,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_npc_cpp_CNPC_processDamage_FUN_00531da0,
        .getDeathState = (CCharacter_getDeathState *)core_charactr_cpp_CCharacter_getDeathState_FUN_00431c30,
        .attractActorToward = (CCharacter_attractActorToward *)core_charactr_cpp_CCharacter_attractActorToward_FUN_004314f0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_charactr_cpp_CCharacter_getCarryObjToBodyXForm_FUN_00432be0,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    }
};
CCharacter_full_vtable g_CHostageVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_hostage_cpp_CHostage_setup_FUN_004ed630,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_hostage_cpp_CHostage_process_FUN_004ed890,
        .renderOpaque = (CDemonActor_renderOpaque *)core_hostage_cpp_CHostage_renderOpaque_FUN_004ed800,
        .renderTransparent = (CDemonActor_renderTransparent *)core_npc_cpp_CNPC_renderTransparent_FUN_00531ba0,
        .renderBackground = (CDemonActor_renderBackground *)core_hostage_cpp_CHostage_renderBackground_FUN_004eefd0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_charactr_cpp_CCharacter_getCollisionType_FUN_004310b0,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_charactr_cpp_CCharacter_isInMotion_FUN_00433cd0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_npc_cpp_CNPC_getPathMap_FUN_00531ea0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_hostage_cpp_CHostage_getActorType_FUN_004ed4f0,
        .dtor = (CDemonActor_dtor *)core_hostage_cpp_CHostage_dtor_FUN_004ef910,
        .archive = (CDemonActor_archive *)core_hostage_cpp_CHostage_archive_FUN_004ef020
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_charactr_cpp_CCharacter_kill_FUN_0042d5f0,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_npc_cpp_CNPC_isInvulnerable_FUN_00531e80,
        .isGrabbable = (CCharacter_isGrabbable *)core_hostage_cpp_CHostage_isGrabbable_FUN_004ef240,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_hostage_cpp_CHostage_canBeGrabbed_FUN_004ef280,
        .getGrabbed = (CCharacter_getGrabbed *)core_hostage_cpp_CHostage_getGrabbed_FUN_004ef290,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_charactr_cpp_CCharacter_releaseFromGrab_FUN_00431440,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_charactr_cpp_CCharacter_doNothing_FUN_00431470,
        .onVictimLost = (CCharacter_onVictimLost *)core_charactr_cpp_CCharacter_doNothing_FUN_00431470,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_hostage_cpp_CHostage_processDamage_FUN_004ef300,
        .getDeathState = (CCharacter_getDeathState *)core_charactr_cpp_CCharacter_getDeathState_FUN_00431c30,
        .attractActorToward = (CCharacter_attractActorToward *)core_charactr_cpp_CCharacter_attractActorToward_FUN_004314f0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_hostage_cpp_CHostage_getCarryObjToBodyXForm_FUN_004ef400,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    }
};
CCharacter_full_vtable g_CHighPriestOfGardathVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_npc_cpp_CNPC_setup_FUN_00531720,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_hpriest_cpp_CHighPriestOfGardath_process_FUN_004f0a20,
        .renderOpaque = (CDemonActor_renderOpaque *)core_npc_cpp_CNPC_renderOpaque_FUN_00531b10,
        .renderTransparent = (CDemonActor_renderTransparent *)core_npc_cpp_CNPC_renderTransparent_FUN_00531ba0,
        .renderBackground = (CDemonActor_renderBackground *)core_npc_cpp_CNPC_renderBackground_FUN_00531ae0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_charactr_cpp_CCharacter_getCollisionType_FUN_004310b0,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_charactr_cpp_CCharacter_isInMotion_FUN_00433cd0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_npc_cpp_CNPC_getPathMap_FUN_00531ea0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_hpriest_cpp_CHighPriestOfGardath_getActorType_FUN_004f0980,
        .dtor = (CDemonActor_dtor *)core_hpriest_cpp_CHighPriestOfGardath_dtor_FUN_004f0a90,
        .archive = (CDemonActor_archive *)core_hpriest_cpp_CHighPriestOfGardath_archive_FUN_004f09f0
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_charactr_cpp_CCharacter_kill_FUN_0042d5f0,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_npc_cpp_CNPC_isInvulnerable_FUN_00531e80,
        .isGrabbable = (CCharacter_isGrabbable *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getGrabbed = (CCharacter_getGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_charactr_cpp_CCharacter_releaseFromGrab_FUN_00431440,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_charactr_cpp_CCharacter_doNothing_FUN_00431470,
        .onVictimLost = (CCharacter_onVictimLost *)core_charactr_cpp_CCharacter_doNothing_FUN_00431470,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_hpriest_cpp_CHighPriestOfGardath_processDamage_FUN_004f0a70,
        .getDeathState = (CCharacter_getDeathState *)core_charactr_cpp_CCharacter_getDeathState_FUN_00431c30,
        .attractActorToward = (CCharacter_attractActorToward *)core_charactr_cpp_CCharacter_attractActorToward_FUN_004314f0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_charactr_cpp_CCharacter_getCarryObjToBodyXForm_FUN_00432be0,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    }
};
CCharacter_full_vtable g_CMooCowVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_moocow_cpp_CMooCow_setup_FUN_00521370,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_moocow_cpp_CMooCow_process_FUN_00521480,
        .renderOpaque = (CDemonActor_renderOpaque *)core_charactr_cpp_CCharacter_renderOpaque_FUN_0042f240,
        .renderTransparent = (CDemonActor_renderTransparent *)core_charactr_cpp_CCharacter_renderTransparent_FUN_004301e0,
        .renderBackground = (CDemonActor_renderBackground *)core_charactr_cpp_CCharacter_renderBackground_FUN_0042f320,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_charactr_cpp_CCharacter_getCollisionType_FUN_004310b0,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_moocow_cpp_CMooCow_getTargetPoints_FUN_00521a60,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_charactr_cpp_CCharacter_isInMotion_FUN_00433cd0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_moocow_cpp_CMooCow_getActorType_FUN_005212f0,
        .dtor = (CDemonActor_dtor *)core_moocow_cpp_CMooCow_dtor_FUN_00521ad0,
        .archive = (CDemonActor_archive *)core_moocow_cpp_CMooCow_archive_FUN_005217d0
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_charactr_cpp_CCharacter_kill_FUN_0042d5f0,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_charactr_cpp_CCharacter_isInvulnerable_FUN_00432230,
        .isGrabbable = (CCharacter_isGrabbable *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getGrabbed = (CCharacter_getGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_charactr_cpp_CCharacter_releaseFromGrab_FUN_00431440,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_charactr_cpp_CCharacter_doNothing_FUN_00431470,
        .onVictimLost = (CCharacter_onVictimLost *)core_charactr_cpp_CCharacter_doNothing_FUN_00431470,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_moocow_cpp_CMooCow_processDamage_FUN_00521990,
        .getDeathState = (CCharacter_getDeathState *)core_charactr_cpp_CCharacter_getDeathState_FUN_00431c30,
        .attractActorToward = (CCharacter_attractActorToward *)core_charactr_cpp_CCharacter_attractActorToward_FUN_004314f0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_charactr_cpp_CCharacter_getCarryObjToBodyXForm_FUN_00432be0,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    }
};
CCharacter_full_vtable g_CNPCVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_npc_cpp_CNPC_setup_FUN_00531720,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_npc_cpp_CNPC_process_FUN_005317c0,
        .renderOpaque = (CDemonActor_renderOpaque *)core_npc_cpp_CNPC_renderOpaque_FUN_00531b10,
        .renderTransparent = (CDemonActor_renderTransparent *)core_npc_cpp_CNPC_renderTransparent_FUN_00531ba0,
        .renderBackground = (CDemonActor_renderBackground *)core_npc_cpp_CNPC_renderBackground_FUN_00531ae0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_charactr_cpp_CCharacter_getCollisionType_FUN_004310b0,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_charactr_cpp_CCharacter_isInMotion_FUN_00433cd0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_npc_cpp_CNPC_getPathMap_FUN_00531ea0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_npc_cpp_CNPC_getActorType_FUN_00531660,
        .dtor = (CDemonActor_dtor *)core_hiram_cpp_CNPC_dtor_FUN_004ed400,
        .archive = (CDemonActor_archive *)core_npc_cpp_CNPC_archive_FUN_00531bf0
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_charactr_cpp_CCharacter_kill_FUN_0042d5f0,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_npc_cpp_CNPC_isInvulnerable_FUN_00531e80,
        .isGrabbable = (CCharacter_isGrabbable *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getGrabbed = (CCharacter_getGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_charactr_cpp_CCharacter_releaseFromGrab_FUN_00431440,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_charactr_cpp_CCharacter_doNothing_FUN_00431470,
        .onVictimLost = (CCharacter_onVictimLost *)core_charactr_cpp_CCharacter_doNothing_FUN_00431470,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_npc_cpp_CNPC_processDamage_FUN_00531da0,
        .getDeathState = (CCharacter_getDeathState *)core_charactr_cpp_CCharacter_getDeathState_FUN_00431c30,
        .attractActorToward = (CCharacter_attractActorToward *)core_charactr_cpp_CCharacter_attractActorToward_FUN_004314f0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_charactr_cpp_CCharacter_getCarryObjToBodyXForm_FUN_00432be0,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    }
};
CCharacter_full_vtable g_CPassengerVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_passngr_cpp_CPassenger_setup_FUN_00532930,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_passngr_cpp_CPassenger_process_FUN_00532af0,
        .renderOpaque = (CDemonActor_renderOpaque *)core_passngr_cpp_CPassenger_renderOpaque_FUN_00532cd0,
        .renderTransparent = (CDemonActor_renderTransparent *)core_npc_cpp_CNPC_renderTransparent_FUN_00531ba0,
        .renderBackground = (CDemonActor_renderBackground *)core_npc_cpp_CNPC_renderBackground_FUN_00531ae0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_charactr_cpp_CCharacter_getCollisionType_FUN_004310b0,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_charactr_cpp_CCharacter_isInMotion_FUN_00433cd0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_npc_cpp_CNPC_getPathMap_FUN_00531ea0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_passngr_cpp_CPassenger_getActorType_FUN_00532760,
        .dtor = (CDemonActor_dtor *)core_passngr_cpp_CPassenger_dtor_FUN_00532850,
        .archive = (CDemonActor_archive *)core_passngr_cpp_CPassenger_archive_FUN_00532dc0
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_charactr_cpp_CCharacter_kill_FUN_0042d5f0,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_npc_cpp_CNPC_isInvulnerable_FUN_00531e80,
        .isGrabbable = (CCharacter_isGrabbable *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getGrabbed = (CCharacter_getGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_charactr_cpp_CCharacter_releaseFromGrab_FUN_00431440,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_charactr_cpp_CCharacter_doNothing_FUN_00431470,
        .onVictimLost = (CCharacter_onVictimLost *)core_charactr_cpp_CCharacter_doNothing_FUN_00431470,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_npc_cpp_CNPC_processDamage_FUN_00531da0,
        .getDeathState = (CCharacter_getDeathState *)core_charactr_cpp_CCharacter_getDeathState_FUN_00431c30,
        .attractActorToward = (CCharacter_attractActorToward *)core_charactr_cpp_CCharacter_attractActorToward_FUN_004314f0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_charactr_cpp_CCharacter_getCarryObjToBodyXForm_FUN_00432be0,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    }
};
CCharacter_full_vtable g_CBassPlayerVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_tbplayer_cpp_CBassPlayer_setup_FUN_005947b0,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_npc_cpp_CNPC_process_FUN_005317c0,
        .renderOpaque = (CDemonActor_renderOpaque *)core_npc_cpp_CNPC_renderOpaque_FUN_00531b10,
        .renderTransparent = (CDemonActor_renderTransparent *)core_npc_cpp_CNPC_renderTransparent_FUN_00531ba0,
        .renderBackground = (CDemonActor_renderBackground *)core_npc_cpp_CNPC_renderBackground_FUN_00531ae0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_charactr_cpp_CCharacter_getCollisionType_FUN_004310b0,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_charactr_cpp_CCharacter_isInMotion_FUN_00433cd0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_npc_cpp_CNPC_getPathMap_FUN_00531ea0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_tbplayer_cpp_CBassPlayer_getActorType_FUN_00594770,
        .dtor = (CDemonActor_dtor *)core_tbplayer_cpp_CBassPlayer_dtor_FUN_00594d50,
        .archive = (CDemonActor_archive *)core_npc_cpp_CNPC_archive_FUN_00531bf0
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_charactr_cpp_CCharacter_kill_FUN_0042d5f0,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_npc_cpp_CNPC_isInvulnerable_FUN_00531e80,
        .isGrabbable = (CCharacter_isGrabbable *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getGrabbed = (CCharacter_getGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_charactr_cpp_CCharacter_releaseFromGrab_FUN_00431440,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_charactr_cpp_CCharacter_doNothing_FUN_00431470,
        .onVictimLost = (CCharacter_onVictimLost *)core_charactr_cpp_CCharacter_doNothing_FUN_00431470,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_tbplayer_cpp_CBassPlayer_processDamage_FUN_00594980,
        .getDeathState = (CCharacter_getDeathState *)core_charactr_cpp_CCharacter_getDeathState_FUN_00431c30,
        .attractActorToward = (CCharacter_attractActorToward *)core_charactr_cpp_CCharacter_attractActorToward_FUN_004314f0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_tbplayer_cpp_CBassPlayer_getCarryObjToBodyXForm_FUN_00594850,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    }
};
CCharacter_full_vtable g_CDrummerVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_tbplayer_cpp_CDrummer_setup_FUN_00594a30,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_npc_cpp_CNPC_process_FUN_005317c0,
        .renderOpaque = (CDemonActor_renderOpaque *)core_npc_cpp_CNPC_renderOpaque_FUN_00531b10,
        .renderTransparent = (CDemonActor_renderTransparent *)core_npc_cpp_CNPC_renderTransparent_FUN_00531ba0,
        .renderBackground = (CDemonActor_renderBackground *)core_npc_cpp_CNPC_renderBackground_FUN_00531ae0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_charactr_cpp_CCharacter_getCollisionType_FUN_004310b0,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_charactr_cpp_CCharacter_isInMotion_FUN_00433cd0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_npc_cpp_CNPC_getPathMap_FUN_00531ea0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_tbplayer_cpp_CDrummer_getActorType_FUN_005949f0,
        .dtor = (CDemonActor_dtor *)core_tbplayer_cpp_CDrummer_dtor_FUN_00594cb0,
        .archive = (CDemonActor_archive *)core_npc_cpp_CNPC_archive_FUN_00531bf0
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_charactr_cpp_CCharacter_kill_FUN_0042d5f0,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_npc_cpp_CNPC_isInvulnerable_FUN_00531e80,
        .isGrabbable = (CCharacter_isGrabbable *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getGrabbed = (CCharacter_getGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_charactr_cpp_CCharacter_releaseFromGrab_FUN_00431440,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_charactr_cpp_CCharacter_doNothing_FUN_00431470,
        .onVictimLost = (CCharacter_onVictimLost *)core_charactr_cpp_CCharacter_doNothing_FUN_00431470,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_tbplayer_cpp_CDrummer_processDamage_FUN_00594c80,
        .getDeathState = (CCharacter_getDeathState *)core_charactr_cpp_CCharacter_getDeathState_FUN_00431c30,
        .attractActorToward = (CCharacter_attractActorToward *)core_charactr_cpp_CCharacter_attractActorToward_FUN_004314f0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_tbplayer_cpp_CDrummer_getCarryObjToBodyXForm_FUN_00594ab0,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    }
};

// CDemonActor*
CDemonActor* g_ScriptSentinelActor = (CDemonActor*)0xFFFFFFFF;

// CDemonActor_vtable
CDemonActor_vtable g_CFlameVTable = {
    .setup = (CDemonActor_setup *)core_flame_cpp_CFlame_setup_FUN_004b7b20,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_flame_cpp_CFlame_process_FUN_004b7b90,
    .renderOpaque = (CDemonActor_renderOpaque *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
    .renderTransparent = (CDemonActor_renderTransparent *)core_flame_cpp_CFlame_renderTransparent_FUN_004b8100,
    .renderBackground = (CDemonActor_renderBackground *)core_flame_cpp_CFlame_renderBackground_FUN_004b8ac0,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_flame_cpp_CFlame_getBoundingBox_FUN_004b8c90,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_flame_cpp_CFlame_getCollisionType_FUN_004b8e30,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_flame_cpp_CFlame_getActorType_FUN_004b7a20,
    .dtor = (CDemonActor_dtor *)core_armour_cpp_CFlame_dtor_FUN_0040ede0,
    .archive = (CDemonActor_archive *)core_flame_cpp_CFlame_archive_FUN_004b8d10
};
CDemonActor_vtable g_CFlameCanVTable = {
    .setup = (CDemonActor_setup *)core_flamecan_cpp_CFlameCan_setup_FUN_004b9010,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_flamecan_cpp_CFlameCan_process_FUN_004b91d0,
    .renderOpaque = (CDemonActor_renderOpaque *)core_flamecan_cpp_CFlameCan_renderOpaque_FUN_004b92a0,
    .renderTransparent = (CDemonActor_renderTransparent *)core_flamecan_cpp_CFlameCan_renderTransparent_FUN_004b9340,
    .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_flamecan_cpp_CFlameCan_getBoundingBox_FUN_004b94b0,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_flamecan_cpp_CFlameCan_getCollisionType_FUN_004b94a0,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_flamecan_cpp_CFlameCan_getTargetPoints_FUN_004b9370,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_flamecan_cpp_CFlameCan_getActorType_FUN_004b8f60,
    .dtor = (CDemonActor_dtor *)core_flamecan_cpp_CFlameCan_dtor_FUN_004b94f0,
    .archive = (CDemonActor_archive *)core_flamecan_cpp_CFlameCan_archive_FUN_004b9440
};
CDemonActor_vtable g_CFliesVTable = {
    .setup = (CDemonActor_setup *)core_flies_cpp_CFlies_setup_FUN_004bfb20,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_flies_cpp_CFlies_process_FUN_004bfc00,
    .renderOpaque = (CDemonActor_renderOpaque *)core_flies_cpp_CFlies_renderOpaque_FUN_004c0080,
    .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
    .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_flies_cpp_CFlies_getBoundingBox_FUN_004c04b0,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_flies_cpp_CFlies_getCollisionType_FUN_004c0520,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_flies_cpp_CFlies_getActorType_FUN_004bfa50,
    .dtor = (CDemonActor_dtor *)core_flies_cpp_CFlies_dtor_FUN_004c09c0,
    .archive = (CDemonActor_archive *)core_flies_cpp_CFlies_archive_FUN_004bfb60
};
CDemonActor_vtable g_CFrankenstienMachineVTable = {
    .setup = (CDemonActor_setup *)core_frankgen_cpp_CFrankenstienMachine_setup_FUN_004c51e0,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_frankgen_cpp_CFrankenstienMachine_process_FUN_004c5470,
    .renderOpaque = (CDemonActor_renderOpaque *)core_frankgen_cpp_CFrankenstienMachine_renderOpaque_FUN_004c5a40,
    .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
    .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_frankgen_cpp_CFrankenstienMachine_getBoundingBox_FUN_004c5bd0,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_frankgen_cpp_CFrankenstienMachine_getCollisionType_FUN_004c5fd0,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_frankgen_cpp_CFrankenstienMachine_getActorType_FUN_004c5140,
    .dtor = (CDemonActor_dtor *)core_frankgen_cpp_CFrankenstienMachine_dtor_FUN_004c6000,
    .archive = (CDemonActor_archive *)core_frankgen_cpp_CFrankenstienMachine_archive_FUN_004c5410
};
CDemonActor_vtable g_CGasMaskVTable = {
    .setup = (CDemonActor_setup *)core_gasmask_cpp_CGasMask_setup_FUN_004ddb10,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_gasmask_cpp_CGasMask_process_FUN_004ddb50,
    .renderOpaque = (CDemonActor_renderOpaque *)core_gasmask_cpp_CGasMask_renderOpaque_FUN_004ddb60,
    .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
    .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_gasmask_cpp_CGasMask_getBoundingBox_FUN_004ddc40,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_gasmask_cpp_CGasMask_getCollisionType_FUN_004ddc30,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_gasmask_cpp_CGasMask_canPickup_FUN_004ddb30,
    .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_gasmask_cpp_CGasMask_getActorType_FUN_004ddab0,
    .dtor = (CDemonActor_dtor *)core_gasmask_cpp_CGasMask_dtor_FUN_004ddc80,
    .archive = (CDemonActor_archive *)core_gasmask_cpp_CGasMask_archive_FUN_004ddc00
};
CDemonActor_vtable g_CGlassVTable = {
    .setup = (CDemonActor_setup *)core_glass_cpp_CGlass_setup_FUN_004e1150,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_glass_cpp_CGlass_process_FUN_004e19c0,
    .renderOpaque = (CDemonActor_renderOpaque *)core_glass_cpp_CGlass_renderOpaque_FUN_004e1a10,
    .renderTransparent = (CDemonActor_renderTransparent *)core_glass_cpp_CGlass_renderTransparent_FUN_004e1be0,
    .renderBackground = (CDemonActor_renderBackground *)core_glass_cpp_CGlass_renderBackground_FUN_004e1fb0,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_glass_cpp_CGlass_getBoundingBox_FUN_004e2170,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_glass_cpp_CGlass_getCollisionType_FUN_004e22f0,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_glass_cpp_CGlass_getGroundType_FUN_004e3a30,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_glass_cpp_CGlass_onLaserHit_FUN_004e38f0,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_glass_cpp_CGlass_getActorType_FUN_004e1000,
    .dtor = (CDemonActor_dtor *)core_glass_cpp_CGlass_dtor_FUN_004e3a60,
    .archive = (CDemonActor_archive *)core_glass_cpp_CGlass_archive_FUN_004e21f0
};
CDemonActor_vtable g_CGogglesVTable = {
    .setup = (CDemonActor_setup *)core_goggles_cpp_CGoggles_setup_FUN_004e3b80,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_goggles_cpp_CGoggles_process_FUN_004e3bc0,
    .renderOpaque = (CDemonActor_renderOpaque *)core_goggles_cpp_CGoggles_renderOpaque_FUN_004e3bd0,
    .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
    .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_goggles_cpp_CGoggles_getBoundingBox_FUN_004e3cb0,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_goggles_cpp_CGoggles_getCollisionType_FUN_004e3ca0,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_goggles_cpp_CGoggles_canPickup_FUN_004e3ba0,
    .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_goggles_cpp_CGoggles_getActorType_FUN_004e3b20,
    .dtor = (CDemonActor_dtor *)core_goggles_cpp_CGoggles_dtor_FUN_004e3cf0,
    .archive = (CDemonActor_archive *)core_goggles_cpp_CGoggles_archive_FUN_004e3c70
};
CDemonActor_vtable g_CGraveVTable = {
    .setup = (CDemonActor_setup *)core_grave_cpp_CGrave_setup_FUN_004e69c0,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_grave_cpp_CGrave_process_FUN_004e69e0,
    .renderOpaque = (CDemonActor_renderOpaque *)core_grave_cpp_CGrave_renderOpaque_FUN_004e6aa0,
    .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
    .renderBackground = (CDemonActor_renderBackground *)core_grave_cpp_CGrave_renderBackground_FUN_004e6b50,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_grave_cpp_CGrave_getBoundingBox_FUN_004e6d50,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_grave_cpp_CGrave_getCollisionType_FUN_004e6e60,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_grave_cpp_CGrave_getActorType_FUN_004e6920,
    .dtor = (CDemonActor_dtor *)core_grave_cpp_CGrave_dtor_FUN_004e6e70,
    .archive = (CDemonActor_archive *)core_grave_cpp_CGrave_archive_FUN_004e6c50
};
CDemonActor_vtable g_CHealthItemVTable = {
    .setup = (CDemonActor_setup *)core_health_cpp_CHealthItem_setup_FUN_004ea390,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_health_cpp_CHealthItem_process_FUN_004ea3b0,
    .renderOpaque = (CDemonActor_renderOpaque *)core_health_cpp_CHealthItem_renderOpaque_FUN_004ea3c0,
    .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
    .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_health_cpp_CHealthItem_getBoundingBox_FUN_004ea440,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_health_cpp_CHealthItem_getCollisionType_FUN_004ea500,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_health_cpp_CHealthItem_onPickup_FUN_004ea580,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_health_cpp_CHealthItem_canPickup_FUN_004ea510,
    .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_health_cpp_CHealthItem_getActorType_FUN_004ea320,
    .dtor = (CDemonActor_dtor *)core_health_cpp_CHealthItem_dtor_FUN_004ea5a0,
    .archive = (CDemonActor_archive *)core_health_cpp_CHealthItem_archive_FUN_004ea480
};
CDemonActor_vtable g_CHeroPlaceholderVTable = {
    .setup = (CDemonActor_setup *)core_actor_cpp_CDemonActor_setup_FUN_00408850,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_actor_cpp_CDemonActor_process_FUN_00408760,
    .renderOpaque = (CDemonActor_renderOpaque *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
    .renderTransparent = (CDemonActor_renderTransparent *)core_hero_cpp_CHeroPlaceholder_renderTransparent_FUN_004ec9c0,
    .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_hero_cpp_CHeroPlaceholder_getBoundingBox_FUN_004ecc60,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_actor_cpp_CDemonActor_getCollisionType_FUN_00408950,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_hero_cpp_CHeroPlaceholder_getActorType_FUN_004ecb90,
    .dtor = (CDemonActor_dtor *)core_hero_cpp_CHeroPlaceholder_dtor_FUN_004ecc00,
    .archive = (CDemonActor_archive *)core_hero_cpp_CHeroPlaceholder_archive_FUN_004ecd50
};
CDemonActor_vtable g_CKeyActorVTable = {
    .setup = (CDemonActor_setup *)core_keyactor_cpp_CKeyActor_setup_FUN_004fc570,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_keyactor_cpp_CKeyActor_process_FUN_004fc590,
    .renderOpaque = (CDemonActor_renderOpaque *)core_keyactor_cpp_CKeyActor_renderOpaque_FUN_004fc630,
    .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
    .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_keyactor_cpp_CKeyActor_getBoundingBox_FUN_004fc6b0,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_keyactor_cpp_CKeyActor_getCollisionType_FUN_004fc760,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_keyactor_cpp_CKeyActor_onPickup_FUN_004fc790,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_keyactor_cpp_CKeyActor_canPickup_FUN_004fc770,
    .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_keyactor_cpp_CKeyActor_getActorType_FUN_004fc500,
    .dtor = (CDemonActor_dtor *)core_keyactor_cpp_CKeyActor_dtor_FUN_004fc7b0,
    .archive = (CDemonActor_archive *)core_keyactor_cpp_CKeyActor_archive_FUN_004fc6f0
};
CDemonActor_vtable g_CLadderVTable = {
    .setup = (CDemonActor_setup *)core_ladder_cpp_CLadder_setup_FUN_004fd3e0,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_ladder_cpp_CLadder_process_FUN_004fd400,
    .renderOpaque = (CDemonActor_renderOpaque *)core_ladder_cpp_CLadder_renderOpaque_FUN_004fd410,
    .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
    .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_ladder_cpp_CLadder_getBoundingBox_FUN_004fd4a0,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_ladder_cpp_CLadder_getCollisionType_FUN_004fd5e0,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_ladder_cpp_CLadder_getGroundType_FUN_004fd890,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_ladder_cpp_CLadder_getActorType_FUN_004fd320,
    .dtor = (CDemonActor_dtor *)core_ladder_cpp_CLadder_dtor_FUN_004fd8a0,
    .archive = (CDemonActor_archive *)core_ladder_cpp_CLadder_archive_FUN_004fd560
};
CDemonActor_vtable g_CLeverVTable = {
    .setup = (CDemonActor_setup *)core_lever_cpp_CLever_setup_FUN_004ff110,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_lever_cpp_CLever_process_FUN_004ff190,
    .renderOpaque = (CDemonActor_renderOpaque *)core_lever_cpp_CLever_renderOpaque_FUN_004ff5d0,
    .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
    .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_lever_cpp_CLever_getBoundingBox_FUN_004ff670,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_lever_cpp_CLever_getCollisionType_FUN_004ff950,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_lever_cpp_CLever_getActorType_FUN_004ff030,
    .dtor = (CDemonActor_dtor *)core_lever_cpp_CLever_dtor_FUN_004ff9f0,
    .archive = (CDemonActor_archive *)core_lever_cpp_CLever_archive_FUN_004ff770
};
CDemonActor_vtable g_CLightConeVTable = {
    .setup = (CDemonActor_setup *)core_litecone_cpp_CLightCone_setup_FUN_00502e10,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_litecone_cpp_CLightCone_process_FUN_00502e20,
    .renderOpaque = (CDemonActor_renderOpaque *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
    .renderTransparent = (CDemonActor_renderTransparent *)core_litecone_cpp_CLightCone_renderTransparent_FUN_00502e80,
    .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_litecone_cpp_CLightCone_getBoundingBox_FUN_00502f20,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_litecone_cpp_CLightCone_getCollisionType_FUN_00503010,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_litecone_cpp_CLightCone_getActorType_FUN_00502d60,
    .dtor = (CDemonActor_dtor *)core_litecone_cpp_CLightCone_dtor_FUN_00503020,
    .archive = (CDemonActor_archive *)core_litecone_cpp_CLightCone_archive_FUN_00502f80
};
CDemonActor_vtable g_CMansionPuzzleCircleVTable = {
    .setup = (CDemonActor_setup *)core_manpuz_cpp_CMansionPuzzleCircle_setup_FUN_00503c90,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_manpuz_cpp_CMansionPuzzleCircle_process_FUN_00504400,
    .renderOpaque = (CDemonActor_renderOpaque *)core_manpuz_cpp_CMansionPuzzleCircle_renderOpaque_FUN_005042e0,
    .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
    .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_manpuz_cpp_CMansionPuzzleCircle_getBoundingBox_FUN_00504510,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_manpuz_cpp_CMansionPuzzleCircle_getCollisionType_FUN_00504570,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_manpuz_cpp_CMansionPuzzleCircle_onLaserHit_FUN_00504ba0,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_manpuz_cpp_CMansionPuzzleCircle_customRayIntersect_FUN_00504580,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_manpuz_cpp_CMansionPuzzleCircle_customIntersectCylinderXZ_FUN_00504b10,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_manpuz_cpp_CMansionPuzzleCircle_customGetFloorHeight_FUN_00504b90,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_manpuz_cpp_CMansionPuzzleCircle_getActorType_FUN_00503b30,
    .dtor = (CDemonActor_dtor *)core_manpuz_cpp_CMansionPuzzleCircle_dtor_FUN_00506760,
    .archive = (CDemonActor_archive *)core_manpuz_cpp_CMansionPuzzleCircle_archive_FUN_00506110
};
CDemonActor_vtable g_CMirrorHackVTable = {
    .setup = (CDemonActor_setup *)core_manpuz_cpp_CMirrorHack_setup_FUN_005064a0,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_manpuz_cpp_CMirrorHack_process_FUN_00506510,
    .renderOpaque = (CDemonActor_renderOpaque *)core_manpuz_cpp_CMirrorHack_renderOpaque_FUN_005064c0,
    .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
    .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_manpuz_cpp_CMirrorHack_getBoundingBox_FUN_005065a0,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_manpuz_cpp_CMirrorHack_getCollisionType_FUN_005065e0,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_manpuz_cpp_CMirrorHack_getInteractionInfo_FUN_00506620,
    .startInteraction = (CDemonActor_startInteraction *)core_manpuz_cpp_CMirrorHack_startInteraction_FUN_00506670,
    .updateInteraction = (CDemonActor_updateInteraction *)core_manpuz_cpp_CMirrorHack_updateInteraction_FUN_00506690,
    .stopInteraction = (CDemonActor_stopInteraction *)core_manpuz_cpp_CMirrorHack_stopInteraction_FUN_005066f0,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_manpuz_cpp_CMirrorHack_onLaserHit_FUN_005065f0,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_manpuz_cpp_CMirrorHack_getActorType_FUN_00506440,
    .dtor = (CDemonActor_dtor *)core_manpuz_cpp_CMirrorHack_dtor_FUN_00506710,
    .archive = (CDemonActor_archive *)core_actor_cpp_CDemonActor_archive_FUN_0040c040
};
CDemonActor_vtable g_CMarqueeVTable = {
    .setup = (CDemonActor_setup *)core_marquee_cpp_CMarquee_setup_FUN_00506b20,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_marquee_cpp_CMarquee_process_FUN_00506b60,
    .renderOpaque = (CDemonActor_renderOpaque *)core_marquee_cpp_CMarquee_renderOpaque_FUN_00506c10,
    .renderTransparent = (CDemonActor_renderTransparent *)core_marquee_cpp_CMarquee_renderTransparent_FUN_00506e20,
    .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_marquee_cpp_CMarquee_getBoundingBox_FUN_005071d0,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_marquee_cpp_CMarquee_getCollisionType_FUN_005071c0,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_marquee_cpp_CMarquee_getActorType_FUN_00506910,
    .dtor = (CDemonActor_dtor *)core_marquee_cpp_CMarquee_dtor_FUN_00507250,
    .archive = (CDemonActor_archive *)core_marquee_cpp_CMarquee_archive_FUN_00507140
};
CDemonActor_vtable g_CMineCarVTable = {
    .setup = (CDemonActor_setup *)core_minecar_cpp_CMineCar_setup_FUN_00510e00,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_minecar_cpp_CMineCar_process_FUN_00510e20,
    .renderOpaque = (CDemonActor_renderOpaque *)core_platfrm_cpp_CPlatform_renderOpaque_FUN_0053a3d0,
    .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
    .renderBackground = (CDemonActor_renderBackground *)core_platfrm_cpp_CPlatform_renderBackground_FUN_0053a520,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_platfrm_cpp_CPlatform_getBoundingBox_FUN_0053a700,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_platfrm_cpp_CPlatform_getCollisionType_FUN_0053ad50,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_platfrm_cpp_CPlatform_getGroundType_FUN_0053ad90,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_platfrm_cpp_CPlatform_getBlockVirtualDirectorFlag_FUN_0053ada0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_platfrm_cpp_CPlatform_allowBulletHoles_FUN_0053ad70,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_minecar_cpp_CMineCar_getActorType_FUN_00510df0,
    .dtor = (CDemonActor_dtor *)core_minecar_cpp_CMineCar_dtor_FUN_00510eb0,
    .archive = (CDemonActor_archive *)core_platfrm_cpp_CPlatform_archive_FUN_0053a740
};
CDemonActor_vtable g_CPendulumVTable = {
    .setup = (CDemonActor_setup *)core_pendulum_cpp_CPendulum_setup_FUN_00536130,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_pendulum_cpp_CPendulum_process_FUN_00537020,
    .renderOpaque = (CDemonActor_renderOpaque *)core_pendulum_cpp_CPendulum_renderOpaque_FUN_00537190,
    .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
    .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_pendulum_cpp_CPendulum_getBoundingBox_FUN_00537210,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_pendulum_cpp_CPendulum_getCollisionType_FUN_005373f0,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_pendulum_cpp_CPendulum_getGroundType_FUN_00537430,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_pendulum_cpp_CPendulum_getActorType_FUN_00536010,
    .dtor = (CDemonActor_dtor *)core_pendulum_cpp_CPendulum_dtor_FUN_00537440,
    .archive = (CDemonActor_archive *)core_pendulum_cpp_CPendulum_archive_FUN_00537250
};
CDemonActor_vtable g_CPlatformVTable = {
    .setup = (CDemonActor_setup *)core_platfrm_cpp_CPlatform_setup_FUN_005395d0,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_platfrm_cpp_CPlatform_process_FUN_00539810,
    .renderOpaque = (CDemonActor_renderOpaque *)core_platfrm_cpp_CPlatform_renderOpaque_FUN_0053a3d0,
    .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
    .renderBackground = (CDemonActor_renderBackground *)core_platfrm_cpp_CPlatform_renderBackground_FUN_0053a520,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_platfrm_cpp_CPlatform_getBoundingBox_FUN_0053a700,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_platfrm_cpp_CPlatform_getCollisionType_FUN_0053ad50,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_platfrm_cpp_CPlatform_getGroundType_FUN_0053ad90,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_platfrm_cpp_CPlatform_getBlockVirtualDirectorFlag_FUN_0053ada0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_platfrm_cpp_CPlatform_allowBulletHoles_FUN_0053ad70,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_platfrm_cpp_CPlatform_getActorType_FUN_005393f0,
    .dtor = (CDemonActor_dtor *)core_conveyor_cpp_CPlatform_dtor_FUN_00447be0,
    .archive = (CDemonActor_archive *)core_platfrm_cpp_CPlatform_archive_FUN_0053a740
};
CDemonActor_vtable g_CSimBoxVTable = {
    .setup = (CDemonActor_setup *)core_simbox_cpp_CSimBox_setup_FUN_00562660,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_simbox_cpp_CSimBox_process_FUN_005627a0,
    .renderOpaque = (CDemonActor_renderOpaque *)core_simbox_cpp_CSimBox_renderOpaque_FUN_00562980,
    .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
    .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_simbox_cpp_CSimBox_getBoundingBox_FUN_00562a00,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_simbox_cpp_CSimBox_getCollisionType_FUN_00562af0,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_simbox_cpp_CSimBox_getActorType_FUN_00562590,
    .dtor = (CDemonActor_dtor *)core_simbox_cpp_CSimBox_dtor_FUN_00562b00,
    .archive = (CDemonActor_archive *)core_simbox_cpp_CSimBox_archive_FUN_00562a40
};
CDemonActor_vtable g_CSpikeVTable = {
    .setup = (CDemonActor_setup *)core_spike_cpp_CSpike_setup_FUN_005830d0,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_spike_cpp_CSpike_process_FUN_005831b0,
    .renderOpaque = (CDemonActor_renderOpaque *)core_spike_cpp_CSpike_renderOpaque_FUN_005834e0,
    .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
    .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_spike_cpp_CSpike_getBoundingBox_FUN_00583560,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_spike_cpp_CSpike_getCollisionType_FUN_005836f0,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_spike_cpp_CSpike_getActorType_FUN_00582f80,
    .dtor = (CDemonActor_dtor *)core_spike_cpp_CSpike_dtor_FUN_00583d10,
    .archive = (CDemonActor_archive *)core_spike_cpp_CSpike_archive_FUN_005835a0
};
CDemonActor_vtable g_CStairsVTable = {
    .setup = (CDemonActor_setup *)core_stairs_cpp_CStairs_setup_FUN_005849b0,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_stairs_cpp_CStairs_process_FUN_005849d0,
    .renderOpaque = (CDemonActor_renderOpaque *)core_stairs_cpp_CStairs_renderOpaque_FUN_005849e0,
    .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
    .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_stairs_cpp_CStairs_getBoundingBox_FUN_005849f0,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_stairs_cpp_CStairs_getCollisionType_FUN_00584ae0,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_stairs_cpp_CStairs_getGroundType_FUN_00584cb0,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_stairs_cpp_CStairs_customRayIntersect_FUN_00584b00,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_stairs_cpp_CStairs_customIntersectCylinderXZ_FUN_00584c20,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_stairs_cpp_CStairs_customGetFloorHeight_FUN_00584c60,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_stairs_cpp_CStairs_getActorType_FUN_00584930,
    .dtor = (CDemonActor_dtor *)core_stairs_cpp_CStairs_dtor_FUN_00584e00,
    .archive = (CDemonActor_archive *)core_stairs_cpp_CStairs_archive_FUN_00584a60
};
CDemonActor_vtable g_CTempleStoneVTable = {
    .setup = (CDemonActor_setup *)core_boxactor_cpp_CBoxActor_setup_FUN_00421de0,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_boxactor_cpp_CBoxActor_process_FUN_00422000,
    .renderOpaque = (CDemonActor_renderOpaque *)core_boxactor_cpp_CBoxActor_renderOpaque_FUN_004224f0,
    .renderTransparent = (CDemonActor_renderTransparent *)core_boxactor_cpp_CBoxActor_renderTransparent_FUN_00422600,
    .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_boxactor_cpp_CBoxActor_getBoundingBox_FUN_00422700,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_boxactor_cpp_CBoxActor_getCollisionType_FUN_00422a60,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_boxactor_cpp_CBoxActor_getGroundType_FUN_00422ce0,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_boxactor_cpp_CBoxActor_getBlockVirtualDirectorFlag_FUN_00422a50,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_boxactor_cpp_CBoxActor_setPositionAndOrientation_FUN_00422e00,
    .onPickup = (CDemonActor_onPickup *)core_boxactor_cpp_CBoxActor_onPickup_FUN_00422cf0,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_boxactor_cpp_CBoxActor_getAllowedMeleeAttackTypes_FUN_00422e90,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_stone_cpp_CTempleStone_canPickup_FUN_00584f10,
    .pickup = (CDemonActor_pickup *)core_boxactor_cpp_CBoxActor_pickup_FUN_00422c60,
    .onDropped = (CDemonActor_onDropped *)core_boxactor_cpp_CBoxActor_onDropped_FUN_00422c70,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_boxactor_cpp_CBoxActor_getCarrier_FUN_00422cd0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_stone_cpp_CTempleStone_getActorType_FUN_00584ea0,
    .dtor = (CDemonActor_dtor *)core_stone_cpp_CTempleStone_dtor_FUN_00584f70,
    .archive = (CDemonActor_archive *)core_stone_cpp_CTempleStone_archive_FUN_00584ee0
};
CDemonActor_vtable g_CTeleportDestVTable = {
    .setup = (CDemonActor_setup *)core_actor_cpp_CDemonActor_setup_FUN_00408850,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_actor_cpp_CDemonActor_process_FUN_00408760,
    .renderOpaque = (CDemonActor_renderOpaque *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
    .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
    .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_teleport_cpp_CTeleportDest_getBoundingBox_FUN_00594e90,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_teleport_cpp_CTeleportDest_getCollisionType_FUN_00594ee0,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_teleport_cpp_CTeleportDest_getActorType_FUN_00594e60,
    .dtor = (CDemonActor_dtor *)core_teleport_cpp_CTeleportDest_dtor_FUN_00595150,
    .archive = (CDemonActor_archive *)core_actor_cpp_CDemonActor_archive_FUN_0040c040
};
CDemonActor_vtable g_CTeleportVTable = {
    .setup = (CDemonActor_setup *)core_actor_cpp_CDemonActor_setup_FUN_00408850,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_teleport_cpp_CTeleport_process_FUN_00594f60,
    .renderOpaque = (CDemonActor_renderOpaque *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
    .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
    .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_teleport_cpp_CTeleport_getBoundingBox_FUN_00595040,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_teleport_cpp_CTeleportDest_getCollisionType_FUN_00594ee0,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_teleport_cpp_CTeleport_getActorType_FUN_00594f10,
    .dtor = (CDemonActor_dtor *)core_teleport_cpp_CTeleport_dtor_FUN_00595100,
    .archive = (CDemonActor_archive *)core_teleport_cpp_CTeleport_archive_FUN_005950c0
};
CDemonActor_vtable g_CTrapVTable = {
    .setup = (CDemonActor_setup *)core_trap_cpp_CTrap_setup_FUN_00599d60,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_trap_cpp_CTrap_process_FUN_00599df0,
    .renderOpaque = (CDemonActor_renderOpaque *)core_trap_cpp_CTrap_renderOpaque_FUN_0059a010,
    .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
    .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_trap_cpp_CTrap_getBoundingBox_FUN_0059a100,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_trap_cpp_CTrap_getCollisionType_FUN_00599da0,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_trap_cpp_CTrap_canPickup_FUN_00599d90,
    .pickup = (CDemonActor_pickup *)core_trap_cpp_CTrap_pickup_FUN_00599dc0,
    .onDropped = (CDemonActor_onDropped *)core_trap_cpp_CTrap_onDropped_FUN_00599dd0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_trap_cpp_CTrap_getCarrier_FUN_00599de0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_trap_cpp_CTrap_getActorType_FUN_00599d00,
    .dtor = (CDemonActor_dtor *)core_trap_cpp_CTrap_dtor_FUN_0059a140,
    .archive = (CDemonActor_archive *)core_trap_cpp_CTrap_archive_FUN_0059a0c0
};
CDemonActor_vtable g_CTrashVTable = {
    .setup = (CDemonActor_setup *)core_trash_cpp_CTrash_setup_FUN_0059a240,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_trash_cpp_CTrash_process_FUN_0059a370,
    .renderOpaque = (CDemonActor_renderOpaque *)core_trash_cpp_CTrash_renderOpaque_FUN_0059ad40,
    .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
    .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_trash_cpp_CTrash_getBoundingBox_FUN_0059ae20,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_trash_cpp_CTrash_getCollisionType_FUN_0059aef0,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_trash_cpp_CTrash_getActorType_FUN_0059a1e0,
    .dtor = (CDemonActor_dtor *)core_trash_cpp_CTrash_dtor_FUN_0059af00,
    .archive = (CDemonActor_archive *)core_trash_cpp_CTrash_archive_FUN_0059a300
};
CDemonActor_vtable g_CTriggerVTable = {
    .setup = (CDemonActor_setup *)core_trigger_cpp_CTrigger_setup_FUN_0059b100,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_trigger_cpp_CTrigger_process_FUN_0059b240,
    .renderOpaque = (CDemonActor_renderOpaque *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
    .renderTransparent = (CDemonActor_renderTransparent *)core_trigger_cpp_CTrigger_renderTransparent_FUN_0059b8c0,
    .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_trigger_cpp_CTrigger_getBoundingBox_FUN_0059b8d0,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_trigger_cpp_CTrigger_getCollisionType_FUN_0059bc10,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_trigger_cpp_CTrigger_getTargetPoints_FUN_0059bfb0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_trigger_cpp_CTrigger_evaluateTriggerCondition_FUN_0059bc70,
    .processActionButton = (CDemonActor_processActionButton *)core_trigger_cpp_CTrigger_processActionButton_FUN_0059bd50,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_trigger_cpp_CTrigger_onLaserHit_FUN_0059bd80,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_trigger_cpp_CTrigger_getActorType_FUN_0059afa0,
    .dtor = (CDemonActor_dtor *)core_trigger_cpp_CTrigger_dtor_FUN_0059c420,
    .archive = (CDemonActor_archive *)core_trigger_cpp_CTrigger_archive_FUN_0059b950
};
CDemonActor_vtable g_CVehicleVTable = {
    .setup = (CDemonActor_setup *)core_vehicle_cpp_CVehicle_setup_FUN_005a7870,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_vehicle_cpp_CVehicle_process_FUN_005a7b50,
    .renderOpaque = (CDemonActor_renderOpaque *)core_vehicle_cpp_CVehicle_renderOpaque_FUN_005a8670,
    .renderTransparent = (CDemonActor_renderTransparent *)core_vehicle_cpp_CVehicle_renderTransparent_FUN_005a89a0,
    .renderBackground = (CDemonActor_renderBackground *)core_vehicle_cpp_CVehicle_renderBackground_FUN_005a89b0,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_vehicle_cpp_CVehicle_getBoundingBox_FUN_005a8490,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_vehicle_cpp_CVehicle_getCollisionType_FUN_005a8660,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_vehicle_cpp_CVehicle_getActorType_FUN_005a7610,
    .dtor = (CDemonActor_dtor *)core_vehicle_cpp_CVehicle_dtor_FUN_005a8a10,
    .archive = (CDemonActor_archive *)core_vehicle_cpp_CVehicle_archive_FUN_005a84d0
};
CDemonActor_vtable g_CCryptVesselVTable = {
    .setup = (CDemonActor_setup *)core_vessel_cpp_CCryptVessel_setup_FUN_005a8c60,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_vessel_cpp_CCryptVessel_process_FUN_005a8e60,
    .renderOpaque = (CDemonActor_renderOpaque *)core_vessel_cpp_CCryptVessel_renderOpaque_FUN_005a9440,
    .renderTransparent = (CDemonActor_renderTransparent *)core_vessel_cpp_CCryptVessel_renderTransparent_FUN_005a95c0,
    .renderBackground = (CDemonActor_renderBackground *)core_vessel_cpp_CCryptVessel_renderBackground_FUN_005a9710,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_vessel_cpp_CCryptVessel_getBoundingBox_FUN_005a98c0,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_vessel_cpp_CCryptVessel_getCollisionType_FUN_005a98a0,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_vessel_cpp_CCryptVessel_canPickup_FUN_005a8dc0,
    .pickup = (CDemonActor_pickup *)core_vessel_cpp_CCryptVessel_pickup_FUN_005a8e00,
    .onDropped = (CDemonActor_onDropped *)core_vessel_cpp_CCryptVessel_onDropped_FUN_005a8e10,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_vessel_cpp_CCryptVessel_getCarrier_FUN_005a8e30,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_vessel_cpp_CCryptVessel_getActorType_FUN_005a8af0,
    .dtor = (CDemonActor_dtor *)core_vessel_cpp_CCryptVessel_dtor_FUN_005a9900,
    .archive = (CDemonActor_archive *)core_vessel_cpp_CCryptVessel_archive_FUN_005a9790
};
CDemonActor_vtable g_CWaterActorVTable = {
    .setup = (CDemonActor_setup *)core_wateract_cpp_CWaterActor_setup_FUN_005aa720,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_wateract_cpp_CWaterActor_process_FUN_005aaeb0,
    .renderOpaque = (CDemonActor_renderOpaque *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
    .renderTransparent = (CDemonActor_renderTransparent *)core_wateract_cpp_CWaterActor_renderTransparent_FUN_005ab030,
    .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_wateract_cpp_CWaterActor_getBoundingBox_FUN_005ab280,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_wateract_cpp_CWaterActor_getCollisionType_FUN_005ab500,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_wateract_cpp_CWaterActor_getGroundType_FUN_005ab520,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
    .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_wateract_cpp_CWaterActor_onLaserHit_FUN_005ab7c0,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_wateract_cpp_CWaterActor_customRayIntersect_FUN_005ab530,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_wateract_cpp_CWaterActor_getActorType_FUN_005aa5c0,
    .dtor = (CDemonActor_dtor *)core_wateract_cpp_CWaterActor_dtor_FUN_005ab7f0,
    .archive = (CDemonActor_archive *)core_wateract_cpp_CWaterActor_archive_FUN_005ab300
};
CDemonActor_vtable g_CWayPointVTable = {
    .setup = (CDemonActor_setup *)core_waypoint_cpp_CWayPoint_setup_FUN_005aba00,
    .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
    .process = (CDemonActor_process *)core_trigger_cpp_CTrigger_process_FUN_0059b240,
    .renderOpaque = (CDemonActor_renderOpaque *)core_waypoint_cpp_CWayPoint_renderOpaque_FUN_005abad0,
    .renderTransparent = (CDemonActor_renderTransparent *)core_trigger_cpp_CTrigger_renderTransparent_FUN_0059b8c0,
    .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
    .getBoundingBox = (CDemonActor_getBoundingBox *)core_trigger_cpp_CTrigger_getBoundingBox_FUN_0059b8d0,
    .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
    .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
    .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
    .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
    .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
    .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
    .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
    .getCollisionType = (CDemonActor_getCollisionType *)core_trigger_cpp_CTrigger_getCollisionType_FUN_0059bc10,
    .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
    .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
    .getTargetPoints = (CDemonActor_getTargetPoints *)core_trigger_cpp_CTrigger_getTargetPoints_FUN_0059bfb0,
    .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
    .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_trigger_cpp_CTrigger_evaluateTriggerCondition_FUN_0059bc70,
    .processActionButton = (CDemonActor_processActionButton *)core_trigger_cpp_CTrigger_processActionButton_FUN_0059bd50,
    .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
    .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
    .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
    .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
    .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
    .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
    .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
    .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
    .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
    .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
    .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
    .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
    .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
    .onLaserHit = (CDemonActor_onLaserHit *)core_trigger_cpp_CTrigger_onLaserHit_FUN_0059bd80,
    .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
    .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
    .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
    .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
    .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
    .getActorType = (CDemonActor_getActorType *)core_waypoint_cpp_CWayPoint_getActorType_FUN_005ab9b0,
    .dtor = (CDemonActor_dtor *)core_waypoint_cpp_CWayPoint_dtor_FUN_005abd30,
    .archive = (CDemonActor_archive *)core_waypoint_cpp_CWayPoint_archive_FUN_005abae0
};

// CEnemy_full_vtable
CEnemy_full_vtable g_CGargoyleVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_gargoyle_cpp_CGargoyle_setup_FUN_004dc370,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_gargoyle_cpp_CGargoyle_process_FUN_004dc7e0,
        .renderOpaque = (CDemonActor_renderOpaque *)core_gargoyle_cpp_CGargoyle_renderOpaque_FUN_004dd2c0,
        .renderTransparent = (CDemonActor_renderTransparent *)core_charactr_cpp_CCharacter_renderTransparent_FUN_004301e0,
        .renderBackground = (CDemonActor_renderBackground *)core_enemy_cpp_CEnemy_renderBackground_FUN_004a0fb0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_gargoyle_cpp_CGargoyle_getCollisionType_FUN_004dd9b0,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_gargoyle_cpp_CGargoyle_getTargetPoints_FUN_004dd790,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_charactr_cpp_CCharacter_isInMotion_FUN_00433cd0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_gargoyle_cpp_CGargoyle_getActorType_FUN_004dc260,
        .dtor = (CDemonActor_dtor *)core_gargoyle_cpp_CGargoyle_dtor_FUN_004dd9d0,
        .archive = (CDemonActor_archive *)core_gargoyle_cpp_CGargoyle_archive_FUN_004dd2d0
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_charactr_cpp_CCharacter_kill_FUN_0042d5f0,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_charactr_cpp_CCharacter_isInvulnerable_FUN_00432230,
        .isGrabbable = (CCharacter_isGrabbable *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getGrabbed = (CCharacter_getGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_charactr_cpp_CCharacter_releaseFromGrab_FUN_00431440,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_enemy_cpp_CEnemy_releaseVictim_FUN_004a1040,
        .onVictimLost = (CCharacter_onVictimLost *)core_enemy_cpp_CEnemy_onVictimLost_FUN_004a10f0,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_gargoyle_cpp_CGargoyle_processDamage_FUN_004dd630,
        .getDeathState = (CCharacter_getDeathState *)core_charactr_cpp_CCharacter_getDeathState_FUN_00431c30,
        .attractActorToward = (CCharacter_attractActorToward *)core_charactr_cpp_CCharacter_attractActorToward_FUN_004314f0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_charactr_cpp_CCharacter_getCarryObjToBodyXForm_FUN_00432be0,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    },
    ._ue = {.getTargetPoint = (CEnemy_getTargetPoint *)core_enemy_cpp_CEnemy_getTargetPoint_FUN_004a08b0, .updateVictim = (CEnemy_updateVictim *)core_enemy_cpp_CEnemy_updateVictim_FUN_004a0ab0}
};
CEnemy_full_vtable g_CGhoulVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_ghoul_cpp_CGhoul_setup_FUN_004dde90,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_ghoul_cpp_CGhoul_process_FUN_004de330,
        .renderOpaque = (CDemonActor_renderOpaque *)core_charactr_cpp_CCharacter_renderOpaque_FUN_0042f240,
        .renderTransparent = (CDemonActor_renderTransparent *)core_charactr_cpp_CCharacter_renderTransparent_FUN_004301e0,
        .renderBackground = (CDemonActor_renderBackground *)core_ghoul_cpp_CGhoul_renderBackground_FUN_004e0100,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_charactr_cpp_CCharacter_getCollisionType_FUN_004310b0,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_ghoul_cpp_CGhoul_getTargetPoints_FUN_004e0c50,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_charactr_cpp_CCharacter_isInMotion_FUN_00433cd0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_ghoul_cpp_CGhoul_getActorType_FUN_004ddd50,
        .dtor = (CDemonActor_dtor *)core_ghoul_cpp_CGhoul_dtor_FUN_004e0f20,
        .archive = (CDemonActor_archive *)core_ghoul_cpp_CGhoul_archive_FUN_004e0130
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_charactr_cpp_CCharacter_kill_FUN_0042d5f0,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_charactr_cpp_CCharacter_isInvulnerable_FUN_00432230,
        .isGrabbable = (CCharacter_isGrabbable *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getGrabbed = (CCharacter_getGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_charactr_cpp_CCharacter_releaseFromGrab_FUN_00431440,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_enemy_cpp_CEnemy_releaseVictim_FUN_004a1040,
        .onVictimLost = (CCharacter_onVictimLost *)core_enemy_cpp_CEnemy_onVictimLost_FUN_004a10f0,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_ghoul_cpp_CGhoul_processDamage_FUN_004e0870,
        .getDeathState = (CCharacter_getDeathState *)core_charactr_cpp_CCharacter_getDeathState_FUN_00431c30,
        .attractActorToward = (CCharacter_attractActorToward *)core_charactr_cpp_CCharacter_attractActorToward_FUN_004314f0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_ghoul_cpp_CGhoul_canBeAttracted_FUN_004e0240,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_charactr_cpp_CCharacter_getCarryObjToBodyXForm_FUN_00432be0,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    },
    ._ue = {.getTargetPoint = (CEnemy_getTargetPoint *)core_ghoul_cpp_CGhoul_getTargetPoint_FUN_004e0520, .updateVictim = (CEnemy_updateVictim *)core_enemy_cpp_CEnemy_updateVictim_FUN_004a0ab0}
};
CEnemy_full_vtable g_CHotDemonVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_hotdemon_cpp_CHotDemon_setup_FUN_004efa70,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_hotdemon_cpp_CHotDemon_process_FUN_004efc90,
        .renderOpaque = (CDemonActor_renderOpaque *)core_charactr_cpp_CCharacter_renderOpaque_FUN_0042f240,
        .renderTransparent = (CDemonActor_renderTransparent *)core_charactr_cpp_CCharacter_renderTransparent_FUN_004301e0,
        .renderBackground = (CDemonActor_renderBackground *)core_enemy_cpp_CEnemy_renderBackground_FUN_004a0fb0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_hotdemon_cpp_CHotDemon_getCollisionType_FUN_004f0880,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_hotdemon_cpp_CHotDemon_getTargetPoints_FUN_004f0780,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_charactr_cpp_CCharacter_isInMotion_FUN_00433cd0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_hotdemon_cpp_CHotDemon_getActorType_FUN_004efa00,
        .dtor = (CDemonActor_dtor *)core_hotdemon_cpp_CHotDemon_dtor_FUN_004f08a0,
        .archive = (CDemonActor_archive *)core_hotdemon_cpp_CHotDemon_archive_FUN_004f0550
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_charactr_cpp_CCharacter_kill_FUN_0042d5f0,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_charactr_cpp_CCharacter_isInvulnerable_FUN_00432230,
        .isGrabbable = (CCharacter_isGrabbable *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getGrabbed = (CCharacter_getGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_charactr_cpp_CCharacter_releaseFromGrab_FUN_00431440,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_enemy_cpp_CEnemy_releaseVictim_FUN_004a1040,
        .onVictimLost = (CCharacter_onVictimLost *)core_enemy_cpp_CEnemy_onVictimLost_FUN_004a10f0,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_hotdemon_cpp_CHotDemon_processDamage_FUN_004f05b0,
        .getDeathState = (CCharacter_getDeathState *)core_hotdemon_cpp_CHotDemon_getDeathState_FUN_004f0510,
        .attractActorToward = (CCharacter_attractActorToward *)core_charactr_cpp_CCharacter_attractActorToward_FUN_004314f0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_charactr_cpp_CCharacter_getCarryObjToBodyXForm_FUN_00432be0,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    },
    ._ue = {.getTargetPoint = (CEnemy_getTargetPoint *)core_enemy_cpp_CEnemy_getTargetPoint_FUN_004a08b0, .updateVictim = (CEnemy_updateVictim *)core_enemy_cpp_CEnemy_updateVictim_FUN_004a0ab0}
};
CEnemy_full_vtable g_CImpVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_imp_cpp_CImp_setup_FUN_004f2860,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_imp_cpp_CImp_process_FUN_004f2b80,
        .renderOpaque = (CDemonActor_renderOpaque *)core_charactr_cpp_CCharacter_renderOpaque_FUN_0042f240,
        .renderTransparent = (CDemonActor_renderTransparent *)core_charactr_cpp_CCharacter_renderTransparent_FUN_004301e0,
        .renderBackground = (CDemonActor_renderBackground *)core_enemy_cpp_CEnemy_renderBackground_FUN_004a0fb0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_imp_cpp_CImp_getCollisionType_FUN_004f42b0,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_imp_cpp_CImp_getTargetPoints_FUN_004f4090,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_charactr_cpp_CCharacter_isInMotion_FUN_00433cd0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_imp_cpp_CImp_getActorType_FUN_004f27e0,
        .dtor = (CDemonActor_dtor *)core_imp_cpp_CImp_dtor_FUN_004f42d0,
        .archive = (CDemonActor_archive *)core_imp_cpp_CImp_archive_FUN_004f3c50
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_charactr_cpp_CCharacter_kill_FUN_0042d5f0,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_charactr_cpp_CCharacter_isInvulnerable_FUN_00432230,
        .isGrabbable = (CCharacter_isGrabbable *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getGrabbed = (CCharacter_getGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_charactr_cpp_CCharacter_releaseFromGrab_FUN_00431440,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_enemy_cpp_CEnemy_releaseVictim_FUN_004a1040,
        .onVictimLost = (CCharacter_onVictimLost *)core_enemy_cpp_CEnemy_onVictimLost_FUN_004a10f0,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_imp_cpp_CImp_processDamage_FUN_004f3f50,
        .getDeathState = (CCharacter_getDeathState *)core_charactr_cpp_CCharacter_getDeathState_FUN_00431c30,
        .attractActorToward = (CCharacter_attractActorToward *)core_imp_cpp_CImp_attractActorToward_FUN_004f3c40,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_imp_cpp_CImp_getCarryObjToBodyXForm_FUN_004f3a50,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    },
    ._ue = {.getTargetPoint = (CEnemy_getTargetPoint *)core_enemy_cpp_CEnemy_getTargetPoint_FUN_004a08b0, .updateVictim = (CEnemy_updateVictim *)core_enemy_cpp_CEnemy_updateVictim_FUN_004a0ab0}
};
CEnemy_full_vtable g_CLarvaVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_larva_cpp_CLarva_setup_FUN_004fd9e0,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_larva_cpp_CLarva_process_FUN_004fda40,
        .renderOpaque = (CDemonActor_renderOpaque *)core_charactr_cpp_CCharacter_renderOpaque_FUN_0042f240,
        .renderTransparent = (CDemonActor_renderTransparent *)core_charactr_cpp_CCharacter_renderTransparent_FUN_004301e0,
        .renderBackground = (CDemonActor_renderBackground *)core_enemy_cpp_CEnemy_renderBackground_FUN_004a0fb0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_charactr_cpp_CCharacter_getCollisionType_FUN_004310b0,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_larva_cpp_CLarva_getTargetPoints_FUN_004fe710,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_charactr_cpp_CCharacter_isInMotion_FUN_00433cd0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_larva_cpp_CLarva_getActorType_FUN_004fd940,
        .dtor = (CDemonActor_dtor *)core_larva_cpp_CLarva_dtor_FUN_004fe770,
        .archive = (CDemonActor_archive *)core_larva_cpp_CLarva_archive_FUN_004fe450
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_charactr_cpp_CCharacter_kill_FUN_0042d5f0,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_charactr_cpp_CCharacter_isInvulnerable_FUN_00432230,
        .isGrabbable = (CCharacter_isGrabbable *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getGrabbed = (CCharacter_getGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_charactr_cpp_CCharacter_releaseFromGrab_FUN_00431440,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_enemy_cpp_CEnemy_releaseVictim_FUN_004a1040,
        .onVictimLost = (CCharacter_onVictimLost *)core_enemy_cpp_CEnemy_onVictimLost_FUN_004a10f0,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_larva_cpp_CLarva_processDamage_FUN_004fe510,
        .getDeathState = (CCharacter_getDeathState *)core_charactr_cpp_CCharacter_getDeathState_FUN_00431c30,
        .attractActorToward = (CCharacter_attractActorToward *)core_charactr_cpp_CCharacter_attractActorToward_FUN_004314f0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_charactr_cpp_CCharacter_getCarryObjToBodyXForm_FUN_00432be0,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    },
    ._ue = {.getTargetPoint = (CEnemy_getTargetPoint *)core_enemy_cpp_CEnemy_getTargetPoint_FUN_004a08b0, .updateVictim = (CEnemy_updateVictim *)core_enemy_cpp_CEnemy_updateVictim_FUN_004a0ab0}
};
CEnemy_full_vtable g_CMimicVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_mimic_cpp_CMimic_setup_FUN_0050f290,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_mimic_cpp_CMimic_process_FUN_0050f630,
        .renderOpaque = (CDemonActor_renderOpaque *)core_mimic_cpp_CMimic_renderOpaque_FUN_005108d0,
        .renderTransparent = (CDemonActor_renderTransparent *)core_mimic_cpp_CMimic_renderTransparent_FUN_005108f0,
        .renderBackground = (CDemonActor_renderBackground *)core_mimic_cpp_CMimic_renderBackground_FUN_00510910,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_mimic_cpp_CMimic_getCollisionType_FUN_00510a80,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_enemy_cpp_CEnemy_getTargetPoints_FUN_004a0680,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_charactr_cpp_CCharacter_isInMotion_FUN_00433cd0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_mimic_cpp_CMimic_getActorType_FUN_0050f0b0,
        .dtor = (CDemonActor_dtor *)core_mimic_cpp_CMimic_dtor_FUN_0050f1b0,
        .archive = (CDemonActor_archive *)core_mimic_cpp_CMimic_archive_FUN_005109b0
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_charactr_cpp_CCharacter_kill_FUN_0042d5f0,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_charactr_cpp_CCharacter_isInvulnerable_FUN_00432230,
        .isGrabbable = (CCharacter_isGrabbable *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getGrabbed = (CCharacter_getGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_charactr_cpp_CCharacter_releaseFromGrab_FUN_00431440,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_enemy_cpp_CEnemy_releaseVictim_FUN_004a1040,
        .onVictimLost = (CCharacter_onVictimLost *)core_enemy_cpp_CEnemy_onVictimLost_FUN_004a10f0,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_enemy_cpp_CEnemy_processDamage_FUN_004a0f00,
        .getDeathState = (CCharacter_getDeathState *)core_mimic_cpp_CMimic_getDeathState_FUN_00510900,
        .attractActorToward = (CCharacter_attractActorToward *)core_charactr_cpp_CCharacter_attractActorToward_FUN_004314f0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_charactr_cpp_CCharacter_getCarryObjToBodyXForm_FUN_00432be0,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    },
    ._ue = {.getTargetPoint = (CEnemy_getTargetPoint *)core_enemy_cpp_CEnemy_getTargetPoint_FUN_004a08b0, .updateVictim = (CEnemy_updateVictim *)core_enemy_cpp_CEnemy_updateVictim_FUN_004a0ab0}
};
CEnemy_full_vtable g_CSentinelVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_sentinel_cpp_CSentinel_setup_FUN_0054ba80,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_sentinel_cpp_CSentinel_process_FUN_0054bc90,
        .renderOpaque = (CDemonActor_renderOpaque *)core_charactr_cpp_CCharacter_renderOpaque_FUN_0042f240,
        .renderTransparent = (CDemonActor_renderTransparent *)core_charactr_cpp_CCharacter_renderTransparent_FUN_004301e0,
        .renderBackground = (CDemonActor_renderBackground *)core_enemy_cpp_CEnemy_renderBackground_FUN_004a0fb0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_sentinel_cpp_CSentinel_getCollisionType_FUN_0054ce10,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_sentinel_cpp_CSentinel_getTargetPoints_FUN_0054cc80,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_charactr_cpp_CCharacter_isInMotion_FUN_00433cd0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_sentinel_cpp_CSentinel_getActorType_FUN_0054ba00,
        .dtor = (CDemonActor_dtor *)core_sentinel_cpp_CSentinel_dtor_FUN_0054ce30,
        .archive = (CDemonActor_archive *)core_sentinel_cpp_CSentinel_archive_FUN_0054cb20
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_charactr_cpp_CCharacter_kill_FUN_0042d5f0,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_charactr_cpp_CCharacter_isInvulnerable_FUN_00432230,
        .isGrabbable = (CCharacter_isGrabbable *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getGrabbed = (CCharacter_getGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_charactr_cpp_CCharacter_releaseFromGrab_FUN_00431440,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_enemy_cpp_CEnemy_releaseVictim_FUN_004a1040,
        .onVictimLost = (CCharacter_onVictimLost *)core_enemy_cpp_CEnemy_onVictimLost_FUN_004a10f0,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_sentinel_cpp_CSentinel_processDamage_FUN_0054cb80,
        .getDeathState = (CCharacter_getDeathState *)core_charactr_cpp_CCharacter_getDeathState_FUN_00431c30,
        .attractActorToward = (CCharacter_attractActorToward *)core_sentinel_cpp_CSentinel_attractActorToward_FUN_0054c9c0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_charactr_cpp_CCharacter_getCarryObjToBodyXForm_FUN_00432be0,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    },
    ._ue = {.getTargetPoint = (CEnemy_getTargetPoint *)core_enemy_cpp_CEnemy_getTargetPoint_FUN_004a08b0, .updateVictim = (CEnemy_updateVictim *)core_enemy_cpp_CEnemy_updateVictim_FUN_004a0ab0}
};
CEnemy_full_vtable g_CShadowVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_shadow_cpp_CShadow_setup_FUN_0055dbf0,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_shadow_cpp_CShadow_process_FUN_0055de50,
        .renderOpaque = (CDemonActor_renderOpaque *)core_shadow_cpp_CShadow_renderOpaque_FUN_0055fbf0,
        .renderTransparent = (CDemonActor_renderTransparent *)core_shadow_cpp_CShadow_renderTransparent_FUN_0055fc60,
        .renderBackground = (CDemonActor_renderBackground *)core_enemy_cpp_CEnemy_renderBackground_FUN_004a0fb0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_charactr_cpp_CCharacter_getCollisionType_FUN_004310b0,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_shadow_cpp_CShadow_getTargetPoints_FUN_00560150,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_charactr_cpp_CCharacter_isInMotion_FUN_00433cd0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_shadow_cpp_CShadow_getActorType_FUN_0055dac0,
        .dtor = (CDemonActor_dtor *)core_shadow_cpp_CShadow_dtor_FUN_005603b0,
        .archive = (CDemonActor_archive *)core_shadow_cpp_CShadow_archive_FUN_0055fe00
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_charactr_cpp_CCharacter_kill_FUN_0042d5f0,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_charactr_cpp_CCharacter_isInvulnerable_FUN_00432230,
        .isGrabbable = (CCharacter_isGrabbable *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getGrabbed = (CCharacter_getGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_charactr_cpp_CCharacter_releaseFromGrab_FUN_00431440,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_enemy_cpp_CEnemy_releaseVictim_FUN_004a1040,
        .onVictimLost = (CCharacter_onVictimLost *)core_enemy_cpp_CEnemy_onVictimLost_FUN_004a10f0,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_shadow_cpp_CShadow_processDamage_FUN_0055fea0,
        .getDeathState = (CCharacter_getDeathState *)core_shadow_cpp_CShadow_getDeathState_FUN_00560110,
        .attractActorToward = (CCharacter_attractActorToward *)core_charactr_cpp_CCharacter_attractActorToward_FUN_004314f0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_charactr_cpp_CCharacter_getCarryObjToBodyXForm_FUN_00432be0,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_shadow_cpp_CShadow_setWalkTarget_FUN_0055f3d0,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    },
    ._ue = {.getTargetPoint = (CEnemy_getTargetPoint *)core_enemy_cpp_CEnemy_getTargetPoint_FUN_004a08b0, .updateVictim = (CEnemy_updateVictim *)core_enemy_cpp_CEnemy_updateVictim_FUN_004a0ab0}
};
CEnemy_full_vtable g_CShadowscVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_shadowsc_cpp_CShadowsc_setup_FUN_00560510,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_shadowsc_cpp_CShadowsc_process_FUN_00560630,
        .renderOpaque = (CDemonActor_renderOpaque *)core_shadowsc_cpp_CShadowsc_renderOpaque_FUN_00561120,
        .renderTransparent = (CDemonActor_renderTransparent *)core_shadowsc_cpp_CShadowsc_renderTransparent_FUN_005611a0,
        .renderBackground = (CDemonActor_renderBackground *)core_enemy_cpp_CEnemy_renderBackground_FUN_004a0fb0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_charactr_cpp_CCharacter_getCollisionType_FUN_004310b0,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_shadowsc_cpp_CShadowsc_getTargetPoints_FUN_00561460,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_charactr_cpp_CCharacter_isInMotion_FUN_00433cd0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_shadowsc_cpp_CShadowsc_getActorType_FUN_00560490,
        .dtor = (CDemonActor_dtor *)core_shadowsc_cpp_CShadowsc_dtor_FUN_005614d0,
        .archive = (CDemonActor_archive *)core_shadowsc_cpp_CShadowsc_archive_FUN_005612d0
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_charactr_cpp_CCharacter_kill_FUN_0042d5f0,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_charactr_cpp_CCharacter_isInvulnerable_FUN_00432230,
        .isGrabbable = (CCharacter_isGrabbable *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getGrabbed = (CCharacter_getGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_charactr_cpp_CCharacter_releaseFromGrab_FUN_00431440,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_enemy_cpp_CEnemy_releaseVictim_FUN_004a1040,
        .onVictimLost = (CCharacter_onVictimLost *)core_enemy_cpp_CEnemy_onVictimLost_FUN_004a10f0,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_shadowsc_cpp_CShadowsc_processDamage_FUN_00561330,
        .getDeathState = (CCharacter_getDeathState *)core_charactr_cpp_CCharacter_getDeathState_FUN_00431c30,
        .attractActorToward = (CCharacter_attractActorToward *)core_charactr_cpp_CCharacter_attractActorToward_FUN_004314f0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_charactr_cpp_CCharacter_getCarryObjToBodyXForm_FUN_00432be0,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    },
    ._ue = {.getTargetPoint = (CEnemy_getTargetPoint *)core_enemy_cpp_CEnemy_getTargetPoint_FUN_004a08b0, .updateVictim = (CEnemy_updateVictim *)core_enemy_cpp_CEnemy_updateVictim_FUN_004a0ab0}
};
CEnemy_full_vtable g_CSuccubusVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_succubus_cpp_CSuccubus_setup_FUN_00591ff0,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_succubus_cpp_CSuccubus_process_FUN_00592320,
        .renderOpaque = (CDemonActor_renderOpaque *)core_succubus_cpp_CSuccubus_renderOpaque_FUN_00592aa0,
        .renderTransparent = (CDemonActor_renderTransparent *)core_charactr_cpp_CCharacter_renderTransparent_FUN_004301e0,
        .renderBackground = (CDemonActor_renderBackground *)core_enemy_cpp_CEnemy_renderBackground_FUN_004a0fb0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_succubus_cpp_CSuccubus_getCollisionType_FUN_00592cc0,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_succubus_cpp_CSuccubus_getTargetPoints_FUN_00592cb0,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_charactr_cpp_CCharacter_isInMotion_FUN_00433cd0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_succubus_cpp_CSuccubus_getActorType_FUN_00591f00,
        .dtor = (CDemonActor_dtor *)core_succubus_cpp_CSuccubus_dtor_FUN_00592ce0,
        .archive = (CDemonActor_archive *)core_succubus_cpp_CSuccubus_archive_FUN_00592c40
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_charactr_cpp_CCharacter_kill_FUN_0042d5f0,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_charactr_cpp_CCharacter_isInvulnerable_FUN_00432230,
        .isGrabbable = (CCharacter_isGrabbable *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getGrabbed = (CCharacter_getGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_charactr_cpp_CCharacter_releaseFromGrab_FUN_00431440,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_enemy_cpp_CEnemy_releaseVictim_FUN_004a1040,
        .onVictimLost = (CCharacter_onVictimLost *)core_enemy_cpp_CEnemy_onVictimLost_FUN_004a10f0,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_succubus_cpp_CSuccubus_processDamage_FUN_00592c90,
        .getDeathState = (CCharacter_getDeathState *)core_charactr_cpp_CCharacter_getDeathState_FUN_00431c30,
        .attractActorToward = (CCharacter_attractActorToward *)core_charactr_cpp_CCharacter_attractActorToward_FUN_004314f0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_charactr_cpp_CCharacter_getCarryObjToBodyXForm_FUN_00432be0,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    },
    ._ue = {.getTargetPoint = (CEnemy_getTargetPoint *)core_enemy_cpp_CEnemy_getTargetPoint_FUN_004a08b0, .updateVictim = (CEnemy_updateVictim *)core_enemy_cpp_CEnemy_updateVictim_FUN_004a0ab0}
};
CEnemy_full_vtable g_CTentacleVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_tentacle_cpp_CTentacle_setup_FUN_00595260,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_tentacle_cpp_CTentacle_process_FUN_005952f0,
        .renderOpaque = (CDemonActor_renderOpaque *)core_tentacle_cpp_CTentacle_renderOpaque_FUN_00595b80,
        .renderTransparent = (CDemonActor_renderTransparent *)core_charactr_cpp_CCharacter_renderTransparent_FUN_004301e0,
        .renderBackground = (CDemonActor_renderBackground *)core_enemy_cpp_CEnemy_renderBackground_FUN_004a0fb0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_charactr_cpp_CCharacter_getCollisionType_FUN_004310b0,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_enemy_cpp_CEnemy_getTargetPoints_FUN_004a0680,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_charactr_cpp_CCharacter_isInMotion_FUN_00433cd0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_tentacle_cpp_CTentacle_shouldIgnoreForTargeting_FUN_00595ed0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_tentacle_cpp_CTentacle_getActorType_FUN_005951f0,
        .dtor = (CDemonActor_dtor *)core_tentacle_cpp_CTentacle_dtor_FUN_00596000,
        .archive = (CDemonActor_archive *)core_tentacle_cpp_CTentacle_archive_FUN_00595bc0
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_charactr_cpp_CCharacter_kill_FUN_0042d5f0,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_charactr_cpp_CCharacter_isInvulnerable_FUN_00432230,
        .isGrabbable = (CCharacter_isGrabbable *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getGrabbed = (CCharacter_getGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_charactr_cpp_CCharacter_releaseFromGrab_FUN_00431440,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_enemy_cpp_CEnemy_releaseVictim_FUN_004a1040,
        .onVictimLost = (CCharacter_onVictimLost *)core_enemy_cpp_CEnemy_onVictimLost_FUN_004a10f0,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_enemy_cpp_CEnemy_processDamage_FUN_004a0f00,
        .getDeathState = (CCharacter_getDeathState *)core_charactr_cpp_CCharacter_getDeathState_FUN_00431c30,
        .attractActorToward = (CCharacter_attractActorToward *)core_tentacle_cpp_CTentacle_attractActorToward_FUN_00595d40,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_charactr_cpp_CCharacter_getCarryObjToBodyXForm_FUN_00432be0,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    },
    ._ue = {.getTargetPoint = (CEnemy_getTargetPoint *)core_enemy_cpp_CEnemy_getTargetPoint_FUN_004a08b0, .updateVictim = (CEnemy_updateVictim *)core_enemy_cpp_CEnemy_updateVictim_FUN_004a0ab0}
};
CEnemy_full_vtable g_CTheHandVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_thehand_cpp_CTheHand_setup_FUN_005990d0,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_thehand_cpp_CTheHand_process_FUN_00599150,
        .renderOpaque = (CDemonActor_renderOpaque *)core_thehand_cpp_CTheHand_renderOpaque_FUN_00599890,
        .renderTransparent = (CDemonActor_renderTransparent *)core_charactr_cpp_CCharacter_renderTransparent_FUN_004301e0,
        .renderBackground = (CDemonActor_renderBackground *)core_enemy_cpp_CEnemy_renderBackground_FUN_004a0fb0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_charactr_cpp_CCharacter_getCollisionType_FUN_004310b0,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_enemy_cpp_CEnemy_getTargetPoints_FUN_004a0680,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_charactr_cpp_CCharacter_isInMotion_FUN_00433cd0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_thehand_cpp_CTheHand_shouldIgnoreForTargeting_FUN_00599ba0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_thehand_cpp_CTheHand_getActorType_FUN_00599060,
        .dtor = (CDemonActor_dtor *)core_thehand_cpp_CTheHand_dtor_FUN_00599c20,
        .archive = (CDemonActor_archive *)core_thehand_cpp_CTheHand_archive_FUN_005998d0
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_charactr_cpp_CCharacter_kill_FUN_0042d5f0,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_charactr_cpp_CCharacter_isInvulnerable_FUN_00432230,
        .isGrabbable = (CCharacter_isGrabbable *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getGrabbed = (CCharacter_getGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_charactr_cpp_CCharacter_releaseFromGrab_FUN_00431440,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_enemy_cpp_CEnemy_releaseVictim_FUN_004a1040,
        .onVictimLost = (CCharacter_onVictimLost *)core_enemy_cpp_CEnemy_onVictimLost_FUN_004a10f0,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_enemy_cpp_CEnemy_processDamage_FUN_004a0f00,
        .getDeathState = (CCharacter_getDeathState *)core_charactr_cpp_CCharacter_getDeathState_FUN_00431c30,
        .attractActorToward = (CCharacter_attractActorToward *)core_thehand_cpp_CTheHand_attractActorToward_FUN_00599a10,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_charactr_cpp_CCharacter_getCarryObjToBodyXForm_FUN_00432be0,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    },
    ._ue = {.getTargetPoint = (CEnemy_getTargetPoint *)core_enemy_cpp_CEnemy_getTargetPoint_FUN_004a08b0, .updateVictim = (CEnemy_updateVictim *)core_enemy_cpp_CEnemy_updateVictim_FUN_004a0ab0}
};
CEnemy_full_vtable g_CTVBatVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_tvbat_cpp_CTVBat_setup_FUN_005a40a0,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_tvbat_cpp_CTVBat_process_FUN_005a4260,
        .renderOpaque = (CDemonActor_renderOpaque *)core_tvbat_cpp_CTVBat_renderOpaque_FUN_005a4ec0,
        .renderTransparent = (CDemonActor_renderTransparent *)core_charactr_cpp_CCharacter_renderTransparent_FUN_004301e0,
        .renderBackground = (CDemonActor_renderBackground *)core_enemy_cpp_CEnemy_renderBackground_FUN_004a0fb0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_tvbat_cpp_CTVBat_getBoundingBox_FUN_005a4f50,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_tvbat_cpp_CTVBat_getCollisionType_FUN_005a4fb0,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_tvbat_cpp_CTVBat_getTargetPoints_FUN_005a4fd0,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_charactr_cpp_CCharacter_isInMotion_FUN_00433cd0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_tvbat_cpp_CTVBat_getActorType_FUN_005a3f00,
        .dtor = (CDemonActor_dtor *)core_tvbat_cpp_CTVBat_dtor_FUN_005a5080,
        .archive = (CDemonActor_archive *)core_tvbat_cpp_CTVBat_archive_FUN_005a4110
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_charactr_cpp_CCharacter_kill_FUN_0042d5f0,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_charactr_cpp_CCharacter_isInvulnerable_FUN_00432230,
        .isGrabbable = (CCharacter_isGrabbable *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getGrabbed = (CCharacter_getGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_charactr_cpp_CCharacter_releaseFromGrab_FUN_00431440,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_enemy_cpp_CEnemy_releaseVictim_FUN_004a1040,
        .onVictimLost = (CCharacter_onVictimLost *)core_enemy_cpp_CEnemy_onVictimLost_FUN_004a10f0,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_tvbat_cpp_CTVBat_processDamage_FUN_005a5010,
        .getDeathState = (CCharacter_getDeathState *)core_tvbat_cpp_CTVBat_getDeathState_FUN_005a4fe0,
        .attractActorToward = (CCharacter_attractActorToward *)core_charactr_cpp_CCharacter_attractActorToward_FUN_004314f0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_charactr_cpp_CCharacter_getCarryObjToBodyXForm_FUN_00432be0,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    },
    ._ue = {.getTargetPoint = (CEnemy_getTargetPoint *)core_enemy_cpp_CEnemy_getTargetPoint_FUN_004a08b0, .updateVictim = (CEnemy_updateVictim *)core_enemy_cpp_CEnemy_updateVictim_FUN_004a0ab0}
};
CEnemy_full_vtable g_CVampireBossVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_vampboss_cpp_CVampireBoss_setup_FUN_005a52a0,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_vampboss_cpp_CVampireBoss_process_FUN_005a5550,
        .renderOpaque = (CDemonActor_renderOpaque *)core_vampboss_cpp_CVampireBoss_renderOpaque_FUN_005a6b00,
        .renderTransparent = (CDemonActor_renderTransparent *)core_charactr_cpp_CCharacter_renderTransparent_FUN_004301e0,
        .renderBackground = (CDemonActor_renderBackground *)core_enemy_cpp_CEnemy_renderBackground_FUN_004a0fb0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_vampboss_cpp_CVampireBoss_getCollisionType_FUN_005a73c0,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_vampboss_cpp_CVampireBoss_getTargetPoints_FUN_005a7020,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_charactr_cpp_CCharacter_isInMotion_FUN_00433cd0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_vampboss_cpp_CVampireBoss_getActorType_FUN_005a5160,
        .dtor = (CDemonActor_dtor *)core_vampboss_cpp_CVampireBoss_dtor_FUN_005a7420,
        .archive = (CDemonActor_archive *)core_vampboss_cpp_CVampireBoss_archive_FUN_005a6cc0
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_charactr_cpp_CCharacter_kill_FUN_0042d5f0,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_charactr_cpp_CCharacter_isInvulnerable_FUN_00432230,
        .isGrabbable = (CCharacter_isGrabbable *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getGrabbed = (CCharacter_getGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_charactr_cpp_CCharacter_releaseFromGrab_FUN_00431440,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_enemy_cpp_CEnemy_releaseVictim_FUN_004a1040,
        .onVictimLost = (CCharacter_onVictimLost *)core_enemy_cpp_CEnemy_onVictimLost_FUN_004a10f0,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_vampboss_cpp_CVampireBoss_processDamage_FUN_005a6da0,
        .getDeathState = (CCharacter_getDeathState *)core_vampboss_cpp_CVampireBoss_getDeathState_FUN_005a7010,
        .attractActorToward = (CCharacter_attractActorToward *)core_charactr_cpp_CCharacter_attractActorToward_FUN_004314f0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_vampboss_cpp_CVampireBoss_getCarryObjToBodyXForm_FUN_005a68d0,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    },
    ._ue = {.getTargetPoint = (CEnemy_getTargetPoint *)core_enemy_cpp_CEnemy_getTargetPoint_FUN_004a08b0, .updateVictim = (CEnemy_updateVictim *)core_enemy_cpp_CEnemy_updateVictim_FUN_004a0ab0}
};
CEnemy_full_vtable g_CWerewolfVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_werewolf_cpp_CWerewolf_setup_FUN_005af380,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_werewolf_cpp_CWerewolf_process_FUN_005af4a0,
        .renderOpaque = (CDemonActor_renderOpaque *)core_charactr_cpp_CCharacter_renderOpaque_FUN_0042f240,
        .renderTransparent = (CDemonActor_renderTransparent *)core_werewolf_cpp_CWerewolf_renderTransparent_FUN_005b11c0,
        .renderBackground = (CDemonActor_renderBackground *)core_enemy_cpp_CEnemy_renderBackground_FUN_004a0fb0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_charactr_cpp_CCharacter_getCollisionType_FUN_004310b0,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_werewolf_cpp_CWerewolf_getTargetPoints_FUN_005b17e0,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_charactr_cpp_CCharacter_isInMotion_FUN_00433cd0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_werewolf_cpp_CWerewolf_getActorType_FUN_005af2c0,
        .dtor = (CDemonActor_dtor *)core_werewolf_cpp_CWerewolf_dtor_FUN_005b1a40,
        .archive = (CDemonActor_archive *)core_werewolf_cpp_CWerewolf_archive_FUN_005b1330
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_charactr_cpp_CCharacter_kill_FUN_0042d5f0,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_charactr_cpp_CCharacter_isInvulnerable_FUN_00432230,
        .isGrabbable = (CCharacter_isGrabbable *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getGrabbed = (CCharacter_getGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_charactr_cpp_CCharacter_releaseFromGrab_FUN_00431440,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_enemy_cpp_CEnemy_releaseVictim_FUN_004a1040,
        .onVictimLost = (CCharacter_onVictimLost *)core_enemy_cpp_CEnemy_onVictimLost_FUN_004a10f0,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_werewolf_cpp_CWerewolf_processDamage_FUN_005b1470,
        .getDeathState = (CCharacter_getDeathState *)core_werewolf_cpp_CWerewolf_getDeathState_FUN_005b17a0,
        .attractActorToward = (CCharacter_attractActorToward *)core_charactr_cpp_CCharacter_attractActorToward_FUN_004314f0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_charactr_cpp_CCharacter_getCarryObjToBodyXForm_FUN_00432be0,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_werewolf_cpp_CWerewolf_setWalkTarget_FUN_005b0b70,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    },
    ._ue = {.getTargetPoint = (CEnemy_getTargetPoint *)core_enemy_cpp_CEnemy_getTargetPoint_FUN_004a08b0, .updateVictim = (CEnemy_updateVictim *)core_enemy_cpp_CEnemy_updateVictim_FUN_004a0ab0}
};
CEnemy_full_vtable g_CYowVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_yow_cpp_CYow_setup_FUN_005b81d0,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_yow_cpp_CYow_process_FUN_005b8440,
        .renderOpaque = (CDemonActor_renderOpaque *)core_charactr_cpp_CCharacter_renderOpaque_FUN_0042f240,
        .renderTransparent = (CDemonActor_renderTransparent *)core_charactr_cpp_CCharacter_renderTransparent_FUN_004301e0,
        .renderBackground = (CDemonActor_renderBackground *)core_enemy_cpp_CEnemy_renderBackground_FUN_004a0fb0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_charactr_cpp_CCharacter_getCollisionType_FUN_004310b0,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_yow_cpp_CYow_getTargetPoints_FUN_005b9290,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_charactr_cpp_CCharacter_isInMotion_FUN_00433cd0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_yow_cpp_CYow_getActorType_FUN_005b8150,
        .dtor = (CDemonActor_dtor *)core_yow_cpp_CYow_dtor_FUN_005b95a0,
        .archive = (CDemonActor_archive *)core_yow_cpp_CYow_archive_FUN_005b9110
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_charactr_cpp_CCharacter_kill_FUN_0042d5f0,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_charactr_cpp_CCharacter_isInvulnerable_FUN_00432230,
        .isGrabbable = (CCharacter_isGrabbable *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getGrabbed = (CCharacter_getGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_charactr_cpp_CCharacter_releaseFromGrab_FUN_00431440,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_enemy_cpp_CEnemy_releaseVictim_FUN_004a1040,
        .onVictimLost = (CCharacter_onVictimLost *)core_enemy_cpp_CEnemy_onVictimLost_FUN_004a10f0,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_yow_cpp_CYow_processDamage_FUN_005b9170,
        .getDeathState = (CCharacter_getDeathState *)core_charactr_cpp_CCharacter_getDeathState_FUN_00431c30,
        .attractActorToward = (CCharacter_attractActorToward *)core_charactr_cpp_CCharacter_attractActorToward_FUN_004314f0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_charactr_cpp_CCharacter_getCarryObjToBodyXForm_FUN_00432be0,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    },
    ._ue = {.getTargetPoint = (CEnemy_getTargetPoint *)core_enemy_cpp_CEnemy_getTargetPoint_FUN_004a08b0, .updateVictim = (CEnemy_updateVictim *)core_enemy_cpp_CEnemy_updateVictim_FUN_004a0ab0}
};
CEnemy_full_vtable g_CZombieVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_zombie_cpp_CZombie_setup_FUN_005bac80,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_zombie_cpp_CZombie_process_FUN_005bafb0,
        .renderOpaque = (CDemonActor_renderOpaque *)core_zombie_cpp_CZombie_renderOpaque_FUN_005bdfe0,
        .renderTransparent = (CDemonActor_renderTransparent *)core_zombie_cpp_CZombie_renderTransparent_FUN_005be020,
        .renderBackground = (CDemonActor_renderBackground *)core_enemy_cpp_CEnemy_renderBackground_FUN_004a0fb0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_charactr_cpp_CCharacter_getCollisionType_FUN_004310b0,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_zombie_cpp_CZombie_getTargetPoints_FUN_005be980,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_charactr_cpp_CCharacter_isInMotion_FUN_00433cd0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_zombie_cpp_CZombie_shouldIgnoreForTargeting_FUN_005bed50,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_zombie_cpp_CZombie_getActorType_FUN_005bab00,
        .dtor = (CDemonActor_dtor *)core_zombie_cpp_CZombie_dtor_FUN_005bedf0,
        .archive = (CDemonActor_archive *)core_zombie_cpp_CZombie_archive_FUN_005be1e0
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_charactr_cpp_CCharacter_kill_FUN_0042d5f0,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_charactr_cpp_CCharacter_isInvulnerable_FUN_00432230,
        .isGrabbable = (CCharacter_isGrabbable *)core_zombie_cpp_CZombie_isGrabbable_FUN_005bec90,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_zombie_cpp_CZombie_canBeGrabbed_FUN_005becd0,
        .getGrabbed = (CCharacter_getGrabbed *)core_zombie_cpp_CZombie_getGrabbed_FUN_005bece0,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_charactr_cpp_CCharacter_releaseFromGrab_FUN_00431440,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_enemy_cpp_CEnemy_releaseVictim_FUN_004a1040,
        .onVictimLost = (CCharacter_onVictimLost *)core_enemy_cpp_CEnemy_onVictimLost_FUN_004a10f0,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_zombie_cpp_CZombie_processDamage_FUN_005be750,
        .getDeathState = (CCharacter_getDeathState *)core_charactr_cpp_CCharacter_getDeathState_FUN_00431c30,
        .attractActorToward = (CCharacter_attractActorToward *)core_charactr_cpp_CCharacter_attractActorToward_FUN_004314f0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_zombie_cpp_CZombie_canBeAttracted_FUN_005be330,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_zombie_cpp_CZombie_getCarryObjToBodyXForm_FUN_005bd120,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    },
    ._ue = {.getTargetPoint = (CEnemy_getTargetPoint *)core_enemy_cpp_CEnemy_getTargetPoint_FUN_004a08b0, .updateVictim = (CEnemy_updateVictim *)core_enemy_cpp_CEnemy_updateVictim_FUN_004a0ab0}
};

// CFont_vtable
CFont_vtable g_CFont_vtable_00608164 = {
    .ctor = (void *)engine_winfont_cpp_CWinFont_dtor_FUN_005b1b90,
    .drawText = (void *)engine_winfont_cpp_CWinFont_drawText_FUN_005b1c00,
    .getStringWidth = (void *)engine_winfont_cpp_CWinFont_getStringWidth_FUN_005b2100,
    .getStringHeight = (void *)engine_winfont_cpp_CWinFont_getStringHeight_FUN_005b2160,
    .getLineSpacing = (void *)engine_winfont_cpp_CWinFont_getLineSpacing_FUN_005b21d0
};

// CHero_full_vtable
CHero_full_vtable g_CGabriellaVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_gabriela_cpp_CGabriella_setup_FUN_004c6390,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_gabriela_cpp_CGabriella_process_FUN_004c65f0,
        .renderOpaque = (CDemonActor_renderOpaque *)core_gabriela_cpp_CGabriella_renderOpaque_FUN_004c9fa0,
        .renderTransparent = (CDemonActor_renderTransparent *)core_gabriela_cpp_CGabriella_renderTransparent_FUN_004ca090,
        .renderBackground = (CDemonActor_renderBackground *)core_charactr_cpp_CCharacter_renderBackground_FUN_0042f320,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_charactr_cpp_CCharacter_getCollisionType_FUN_004310b0,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_hero_cpp_CHero_isInMotion_FUN_004ec1b0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_hero_cpp_CHero_testCylinderCollision_FUN_004eaa70,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_hero_cpp_CHero_testLineIntersection_FUN_004eaab0,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_hero_cpp_CHero_getPathMap_FUN_004ead80,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_gabriela_cpp_CGabriella_getActorType_FUN_004c6260,
        .dtor = (CDemonActor_dtor *)core_gabriela_cpp_CGabriella_dtor_FUN_004cb760,
        .archive = (CDemonActor_archive *)core_gabriela_cpp_CGabriella_archive_FUN_004c9ef0
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_hero_cpp_CHero_kill_FUN_004ec540,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_hero_cpp_CHero_isInvulnerable_FUN_004eadb0,
        .isGrabbable = (CCharacter_isGrabbable *)core_hero_cpp_CHero_isGrabbable_FUN_004ead90,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_hero_cpp_CHero_canBeGrabbed_FUN_004eada0,
        .getGrabbed = (CCharacter_getGrabbed *)core_hero_cpp_CHero_getGrabbed_FUN_004eadf0,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_hero_cpp_CHero_releaseFromGrab_FUN_004eaf20,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_charactr_cpp_CCharacter_doNothing_FUN_00431470,
        .onVictimLost = (CCharacter_onVictimLost *)core_charactr_cpp_CCharacter_doNothing_FUN_00431470,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_gabriela_cpp_CGabriella_processDamage_FUN_004cab10,
        .getDeathState = (CCharacter_getDeathState *)core_charactr_cpp_CCharacter_getDeathState_FUN_00431c30,
        .attractActorToward = (CCharacter_attractActorToward *)core_charactr_cpp_CCharacter_attractActorToward_FUN_004314f0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_gabriela_cpp_CGabriella_getCarryObjToBodyXForm_FUN_004cb1e0,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    },
    ._uh = {
        .createDefaultWeapon = (CHero_createDefaultWeapon *)core_hero_cpp_CHero_createDefaultWeapon_FUN_004eafd0,
        .drawWeapon = (CHero_drawWeapon *)core_gabriela_cpp_CGabriella_drawWeapon_FUN_004cb730,
        .isWeaponDrawn = (CHero_isWeaponDrawn *)core_gabriela_cpp_CGabriella_isWeaponDrawn_FUN_004cb710,
        .reset = (CHero_reset *)core_hero_cpp_CHero_reset_FUN_004ec570,
        .toggleGoggles = (CHero_toggleGoggles *)core_hero_cpp_CHero_toggleGoggles_FUN_004ec9e0,
        .canReachPickup = (CHero_canReachPickup *)core_hero_cpp_CHero_canReachPickup_FUN_004eade0,
        .doHeroAction = (CHero_doHeroAction *)core_hero_cpp_CHero_doHeroAction_FUN_004ec640,
        .canDoHeroAction = (CHero_canDoHeroAction *)core_hero_cpp_CHero_canDoHeroAction_FUN_004ec950
    }
};
CHero_full_vtable g_CHaystackVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_haystack_cpp_CHaystack_setup_FUN_004e9090,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_haystack_cpp_CHaystack_process_FUN_004e9250,
        .renderOpaque = (CDemonActor_renderOpaque *)core_haystack_cpp_CHaystack_renderOpaque_FUN_004ea130,
        .renderTransparent = (CDemonActor_renderTransparent *)core_charactr_cpp_CCharacter_renderTransparent_FUN_004301e0,
        .renderBackground = (CDemonActor_renderBackground *)core_charactr_cpp_CCharacter_renderBackground_FUN_0042f320,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_charactr_cpp_CCharacter_getCollisionType_FUN_004310b0,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_hero_cpp_CHero_isInMotion_FUN_004ec1b0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_hero_cpp_CHero_testCylinderCollision_FUN_004eaa70,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_hero_cpp_CHero_testLineIntersection_FUN_004eaab0,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_hero_cpp_CHero_getPathMap_FUN_004ead80,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_haystack_cpp_CHaystack_getActorType_FUN_004e9010,
        .dtor = (CDemonActor_dtor *)core_haystack_cpp_CHaystack_dtor_FUN_004ea280,
        .archive = (CDemonActor_archive *)core_haystack_cpp_CHaystack_archive_FUN_004ea120
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_hero_cpp_CHero_kill_FUN_004ec540,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_hero_cpp_CHero_isInvulnerable_FUN_004eadb0,
        .isGrabbable = (CCharacter_isGrabbable *)core_hero_cpp_CHero_isGrabbable_FUN_004ead90,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_hero_cpp_CHero_canBeGrabbed_FUN_004eada0,
        .getGrabbed = (CCharacter_getGrabbed *)core_hero_cpp_CHero_getGrabbed_FUN_004eadf0,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_hero_cpp_CHero_releaseFromGrab_FUN_004eaf20,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_charactr_cpp_CCharacter_doNothing_FUN_00431470,
        .onVictimLost = (CCharacter_onVictimLost *)core_charactr_cpp_CCharacter_doNothing_FUN_00431470,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_haystack_cpp_CHaystack_processDamage_FUN_004ea140,
        .getDeathState = (CCharacter_getDeathState *)core_charactr_cpp_CCharacter_getDeathState_FUN_00431c30,
        .attractActorToward = (CCharacter_attractActorToward *)core_charactr_cpp_CCharacter_attractActorToward_FUN_004314f0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_charactr_cpp_CCharacter_getCarryObjToBodyXForm_FUN_00432be0,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    },
    ._uh = {
        .createDefaultWeapon = (CHero_createDefaultWeapon *)core_hero_cpp_CHero_createDefaultWeapon_FUN_004eafd0,
        .drawWeapon = (CHero_drawWeapon *)core_haystack_cpp_CHaystack_drawWeapon_FUN_004ea270,
        .isWeaponDrawn = (CHero_isWeaponDrawn *)core_haystack_cpp_CHaystack_isWeaponDrawn_FUN_004ea260,
        .reset = (CHero_reset *)core_hero_cpp_CHero_reset_FUN_004ec570,
        .toggleGoggles = (CHero_toggleGoggles *)core_hero_cpp_CHero_toggleGoggles_FUN_004ec9e0,
        .canReachPickup = (CHero_canReachPickup *)core_hero_cpp_CHero_canReachPickup_FUN_004eade0,
        .doHeroAction = (CHero_doHeroAction *)core_hero_cpp_CHero_doHeroAction_FUN_004ec640,
        .canDoHeroAction = (CHero_canDoHeroAction *)core_hero_cpp_CHero_canDoHeroAction_FUN_004ec950
    }
};
CHero_full_vtable g_CIcePickVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_icepick_cpp_CIcePick_setup_FUN_004f0c20,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_icepick_cpp_CIcePick_process_FUN_004f0e50,
        .renderOpaque = (CDemonActor_renderOpaque *)core_icepick_cpp_CIcePick_renderOpaque_FUN_004f2560,
        .renderTransparent = (CDemonActor_renderTransparent *)core_charactr_cpp_CCharacter_renderTransparent_FUN_004301e0,
        .renderBackground = (CDemonActor_renderBackground *)core_charactr_cpp_CCharacter_renderBackground_FUN_0042f320,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_charactr_cpp_CCharacter_getCollisionType_FUN_004310b0,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_hero_cpp_CHero_isInMotion_FUN_004ec1b0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_hero_cpp_CHero_testCylinderCollision_FUN_004eaa70,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_hero_cpp_CHero_testLineIntersection_FUN_004eaab0,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_hero_cpp_CHero_getPathMap_FUN_004ead80,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_icepick_cpp_CIcePick_getActorType_FUN_004f0b80,
        .dtor = (CDemonActor_dtor *)core_icepick_cpp_CIcePick_dtor_FUN_004f2740,
        .archive = (CDemonActor_archive *)core_icepick_cpp_CIcePick_archive_FUN_004f2550
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_hero_cpp_CHero_kill_FUN_004ec540,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_hero_cpp_CHero_isInvulnerable_FUN_004eadb0,
        .isGrabbable = (CCharacter_isGrabbable *)core_hero_cpp_CHero_isGrabbable_FUN_004ead90,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_hero_cpp_CHero_canBeGrabbed_FUN_004eada0,
        .getGrabbed = (CCharacter_getGrabbed *)core_hero_cpp_CHero_getGrabbed_FUN_004eadf0,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_hero_cpp_CHero_releaseFromGrab_FUN_004eaf20,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_charactr_cpp_CCharacter_doNothing_FUN_00431470,
        .onVictimLost = (CCharacter_onVictimLost *)core_charactr_cpp_CCharacter_doNothing_FUN_00431470,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_icepick_cpp_CIcePick_processDamage_FUN_004f2570,
        .getDeathState = (CCharacter_getDeathState *)core_charactr_cpp_CCharacter_getDeathState_FUN_00431c30,
        .attractActorToward = (CCharacter_attractActorToward *)core_charactr_cpp_CCharacter_attractActorToward_FUN_004314f0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_icepick_cpp_CIcePick_getCarryObjToBodyXForm_FUN_004f19e0,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    },
    ._uh = {
        .createDefaultWeapon = (CHero_createDefaultWeapon *)core_hero_cpp_CHero_createDefaultWeapon_FUN_004eafd0,
        .drawWeapon = (CHero_drawWeapon *)core_icepick_cpp_CIcePick_drawWeapon_FUN_004f2730,
        .isWeaponDrawn = (CHero_isWeaponDrawn *)core_icepick_cpp_CIcePick_isWeaponDrawn_FUN_004f2720,
        .reset = (CHero_reset *)core_hero_cpp_CHero_reset_FUN_004ec570,
        .toggleGoggles = (CHero_toggleGoggles *)core_hero_cpp_CHero_toggleGoggles_FUN_004ec9e0,
        .canReachPickup = (CHero_canReachPickup *)core_hero_cpp_CHero_canReachPickup_FUN_004eade0,
        .doHeroAction = (CHero_doHeroAction *)core_hero_cpp_CHero_doHeroAction_FUN_004ec640,
        .canDoHeroAction = (CHero_canDoHeroAction *)core_hero_cpp_CHero_canDoHeroAction_FUN_004ec950
    }
};
CHero_full_vtable g_CMolochVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_moloch_cpp_CMoloch_setup_FUN_00520430,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_moloch_cpp_CMoloch_process_FUN_005204e0,
        .renderOpaque = (CDemonActor_renderOpaque *)core_moloch_cpp_CMoloch_renderOpaque_FUN_00521070,
        .renderTransparent = (CDemonActor_renderTransparent *)core_charactr_cpp_CCharacter_renderTransparent_FUN_004301e0,
        .renderBackground = (CDemonActor_renderBackground *)core_charactr_cpp_CCharacter_renderBackground_FUN_0042f320,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_charactr_cpp_CCharacter_getCollisionType_FUN_004310b0,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_hero_cpp_CHero_isInMotion_FUN_004ec1b0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_hero_cpp_CHero_testCylinderCollision_FUN_004eaa70,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_hero_cpp_CHero_testLineIntersection_FUN_004eaab0,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_hero_cpp_CHero_getPathMap_FUN_004ead80,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_moloch_cpp_CMoloch_getActorType_FUN_005202e0,
        .dtor = (CDemonActor_dtor *)core_moloch_cpp_CMoloch_dtor_FUN_005203b0,
        .archive = (CDemonActor_archive *)core_moloch_cpp_CMoloch_archive_FUN_005211b0
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_hero_cpp_CHero_kill_FUN_004ec540,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_hero_cpp_CHero_isInvulnerable_FUN_004eadb0,
        .isGrabbable = (CCharacter_isGrabbable *)core_hero_cpp_CHero_isGrabbable_FUN_004ead90,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_hero_cpp_CHero_canBeGrabbed_FUN_004eada0,
        .getGrabbed = (CCharacter_getGrabbed *)core_hero_cpp_CHero_getGrabbed_FUN_004eadf0,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_hero_cpp_CHero_releaseFromGrab_FUN_004eaf20,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_charactr_cpp_CCharacter_doNothing_FUN_00431470,
        .onVictimLost = (CCharacter_onVictimLost *)core_charactr_cpp_CCharacter_doNothing_FUN_00431470,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_charactr_cpp_CCharacter_processDamage_FUN_004319e0,
        .getDeathState = (CCharacter_getDeathState *)core_charactr_cpp_CCharacter_getDeathState_FUN_00431c30,
        .attractActorToward = (CCharacter_attractActorToward *)core_charactr_cpp_CCharacter_attractActorToward_FUN_004314f0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_charactr_cpp_CCharacter_getCarryObjToBodyXForm_FUN_00432be0,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    },
    ._uh = {
        .createDefaultWeapon = (CHero_createDefaultWeapon *)core_hero_cpp_CHero_createDefaultWeapon_FUN_004eafd0,
        .drawWeapon = (CHero_drawWeapon *)core_moloch_cpp_CMoloch_drawWeapon_FUN_00521280,
        .isWeaponDrawn = (CHero_isWeaponDrawn *)core_moloch_cpp_CMoloch_isWeaponDrawn_FUN_00521290,
        .reset = (CHero_reset *)core_hero_cpp_CHero_reset_FUN_004ec570,
        .toggleGoggles = (CHero_toggleGoggles *)core_hero_cpp_CHero_toggleGoggles_FUN_004ec9e0,
        .canReachPickup = (CHero_canReachPickup *)core_hero_cpp_CHero_canReachPickup_FUN_004eade0,
        .doHeroAction = (CHero_doHeroAction *)core_hero_cpp_CHero_doHeroAction_FUN_004ec640,
        .canDoHeroAction = (CHero_canDoHeroAction *)core_hero_cpp_CHero_canDoHeroAction_FUN_004ec950
    }
};
CHero_full_vtable g_CScatVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_scat_cpp_CScat_setup_FUN_00540b90,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_scat_cpp_CScat_process_FUN_00540df0,
        .renderOpaque = (CDemonActor_renderOpaque *)core_scat_cpp_CScat_renderOpaque_FUN_00541bc0,
        .renderTransparent = (CDemonActor_renderTransparent *)core_charactr_cpp_CCharacter_renderTransparent_FUN_004301e0,
        .renderBackground = (CDemonActor_renderBackground *)core_charactr_cpp_CCharacter_renderBackground_FUN_0042f320,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_charactr_cpp_CCharacter_getCollisionType_FUN_004310b0,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_hero_cpp_CHero_isInMotion_FUN_004ec1b0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_hero_cpp_CHero_testCylinderCollision_FUN_004eaa70,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_hero_cpp_CHero_testLineIntersection_FUN_004eaab0,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_hero_cpp_CHero_getPathMap_FUN_004ead80,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_scat_cpp_CScat_getActorType_FUN_00540ac0,
        .dtor = (CDemonActor_dtor *)core_scat_cpp_CScat_dtor_FUN_00543070,
        .archive = (CDemonActor_archive *)core_scat_cpp_CScat_archive_FUN_00541b80
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_hero_cpp_CHero_kill_FUN_004ec540,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_hero_cpp_CHero_isInvulnerable_FUN_004eadb0,
        .isGrabbable = (CCharacter_isGrabbable *)core_hero_cpp_CHero_isGrabbable_FUN_004ead90,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_hero_cpp_CHero_canBeGrabbed_FUN_004eada0,
        .getGrabbed = (CCharacter_getGrabbed *)core_hero_cpp_CHero_getGrabbed_FUN_004eadf0,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_hero_cpp_CHero_releaseFromGrab_FUN_004eaf20,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_charactr_cpp_CCharacter_doNothing_FUN_00431470,
        .onVictimLost = (CCharacter_onVictimLost *)core_charactr_cpp_CCharacter_doNothing_FUN_00431470,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_scat_cpp_CScat_processDamage_FUN_00541c70,
        .getDeathState = (CCharacter_getDeathState *)core_charactr_cpp_CCharacter_getDeathState_FUN_00431c30,
        .attractActorToward = (CCharacter_attractActorToward *)core_charactr_cpp_CCharacter_attractActorToward_FUN_004314f0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_charactr_cpp_CCharacter_getCarryObjToBodyXForm_FUN_00432be0,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    },
    ._uh = {
        .createDefaultWeapon = (CHero_createDefaultWeapon *)core_scat_cpp_CScat_createDefaultWeapon_FUN_00540d50,
        .drawWeapon = (CHero_drawWeapon *)core_scat_cpp_CScat_drawWeapon_FUN_00541dd0,
        .isWeaponDrawn = (CHero_isWeaponDrawn *)core_scat_cpp_CScat_isWeaponDrawn_FUN_00541dc0,
        .reset = (CHero_reset *)core_hero_cpp_CHero_reset_FUN_004ec570,
        .toggleGoggles = (CHero_toggleGoggles *)core_hero_cpp_CHero_toggleGoggles_FUN_004ec9e0,
        .canReachPickup = (CHero_canReachPickup *)core_hero_cpp_CHero_canReachPickup_FUN_004eade0,
        .doHeroAction = (CHero_doHeroAction *)core_hero_cpp_CHero_doHeroAction_FUN_004ec640,
        .canDoHeroAction = (CHero_canDoHeroAction *)core_hero_cpp_CHero_canDoHeroAction_FUN_004ec950
    }
};
CHero_full_vtable g_CStrangerVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_stranger_cpp_CStranger_setup_FUN_00585670,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_stranger_cpp_CStranger_process_FUN_00585a10,
        .renderOpaque = (CDemonActor_renderOpaque *)core_stranger_cpp_CStranger_renderOpaque_FUN_0058e3c0,
        .renderTransparent = (CDemonActor_renderTransparent *)core_stranger_cpp_CStranger_renderTransparent_FUN_0058e8d0,
        .renderBackground = (CDemonActor_renderBackground *)core_charactr_cpp_CCharacter_renderBackground_FUN_0042f320,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_charactr_cpp_CCharacter_getCollisionType_FUN_004310b0,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_hero_cpp_CHero_isInMotion_FUN_004ec1b0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_stranger_cpp_CStranger_setPositionAndOrientation_FUN_0058a320,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_stranger_cpp_CStranger_drop_FUN_00591de0,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_hero_cpp_CHero_testCylinderCollision_FUN_004eaa70,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_hero_cpp_CHero_testLineIntersection_FUN_004eaab0,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_hero_cpp_CHero_getPathMap_FUN_004ead80,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_stranger_cpp_CStranger_getActorType_FUN_00585260,
        .dtor = (CDemonActor_dtor *)core_stranger_cpp_CStranger_dtor_FUN_00591e60,
        .archive = (CDemonActor_archive *)core_stranger_cpp_CStranger_archive_FUN_0058e240
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_hero_cpp_CHero_kill_FUN_004ec540,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_hero_cpp_CHero_isInvulnerable_FUN_004eadb0,
        .isGrabbable = (CCharacter_isGrabbable *)core_hero_cpp_CHero_isGrabbable_FUN_004ead90,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_hero_cpp_CHero_canBeGrabbed_FUN_004eada0,
        .getGrabbed = (CCharacter_getGrabbed *)core_stranger_cpp_CStranger_getGrabbed_FUN_00591c30,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_hero_cpp_CHero_releaseFromGrab_FUN_004eaf20,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_charactr_cpp_CCharacter_doNothing_FUN_00431470,
        .onVictimLost = (CCharacter_onVictimLost *)core_charactr_cpp_CCharacter_doNothing_FUN_00431470,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_stranger_cpp_CStranger_processDamage_FUN_0058fcb0,
        .getDeathState = (CCharacter_getDeathState *)core_stranger_cpp_CStranger_getDeathState_FUN_00591d50,
        .attractActorToward = (CCharacter_attractActorToward *)core_charactr_cpp_CCharacter_attractActorToward_FUN_004314f0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_stranger_cpp_CStranger_dropCarriedObject_FUN_00591d80,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_stranger_cpp_CStranger_getCarryObjToBodyXForm_FUN_00590690,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    },
    ._uh = {
        .createDefaultWeapon = (CHero_createDefaultWeapon *)core_hero_cpp_CHero_createDefaultWeapon_FUN_004eafd0,
        .drawWeapon = (CHero_drawWeapon *)core_stranger_cpp_CStranger_drawWeapon_FUN_00591bf0,
        .isWeaponDrawn = (CHero_isWeaponDrawn *)core_stranger_cpp_CStranger_isWeaponDrawn_FUN_00591be0,
        .reset = (CHero_reset *)core_stranger_cpp_CStranger_reset_FUN_00591ce0,
        .toggleGoggles = (CHero_toggleGoggles *)core_hero_cpp_CHero_toggleGoggles_FUN_004ec9e0,
        .canReachPickup = (CHero_canReachPickup *)core_hero_cpp_CHero_canReachPickup_FUN_004eade0,
        .doHeroAction = (CHero_doHeroAction *)core_hero_cpp_CHero_doHeroAction_FUN_004ec640,
        .canDoHeroAction = (CHero_canDoHeroAction *)core_hero_cpp_CHero_canDoHeroAction_FUN_004ec950
    }
};
CHero_full_vtable g_CSvetlanaVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_svetlana_cpp_CSvetlana_setup_FUN_00592e90,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_svetlana_cpp_CSvetlana_process_FUN_00593150,
        .renderOpaque = (CDemonActor_renderOpaque *)core_svetlana_cpp_CSvetlana_renderOpaque_FUN_00594340,
        .renderTransparent = (CDemonActor_renderTransparent *)core_charactr_cpp_CCharacter_renderTransparent_FUN_004301e0,
        .renderBackground = (CDemonActor_renderBackground *)core_charactr_cpp_CCharacter_renderBackground_FUN_0042f320,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_charactr_cpp_CCharacter_getCollisionType_FUN_004310b0,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_hero_cpp_CHero_isInMotion_FUN_004ec1b0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_hero_cpp_CHero_testCylinderCollision_FUN_004eaa70,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_hero_cpp_CHero_testLineIntersection_FUN_004eaab0,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_hero_cpp_CHero_getPathMap_FUN_004ead80,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_svetlana_cpp_CSvetlana_getActorType_FUN_00592df0,
        .dtor = (CDemonActor_dtor *)core_svetlana_cpp_CSvetlana_dtor_FUN_00594680,
        .archive = (CDemonActor_archive *)core_svetlana_cpp_CSvetlana_archive_FUN_00594330
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_hero_cpp_CHero_kill_FUN_004ec540,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_hero_cpp_CHero_isInvulnerable_FUN_004eadb0,
        .isGrabbable = (CCharacter_isGrabbable *)core_hero_cpp_CHero_isGrabbable_FUN_004ead90,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_hero_cpp_CHero_canBeGrabbed_FUN_004eada0,
        .getGrabbed = (CCharacter_getGrabbed *)core_svetlana_cpp_CSvetlana_getGrabbed_FUN_00594650,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_hero_cpp_CHero_releaseFromGrab_FUN_004eaf20,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_charactr_cpp_CCharacter_doNothing_FUN_00431470,
        .onVictimLost = (CCharacter_onVictimLost *)core_charactr_cpp_CCharacter_doNothing_FUN_00431470,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_svetlana_cpp_CSvetlana_processDamage_FUN_005944c0,
        .getDeathState = (CCharacter_getDeathState *)core_charactr_cpp_CCharacter_getDeathState_FUN_00431c30,
        .attractActorToward = (CCharacter_attractActorToward *)core_charactr_cpp_CCharacter_attractActorToward_FUN_004314f0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_charactr_cpp_CCharacter_getCarryObjToBodyXForm_FUN_00432be0,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    },
    ._uh = {
        .createDefaultWeapon = (CHero_createDefaultWeapon *)core_hero_cpp_CHero_createDefaultWeapon_FUN_004eafd0,
        .drawWeapon = (CHero_drawWeapon *)core_svetlana_cpp_CSvetlana_drawWeapon_FUN_00594670,
        .isWeaponDrawn = (CHero_isWeaponDrawn *)core_svetlana_cpp_CSvetlana_isWeaponDrawn_FUN_00594660,
        .reset = (CHero_reset *)core_hero_cpp_CHero_reset_FUN_004ec570,
        .toggleGoggles = (CHero_toggleGoggles *)core_hero_cpp_CHero_toggleGoggles_FUN_004ec9e0,
        .canReachPickup = (CHero_canReachPickup *)core_hero_cpp_CHero_canReachPickup_FUN_004eade0,
        .doHeroAction = (CHero_doHeroAction *)core_hero_cpp_CHero_doHeroAction_FUN_004ec640,
        .canDoHeroAction = (CHero_canDoHeroAction *)core_hero_cpp_CHero_canDoHeroAction_FUN_004ec950
    }
};

// CMobster_full_vtable
CMobster_full_vtable g_CMobsterVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_mobster_cpp_CMobster_setup_FUN_0051c910,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_mobster_cpp_CMobster_process_FUN_0051ce40,
        .renderOpaque = (CDemonActor_renderOpaque *)core_charactr_cpp_CCharacter_renderOpaque_FUN_0042f240,
        .renderTransparent = (CDemonActor_renderTransparent *)core_charactr_cpp_CCharacter_renderTransparent_FUN_004301e0,
        .renderBackground = (CDemonActor_renderBackground *)core_enemy_cpp_CEnemy_renderBackground_FUN_004a0fb0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_mobster_cpp_CMobster_getCollisionType_FUN_0051f310,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_mobster_cpp_CMobster_getTargetPoints_FUN_0051f1d0,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_charactr_cpp_CCharacter_isInMotion_FUN_00433cd0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_mobster_cpp_CMobster_getActorType_FUN_0051c7c0,
        .dtor = (CDemonActor_dtor *)core_mobster_cpp_CMobster_dtor_FUN_0051f4b0,
        .archive = (CDemonActor_archive *)core_mobster_cpp_CMobster_archive_FUN_0051eb30
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_charactr_cpp_CCharacter_kill_FUN_0042d5f0,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_charactr_cpp_CCharacter_isInvulnerable_FUN_00432230,
        .isGrabbable = (CCharacter_isGrabbable *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getGrabbed = (CCharacter_getGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_charactr_cpp_CCharacter_releaseFromGrab_FUN_00431440,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_enemy_cpp_CEnemy_releaseVictim_FUN_004a1040,
        .onVictimLost = (CCharacter_onVictimLost *)core_enemy_cpp_CEnemy_onVictimLost_FUN_004a10f0,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_mobster_cpp_CMobster_processDamage_FUN_0051f040,
        .getDeathState = (CCharacter_getDeathState *)core_charactr_cpp_CCharacter_getDeathState_FUN_00431c30,
        .attractActorToward = (CCharacter_attractActorToward *)core_charactr_cpp_CCharacter_attractActorToward_FUN_004314f0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_mobster_cpp_CMobster_getCarryObjToBodyXForm_FUN_0051e2f0,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    },
    ._ue = {.getTargetPoint = (CEnemy_getTargetPoint *)core_enemy_cpp_CEnemy_getTargetPoint_FUN_004a08b0, .updateVictim = (CEnemy_updateVictim *)core_enemy_cpp_CEnemy_updateVictim_FUN_004a0ab0},
    ._um = {.reset = (CMobster_reset *)core_mobster_cpp_CMobster_reset_FUN_0051ec60}
};

// CParticle_vtable
CParticle_vtable g_CShellVTable = {
    .setup = (CParticle_setup *)core_particle_cpp_CParticle_setup_FUN_00532160,
    .process = (CParticle_process *)core_fire_cpp_CShell_process_FUN_004b4190,
    .render = (CParticle_render *)core_fire_cpp_CShell_render_FUN_004b4090,
    .onCollision = (CParticle_onCollision *)core_fire_cpp_CShell_onCollision_FUN_004b4230
};
CParticle_vtable g_CGlassParticleVTable = {
    .setup = (CParticle_setup *)core_particle_cpp_CParticle_setup_FUN_00532160,
    .process = (CParticle_process *)core_fire_cpp_CGlassParticle_process_FUN_004afbf0,
    .render = (CParticle_render *)core_fire_cpp_CGlassParticle_render_FUN_004af9f0,
    .onCollision = (CParticle_onCollision *)core_fire_cpp_CGlassParticle_onCollision_FUN_004afc60
};
CParticle_vtable g_CRockVTable = {
    .setup = (CParticle_setup *)core_particle_cpp_CParticle_setup_FUN_00532160,
    .process = (CParticle_process *)core_fire_cpp_CRock_process_FUN_004aefc0,
    .render = (CParticle_render *)core_fire_cpp_CRock_render_FUN_004af040,
    .onCollision = (CParticle_onCollision *)core_fire_cpp_CSpark_onCollision_FUN_004ad850
};
CParticle_vtable g_CFireballVTable = {
    .setup = (CParticle_setup *)core_particle_cpp_CParticle_setup_FUN_00532160,
    .process = (CParticle_process *)core_fire_cpp_CFireball_process_FUN_004ae300,
    .render = (CParticle_render *)core_fire_cpp_CFireball_render_FUN_004ae640,
    .onCollision = (CParticle_onCollision *)core_fire_cpp_CFireball_onCollision_FUN_004aee60
};
CParticle_vtable g_CSparkVTable = {
    .setup = (CParticle_setup *)core_particle_cpp_CParticle_setup_FUN_00532160,
    .process = (CParticle_process *)core_fire_cpp_CSpark_process_FUN_004acf50,
    .render = (CParticle_render *)core_fire_cpp_CSpark_render_FUN_004ad140,
    .onCollision = (CParticle_onCollision *)core_fire_cpp_CSpark_onCollision_FUN_004ad850
};
CParticle_vtable g_CBloodParticleVTable = {
    .setup = (CParticle_setup *)core_particle_cpp_CParticle_setup_FUN_00532160,
    .process = (CParticle_process *)core_particle_cpp_CParticle_process_FUN_00532250,
    .render = (CParticle_render *)core_gore_cpp_CBloodParticle_render_FUN_004e3f40,
    .onCollision = (CParticle_onCollision *)core_gore_cpp_CBloodParticle_onCollision_FUN_004e4730
};
CParticle_vtable g_CParticle_vtable_006045e0 = {
    .setup = (CParticle_setup *)core_particle_cpp_CParticle_setup_FUN_00532160,
    .process = (CParticle_process *)core_particle_cpp_CParticle_process_FUN_00532250,
    .render = (CParticle_render *)core_particle_cpp_CParticle_render_FUN_005326d0,
    .onCollision = (CParticle_onCollision *)core_particle_cpp_CParticle_onCollision_FUN_00532700
};

// CPod_vtable
CPod_vtable g_CPod_vtable_00604a34 = {
    .dtor = (void *)engine_pod_cpp_CPod_dtor_FUN_0053c5f0,
    .load = (CPod_load *)0x0053C620,
    .findFile = (CPod_findFile *)engine_pod_cpp_CPod_findFile_FUN_0053cf50,
    .mount = (CPod_mount *)engine_pod_cpp_CPod_mount_FUN_0053c650,
    .dismount = (CPod_dismount *)engine_pod_cpp_CPod_dismount_FUN_0053c800,
    .remount = (CPod_remount *)engine_pod_cpp_CPod_remount_FUN_0053c750
};

// CQuaternion4f
CQuaternion4f g_IdentityQuaternion = {
    .w = 1.0f,
    .x = 0.0f,
    .y = 0.0f,
    .z = 0.0f
};

// CSmiley_full_vtable
CSmiley_full_vtable g_CSmileyVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_smiley_cpp_CSmiley_setup_FUN_0056bef0,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_charactr_cpp_CCharacter_markResourcesInUse_FUN_0042c7a0,
        .releaseResources = (CDemonActor_releaseResources *)core_charactr_cpp_CCharacter_releaseResources_FUN_0042c7d0,
        .process = (CDemonActor_process *)core_smiley_cpp_CSmiley_process_FUN_0056c220,
        .renderOpaque = (CDemonActor_renderOpaque *)core_charactr_cpp_CCharacter_renderOpaque_FUN_0042f240,
        .renderTransparent = (CDemonActor_renderTransparent *)core_charactr_cpp_CCharacter_renderTransparent_FUN_004301e0,
        .renderBackground = (CDemonActor_renderBackground *)core_enemy_cpp_CEnemy_renderBackground_FUN_004a0fb0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_charactr_cpp_CCharacter_getBoundingBox_FUN_00430c10,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_smiley_cpp_CSmiley_getCollisionType_FUN_0056d3e0,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_smiley_cpp_CSmiley_getTargetPoints_FUN_0056d200,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_charactr_cpp_CCharacter_isInMotion_FUN_00433cd0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_charactr_cpp_CCharacter_setPositionAndOrientation_FUN_0042cbe0,
        .onPickup = (CDemonActor_onPickup *)core_actor_cpp_CDemonActor_onPickup_FUN_00409d10,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .pickup = (CDemonActor_pickup *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .onDropped = (CDemonActor_onDropped *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .drop = (CDemonActor_drop *)core_charactr_cpp_CCharacter_drop_FUN_00431490,
        .getCarrier = (CDemonActor_getCarrier *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_charactr_cpp_CCharacter_spawnFlies_FUN_00433e50,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_charactr_cpp_CCharacter_onLaserHit_FUN_00431160,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_charactr_cpp_CCharacter_calculateChecksum_FUN_00433c60,
        .getActorType = (CDemonActor_getActorType *)core_smiley_cpp_CSmiley_getActorType_FUN_0056be40,
        .dtor = (CDemonActor_dtor *)core_smiley_cpp_CSmiley_dtor_FUN_0056d400,
        .archive = (CDemonActor_archive *)core_smiley_cpp_CSmiley_archive_FUN_0056cd90
    },
    ._uc = {
        .applyDamage = (CCharacter_applyDamage *)core_charactr_cpp_CCharacter_applyDamage_FUN_0042d6a0,
        .kill = (CCharacter_kill *)core_charactr_cpp_CCharacter_kill_FUN_0042d5f0,
        .isInvulnerable = (CCharacter_isInvulnerable *)core_charactr_cpp_CCharacter_isInvulnerable_FUN_00432230,
        .isGrabbable = (CCharacter_isGrabbable *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .canBeGrabbed = (CCharacter_canBeGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getGrabbed = (CCharacter_getGrabbed *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .releaseFromGrab = (CCharacter_releaseFromGrab *)core_charactr_cpp_CCharacter_releaseFromGrab_FUN_00431440,
        .getGrabber = (CCharacter_getGrabber *)core_charactr_cpp_CCharacter_getGrabber_FUN_00431480,
        .releaseVictim = (CCharacter_releaseVictim *)core_enemy_cpp_CEnemy_releaseVictim_FUN_004a1040,
        .onVictimLost = (CCharacter_onVictimLost *)core_enemy_cpp_CEnemy_onVictimLost_FUN_004a10f0,
        .checkCylinderCollisionWorld = (CCharacter_checkCylinderCollisionWorld *)core_charactr_cpp_CCharacter_checkCylinderCollisionWorld_FUN_00431620,
        .testDamageLine = (CCharacter_testDamageLine *)core_charactr_cpp_CCharacter_testDamageLine_FUN_004316b0,
        .processDamage = (CCharacter_processDamage *)core_smiley_cpp_CSmiley_processDamage_FUN_0056d0f0,
        .getDeathState = (CCharacter_getDeathState *)core_charactr_cpp_CCharacter_getDeathState_FUN_00431c30,
        .attractActorToward = (CCharacter_attractActorToward *)core_smiley_cpp_CSmiley_attractActorToward_FUN_0056ccc0,
        .canBeAttracted = (CCharacter_canBeAttracted *)core_charactr_cpp_CCharacter_isGrabbable_FUN_00431430,
        .getPartDominantBone = (CCharacter_getPartDominantBone *)core_charactr_cpp_CCharacter_getPartDominantBone_FUN_0042f390,
        .setDoorTarget = (CCharacter_setDoorTarget *)core_charactr_cpp_CCharacter_setDoorTarget_FUN_00432550,
        .clearDoorTarget = (CCharacter_clearDoorTarget *)core_charactr_cpp_CCharacter_clearDoorTarget_FUN_00432560,
        .hasNoDoorTarget = (CCharacter_hasNoDoorTarget *)core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590,
        .dropCarriedObject = (CCharacter_dropCarriedObject *)core_charactr_cpp_CCharacter_dropCarriedObject_FUN_00432820,
        .getCarryObjToBodyXForm = (CCharacter_getCarryObjToBodyXForm *)core_charactr_cpp_CCharacter_getCarryObjToBodyXForm_FUN_00432be0,
        .setWalkTarget = (CCharacter_setWalkTarget *)core_charactr_cpp_CCharacter_setWalkTarget_FUN_00432050,
        .setWalkTargetImmediate = (CCharacter_setWalkTargetImmediate *)core_charactr_cpp_CCharacter_setWalkTargetImmediate_FUN_004321a0,
        .setWalkTimeout = (CCharacter_setWalkTimeout *)core_charactr_cpp_CCharacter_setWalkTimeout_FUN_004321f0,
        .isWalkComplete = (CCharacter_isWalkComplete *)core_charactr_cpp_CCharacter_isWalkComplete_FUN_00432200
    },
    ._ue = {.getTargetPoint = (CEnemy_getTargetPoint *)core_enemy_cpp_CEnemy_getTargetPoint_FUN_004a08b0, .updateVictim = (CEnemy_updateVictim *)core_enemy_cpp_CEnemy_updateVictim_FUN_004a0ab0},
    ._us = {.reset = (CSmiley_reset *)core_smiley_cpp_CSmiley_reset_FUN_0056cdf0}
};

// CSoundDeviceBasic_vtable
CSoundDeviceBasic_vtable g_CWavInDeviceVTable = {
    .close = (CSoundDevice_close *)sound_sndwav_cpp_CWavInDevice_close_FUN_0057ac70,
    .start = (CSoundDevice_start *)sound_sndwav_cpp_CWavInDevice_start_FUN_0057ad20,
    .reset = (CSoundDevice_reset *)sound_sndwav_cpp_CWavInDevice_reset_FUN_0057ae10,
    .setMode = (CSoundDevice_setMode *)sound_sndwav_cpp_CWavInDevice_setMode_FUN_0057ae70,
    .poll = (CSoundDevice_poll *)sound_sndwav_cpp_CWavInDevice_poll_FUN_0057b1e0
};

// CSoundDeviceFull_vtable
CSoundDeviceFull_vtable g_CDirectSoundDeviceVTable = {
    .close = (CSoundDevice_close *)sound_snddx_cpp_CDirectSoundDevice_close_FUN_00577a90,
    .start = (CSoundDevice_start *)sound_snddx_cpp_CDirectSoundDevice_start_FUN_00577b60,
    .reset = (CSoundDevice_reset *)sound_snddx_cpp_CDirectSoundDevice_reset_FUN_00577cd0,
    .setMode = (CSoundDevice_setMode *)sound_snddx_cpp_CDirectSoundDevice_setMode_FUN_00577f90,
    .poll = (CSoundDevice_pollPlayback *)sound_snddx_cpp_CDirectSoundDevice_poll_FUN_005784b0,
    .hasHardware3D = (CSoundDevice_hasHardware3D *)sound_snddx_cpp_CDirectSoundDevice_hasHardware3D_FUN_00578590,
    .commitDeferredSettings = (CSoundDevice_commitDeferredSettings *)sound_snddx_cpp_CDirectSoundDevice_commitDeferredSettings_FUN_0057a230,
    .set3DListenerPos = (CSoundDevice_set3DListenerPos *)sound_snddx_cpp_CDirectSoundDevice_set3DListenerPos_FUN_00578640,
    .set3DListenerOrient = (CSoundDevice_set3DListenerOrient *)sound_snddx_cpp_CDirectSoundDevice_set3DListenerOrient_FUN_00578680,
    .set3DListenerVelocity = (CSoundDevice_set3DListenerVelocity *)sound_snddx_cpp_CDirectSoundDevice_set3DListenerVelocity_FUN_005786b0,
    .set3DListenerDistanceFactor = (CSoundDevice_set3DListenerDistanceFactor *)sound_snddx_cpp_CDirectSoundDevice_set3DListenerDistanceFactor_FUN_005786e0,
    .setReverb = (CSoundDevice_setReverb *)sound_snddx_cpp_CDirectSoundDevice_setReverb_FUN_0057a1e0,
    .allocateSample = (CSoundDevice_allocateSample *)sound_snddx_cpp_CDirectSoundDevice_allocateSample_FUN_00578710,
    .freeSample = (CSoundDevice_freeSample *)sound_snddx_cpp_CDirectSoundDevice_freeSample_FUN_00578a20,
    .lockSample = (CSoundDevice_lockSample *)sound_snddx_cpp_CDirectSoundDevice_lockSample_FUN_00578a80,
    .unlockSample = (CSoundDevice_unlockSample *)sound_snddx_cpp_CDirectSoundDevice_unlockSample_FUN_00578be0,
    .allocateSfx = (CSoundDevice_allocateSfx *)sound_snddx_cpp_CDirectSoundDevice_allocateSfx_FUN_00578cc0,
    .applySfxChanges = (CSoundDevice_applySfxChanges *)sound_snddx_cpp_CDirectSoundDevice_applySfxChanges_FUN_00578f80,
    .getSfxPlaybackPos = (CSoundDevice_getSfxPlaybackPos *)sound_snddx_cpp_CDirectSoundDevice_getSfxPlaybackPos_FUN_005799b0,
    .startSfx = (CSoundDevice_startSfx *)sound_snddx_cpp_CDirectSoundDevice_startSfx_FUN_00579ad0,
    .killSfx = (CSoundDevice_killSfx *)sound_snddx_cpp_CDirectSoundDevice_killSfx_FUN_00579f30,
    .isSfxPlaying = (CSoundDevice_isSfxPlaying *)sound_snddx_cpp_CDirectSoundDevice_isSfxPlaying_FUN_00579900
};
CSoundDeviceFull_vtable g_CWavOutDeviceVTable = {
    .close = (CSoundDevice_close *)sound_sndwav_cpp_CWavOutDevice_close_FUN_0057a740,
    .start = (CSoundDevice_start *)sound_sndwav_cpp_CWavOutDevice_start_FUN_0057a7f0,
    .reset = (CSoundDevice_reset *)sound_sndwav_cpp_CWavOutDevice_reset_FUN_0057a8c0,
    .setMode = (CSoundDevice_setMode *)sound_sndwav_cpp_CWavOutDevice_setMode_FUN_0057a930,
    .poll = (CSoundDevice_pollPlayback *)sound_sndwav_cpp_CWavOutDevice_poll_FUN_0057ab10,
    .hasHardware3D = (CSoundDevice_hasHardware3D *)sound_sndwav_cpp_CWavOutDevice_hasHardware3D_FUN_0057b550,
    .commitDeferredSettings = (CSoundDevice_commitDeferredSettings *)sound_sndwav_cpp_CWavOutDevice_commitDeferredSettings_FUN_0057b560,
    .set3DListenerPos = (CSoundDevice_set3DListenerPos *)sound_sndwav_cpp_CWavOutDevice_set3DListenerPos_FUN_0057b570,
    .set3DListenerOrient = (CSoundDevice_set3DListenerOrient *)sound_sndwav_cpp_CWavOutDevice_set3DListenerOrient_FUN_0057b580,
    .set3DListenerVelocity = (CSoundDevice_set3DListenerVelocity *)sound_sndwav_cpp_CWavOutDevice_set3DListenerVelocity_FUN_0057b590,
    .set3DListenerDistanceFactor = (CSoundDevice_set3DListenerDistanceFactor *)sound_sndwav_cpp_CWavOutDevice_set3DListenerDistanceFactor_FUN_0057b5a0,
    .setReverb = (CSoundDevice_setReverb *)sound_sndwav_cpp_CWavOutDevice_setReverb_FUN_0057b5b0,
    .allocateSample = (CSoundDevice_allocateSample *)sound_sndwav_cpp_CWavOutDevice_allocateSample_FUN_0057b5c0,
    .freeSample = (CSoundDevice_freeSample *)sound_sndwav_cpp_CWavOutDevice_freeSample_FUN_0057b5d0,
    .lockSample = (CSoundDevice_lockSample *)sound_sndwav_cpp_CWavOutDevice_lockSample_FUN_0057b5e0,
    .unlockSample = (CSoundDevice_unlockSample *)sound_sndwav_cpp_CWavOutDevice_unlockSample_FUN_0057b5f0,
    .allocateSfx = (CSoundDevice_allocateSfx *)sound_sndwav_cpp_CWavOutDevice_allocateSfx_FUN_0057b600,
    .applySfxChanges = (CSoundDevice_applySfxChanges *)sound_sndwav_cpp_CWavOutDevice_applySfxChanges_FUN_0057b610,
    .getSfxPlaybackPos = (CSoundDevice_getSfxPlaybackPos *)sound_sndwav_cpp_CWavOutDevice_getSfxPlaybackPos_FUN_0057b620,
    .startSfx = (CSoundDevice_startSfx *)sound_sndwav_cpp_CWavOutDevice_startSfx_FUN_0057b640,
    .killSfx = (CSoundDevice_killSfx *)sound_sndwav_cpp_CWavOutDevice_killSfx_FUN_0057b650,
    .isSfxPlaying = (CSoundDevice_isSfxPlaying *)sound_sndwav_cpp_CWavOutDevice_isSfxPlaying_FUN_0057b660
};

// CWeapon_full_vtable
CWeapon_full_vtable g_CFlameThrowerVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_weapon_cpp_CWeapon_setup_FUN_005ad640,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
        .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
        .process = (CDemonActor_process *)core_flamegun_cpp_CFlameThrower_process_FUN_004b9710,
        .renderOpaque = (CDemonActor_renderOpaque *)core_weapon_cpp_CWeapon_renderOpaque_FUN_005ad680,
        .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
        .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_weapon_cpp_CWeapon_getBoundingBox_FUN_005ad730,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_weapon_cpp_CWeapon_getCollisionType_FUN_005ad990,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
        .onPickup = (CDemonActor_onPickup *)core_weapon_cpp_CWeapon_onPickup_FUN_005add60,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_weapon_cpp_CWeapon_canPickup_FUN_005ad9a0,
        .pickup = (CDemonActor_pickup *)core_weapon_cpp_CWeapon_pickup_FUN_005ada50,
        .onDropped = (CDemonActor_onDropped *)core_weapon_cpp_CWeapon_onDropped_FUN_005ada60,
        .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .getCarrier = (CDemonActor_getCarrier *)core_weapon_cpp_CWeapon_getCarrier_FUN_005adb10,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
        .getActorType = (CDemonActor_getActorType *)core_flamegun_cpp_CFlameThrower_getActorType_FUN_004b95b0,
        .dtor = (CDemonActor_dtor *)core_flamegun_cpp_CFlameThrower_dtor_FUN_004b9860,
        .archive = (CDemonActor_archive *)core_weapon_cpp_CWeapon_archive_FUN_005ad8b0
    },
    ._uw = {
        .onFired = (CWeapon_onFired *)core_weapon_cpp_CWeapon_onFired_FUN_005adfc0,
        .setWeaponState = (CWeapon_setWeaponState *)core_weapon_cpp_CWeapon_setWeaponState_FUN_005add50,
        .getMuzzlePoint = (CWeapon_getMuzzlePoint *)core_weapon_cpp_CWeapon_getMuzzlePoint_FUN_005add80,
        .fire = (CWeapon_fire *)core_flamegun_cpp_CFlameThrower_fire_FUN_004b9660,
        .isReadyToFire = (CWeapon_isReadyToFire *)core_weapon_cpp_CWeapon_isReadyToFire_FUN_005ade10,
        .getDamage = (CWeapon_getDamage *)core_flamegun_cpp_CFlameThrower_getDamage_FUN_004b9810,
        .renderAimBeam = (CWeapon_renderAimBeam *)core_flamegun_cpp_CFlameThrower_renderAimBeam_FUN_004b9830,
        .updateLighting = (CWeapon_updateLighting *)core_weapon_cpp_CWeapon_updateLighting_FUN_005adb20
    }
};
CWeapon_full_vtable g_CFlashlightVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_weapon_cpp_CWeapon_setup_FUN_005ad640,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
        .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
        .process = (CDemonActor_process *)core_weapon_cpp_CWeapon_process_FUN_005ad770,
        .renderOpaque = (CDemonActor_renderOpaque *)core_weapon_cpp_CWeapon_renderOpaque_FUN_005ad680,
        .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
        .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_weapon_cpp_CWeapon_getBoundingBox_FUN_005ad730,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_weapon_cpp_CWeapon_getCollisionType_FUN_005ad990,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
        .onPickup = (CDemonActor_onPickup *)core_weapon_cpp_CWeapon_onPickup_FUN_005add60,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_weapon_cpp_CWeapon_canPickup_FUN_005ad9a0,
        .pickup = (CDemonActor_pickup *)core_weapon_cpp_CWeapon_pickup_FUN_005ada50,
        .onDropped = (CDemonActor_onDropped *)core_weapon_cpp_CWeapon_onDropped_FUN_005ada60,
        .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .getCarrier = (CDemonActor_getCarrier *)core_weapon_cpp_CWeapon_getCarrier_FUN_005adb10,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
        .getActorType = (CDemonActor_getActorType *)core_flashlit_cpp_CFlashlight_getActorType_FUN_004b9900,
        .dtor = (CDemonActor_dtor *)core_flashlit_cpp_CFlashlight_dtor_FUN_004b9a60,
        .archive = (CDemonActor_archive *)core_weapon_cpp_CWeapon_archive_FUN_005ad8b0
    },
    ._uw = {
        .onFired = (CWeapon_onFired *)core_weapon_cpp_CWeapon_onFired_FUN_005adfc0,
        .setWeaponState = (CWeapon_setWeaponState *)core_weapon_cpp_CWeapon_setWeaponState_FUN_005add50,
        .getMuzzlePoint = (CWeapon_getMuzzlePoint *)core_flashlit_cpp_CFlashlight_getMuzzlePoint_FUN_004b99c0,
        .fire = (CWeapon_fire *)core_flashlit_cpp_CFlashlight_fire_FUN_004b9990,
        .isReadyToFire = (CWeapon_isReadyToFire *)core_weapon_cpp_CWeapon_isReadyToFire_FUN_005ade10,
        .getDamage = (CWeapon_getDamage *)core_flashlit_cpp_CFlashlight_getDamage_FUN_004b99b0,
        .renderAimBeam = (CWeapon_renderAimBeam *)core_flashlit_cpp_CFlashlight_renderAimBeam_FUN_004b99a0,
        .updateLighting = (CWeapon_updateLighting *)core_weapon_cpp_CWeapon_updateLighting_FUN_005adb20
    }
};
CWeapon_full_vtable g_CGunVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_weapon_cpp_CWeapon_setup_FUN_005ad640,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
        .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
        .process = (CDemonActor_process *)core_weapon_cpp_CWeapon_process_FUN_005ad770,
        .renderOpaque = (CDemonActor_renderOpaque *)core_weapon_cpp_CWeapon_renderOpaque_FUN_005ad680,
        .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
        .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_weapon_cpp_CWeapon_getBoundingBox_FUN_005ad730,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_weapon_cpp_CWeapon_getCollisionType_FUN_005ad990,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
        .onPickup = (CDemonActor_onPickup *)core_weapon_cpp_CWeapon_onPickup_FUN_005add60,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_weapon_cpp_CWeapon_canPickup_FUN_005ad9a0,
        .pickup = (CDemonActor_pickup *)core_weapon_cpp_CWeapon_pickup_FUN_005ada50,
        .onDropped = (CDemonActor_onDropped *)core_weapon_cpp_CWeapon_onDropped_FUN_005ada60,
        .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .getCarrier = (CDemonActor_getCarrier *)core_weapon_cpp_CWeapon_getCarrier_FUN_005adb10,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
        .getActorType = (CDemonActor_getActorType *)core_gun_cpp_CGun_getActorType_FUN_004e85c0,
        .dtor = (CDemonActor_dtor *)core_gun_cpp_CGun_dtor_FUN_004e8f70,
        .archive = (CDemonActor_archive *)core_weapon_cpp_CWeapon_archive_FUN_005ad8b0
    },
    ._uw = {
        .onFired = (CWeapon_onFired *)core_weapon_cpp_CWeapon_onFired_FUN_005adfc0,
        .setWeaponState = (CWeapon_setWeaponState *)core_weapon_cpp_CWeapon_setWeaponState_FUN_005add50,
        .getMuzzlePoint = (CWeapon_getMuzzlePoint *)core_weapon_cpp_CWeapon_getMuzzlePoint_FUN_005add80,
        .fire = (CWeapon_fire *)core_gun_cpp_CGun_fire_FUN_004e8630,
        .isReadyToFire = (CWeapon_isReadyToFire *)core_weapon_cpp_CWeapon_isReadyToFire_FUN_005ade10,
        .getDamage = (CWeapon_getDamage *)core_gun_cpp_CGun_getDamage_FUN_004e8ef0,
        .renderAimBeam = (CWeapon_renderAimBeam *)core_weapon_cpp_CWeapon_renderAimBeam_FUN_005adf90,
        .updateLighting = (CWeapon_updateLighting *)core_weapon_cpp_CWeapon_updateLighting_FUN_005adb20
    }
};
CWeapon_full_vtable g_CLightGunVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_weapon_cpp_CWeapon_setup_FUN_005ad640,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
        .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
        .process = (CDemonActor_process *)core_lightgun_cpp_CLightGun_process_FUN_00500d20,
        .renderOpaque = (CDemonActor_renderOpaque *)core_weapon_cpp_CWeapon_renderOpaque_FUN_005ad680,
        .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
        .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_weapon_cpp_CWeapon_getBoundingBox_FUN_005ad730,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_weapon_cpp_CWeapon_getCollisionType_FUN_005ad990,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
        .onPickup = (CDemonActor_onPickup *)core_weapon_cpp_CWeapon_onPickup_FUN_005add60,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_weapon_cpp_CWeapon_canPickup_FUN_005ad9a0,
        .pickup = (CDemonActor_pickup *)core_weapon_cpp_CWeapon_pickup_FUN_005ada50,
        .onDropped = (CDemonActor_onDropped *)core_weapon_cpp_CWeapon_onDropped_FUN_005ada60,
        .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .getCarrier = (CDemonActor_getCarrier *)core_weapon_cpp_CWeapon_getCarrier_FUN_005adb10,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
        .getActorType = (CDemonActor_getActorType *)core_lightgun_cpp_CLightGun_getActorType_FUN_004ffea0,
        .dtor = (CDemonActor_dtor *)core_lightgun_cpp_CLightGun_dtor_FUN_00501560,
        .archive = (CDemonActor_archive *)core_weapon_cpp_CWeapon_archive_FUN_005ad8b0
    },
    ._uw = {
        .onFired = (CWeapon_onFired *)core_weapon_cpp_CWeapon_onFired_FUN_005adfc0,
        .setWeaponState = (CWeapon_setWeaponState *)core_weapon_cpp_CWeapon_setWeaponState_FUN_005add50,
        .getMuzzlePoint = (CWeapon_getMuzzlePoint *)core_lightgun_cpp_CLightGun_getMuzzlePoint_FUN_00500160,
        .fire = (CWeapon_fire *)core_lightgun_cpp_CLightGun_fire_FUN_00500310,
        .isReadyToFire = (CWeapon_isReadyToFire *)core_weapon_cpp_CWeapon_isReadyToFire_FUN_005ade10,
        .getDamage = (CWeapon_getDamage *)core_lightgun_cpp_CLightGun_getDamage_FUN_00500f20,
        .renderAimBeam = (CWeapon_renderAimBeam *)core_lightgun_cpp_CLightGun_renderAimBeam_FUN_00500f90,
        .updateLighting = (CWeapon_updateLighting *)core_weapon_cpp_CWeapon_updateLighting_FUN_005adb20
    }
};
CWeapon_full_vtable g_CLightPisVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_weapon_cpp_CWeapon_setup_FUN_005ad640,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
        .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
        .process = (CDemonActor_process *)core_lightpis_cpp_CLightPis_process_FUN_00502480,
        .renderOpaque = (CDemonActor_renderOpaque *)core_weapon_cpp_CWeapon_renderOpaque_FUN_005ad680,
        .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
        .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_weapon_cpp_CWeapon_getBoundingBox_FUN_005ad730,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_weapon_cpp_CWeapon_getCollisionType_FUN_005ad990,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
        .onPickup = (CDemonActor_onPickup *)core_weapon_cpp_CWeapon_onPickup_FUN_005add60,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_weapon_cpp_CWeapon_canPickup_FUN_005ad9a0,
        .pickup = (CDemonActor_pickup *)core_weapon_cpp_CWeapon_pickup_FUN_005ada50,
        .onDropped = (CDemonActor_onDropped *)core_weapon_cpp_CWeapon_onDropped_FUN_005ada60,
        .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .getCarrier = (CDemonActor_getCarrier *)core_weapon_cpp_CWeapon_getCarrier_FUN_005adb10,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
        .getActorType = (CDemonActor_getActorType *)core_lightpis_cpp_CLightPis_getActorType_FUN_00501600,
        .dtor = (CDemonActor_dtor *)core_lightpis_cpp_CLightPis_dtor_FUN_00502cc0,
        .archive = (CDemonActor_archive *)core_weapon_cpp_CWeapon_archive_FUN_005ad8b0
    },
    ._uw = {
        .onFired = (CWeapon_onFired *)core_weapon_cpp_CWeapon_onFired_FUN_005adfc0,
        .setWeaponState = (CWeapon_setWeaponState *)core_weapon_cpp_CWeapon_setWeaponState_FUN_005add50,
        .getMuzzlePoint = (CWeapon_getMuzzlePoint *)core_lightpis_cpp_CLightPis_getMuzzlePoint_FUN_005018c0,
        .fire = (CWeapon_fire *)core_lightpis_cpp_CLightPis_fire_FUN_00501a70,
        .isReadyToFire = (CWeapon_isReadyToFire *)core_weapon_cpp_CWeapon_isReadyToFire_FUN_005ade10,
        .getDamage = (CWeapon_getDamage *)core_lightpis_cpp_CLightPis_getDamage_FUN_00502680,
        .renderAimBeam = (CWeapon_renderAimBeam *)core_lightpis_cpp_CLightPis_renderAimBeam_FUN_005026f0,
        .updateLighting = (CWeapon_updateLighting *)core_weapon_cpp_CWeapon_updateLighting_FUN_005adb20
    }
};
CWeapon_full_vtable g_CMeleeVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_weapon_cpp_CWeapon_setup_FUN_005ad640,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
        .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
        .process = (CDemonActor_process *)core_melee_cpp_CMelee_process_FUN_005099a0,
        .renderOpaque = (CDemonActor_renderOpaque *)core_weapon_cpp_CWeapon_renderOpaque_FUN_005ad680,
        .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
        .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_weapon_cpp_CWeapon_getBoundingBox_FUN_005ad730,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_weapon_cpp_CWeapon_getCollisionType_FUN_005ad990,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
        .onPickup = (CDemonActor_onPickup *)core_weapon_cpp_CWeapon_onPickup_FUN_005add60,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_melee_cpp_CMelee_getAllowedMeleeAttackTypes_FUN_00509860,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_melee_cpp_CMelee_fillAttackDamageInfo_FUN_00509870,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_melee_cpp_CMelee_playAttackHitEffects_FUN_005098d0,
        .canPickup = (CDemonActor_canPickup *)core_melee_cpp_CMelee_canPickup_FUN_00509830,
        .pickup = (CDemonActor_pickup *)core_weapon_cpp_CWeapon_pickup_FUN_005ada50,
        .onDropped = (CDemonActor_onDropped *)core_weapon_cpp_CWeapon_onDropped_FUN_005ada60,
        .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .getCarrier = (CDemonActor_getCarrier *)core_weapon_cpp_CWeapon_getCarrier_FUN_005adb10,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
        .getActorType = (CDemonActor_getActorType *)core_melee_cpp_CMelee_getActorType_FUN_00509540,
        .dtor = (CDemonActor_dtor *)core_melee_cpp_CMelee_dtor_FUN_00509a90,
        .archive = (CDemonActor_archive *)core_melee_cpp_CMelee_archive_FUN_005096a0
    },
    ._uw = {
        .onFired = (CWeapon_onFired *)core_weapon_cpp_CWeapon_onFired_FUN_005adfc0,
        .setWeaponState = (CWeapon_setWeaponState *)core_melee_cpp_CMelee_setWeaponState_FUN_00509a70,
        .getMuzzlePoint = (CWeapon_getMuzzlePoint *)core_weapon_cpp_CWeapon_getMuzzlePoint_FUN_005add80,
        .fire = (CWeapon_fire *)core_melee_cpp_CMelee_fire_FUN_005097c0,
        .isReadyToFire = (CWeapon_isReadyToFire *)core_weapon_cpp_CWeapon_isReadyToFire_FUN_005ade10,
        .getDamage = (CWeapon_getDamage *)core_melee_cpp_CMelee_getDamage_FUN_005097f0,
        .renderAimBeam = (CWeapon_renderAimBeam *)core_melee_cpp_CMelee_renderAimBeam_FUN_00509820,
        .updateLighting = (CWeapon_updateLighting *)core_weapon_cpp_CWeapon_updateLighting_FUN_005adb20
    }
};
CWeapon_full_vtable g_CRifleVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_weapon_cpp_CWeapon_setup_FUN_005ad640,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
        .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
        .process = (CDemonActor_process *)core_rifle_cpp_CRifle_process_FUN_00540060,
        .renderOpaque = (CDemonActor_renderOpaque *)core_weapon_cpp_CWeapon_renderOpaque_FUN_005ad680,
        .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
        .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_weapon_cpp_CWeapon_getBoundingBox_FUN_005ad730,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_weapon_cpp_CWeapon_getCollisionType_FUN_005ad990,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
        .onPickup = (CDemonActor_onPickup *)core_weapon_cpp_CWeapon_onPickup_FUN_005add60,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_weapon_cpp_CWeapon_canPickup_FUN_005ad9a0,
        .pickup = (CDemonActor_pickup *)core_weapon_cpp_CWeapon_pickup_FUN_005ada50,
        .onDropped = (CDemonActor_onDropped *)core_weapon_cpp_CWeapon_onDropped_FUN_005ada60,
        .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .getCarrier = (CDemonActor_getCarrier *)core_weapon_cpp_CWeapon_getCarrier_FUN_005adb10,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
        .getActorType = (CDemonActor_getActorType *)core_rifle_cpp_CRifle_getActorType_FUN_0053ff10,
        .dtor = (CDemonActor_dtor *)core_rifle_cpp_CRifle_dtor_FUN_005409c0,
        .archive = (CDemonActor_archive *)core_weapon_cpp_CWeapon_archive_FUN_005ad8b0
    },
    ._uw = {
        .onFired = (CWeapon_onFired *)core_rifle_cpp_CRifle_onFired_FUN_005407e0,
        .setWeaponState = (CWeapon_setWeaponState *)core_weapon_cpp_CWeapon_setWeaponState_FUN_005add50,
        .getMuzzlePoint = (CWeapon_getMuzzlePoint *)core_rifle_cpp_CRifle_getMuzzlePoint_FUN_0053ffb0,
        .fire = (CWeapon_fire *)core_rifle_cpp_CRifle_fire_FUN_00540080,
        .isReadyToFire = (CWeapon_isReadyToFire *)core_weapon_cpp_CWeapon_isReadyToFire_FUN_005ade10,
        .getDamage = (CWeapon_getDamage *)core_rifle_cpp_CRifle_getDamage_FUN_00540930,
        .renderAimBeam = (CWeapon_renderAimBeam *)core_rifle_cpp_CRifle_renderAimBeam_FUN_005409b0,
        .updateLighting = (CWeapon_updateLighting *)core_weapon_cpp_CWeapon_updateLighting_FUN_005adb20
    }
};
CWeapon_full_vtable g_CShotgunVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_weapon_cpp_CWeapon_setup_FUN_005ad640,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
        .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
        .process = (CDemonActor_process *)core_shotgun_cpp_CShotgun_process_FUN_00561650,
        .renderOpaque = (CDemonActor_renderOpaque *)core_weapon_cpp_CWeapon_renderOpaque_FUN_005ad680,
        .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
        .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_weapon_cpp_CWeapon_getBoundingBox_FUN_005ad730,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_weapon_cpp_CWeapon_getCollisionType_FUN_005ad990,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
        .onPickup = (CDemonActor_onPickup *)core_weapon_cpp_CWeapon_onPickup_FUN_005add60,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_weapon_cpp_CWeapon_canPickup_FUN_005ad9a0,
        .pickup = (CDemonActor_pickup *)core_weapon_cpp_CWeapon_pickup_FUN_005ada50,
        .onDropped = (CDemonActor_onDropped *)core_weapon_cpp_CWeapon_onDropped_FUN_005ada60,
        .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .getCarrier = (CDemonActor_getCarrier *)core_weapon_cpp_CWeapon_getCarrier_FUN_005adb10,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
        .getActorType = (CDemonActor_getActorType *)core_shotgun_cpp_CShotgun_getActorType_FUN_005615b0,
        .dtor = (CDemonActor_dtor *)core_shotgun_cpp_CShotgun_dtor_FUN_00562360,
        .archive = (CDemonActor_archive *)core_weapon_cpp_CWeapon_archive_FUN_005ad8b0
    },
    ._uw = {
        .onFired = (CWeapon_onFired *)core_shotgun_cpp_CShotgun_onFired_FUN_00561f80,
        .setWeaponState = (CWeapon_setWeaponState *)core_weapon_cpp_CWeapon_setWeaponState_FUN_005add50,
        .getMuzzlePoint = (CWeapon_getMuzzlePoint *)core_weapon_cpp_CWeapon_getMuzzlePoint_FUN_005add80,
        .fire = (CWeapon_fire *)core_shotgun_cpp_CShotgun_fire_FUN_00561760,
        .isReadyToFire = (CWeapon_isReadyToFire *)core_weapon_cpp_CWeapon_isReadyToFire_FUN_005ade10,
        .getDamage = (CWeapon_getDamage *)core_shotgun_cpp_CShotgun_getDamage_FUN_005620c0,
        .renderAimBeam = (CWeapon_renderAimBeam *)core_shotgun_cpp_CShotgun_renderAimBeam_FUN_00562100,
        .updateLighting = (CWeapon_updateLighting *)core_weapon_cpp_CWeapon_updateLighting_FUN_005adb20
    }
};
CWeapon_full_vtable g_CShovelVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_weapon_cpp_CWeapon_setup_FUN_005ad640,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
        .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
        .process = (CDemonActor_process *)core_weapon_cpp_CWeapon_process_FUN_005ad770,
        .renderOpaque = (CDemonActor_renderOpaque *)core_weapon_cpp_CWeapon_renderOpaque_FUN_005ad680,
        .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
        .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_weapon_cpp_CWeapon_getBoundingBox_FUN_005ad730,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_weapon_cpp_CWeapon_getCollisionType_FUN_005ad990,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
        .onPickup = (CDemonActor_onPickup *)core_weapon_cpp_CWeapon_onPickup_FUN_005add60,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_weapon_cpp_CWeapon_canPickup_FUN_005ad9a0,
        .pickup = (CDemonActor_pickup *)core_weapon_cpp_CWeapon_pickup_FUN_005ada50,
        .onDropped = (CDemonActor_onDropped *)core_weapon_cpp_CWeapon_onDropped_FUN_005ada60,
        .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .getCarrier = (CDemonActor_getCarrier *)core_weapon_cpp_CWeapon_getCarrier_FUN_005adb10,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
        .getActorType = (CDemonActor_getActorType *)core_shovel_cpp_CShovel_getActorType_FUN_00562400,
        .dtor = (CDemonActor_dtor *)core_shovel_cpp_CShovel_dtor_FUN_005624f0,
        .archive = (CDemonActor_archive *)core_weapon_cpp_CWeapon_archive_FUN_005ad8b0
    },
    ._uw = {
        .onFired = (CWeapon_onFired *)core_weapon_cpp_CWeapon_onFired_FUN_005adfc0,
        .setWeaponState = (CWeapon_setWeaponState *)core_weapon_cpp_CWeapon_setWeaponState_FUN_005add50,
        .getMuzzlePoint = (CWeapon_getMuzzlePoint *)core_weapon_cpp_CWeapon_getMuzzlePoint_FUN_005add80,
        .fire = (CWeapon_fire *)core_shovel_cpp_CShovel_fire_FUN_00562490,
        .isReadyToFire = (CWeapon_isReadyToFire *)core_weapon_cpp_CWeapon_isReadyToFire_FUN_005ade10,
        .getDamage = (CWeapon_getDamage *)core_shovel_cpp_CShovel_getDamage_FUN_005624b0,
        .renderAimBeam = (CWeapon_renderAimBeam *)core_shovel_cpp_CShovel_renderAimBeam_FUN_005624e0,
        .updateLighting = (CWeapon_updateLighting *)core_weapon_cpp_CWeapon_updateLighting_FUN_005adb20
    }
};
CWeapon_full_vtable g_CTommyGunVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_weapon_cpp_CWeapon_setup_FUN_005ad640,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
        .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
        .process = (CDemonActor_process *)core_tommygun_cpp_CTommyGun_process_FUN_00598d50,
        .renderOpaque = (CDemonActor_renderOpaque *)core_weapon_cpp_CWeapon_renderOpaque_FUN_005ad680,
        .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
        .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_weapon_cpp_CWeapon_getBoundingBox_FUN_005ad730,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_weapon_cpp_CWeapon_getCollisionType_FUN_005ad990,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
        .onPickup = (CDemonActor_onPickup *)core_weapon_cpp_CWeapon_onPickup_FUN_005add60,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_weapon_cpp_CWeapon_canPickup_FUN_005ad9a0,
        .pickup = (CDemonActor_pickup *)core_weapon_cpp_CWeapon_pickup_FUN_005ada50,
        .onDropped = (CDemonActor_onDropped *)core_weapon_cpp_CWeapon_onDropped_FUN_005ada60,
        .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .getCarrier = (CDemonActor_getCarrier *)core_weapon_cpp_CWeapon_getCarrier_FUN_005adb10,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
        .getActorType = (CDemonActor_getActorType *)core_tommygun_cpp_CTommyGun_getActorType_FUN_00598370,
        .dtor = (CDemonActor_dtor *)core_tommygun_cpp_CTommyGun_dtor_FUN_00598fc0,
        .archive = (CDemonActor_archive *)core_weapon_cpp_CWeapon_archive_FUN_005ad8b0
    },
    ._uw = {
        .onFired = (CWeapon_onFired *)core_weapon_cpp_CWeapon_onFired_FUN_005adfc0,
        .setWeaponState = (CWeapon_setWeaponState *)core_tommygun_cpp_CTommyGun_setWeaponState_FUN_00598f90,
        .getMuzzlePoint = (CWeapon_getMuzzlePoint *)core_weapon_cpp_CWeapon_getMuzzlePoint_FUN_005add80,
        .fire = (CWeapon_fire *)core_tommygun_cpp_CTommyGun_fire_FUN_00598420,
        .isReadyToFire = (CWeapon_isReadyToFire *)core_weapon_cpp_CWeapon_isReadyToFire_FUN_005ade10,
        .getDamage = (CWeapon_getDamage *)core_tommygun_cpp_CTommyGun_getDamage_FUN_00598d20,
        .renderAimBeam = (CWeapon_renderAimBeam *)core_weapon_cpp_CWeapon_renderAimBeam_FUN_005adf90,
        .updateLighting = (CWeapon_updateLighting *)core_weapon_cpp_CWeapon_updateLighting_FUN_005adb20
    }
};
CWeapon_full_vtable g_CTurretVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_turret_cpp_CTurret_setup_FUN_005a21a0,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
        .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
        .process = (CDemonActor_process *)core_turret_cpp_CTurret_process_FUN_005a23b0,
        .renderOpaque = (CDemonActor_renderOpaque *)core_turret_cpp_CTurret_renderOpaque_FUN_005a2280,
        .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
        .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_turret_cpp_CTurret_getBoundingBox_FUN_005a28c0,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_weapon_cpp_CWeapon_getCollisionType_FUN_005ad990,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
        .onPickup = (CDemonActor_onPickup *)core_weapon_cpp_CWeapon_onPickup_FUN_005add60,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_turret_cpp_CTurret_canPickup_FUN_005a3e30,
        .pickup = (CDemonActor_pickup *)core_weapon_cpp_CWeapon_pickup_FUN_005ada50,
        .onDropped = (CDemonActor_onDropped *)core_weapon_cpp_CWeapon_onDropped_FUN_005ada60,
        .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .getCarrier = (CDemonActor_getCarrier *)core_weapon_cpp_CWeapon_getCarrier_FUN_005adb10,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_turret_cpp_CTurret_getInteractionInfo_FUN_005a3530,
        .startInteraction = (CDemonActor_startInteraction *)core_turret_cpp_CTurret_startInteraction_FUN_005a35a0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_turret_cpp_CTurret_updateInteraction_FUN_005a35c0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_turret_cpp_CTurret_stopInteraction_FUN_005a3630,
        .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
        .getActorType = (CDemonActor_getActorType *)core_turret_cpp_CTurret_getActorType_FUN_005a2030,
        .dtor = (CDemonActor_dtor *)core_turret_cpp_CTurret_dtor_FUN_005a3e60,
        .archive = (CDemonActor_archive *)core_turret_cpp_CTurret_archive_FUN_005a2bf0
    },
    ._uw = {
        .onFired = (CWeapon_onFired *)core_weapon_cpp_CWeapon_onFired_FUN_005adfc0,
        .setWeaponState = (CWeapon_setWeaponState *)core_weapon_cpp_CWeapon_setWeaponState_FUN_005add50,
        .getMuzzlePoint = (CWeapon_getMuzzlePoint *)core_turret_cpp_CTurret_getMuzzlePoint_FUN_005a3840,
        .fire = (CWeapon_fire *)core_turret_cpp_CTurret_fire_FUN_005a3870,
        .isReadyToFire = (CWeapon_isReadyToFire *)core_weapon_cpp_CWeapon_isReadyToFire_FUN_005ade10,
        .getDamage = (CWeapon_getDamage *)core_turret_cpp_CTurret_getDamage_FUN_005a3810,
        .renderAimBeam = (CWeapon_renderAimBeam *)core_weapon_cpp_CWeapon_renderAimBeam_FUN_005adf90,
        .updateLighting = (CWeapon_updateLighting *)core_weapon_cpp_CWeapon_updateLighting_FUN_005adb20
    }
};
CWeapon_full_vtable g_CWeaponVTable = {
    ._ub = {
        .setup = (CDemonActor_setup *)core_weapon_cpp_CWeapon_setup_FUN_005ad640,
        .markResourcesInUse = (CDemonActor_markResourcesInUse *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
        .releaseResources = (CDemonActor_releaseResources *)core_actor_cpp_CDemonActor_markResourcesInUse_FUN_00408890,
        .process = (CDemonActor_process *)core_weapon_cpp_CWeapon_process_FUN_005ad770,
        .renderOpaque = (CDemonActor_renderOpaque *)core_weapon_cpp_CWeapon_renderOpaque_FUN_005ad680,
        .renderTransparent = (CDemonActor_renderTransparent *)core_actor_cpp_CDemonActor_renderTransparent_FUN_00408790,
        .renderBackground = (CDemonActor_renderBackground *)core_actor_cpp_CDemonActor_renderBackground_FUN_004087a0,
        .getBoundingBox = (CDemonActor_getBoundingBox *)core_weapon_cpp_CWeapon_getBoundingBox_FUN_005ad730,
        .processFootstep = (CDemonActor_processFootstep *)core_actor_cpp_CDemonActor_processFootstep_FUN_0040c6a0,
        .processFootstepAtOffset = (CDemonActor_processFootstepAtOffset *)core_actor_cpp_CDemonActor_processFootstepAtOffset_FUN_0040c750,
        .handleFootstep = (CDemonActor_handleFootstep *)core_actor_cpp_CDemonActor_handleFootstep_FUN_0040c870,
        .playSound = (CDemonActor_playSound *)core_actor_cpp_CDemonActor_playSound_FUN_00408c20,
        .playAmbientSound = (CDemonActor_playAmbientSound *)core_actor_cpp_CDemonActor_playAmbientSound_FUN_00408c40,
        .playSoundWithDelay = (CDemonActor_playSoundWithDelay *)core_actor_cpp_CDemonActor_playSoundWithDelay_FUN_00408c60,
        .playAmbientSoundWithDelay = (CDemonActor_playAmbientSoundWithDelay *)core_actor_cpp_CDemonActor_playAmbientSoundWithDelay_FUN_00408c90,
        .getCollisionType = (CDemonActor_getCollisionType *)core_weapon_cpp_CWeapon_getCollisionType_FUN_005ad990,
        .cylinderGroundCheck = (CDemonActor_cylinderGroundCheck *)core_actor_cpp_CDemonActor_cylinderGroundCheck_FUN_00408a00,
        .getGroundType = (CDemonActor_getGroundType *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .getBlockVirtualDirectorFlag = (CDemonActor_getBlockVirtualDirectorFlag *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .allowBulletHoles = (CDemonActor_allowBulletHoles *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateCollisionData = (CDemonActor_updateCollisionData *)core_actor_cpp_CDemonActor_updateCollisionData_FUN_004096a0,
        .getTargetPoints = (CDemonActor_getTargetPoints *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .renderTargetPoints = (CDemonActor_renderTargetPoints *)core_actor_cpp_CDemonActor_renderTargetPoints_FUN_00409940,
        .isInMotion = (CDemonActor_isInMotion *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .evaluateTriggerCondition = (CDemonActor_evaluateTriggerCondition *)core_actor_cpp_CDemonActor_evaluateTriggerCondition_FUN_00409c80,
        .processActionButton = (CDemonActor_processActionButton *)core_actor_cpp_CDemonActor_processActionButton_FUN_00409c90,
        .setPositionAndOrientation = (CDemonActor_setPositionAndOrientation *)core_actor_cpp_CDemonActor_setPositionAndOrientation_FUN_00409cc0,
        .onPickup = (CDemonActor_onPickup *)core_weapon_cpp_CWeapon_onPickup_FUN_005add60,
        .shouldIgnoreForTargeting = (CDemonActor_shouldIgnoreForTargeting *)core_actor_cpp_CDemonActor_shouldIgnoreForTargeting_FUN_0040c5a0,
        .getAllowedMeleeAttackTypes = (CDemonActor_getAllowedMeleeAttackTypes *)core_actor_cpp_CDemonActor_getAllowedMeleeAttackTypes_FUN_00409d70,
        .processMeleeHit = (CDemonActor_processMeleeHit *)core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20,
        .fillAttackDamageInfo = (CDemonActor_fillAttackDamageInfo *)core_actor_cpp_CDemonActor_fillAttackDamageInfo_FUN_0040aa60,
        .playAttackHitEffects = (CDemonActor_playAttackHitEffects *)core_actor_cpp_CDemonActor_playAttackHitEffects_FUN_0040aaa0,
        .canPickup = (CDemonActor_canPickup *)core_weapon_cpp_CWeapon_canPickup_FUN_005ad9a0,
        .pickup = (CDemonActor_pickup *)core_weapon_cpp_CWeapon_pickup_FUN_005ada50,
        .onDropped = (CDemonActor_onDropped *)core_weapon_cpp_CWeapon_onDropped_FUN_005ada60,
        .drop = (CDemonActor_drop *)core_actor_cpp_CDemonActor_pickup_FUN_00408cc0,
        .getCarrier = (CDemonActor_getCarrier *)core_weapon_cpp_CWeapon_getCarrier_FUN_005adb10,
        .getInteractionInfo = (CDemonActor_getInteractionInfo *)core_actor_cpp_CDemonActor_getInteractionInfo_FUN_00409d20,
        .startInteraction = (CDemonActor_startInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .updateInteraction = (CDemonActor_updateInteraction *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .stopInteraction = (CDemonActor_stopInteraction *)core_actor_cpp_CDemonActor_stopInteraction_FUN_00409d60,
        .spawnFlies = (CDemonActor_spawnFlies *)core_actor_cpp_CDemonActor_spawnFlies_FUN_00409c00,
        .testCylinderCollision = (CDemonActor_testCylinderCollision *)core_actor_cpp_CDemonActor_testCylinderCollision_FUN_00408cd0,
        .testLineIntersection = (CDemonActor_testLineIntersection *)core_actor_cpp_CDemonActor_testLineIntersection_FUN_00408d60,
        .onLaserHit = (CDemonActor_onLaserHit *)core_actor_cpp_CDemonActor_onLaserHit_FUN_00409680,
        .customRayIntersect = (CDemonActor_customRayIntersect *)core_actor_cpp_CDemonActor_customRayIntersect_FUN_00408960,
        .customIntersectCylinderXZ = (CDemonActor_customIntersectCylinderXZ *)core_actor_cpp_CDemonActor_customIntersectCylinderXZ_FUN_00408990,
        .customGetFloorHeight = (CDemonActor_customGetFloorHeight *)core_actor_cpp_CDemonActor_customGetFloorHeight_FUN_004089c0,
        .getPathMap = (CDemonActor_getPathMap *)core_actor_cpp_CDemonActor_getGroundType_FUN_004089f0,
        .calculateChecksum = (CDemonActor_calculateChecksum *)core_actor_cpp_CDemonActor_calculateChecksum_FUN_00409c40,
        .getActorType = (CDemonActor_getActorType *)core_actor_cpp_CDemonActor_getActorType_FUN_00408800,
        .dtor = (CDemonActor_dtor *)core_weapon_cpp_CWeapon_dtor_FUN_005ad5d0,
        .archive = (CDemonActor_archive *)core_weapon_cpp_CWeapon_archive_FUN_005ad8b0
    },
    ._uw = {
        .onFired = (CWeapon_onFired *)core_weapon_cpp_CWeapon_onFired_FUN_005adfc0,
        .setWeaponState = (CWeapon_setWeaponState *)core_weapon_cpp_CWeapon_setWeaponState_FUN_005add50,
        .getMuzzlePoint = (CWeapon_getMuzzlePoint *)core_weapon_cpp_CWeapon_getMuzzlePoint_FUN_005add80,
        .fire = (CWeapon_fire *)core_weapon_cpp_CWeapon_fire_FUN_005adde0,
        .isReadyToFire = (CWeapon_isReadyToFire *)core_weapon_cpp_CWeapon_isReadyToFire_FUN_005ade10,
        .getDamage = (CWeapon_getDamage *)core_weapon_cpp_CWeapon_getDamage_FUN_005ade30,
        .renderAimBeam = (CWeapon_renderAimBeam *)core_weapon_cpp_CWeapon_renderAimBeam_FUN_005adf90,
        .updateLighting = (CWeapon_updateLighting *)core_weapon_cpp_CWeapon_updateLighting_FUN_005adb20
    }
};

// SFontGlyph[224]
SFontGlyph g_FontTable[224] = {
    {
        .width = 0x04,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x01,
        .bitmap = {0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x03,
        .bitmap = {0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0x00, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x07,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x07,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x01,
        .bitmap = {0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x03,
        .bitmap = {0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x03,
        .bitmap = {0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x03,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x02,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x01,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x04,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x01,
        .bitmap = {0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x02,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x03,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x03,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x07,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x01,
        .bitmap = {0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x07,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x07,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x02,
        .bitmap = {0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x04,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x02,
        .bitmap = {0xF8, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x01,
        .bitmap = {0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x04,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x04,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x01,
        .bitmap = {0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x02,
        .bitmap = {0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x04,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x01,
        .bitmap = {0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x07,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x04,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x03,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x07,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x03,
        .bitmap = {0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x01,
        .bitmap = {0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x03,
        .bitmap = {0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x02,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x02,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x02,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x02,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x03,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x0B,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x02,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x0A,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x02,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x02,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x02,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x02,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x02,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x02,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x03,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x07,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x04,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x08,
        .bitmap = {0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0x00, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x02,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x08,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x02,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x02,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x02,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x01,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x01,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x03,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x08,
        .bitmap = {0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x04,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x02,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x08,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x03,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x04,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x04,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x02,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x04,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x02,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x02,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x01,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x04,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x09,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x09,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x0C,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x0A,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x03,
        .bitmap = {0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x03,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x03,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x03,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x07,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x08,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x08,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x04,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x04,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x04,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x04,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x04,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x03,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x03,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x03,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x03,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x06,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x07,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    },
    {
        .width = 0x05,
        .bitmap = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0xF8, 0xF8, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
    }
};

// TerminatedCString
TerminatedCString g_CLeafVTable = "`!S";
TerminatedCString g_CFireflyVTable = "`!S";
TerminatedCString g_CInStreamFileVTable = "P\nZ";

// WatcomDestructorCall
WatcomDestructorCall DAT_00600850 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)core_fldnotes_cpp_SNotesSection_arrdtor6_FUN_004bf720,
    .object_instance = (void *)&SNotesSection_ARRAY_01cc4474
};
WatcomDestructorCall DAT_0060085C = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)core_fldnotes_cpp_SNotesMap_arrdtor4_FUN_004bf700,
    .object_instance = (void *)&SNotesMap_ARRAY_01cc55d0
};
WatcomDestructorCall DAT_00600868 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&CAlphaBitmap_01cc7b94
};
WatcomDestructorCall DAT_00600874 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)core_fldnotes_cpp_CAlphaBitmap_arrdtor6_FUN_004bf6e0,
    .object_instance = (void *)&CAlphaBitmap_ARRAY_01cc7ba8
};
WatcomDestructorCall DAT_00600880 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&CAlphaBitmap_01cc7c20
};
WatcomDestructorCall DAT_0060088C = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&CAlphaBitmap_01cc7c34
};
WatcomDestructorCall DAT_00600898 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&CAlphaBitmap_01cc7c48
};
WatcomDestructorCall DAT_006008A4 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&CAlphaBitmap_01cc7c5c
};
WatcomDestructorCall DAT_006008B0 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&CAlphaBitmap_01cc7c70
};
WatcomDestructorCall DAT_006008BC = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&CAlphaBitmap_01cc7c84
};
WatcomDestructorCall DAT_006008C8 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&CAlphaBitmap_01cc7c98
};
WatcomDestructorCall DAT_006008D4 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&CAlphaBitmap_01cc7cac
};
WatcomDestructorCall DAT_006008E0 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&CAlphaBitmap_01cc7cc0
};
WatcomDestructorCall DAT_006008EC = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)core_fldnotes_cpp_STextView_dtor_FUN_004bb1a0,
    .object_instance = (void *)&g_STextViewInstance
};
WatcomDestructorCall DAT_006008F8 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)core_fldnotes_cpp_CFieldNotes_dtor_FUN_004bcb70,
    .object_instance = (void *)&g_CFieldNotesInstance
};
WatcomDestructorCall DAT_00600F30 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)core_dlight_cpp_CDemonLight_dtor_FUN_00462530,
    .object_instance = (void *)&g_CDemonLightInstance
};
WatcomDestructorCall DAT_00600F3C = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)core_game_cpp_CGame_dtor_FUN_004cbf00,
    .object_instance = (void *)&g_CGameInstance
};
WatcomDestructorCall DAT_00600F48 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)shape_edittool_cpp_CPickList_dtor_FUN_0049a710,
    .object_instance = (void *)&g_CPickList
};
WatcomDestructorCall DAT_00600F54 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)core_dfilter_cpp_CDemonFilter_dtor_FUN_0045d9a0,
    .object_instance = (void *)&CDemonFilter_01cd0af0
};
WatcomDestructorCall DAT_00600F60 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)core_game_cpp_CAlphaBitmap_arrdtor8_FUN_004dc1f0,
    .object_instance = (void *)&CAlphaBitmap_ARRAY_01cd0b44
};
WatcomDestructorCall DAT_00601690 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)core_gore_cpp_CGore_dtor_FUN_004e5bf0,
    .object_instance = (void *)&g_CGoreInstance
};
WatcomDestructorCall DAT_0060169C = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)core_gore_cpp_CBloodParticle_arrdtor256_FUN_004e68b0,
    .object_instance = (void *)&g_BloodParticles
};
WatcomDestructorCall DAT_006018B0 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)core_ground_cpp_CGround_dtor_FUN_004e7220,
    .object_instance = (void *)&g_CGroundInstance
};
WatcomDestructorCall DAT_006029B0 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&g_InvBackgroundBitmap
};
WatcomDestructorCall DAT_006029BC = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&CAlphaBitmap_01d08d8c
};
WatcomDestructorCall DAT_006029C8 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&g_WeapBackgroundBitmap
};
WatcomDestructorCall DAT_006029D4 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&CAlphaBitmap_01d08db4
};
WatcomDestructorCall DAT_006029E0 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&g_BatteryIconBitmap
};
WatcomDestructorCall DAT_006029EC = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&CAlphaBitmap_01d1b9e4
};
WatcomDestructorCall DAT_006029F8 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&CAlphaBitmap_01d1b9f8
};
WatcomDestructorCall DAT_00602A04 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&CAlphaBitmap_01d1ba0c
};
WatcomDestructorCall DAT_00602A10 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&CAlphaBitmap_01d1ba20
};
WatcomDestructorCall DAT_00602A1C = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&CAlphaBitmap_01d1ba34
};
WatcomDestructorCall DAT_00602A28 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&CAlphaBitmap_01d1ba48
};
WatcomDestructorCall DAT_00602A34 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&CAlphaBitmap_01d1ba5c
};
WatcomDestructorCall DAT_00602A40 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&CAlphaBitmap_01d1ba70
};
WatcomDestructorCall DAT_00602A4C = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&CAlphaBitmap_01d1ba84
};
WatcomDestructorCall DAT_00602A58 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&CAlphaBitmap_01d1ba98
};
WatcomDestructorCall DAT_00602A64 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&CAlphaBitmap_01d1baf4
};
WatcomDestructorCall DAT_00602A70 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)core_dcube_cpp_CVector3f_arrdtor16_FUN_004fc490,
    .object_instance = (void *)&CAlphaBitmap_ARRAY_01d1bb08
};
WatcomDestructorCall DAT_00602EA0 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)core_dmodel_cpp_CKeyFramedModel_dtor_FUN_00466880,
    .object_instance = (void *)&g_LoadingMoonModel
};
WatcomDestructorCall DAT_006033D0 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&CAlphaBitmap_01d1d40c
};
WatcomDestructorCall DAT_006033DC = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&CAlphaBitmap_01d1d420
};
WatcomDestructorCall DAT_006033E8 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&CAlphaBitmap_01d1d434
};
WatcomDestructorCall DAT_006033F4 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&CAlphaBitmap_01d1d448
};
WatcomDestructorCall DAT_00603910 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)core_game_cpp_CAlphaBitmap_arrdtor8_FUN_004dc1f0,
    .object_instance = (void *)&g_MenuBitmaps
};
WatcomDestructorCall DAT_0060391C = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)core_moon_cpp_CMoon_dtor_FUN_00521c00,
    .object_instance = (void *)&g_CMoonInstance
};
WatcomDestructorCall DAT_00603928 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&g_MenuBlurLeft
};
WatcomDestructorCall DAT_00603934 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&g_MenuBlurMiddle
};
WatcomDestructorCall DAT_00603940 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&g_MenuBlurRight
};
WatcomDestructorCall DAT_0060394C = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&g_CalibrationBitmap
};
WatcomDestructorCall DAT_00603C70 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_mini3d_cpp_CMini3D_dtor_FUN_00511020,
    .object_instance = (void *)&g_CMini3DInstance
};
WatcomDestructorCall DAT_00604220 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&CAlphaBitmap_01d33ce4
};
WatcomDestructorCall DAT_0060422C = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)core_moon_cpp_CAlphaBitmap_arrdtor30_FUN_005220d0,
    .object_instance = (void *)&g_MoonAnimTextures
};
WatcomDestructorCall DAT_00604238 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_alphabit_cpp_CAlphaBitmap_dtor_FUN_0040d0c0,
    .object_instance = (void *)&CAlphaBitmap_01d33f50
};
WatcomDestructorCall DAT_00604330 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)core_netgame_cpp_CNetGame_dtor_FUN_0052c500,
    .object_instance = (void *)&g_CNetGameInstance
};
WatcomDestructorCall DAT_006043E0 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)engine_ncursfx_cpp_CMouse_dtor_FUN_00531280,
    .object_instance = (void *)&g_CMouseInstance
};
WatcomDestructorCall DAT_00604780 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)core_path_cpp_CPathMap_arrdtor12_FUN_00535920,
    .object_instance = (void *)&g_PathMapCache
};
WatcomDestructorCall g_CDemonPodDestructorNode = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)core_podmain_cpp_CDemonPod_dtor_FUN_0053d730,
    .object_instance = (void *)&g_CDemonPodInstance
};
WatcomDestructorCall DAT_00604DD0 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)shape_edittool_cpp_CPickList_dtor_FUN_0049a710,
    .object_instance = (void *)&g_ScriptPickList
};
WatcomDestructorCall DAT_00604DDC = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)core_script_cpp_CScript_dtor_FUN_00543710,
    .object_instance = (void *)&g_CScriptInstance
};
WatcomDestructorCall DAT_00604FD0 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)core_set_cpp_CDemonSet_dtor_FUN_0054d340,
    .object_instance = (void *)&g_CDemonSetInstance
};
WatcomDestructorCall DAT_00604FDC = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)core_dcamera_cpp_CDemonCamera_dtor_FUN_0044cb00,
    .object_instance = (void *)&g_CDemonCameraInstance
};
WatcomDestructorCall DAT_00604FE8 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)core_dtrace_cpp_CDemonRaytrace_dtor_FUN_0048a930,
    .object_instance = (void *)&g_CDemonRaytraceInstance
};
WatcomDestructorCall DAT_00604FF4 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)core_dmodel_cpp_CKeyFramedModel_dtor_FUN_00466880,
    .object_instance = (void *)&g_CKeyFramedModelInstance
};
WatcomDestructorCall DAT_00605870 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)core_skeleton_cpp_CDeformableModel_arrdtor64_FUN_0056b9d0,
    .object_instance = (void *)&g_DeformableModelPool
};
WatcomDestructorCall DAT_0060587C = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)core_skeleton_cpp_CSkeleton_arrdtor40_FUN_0056b9b0,
    .object_instance = (void *)&g_SkeletonPool
};
WatcomDestructorCall DAT_00605AD0 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)sound_sndmain_cpp_CSfxSample_arrdtor64_FUN_005774d0,
    .object_instance = (void *)&g_SfxSamples
};
WatcomDestructorCall DAT_00605ADC = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)sound_mp3_cpp_CMP3Decoder_dtor_FUN_0052ae80,
    .object_instance = (void *)&g_CMP3DecoderInstance
};
WatcomDestructorCall DAT_00605AE8 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)sound_mp3_cpp_CMP3Decoder_dtor_FUN_0052ae80,
    .object_instance = (void *)&g_CMP3DecoderInstanceOther
};
WatcomDestructorCall DAT_00605C70 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)shape_edittool_cpp_CStrList_dtor_FUN_004993a0,
    .object_instance = (void *)&g_CStrListInstance
};
WatcomDestructorCall DAT_00606C50 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)core_texlist_cpp_CTextureList_dtor_FUN_005960c0,
    .object_instance = (void *)&g_CTextureListInstance
};
WatcomDestructorCall DAT_00607340 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)support_trstream_cpp_COutStreamDebug_dtor_FUN_005a1e30,
    .object_instance = (void *)&g_COutStreamDebugInstance
};
WatcomDestructorCall DAT_00607BA0 = {
    .delete_flags = 0x00000004,
    .destructor_func = (void *)core_water_cpp_CWater_dtor_FUN_005a9a00,
    .object_instance = (void *)&g_CWaterInstance
};

// WatcomTypeInfo
WatcomTypeInfo g_CSmokeParticleTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_fire_cpp_CSmokeParticle_ctor_FUN_004b7840,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_fire_cpp_CSmokeParticle_dtor_FUN_004b7850,
    .instance_size = (int)sizeof(CSmokeParticle),
    .class_name = (char *)s_CSmokeParticle_0061cd94
};
WatcomTypeInfo g_CBulletHoleTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_fire_cpp_CBulletHole_ctor_FUN_004b7820,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_fire_cpp_CBulletHole_dtor_FUN_004b7830,
    .instance_size = (int)sizeof(CBulletHole),
    .class_name = (char *)s_CBulletHole_0061cd74
};
WatcomTypeInfo g_CStakeTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_fire_cpp_CStake_ctor_FUN_004b77e0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_fire_cpp_CStake_dtor_FUN_004b7800,
    .instance_size = (int)sizeof(CStake),
    .class_name = (char *)s_CStake_0061cd64
};
WatcomTypeInfo g_CSparkTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_fire_cpp_CSpark_ctor_FUN_004b77b0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_fire_cpp_CSpark_dtor_FUN_004b77d0,
    .instance_size = (int)sizeof(CSpark),
    .class_name = (char *)s_CSpark_0061cd54
};
WatcomTypeInfo g_CFireflyTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_fire_cpp_CFirefly_ctor_FUN_004b7780,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_fire_cpp_CFirefly_dtor_FUN_004b77a0,
    .instance_size = (int)sizeof(CFirefly),
    .class_name = (char *)s_CFirefly_0061cd44
};
WatcomTypeInfo g_CMuzzleFlashTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_fire_cpp_CMuzzleFlash_ctor_FUN_004b76d0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_fire_cpp_CMuzzleFlash_dtor_FUN_004b76e0,
    .instance_size = (int)sizeof(CMuzzleFlash),
    .class_name = (char *)s_CMuzzleFlash_0061cd24
};
WatcomTypeInfo g_CGlassParticleTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_fire_cpp_CGlassParticle_ctor_FUN_004b7690,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_fire_cpp_CGlassParticle_dtor_FUN_004b76c0,
    .instance_size = (int)sizeof(CGlassParticle),
    .class_name = (char *)s_CGlassParticle_0061cd04
};
WatcomTypeInfo g_CBulletTrailTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_fire_cpp_CBulletTrail_ctor_FUN_004b7670,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_fire_cpp_CBulletTrail_dtor_FUN_004b7680,
    .instance_size = (int)sizeof(CBulletTrail),
    .class_name = (char *)s_CBulletTrail_0061cce4
};
WatcomTypeInfo g_CFireballTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_fire_cpp_CFireball_ctor_FUN_004b7750,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_fire_cpp_CFireball_dtor_FUN_004b7770,
    .instance_size = (int)sizeof(CFireball),
    .class_name = (char *)s_CFireball_0061ccc4
};
WatcomTypeInfo g_CRockTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_fire_cpp_CRock_ctor_FUN_004b7720,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_fire_cpp_CRock_dtor_FUN_004b7740,
    .instance_size = (int)sizeof(CRock),
    .class_name = (char *)s_CRock_0061ccb4
};
WatcomTypeInfo g_CLeafTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_fire_cpp_CLeaf_ctor_FUN_004b76f0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_fire_cpp_CLeaf_dtor_FUN_004b7710,
    .instance_size = (int)sizeof(CLeaf),
    .class_name = (char *)s_CLeaf_0061cca4
};
WatcomTypeInfo g_CLaserBeamTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_fire_cpp_CLaserBeam_ctor_FUN_004b7650,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_fire_cpp_CLaserBeam_dtor_FUN_004b7660,
    .instance_size = (int)sizeof(CLaserBeam),
    .class_name = (char *)s_CLaserBeam_0061cc84
};
WatcomTypeInfo g_CExplosionTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_fire_cpp_CExplosion_ctor_FUN_004b1620,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_fire_cpp_CExplosion_dtor_FUN_004b7640,
    .instance_size = (int)sizeof(CExplosion),
    .class_name = (char *)s_CExplosion_0061cc64
};
WatcomTypeInfo g_CTossTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_fire_cpp_CToss_ctor_FUN_004b1c10,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_fire_cpp_CToss_dtor_FUN_004b7620,
    .instance_size = (int)sizeof(CToss),
    .class_name = (char *)s_CToss_0061cc54
};
WatcomTypeInfo g_CCraterTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_fire_cpp_CCrater_ctor_FUN_004b75f0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_fire_cpp_CCrater_dtor_FUN_004b7610,
    .instance_size = (int)sizeof(CCrater),
    .class_name = (char *)s_CCrater_0061cc44
};
WatcomTypeInfo g_CGunFlameTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_fire_cpp_CGunFlame_ctor_FUN_004b75d0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_fire_cpp_CGunFlame_dtor_FUN_004b75e0,
    .instance_size = (int)sizeof(CGunFlame),
    .class_name = (char *)s_CGunFlame_0061cc24
};
WatcomTypeInfo g_CLightningBoltTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_fire_cpp_CLightningBolt_ctor_FUN_004b75b0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_fire_cpp_CLightningBolt_dtor_FUN_004b75c0,
    .instance_size = (int)sizeof(CLightningBolt),
    .class_name = (char *)s_CLightningBolt_0061cc04
};
WatcomTypeInfo g_CTrailTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_fire_cpp_CTrail_ctor_FUN_004b7590,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_fire_cpp_CTrail_dtor_FUN_004b75a0,
    .instance_size = (int)sizeof(CTrail),
    .class_name = (char *)s_CTrail_0061cbf4
};
WatcomTypeInfo g_CShellTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_fire_cpp_CShell_ctor_FUN_004b7560,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_fire_cpp_CShell_dtor_FUN_004b7580,
    .instance_size = (int)sizeof(CShell),
    .class_name = (char *)s_CShell_0061cbe4
};
WatcomTypeInfo g_CPopcornTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_fire_cpp_CPopcorn_ctor_FUN_004b7530,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_fire_cpp_CPopcorn_dtor_FUN_004b7550,
    .instance_size = (int)sizeof(CPopcorn),
    .class_name = (char *)s_CPopcorn_0061cbd4
};
WatcomTypeInfo g_CRainDropTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_fire_cpp_CRainDrop_ctor_FUN_004b7500,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_fire_cpp_CRainDrop_dtor_FUN_004b7520,
    .instance_size = (int)sizeof(CRainDrop),
    .class_name = (char *)s_CRainDrop_0061cbb4
};
WatcomTypeInfo g_CFlameCanTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_flamecan_cpp_CFlameCan_ctor_FUN_004b8f70,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_flamecan_cpp_CFlameCan_dtor_FUN_004b94f0,
    .instance_size = (int)sizeof(CFlameCan),
    .class_name = (char *)s_CFlameCan_0061d18c
};
WatcomTypeInfo g_CFlameThrowerTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_flamegun_cpp_CFlameThrower_ctor_FUN_004b95c0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_flamegun_cpp_CFlameThrower_dtor_FUN_004b9860,
    .instance_size = (int)sizeof(CFlameThrower),
    .class_name = (char *)s_CFlameThrower_0061d1a4
};
WatcomTypeInfo g_CDeformableModelInstanceTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_skeleton_cpp_CDeformableModelInstance_ctor_FUN_00567370,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_skeleton_cpp_CDeformableModelInstance_dtor_FUN_005673f0,
    .instance_size = (int)sizeof(CDeformableModelInstance),
    .class_name = (char *)s_CDeformableModelInstance_0061d1d4
};
WatcomTypeInfo g_CFlashlightTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_flashlit_cpp_CFlashlight_ctor_FUN_004b9910,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_flashlit_cpp_CFlashlight_dtor_FUN_004b9a60,
    .instance_size = (int)sizeof(CFlashlight),
    .class_name = (char *)s_CFlashlight_0061d1c0
};
WatcomTypeInfo g_NotesSectionTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_fldnotes_cpp_SNotesSection_ctor_FUN_004bbf10,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_fldnotes_cpp_SNotesSection_dtor_FUN_004bbf40,
    .instance_size = (int)sizeof(SNotesSection),
    .class_name = (char *)s_NotesSection_0061d814
};
WatcomTypeInfo g_NotesMapTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_fldnotes_cpp_SNotesMap_ctor_FUN_004bc1b0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_fldnotes_cpp_SNotesMap_dtor_FUN_004bc210,
    .instance_size = (int)sizeof(SNotesMap),
    .class_name = (char *)s_NotesMap_0061d804
};
WatcomTypeInfo g_TextViewTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_fldnotes_cpp_STextView_ctor_FUN_004bb190,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_fldnotes_cpp_STextView_dtor_FUN_004bb1a0,
    .instance_size = (int)sizeof(STextView),
    .class_name = (char *)s_TextView_0061d7f4
};
WatcomTypeInfo g_PageResource_TextTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = nullptr,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_fldnotes_cpp_SPageResourceText_dtor_FUN_004ba8d0,
    .instance_size = (int)sizeof(SPageResourceText),
    .class_name = (char *)s_PageResource_Text_0061d7d4
};
WatcomTypeInfo g_PageResource_BitmapTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_fldnotes_cpp_SPageResourceBitmap_ctor_FUN_004baa10,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_fldnotes_cpp_SPageResourceBitmap_dtor_FUN_004baad0,
    .instance_size = (int)sizeof(SPageResourceBitmap),
    .class_name = (char *)s_PageResource_Bitmap_0061d7b4
};
WatcomTypeInfo g_PageResource_TwanaCharacterTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = nullptr,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_fldnotes_cpp_SPageResourceTwanaCharacter_dtor_FUN_004babf0,
    .instance_size = (int)sizeof(SPageResourceTwanaCharacter),
    .class_name = (char *)s_PageResource_TwanaCharac_0061d784
};
WatcomTypeInfo g_PageResource_TwanaEntryTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_fldnotes_cpp_SPageResourceTwanaEntry_ctor_FUN_004bac90,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_fldnotes_cpp_SPageResourceTwanaEntry_dtor_FUN_004bad40,
    .instance_size = (int)sizeof(SPageResourceTwanaEntry),
    .class_name = (char *)s_PageResource_TwanaEntry_0061d764
};
WatcomTypeInfo g_CFieldNotesTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_fldnotes_cpp_CFieldNotes_ctor_FUN_004bcb60,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_fldnotes_cpp_CFieldNotes_dtor_FUN_004bcb70,
    .instance_size = (int)sizeof(CFieldNotes),
    .class_name = (char *)s_CFieldNotes_0061d744
};
WatcomTypeInfo g_PageResource_MapTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = nullptr,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_fldnotes_cpp_SPageResourceMap_dtor_FUN_004bf670,
    .instance_size = (int)sizeof(SPageResourceMap),
    .class_name = (char *)s_PageResource_Map_0061d724
};
WatcomTypeInfo g_SFlyTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_flies_cpp_SFly_ctor_FUN_004c0a10,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .instance_size = (int)sizeof(SFly),
    .class_name = (char *)s_SFly_CFlies_0061d854
};
WatcomTypeInfo g_CFliesTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_flies_cpp_CFlies_ctor_FUN_004bfa60,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_flies_cpp_CFlies_dtor_FUN_004c09c0,
    .instance_size = (int)sizeof(CFlies),
    .class_name = (char *)s_CFlies_0061d844
};
WatcomTypeInfo g_CFrankenstienMachineTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_frankgen_cpp_CFrankenstienMachine_ctor_FUN_004c5150,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_frankgen_cpp_CFrankenstienMachine_dtor_FUN_004c6000,
    .instance_size = (int)sizeof(CFrankenstienMachine),
    .class_name = (char *)s_CFrankenstienMachine_0061d86c
};
WatcomTypeInfo g_CGabriellaTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_gabriela_cpp_CGabriella_ctor_FUN_004c6270,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_gabriela_cpp_CGabriella_dtor_FUN_004cb760,
    .instance_size = (int)sizeof(CGabriella),
    .class_name = (char *)s_CGabriella_0061d88c
};
WatcomTypeInfo g_CGameTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_game_cpp_CGame_ctor_FUN_004cbc80,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_game_cpp_CGame_dtor_FUN_004cbf00,
    .instance_size = (int)sizeof(CGame),
    .class_name = (char *)s_CGame_0061dbf4
};
WatcomTypeInfo g_CIniFileTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)engine_ini_cpp_CIniFile_dtor_FUN_004f4b30,
    .instance_size = (int)sizeof(CIniFile),
    .class_name = (char *)s_CIniFile_0061dbe4
};
WatcomTypeInfo g_CGargoyleTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_gargoyle_cpp_CGargoyle_ctor_FUN_004dc270,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_gargoyle_cpp_CGargoyle_dtor_FUN_004dd9d0,
    .instance_size = (int)sizeof(CGargoyle),
    .class_name = (char *)s_CGargoyle_0061dc08
};
WatcomTypeInfo g_CGasMaskTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_gasmask_cpp_CGasMask_ctor_FUN_004ddac0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_gasmask_cpp_CGasMask_dtor_FUN_004ddc80,
    .instance_size = (int)sizeof(CGasMask),
    .class_name = (char *)s_CGasMask_0061dc20
};
WatcomTypeInfo g_CGhoulTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_ghoul_cpp_CGhoul_ctor_FUN_004ddd60,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_ghoul_cpp_CGhoul_dtor_FUN_004e0f20,
    .instance_size = (int)sizeof(CGhoul),
    .class_name = (char *)s_CGhoul_0061dc38
};
WatcomTypeInfo g_CGlassTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_glass_cpp_CGlass_ctor_FUN_004e1010,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_glass_cpp_CGlass_dtor_FUN_004e3a60,
    .instance_size = (int)sizeof(CGlass),
    .class_name = (char *)s_CGlass_0061dc64
};
WatcomTypeInfo g_CGogglesTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_goggles_cpp_CGoggles_ctor_FUN_004e3b30,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_goggles_cpp_CGoggles_dtor_FUN_004e3cf0,
    .instance_size = (int)sizeof(CGoggles),
    .class_name = (char *)s_CGoggles_0061dc78
};
WatcomTypeInfo g_CGoreTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_gore_cpp_CGore_ctor_FUN_004e5bd0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_gore_cpp_CGore_dtor_FUN_004e5bf0,
    .instance_size = (int)sizeof(CGore),
    .class_name = (char *)s_CGore_0061ee9c
};
WatcomTypeInfo g_CBloodParticleTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_gore_cpp_CBloodParticle_ctor_FUN_004e6880,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_gore_cpp_CBloodParticle_dtor_FUN_004e68a0,
    .instance_size = (int)sizeof(CBloodParticle),
    .class_name = (char *)s_CBloodParticle_0061ee84
};
WatcomTypeInfo g_CBloodSplatTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_gore_cpp_CBloodSplat_ctor_FUN_004e6860,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_gore_cpp_CBloodSplat_dtor_FUN_004e6870,
    .instance_size = (int)sizeof(CBloodSplat),
    .class_name = (char *)s_CBloodSplat_0061ee70
};
WatcomTypeInfo g_CBloodPoolTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_gore_cpp_CBloodPool_ctor_FUN_004e6840,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_gore_cpp_CBloodPool_dtor_FUN_004e6850,
    .instance_size = (int)sizeof(CBloodPool),
    .class_name = (char *)s_CBloodPool_0061ee5c
};
WatcomTypeInfo g_CFootstepTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_gore_cpp_CFootstep_ctor_FUN_004e6810,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_gore_cpp_CFootstep_dtor_FUN_004e6830,
    .instance_size = (int)sizeof(CFootstep),
    .class_name = (char *)s_CFootstep_0061ee48
};
WatcomTypeInfo g_CGraveTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_grave_cpp_CGrave_ctor_FUN_004e6930,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_grave_cpp_CGrave_dtor_FUN_004e6e70,
    .instance_size = (int)sizeof(CGrave),
    .class_name = (char *)s_CGrave_0061eeb0
};
WatcomTypeInfo g_CGroundTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_ground_cpp_CGround_dtor_FUN_004e7220,
    .instance_size = (int)sizeof(CGround),
    .class_name = (char *)s_CGround_0061eed4
};
WatcomTypeInfo g_CGunTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_gun_cpp_CGun_ctor_FUN_004e85d0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_gun_cpp_CGun_dtor_FUN_004e8f70,
    .instance_size = (int)sizeof(CGun),
    .class_name = (char *)s_CGun_0061eee8
};
WatcomTypeInfo g_CHaystackTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_haystack_cpp_CHaystack_ctor_FUN_004e9020,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_haystack_cpp_CHaystack_dtor_FUN_004ea280,
    .instance_size = (int)sizeof(CHaystack),
    .class_name = (char *)s_CHaystack_0061eef8
};
WatcomTypeInfo g_CHealthItemTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_health_cpp_CHealthItem_ctor_FUN_004ea330,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_health_cpp_CHealthItem_dtor_FUN_004ea5a0,
    .instance_size = (int)sizeof(CHealthItem),
    .class_name = (char *)s_CHealthItem_0061ef10
};
WatcomTypeInfo g_CHeroPlaceholderTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_hero_cpp_CHeroPlaceholder_ctor_FUN_004ecba0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_hero_cpp_CHeroPlaceholder_dtor_FUN_004ecc00,
    .instance_size = (int)sizeof(CHeroPlaceholder),
    .class_name = (char *)s_CHeroPlaceholder_0061ef58
};
WatcomTypeInfo g_CHiramTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_hiram_cpp_CHiram_ctor_FUN_004ed190,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_hiram_cpp_CHiram_dtor_FUN_004ed1f0,
    .instance_size = (int)sizeof(CHiram),
    .class_name = (char *)s_CHiram_0061ef80
};
WatcomTypeInfo g_CNPCTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_npc_cpp_CNPC_ctor_FUN_00531670,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_hiram_cpp_CNPC_dtor_FUN_004ed400,
    .instance_size = (int)sizeof(CNPC),
    .class_name = (char *)s_CNPC_0061ef74
};
WatcomTypeInfo g_CHostageTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_hostage_cpp_CHostage_ctor_FUN_004ed500,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_hostage_cpp_CHostage_dtor_FUN_004ef910,
    .instance_size = (int)sizeof(CHostage),
    .class_name = (char *)s_CHostage_0061ef94
};
WatcomTypeInfo g_CHotDemonTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_hotdemon_cpp_CHotDemon_ctor_FUN_004efa10,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_hotdemon_cpp_CHotDemon_dtor_FUN_004f08a0,
    .instance_size = (int)sizeof(CHotDemon),
    .class_name = (char *)s_CHotDemon_0061efa8
};
WatcomTypeInfo g_CHighPriestOfGardathTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_hpriest_cpp_CHighPriestOfGardath_ctor_FUN_004f0990,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_hpriest_cpp_CHighPriestOfGardath_dtor_FUN_004f0a90,
    .instance_size = (int)sizeof(CHighPriestOfGardath),
    .class_name = (char *)s_CHighPriestOfGardath_0061efc0
};
WatcomTypeInfo g_CIcePickTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_icepick_cpp_CIcePick_ctor_FUN_004f0b90,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_icepick_cpp_CIcePick_dtor_FUN_004f2740,
    .instance_size = (int)sizeof(CIcePick),
    .class_name = (char *)s_CIcePick_0061efe0
};
WatcomTypeInfo g_CImpTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_imp_cpp_CImp_ctor_FUN_004f27f0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_imp_cpp_CImp_dtor_FUN_004f42d0,
    .instance_size = (int)sizeof(CImp),
    .class_name = (char *)s_CImp_0061eff4
};
WatcomTypeInfo g_CIniTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)engine_ini_cpp_CIni_ctor_FUN_004f4f30,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)engine_ini_cpp_CIni_dtor_FUN_004f4f40,
    .instance_size = (int)sizeof(CIni),
    .class_name = (char *)s_cIni_0061f000
};
WatcomTypeInfo g_CKeyActorTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_keyactor_cpp_CKeyActor_ctor_FUN_004fc510,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_keyactor_cpp_CKeyActor_dtor_FUN_004fc7b0,
    .instance_size = (int)sizeof(CKeyActor),
    .class_name = (char *)s_CKeyActor_0061f294
};
WatcomTypeInfo g_CLadderTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_ladder_cpp_CLadder_ctor_FUN_004fd330,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_ladder_cpp_CLadder_dtor_FUN_004fd8a0,
    .instance_size = (int)sizeof(CLadder),
    .class_name = (char *)s_CLadder_0061f2b0
};
WatcomTypeInfo g_CLarvaTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_larva_cpp_CLarva_ctor_FUN_004fd950,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_larva_cpp_CLarva_dtor_FUN_004fe770,
    .instance_size = (int)sizeof(CLarva),
    .class_name = (char *)s_CLarva_0061f2c4
};
WatcomTypeInfo g_CLeverTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_lever_cpp_CLever_ctor_FUN_004ff040,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_lever_cpp_CLever_dtor_FUN_004ff9f0,
    .instance_size = (int)sizeof(CLever),
    .class_name = (char *)s_CLever_0061f304
};
WatcomTypeInfo g_CLightGunTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_lightgun_cpp_CLightGun_ctor_FUN_004ffeb0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_lightgun_cpp_CLightGun_dtor_FUN_00501560,
    .instance_size = (int)sizeof(CLightGun),
    .class_name = (char *)s_CLightGun_0061f328
};
WatcomTypeInfo g_CLightPisTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_lightpis_cpp_CLightPis_ctor_FUN_00501610,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_lightpis_cpp_CLightPis_dtor_FUN_00502cc0,
    .instance_size = (int)sizeof(CLightPis),
    .class_name = (char *)s_CLightPis_0061f340
};
WatcomTypeInfo g_CLightConeTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_litecone_cpp_CLightCone_ctor_FUN_00502d70,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_litecone_cpp_CLightCone_dtor_FUN_00503020,
    .instance_size = (int)sizeof(CLightCone),
    .class_name = (char *)s_CLightCone_0061f358
};
WatcomTypeInfo g_SPanelTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_manpuz_cpp_SPanel_ctor_FUN_005067e0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .instance_size = (int)sizeof(SPanel),
    .class_name = (char *)s_SPanel_0061f404
};
WatcomTypeInfo g_SGemTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_manpuz_cpp_SGem_ctor_FUN_005067c0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .instance_size = (int)sizeof(SGem),
    .class_name = (char *)s_SGem_0061f3f8
};
WatcomTypeInfo g_SReflectorTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_manpuz_cpp_SReflector_ctor_FUN_005067b0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .instance_size = (int)sizeof(SReflector),
    .class_name = (char *)s_SReflector_0061f3e4
};
WatcomTypeInfo g_CMirrorHackTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_manpuz_cpp_CMirrorHack_ctor_FUN_00506450,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_manpuz_cpp_CMirrorHack_dtor_FUN_00506710,
    .instance_size = (int)sizeof(CMirrorHack),
    .class_name = (char *)s_CMirrorHack_0061f3d0
};
WatcomTypeInfo g_CMansionPuzzleCircleTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_manpuz_cpp_CMansionPuzzleCircle_ctor_FUN_00503b40,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_manpuz_cpp_CMansionPuzzleCircle_dtor_FUN_00506760,
    .instance_size = (int)sizeof(CMansionPuzzleCircle),
    .class_name = (char *)s_CMansionPuzzleCircle_0061f3b4
};
WatcomTypeInfo g_CMarqueeTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_marquee_cpp_CMarquee_ctor_FUN_00506920,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_marquee_cpp_CMarquee_dtor_FUN_00507250,
    .instance_size = (int)sizeof(CMarquee),
    .class_name = (char *)s_CMarquee_0061f430
};
WatcomTypeInfo g_CMeleeTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_melee_cpp_CMelee_ctor_FUN_00509550,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_melee_cpp_CMelee_dtor_FUN_00509a90,
    .instance_size = (int)sizeof(CMelee),
    .class_name = (char *)s_CMelee_0061f444
};
WatcomTypeInfo g_CMoonTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_moon_cpp_CMoon_ctor_FUN_00521bc0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_moon_cpp_CMoon_dtor_FUN_00521c00,
    .instance_size = (int)sizeof(CMoon),
    .class_name = (char *)s_CMoon_0061f594
};
WatcomTypeInfo g_CMimicTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_mimic_cpp_CMimic_ctor_FUN_0050f0c0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_mimic_cpp_CMimic_dtor_FUN_0050f1b0,
    .instance_size = (int)sizeof(CMimic),
    .class_name = (char *)s_CMimic_0061f5a8
};
WatcomTypeInfo g_CMineCarTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_minecar_cpp_CMineCar_ctor_FUN_00510e90,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_minecar_cpp_CMineCar_dtor_FUN_00510eb0,
    .instance_size = (int)sizeof(CMineCar),
    .class_name = (char *)s_CMineCar_0061f5bc
};
WatcomTypeInfo g_CMini3DTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)engine_mini3d_cpp_CMini3D_ctor_FUN_00510f60,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)engine_mini3d_cpp_CMini3D_dtor_FUN_00511020,
    .instance_size = (int)sizeof(CMini3D),
    .class_name = (char *)s_CMini3D_0061f630
};
WatcomTypeInfo g_SDynamicLightTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)engine_mini3d_cpp_SDynamicLight_ctor_FUN_00518360,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)engine_mini3d_cpp_SDynamicLight_dtor_FUN_00518370,
    .instance_size = (int)sizeof(SDynamicLight),
    .class_name = (char *)s_SDynamicLight_0061f618
};
WatcomTypeInfo g_SClipPlaneTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_mirror_cpp_SClipPlane_ctor_FUN_0051a290,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .instance_size = (int)sizeof(SClipPlane),
    .class_name = (char *)s_SClipPlane_0061f63f
};
WatcomTypeInfo g_CMobsterTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_mobster_cpp_CMobster_ctor_FUN_0051c7d0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_mobster_cpp_CMobster_dtor_FUN_0051f4b0,
    .instance_size = (int)sizeof(CMobster),
    .class_name = (char *)s_CMobster_0061f7cc
};
WatcomTypeInfo g_CMolochTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_moloch_cpp_CMoloch_ctor_FUN_005202f0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_moloch_cpp_CMoloch_dtor_FUN_005203b0,
    .instance_size = (int)sizeof(CMoloch),
    .class_name = (char *)s_CMoloch_0061f7e0
};
WatcomTypeInfo g_CMooCowTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_moocow_cpp_CMooCow_ctor_FUN_00521300,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_moocow_cpp_CMooCow_dtor_FUN_00521ad0,
    .instance_size = (int)sizeof(CMooCow),
    .class_name = (char *)s_CMooCow_0061f7f4
};
WatcomTypeInfo g_CMorphModelTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_morph_cpp_CMorphModel_ctor_FUN_00522120,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_morph_cpp_CMorphModel_dtor_FUN_00522150,
    .instance_size = (int)sizeof(CMorphModel),
    .class_name = (char *)s_CMorphModel_0061f8d2
};
WatcomTypeInfo g_CBoundingBox3DTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_box_cpp_CBoundingBox3D_ctor_FUN_00523860,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_box_cpp_CBoundingBox3D_dtor_FUN_00523870,
    .instance_size = (int)sizeof(CBoundingBox3D),
    .class_name = (char *)s_CBoundingBox3D_0061f8bc
};
WatcomTypeInfo g_CMotionControllerTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_motion_cpp_CMotionController_ctor_FUN_005241d0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_motion_cpp_CMotionController_dtor_FUN_00524200,
    .instance_size = (int)sizeof(CMotionController),
    .class_name = (char *)s_CMotionController_0061f8e5
};
WatcomTypeInfo g_CNetGameTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_netgame_cpp_CNetGame_ctor_FUN_0052c470,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_netgame_cpp_CNetGame_dtor_FUN_0052c500,
    .instance_size = (int)sizeof(CNetGame),
    .class_name = (char *)s_CNetGame_006225dc
};
WatcomTypeInfo g_SChatHistoryTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_netgame_cpp_SChatHistory_ctor_FUN_00530a60,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_netgame_cpp_SChatHistory_dtor_FUN_00530a70,
    .instance_size = (int)sizeof(SChatHistory),
    .class_name = (char *)s_SChatHistory_006225c8
};
WatcomTypeInfo g_SPlayerTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_netgame_cpp_SPlayer_ctor_FUN_00530a50,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .instance_size = (int)sizeof(SPlayer),
    .class_name = (char *)s_GSPlayer_PGameSettingsCh_006225a0
};
WatcomTypeInfo g_SNetPlayerTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_netgame_cpp_SNetPlayer_ctor_FUN_00530a80,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)core_netgame_cpp_SNetPlayer_copy_FUN_00530a90,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .instance_size = (int)sizeof(SNetPlayer),
    .class_name = (char *)s_SNetPlayer_0062258c
};
WatcomTypeInfo g_CMouseTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)engine_ncursfx_cpp_CMouse_ctor_FUN_00531220,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)engine_ncursfx_cpp_CMouse_dtor_FUN_00531280,
    .instance_size = (int)sizeof(CMouse),
    .class_name = (char *)s_CMouse_00622708
};
WatcomTypeInfo g_CPassengerTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_passngr_cpp_CPassenger_ctor_FUN_00532770,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_passngr_cpp_CPassenger_dtor_FUN_00532850,
    .instance_size = (int)sizeof(CPassenger),
    .class_name = (char *)s_CPassenger_00622720
};
WatcomTypeInfo g_CPathMapTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_path_cpp_CPathMap_ctor_FUN_00532fe0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_path_cpp_CPathMap_dtor_FUN_00533060,
    .instance_size = (int)sizeof(CPathMap),
    .class_name = (char *)s_CPathMap_006227f8
};
WatcomTypeInfo g_CPendulumTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_pendulum_cpp_CPendulum_ctor_FUN_00536020,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_pendulum_cpp_CPendulum_dtor_FUN_00537440,
    .instance_size = (int)sizeof(CPendulum),
    .class_name = (char *)s_CPendulum_0062280c
};
WatcomTypeInfo g_CPackedBitmapTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)cockpit_pkbitmap_cpp_CPackedBitmap_ctor_FUN_00537490,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)cockpit_pkbitmap_cpp_CPackedBitmap_dtor_FUN_00537500,
    .instance_size = (int)sizeof(CPackedBitmap),
    .class_name = (char *)s_CPackedBitmap_00622828
};
WatcomTypeInfo g_CPodTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)engine_pod_cpp_CPod_ctor_FUN_0053c5c0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)engine_pod_cpp_CPod_dtor_FUN_0053c5f0,
    .instance_size = (int)sizeof(CPod),
    .class_name = (char *)s_CPod_00622a54
};
WatcomTypeInfo g_CPodFileTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)engine_pod_cpp_CPodFile_ctor_FUN_0053b1a0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)engine_pod_cpp_CPodFile_dtor_FUN_0053b210,
    .instance_size = (int)sizeof(CPodFile),
    .class_name = (char *)s_CPodFile_00622a44
};
WatcomTypeInfo g_CDemonPodTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_podmain_cpp_CDemonPod_ctor_FUN_0053d710,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_podmain_cpp_CDemonPod_dtor_FUN_0053d730,
    .instance_size = (int)sizeof(CDemonPod),
    .class_name = (char *)s_CDemonPod_00622a74
};
WatcomTypeInfo g_CRifleTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_rifle_cpp_CRifle_ctor_FUN_0053ff20,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_rifle_cpp_CRifle_dtor_FUN_005409c0,
    .instance_size = (int)sizeof(CRifle),
    .class_name = (char *)s_CRifle_00622a90
};
WatcomTypeInfo g_CScatTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_scat_cpp_CScat_ctor_FUN_00540ad0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_scat_cpp_CScat_dtor_FUN_00543070,
    .instance_size = (int)sizeof(CScat),
    .class_name = (char *)s_CScat_00622aa4
};
WatcomTypeInfo g_CScriptTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_script_cpp_CScript_ctor_FUN_005436d0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_script_cpp_CScript_dtor_FUN_00543710,
    .instance_size = (int)sizeof(CScript),
    .class_name = (char *)s_CScript_00622bb4
};
WatcomTypeInfo g_CSentinelTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_sentinel_cpp_CSentinel_ctor_FUN_0054ba10,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_sentinel_cpp_CSentinel_dtor_FUN_0054ce30,
    .instance_size = (int)sizeof(CSentinel),
    .class_name = (char *)s_CSentinel_00622bc8
};
WatcomTypeInfo g_CDemonSetTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_set_cpp_CDemonSet_ctor_FUN_0054d000,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_set_cpp_CDemonSet_dtor_FUN_0054d340,
    .instance_size = (int)sizeof(CDemonSet),
    .class_name = (char *)s_CDemonSet_00622fb8
};
WatcomTypeInfo g_CDemonRaytraceTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_dtrace_cpp_CDemonRaytrace_ctor_FUN_0048a8f0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_dtrace_cpp_CDemonRaytrace_dtor_FUN_0048a930,
    .instance_size = (int)sizeof(CDemonRaytrace),
    .class_name = (char *)s_CDemonRaytrace_00622fa0
};
WatcomTypeInfo g_C3DSCameraTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_setutil_cpp_C3DSCamera_ctor_FUN_0055c0b0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_setutil_cpp_C3DSCamera_dtor_FUN_0055c0e0,
    .instance_size = (int)sizeof(C3DSCamera),
    .class_name = (char *)s_C3DSCamera_00622f8c
};
WatcomTypeInfo g_C3DSLightTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_setutil_cpp_C3DSLight_ctor_FUN_0055c7e0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .instance_size = (int)sizeof(C3DSLight),
    .class_name = (char *)s_C3DSLight_00622f78
};
WatcomTypeInfo g_SRoomTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_set_cpp_SRoom_ctor_FUN_00556130,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .instance_size = (int)sizeof(SRoom),
    .class_name = (char *)s_SRoom_CDemonSet_00622f60
};
WatcomTypeInfo g_SVDBoxTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_set_cpp_SVDBox_ctor_FUN_00556140,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .instance_size = (int)sizeof(SVDBox),
    .class_name = (char *)s_SVDBox_00622f50
};
WatcomTypeInfo g_SRaytraceStateTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_setcolid_cpp_SRaytraceState_ctor_FUN_005596f0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_setcolid_cpp_SRaytraceState_dtor_FUN_00559700,
    .instance_size = (int)sizeof(SRaytraceState),
    .class_name = (char *)s_SRaytraceState_00622fc9
};
WatcomTypeInfo g_CShadowTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_shadow_cpp_CShadow_ctor_FUN_0055dad0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_shadow_cpp_CShadow_dtor_FUN_005603b0,
    .instance_size = (int)sizeof(CShadow),
    .class_name = (char *)s_CShadow_006231c4
};
WatcomTypeInfo g_CShadowscTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_shadowsc_cpp_CShadowsc_ctor_FUN_005604a0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_shadowsc_cpp_CShadowsc_dtor_FUN_005614d0,
    .instance_size = (int)sizeof(CShadowsc),
    .class_name = (char *)s_CShadowsc_006231d8
};
WatcomTypeInfo g_CShotgunTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_shotgun_cpp_CShotgun_ctor_FUN_005615c0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_shotgun_cpp_CShotgun_dtor_FUN_00562360,
    .instance_size = (int)sizeof(CShotgun),
    .class_name = (char *)s_CShotgun_006231f0
};
WatcomTypeInfo g_CShovelTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_shovel_cpp_CShovel_ctor_FUN_00562410,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_shovel_cpp_CShovel_dtor_FUN_005624f0,
    .instance_size = (int)sizeof(CShovel),
    .class_name = (char *)s_CShovel_00623204
};
WatcomTypeInfo g_CSimBoxTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_simbox_cpp_CSimBox_ctor_FUN_005625a0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_simbox_cpp_CSimBox_dtor_FUN_00562b00,
    .instance_size = (int)sizeof(CSimBox),
    .class_name = (char *)s_CSimBox_00623218
};
WatcomTypeInfo g_SVertTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_skeleton_cpp_SVert_ctor_FUN_0056b990,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .instance_size = (int)sizeof(SVert),
    .class_name = (char *)s_SVert_CDeformableModel_00623279
};
WatcomTypeInfo g_CDeformableModelTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_skeleton_cpp_CDeformableModel_ctor_FUN_00563690,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_skeleton_cpp_CDeformableModel_dtor_FUN_005637b0,
    .instance_size = (int)sizeof(CDeformableModel),
    .class_name = (char *)s_CDeformableModel_00623261
};
WatcomTypeInfo g_CSkeletonTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_skeleton_cpp_CSkeleton_ctor_FUN_00562dd0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_skeleton_cpp_CSkeleton_dtor_FUN_00562e30,
    .instance_size = (int)sizeof(CSkeleton),
    .class_name = (char *)s_CSkeleton_00623250
};
WatcomTypeInfo g_CSmileyTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_smiley_cpp_CSmiley_ctor_FUN_0056be50,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_smiley_cpp_CSmiley_dtor_FUN_0056d400,
    .instance_size = (int)sizeof(CSmiley),
    .class_name = (char *)s_CSmiley_006232a0
};
WatcomTypeInfo g_SfxSlotTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)sound_sndmain_cpp_CSfxSlot_ctor_FUN_00577490,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)sound_sndmain_cpp_CSfxSlot_dtor_FUN_005774b0,
    .instance_size = (int)sizeof(CSfxSlot),
    .class_name = (char *)s_SfxSlot_00623594
};
WatcomTypeInfo g_SfxOptionsTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)sound_sndmain_cpp_CSfxOptions_ctor_FUN_00577460,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)sound_sndmain_cpp_CSfxOptions_dtor_FUN_005774c0,
    .instance_size = (int)sizeof(CSfxOptions),
    .class_name = (char *)s_SfxOptions_00623574
};
WatcomTypeInfo g_SfxSampleTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)sound_sndmain_cpp_CSfxSample_ctor_FUN_0056fe10,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)sound_sndmain_cpp_CSfxSample_dtor_FUN_0056fe80,
    .instance_size = (int)sizeof(CSfxSample),
    .class_name = (char *)s_SfxSample_00623554
};
WatcomTypeInfo g_CMP3DecoderTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)sound_mp3_cpp_CMP3Decoder_ctor_FUN_0052ae40,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)sound_mp3_cpp_CMP3Decoder_dtor_FUN_0052ae80,
    .instance_size = (int)sizeof(CMP3Decoder),
    .class_name = (char *)s_CMP3Decoder_00623534
};
WatcomTypeInfo g_STrainNoiseTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_sound_cpp_STrainNoise_ctor_FUN_0057dc20,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_sound_cpp_STrainNoise_dtor_FUN_0057dc30,
    .instance_size = (int)sizeof(STrainNoise),
    .class_name = (char *)s_STrainNoise_00623944
};
WatcomTypeInfo g_CSpikeTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_spike_cpp_CSpike_ctor_FUN_00582f90,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_spike_cpp_CSpike_dtor_FUN_00583d10,
    .instance_size = (int)sizeof(CSpike),
    .class_name = (char *)s_CSpike_006258ec
};
WatcomTypeInfo g_CStairsTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_stairs_cpp_CStairs_ctor_FUN_00584940,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_stairs_cpp_CStairs_dtor_FUN_00584e00,
    .instance_size = (int)sizeof(CStairs),
    .class_name = (char *)s_CStairs_0062590c
};
WatcomTypeInfo g_CTempleStoneTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_stone_cpp_CTempleStone_ctor_FUN_00584eb0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_stone_cpp_CTempleStone_dtor_FUN_00584f70,
    .instance_size = (int)sizeof(CTempleStone),
    .class_name = (char *)s_CTempleStone_00625920
};
WatcomTypeInfo g_CStrangerTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_stranger_cpp_CStranger_ctor_FUN_00585270,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_stranger_cpp_CStranger_dtor_FUN_00591e60,
    .instance_size = (int)sizeof(CStranger),
    .class_name = (char *)s_CStranger_00625938
};
WatcomTypeInfo g_CSuccubusTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_succubus_cpp_CSuccubus_ctor_FUN_00591f10,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_succubus_cpp_CSuccubus_dtor_FUN_00592ce0,
    .instance_size = (int)sizeof(CSuccubus),
    .class_name = (char *)s_CSuccubus_00625950
};
WatcomTypeInfo g_CSvetlanaTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_svetlana_cpp_CSvetlana_ctor_FUN_00592e00,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_svetlana_cpp_CSvetlana_dtor_FUN_00594680,
    .instance_size = (int)sizeof(CSvetlana),
    .class_name = (char *)s_CSvetlana_00625980
};
WatcomTypeInfo g_CDrummerTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_tbplayer_cpp_CDrummer_ctor_FUN_00594a00,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_tbplayer_cpp_CDrummer_dtor_FUN_00594cb0,
    .instance_size = (int)sizeof(CDrummer),
    .class_name = (char *)s_CDrummer_006259b0
};
WatcomTypeInfo g_CBassPlayerTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_tbplayer_cpp_CBassPlayer_ctor_FUN_00594780,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_tbplayer_cpp_CBassPlayer_dtor_FUN_00594d50,
    .instance_size = (int)sizeof(CBassPlayer),
    .class_name = (char *)s_CBassPlayer_0062599c
};
WatcomTypeInfo g_CTeleportTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_teleport_cpp_CTeleport_ctor_FUN_00594f20,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_teleport_cpp_CTeleport_dtor_FUN_00595100,
    .instance_size = (int)sizeof(CTeleport),
    .class_name = (char *)s_CTeleport_006259e0
};
WatcomTypeInfo g_CTeleportDestTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_teleport_cpp_CTeleportDest_ctor_FUN_00594e70,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_teleport_cpp_CTeleportDest_dtor_FUN_00595150,
    .instance_size = (int)sizeof(CTeleportDest),
    .class_name = (char *)s_CTeleportDest_006259c8
};
WatcomTypeInfo g_CTentacleTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_tentacle_cpp_CTentacle_ctor_FUN_00595200,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_tentacle_cpp_CTentacle_dtor_FUN_00596000,
    .instance_size = (int)sizeof(CTentacle),
    .class_name = (char *)s_CTentacle_006259f8
};
WatcomTypeInfo g_CTextureListTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_texlist_cpp_CTextureList_ctor_FUN_005960b0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_texlist_cpp_CTextureList_dtor_FUN_005960c0,
    .instance_size = (int)sizeof(CTextureList),
    .class_name = (char *)s_CTextureList_00625a20
};
WatcomTypeInfo g_CTommyGunTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_tommygun_cpp_CTommyGun_ctor_FUN_00598380,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_tommygun_cpp_CTommyGun_dtor_FUN_00598fc0,
    .instance_size = (int)sizeof(CTommyGun),
    .class_name = (char *)s_CTommyGun_00625a38
};
WatcomTypeInfo g_CTheHandTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_thehand_cpp_CTheHand_ctor_FUN_00599070,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_thehand_cpp_CTheHand_dtor_FUN_00599c20,
    .instance_size = (int)sizeof(CTheHand),
    .class_name = (char *)s_CTheHand_00625a50
};
WatcomTypeInfo g_CTrapTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_trap_cpp_CTrap_ctor_FUN_00599d10,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_trap_cpp_CTrap_dtor_FUN_0059a140,
    .instance_size = (int)sizeof(CTrap),
    .class_name = (char *)s_CTrap_00625a64
};
WatcomTypeInfo g_CTrashTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_trash_cpp_CTrash_ctor_FUN_0059a1f0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_trash_cpp_CTrash_dtor_FUN_0059af00,
    .instance_size = (int)sizeof(CTrash),
    .class_name = (char *)s_CTrash_00625a78
};
WatcomTypeInfo g_CTriggerTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_trigger_cpp_CTrigger_ctor_FUN_0059afb0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_trigger_cpp_CTrigger_dtor_FUN_0059c420,
    .instance_size = (int)sizeof(CTrigger),
    .class_name = (char *)s_CTrigger_00625a8c
};
WatcomTypeInfo g_SocketTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)support_trisock_cpp_CSocket_ctor_FUN_0059c8e0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)support_trisock_cpp_Socket_copy_FUN_0059c8b0,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)support_trisock_cpp_CSocket_dtor_FUN_0059c8f0,
    .instance_size = (int)sizeof(CSocket),
    .class_name = (char *)s_Socket_00625bb4
};
WatcomTypeInfo g_IpAddrTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)support_trisock_cpp_IpAddr_ctor_FUN_0059f300,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)core_netgame_cpp_IpAddr_copy_FUN_00530bd0,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .instance_size = 0x00000004 /* FIXME(64bit): unresolved WatcomTypeInfo type, 32-bit-only size */,
    .class_name = (char *)s_IpAddr_00625ba4
};
WatcomTypeInfo g_COutStreamDebugTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)support_trstream_cpp_COutStreamDebug_ctor_FUN_005a1e10,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)support_trstream_cpp_COutStreamDebug_dtor_FUN_005a1e30,
    .instance_size = (int)sizeof(COutStreamDebug),
    .class_name = (char *)s_COutStreamDebug_00625bf0
};
WatcomTypeInfo g_CTurretTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_turret_cpp_CTurret_ctor_FUN_005a2040,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_turret_cpp_CTurret_dtor_FUN_005a3e60,
    .instance_size = (int)sizeof(CTurret),
    .class_name = (char *)s_CTurret_00625c0c
};
WatcomTypeInfo g_CTVBatTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_tvbat_cpp_CTVBat_ctor_FUN_005a3f40,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_tvbat_cpp_CTVBat_dtor_FUN_005a5080,
    .instance_size = (int)sizeof(CTVBat),
    .class_name = (char *)s_CTVBat_00625c20
};
WatcomTypeInfo g_CVampireBossTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_vampboss_cpp_CVampireBoss_ctor_FUN_005a5170,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_vampboss_cpp_CVampireBoss_dtor_FUN_005a7420,
    .instance_size = (int)sizeof(CVampireBoss),
    .class_name = (char *)s_CVampireBoss_00625c34
};
WatcomTypeInfo g_CTireTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_vehicle_cpp_CTire_ctor_FUN_005a8a80,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .instance_size = (int)sizeof(CTire),
    .class_name = (char *)s_CTire_00625c5c
};
WatcomTypeInfo g_CVehicleTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_vehicle_cpp_CVehicle_ctor_FUN_005a7620,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_vehicle_cpp_CVehicle_dtor_FUN_005a8a10,
    .instance_size = (int)sizeof(CVehicle),
    .class_name = (char *)s_CVehicle_00625c4c
};
WatcomTypeInfo g_CCryptVesselTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_vessel_cpp_CCryptVessel_ctor_FUN_005a8b00,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_vessel_cpp_CCryptVessel_dtor_FUN_005a9900,
    .instance_size = (int)sizeof(CCryptVessel),
    .class_name = (char *)s_CCryptVessel_00625c70
};
WatcomTypeInfo g_CWaterTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_water_cpp_CWater_ctor_FUN_005a99e0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_water_cpp_CWater_dtor_FUN_005a9a00,
    .instance_size = (int)sizeof(CWater),
    .class_name = (char *)s_CWater_00625e68
};
WatcomTypeInfo g_SWaterVertexTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_wateract_cpp_SWaterVertex_ctor_FUN_005ab840,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .instance_size = (int)sizeof(SWaterVertex),
    .class_name = (char *)s_SWaterVertex_00626010
};
WatcomTypeInfo g_CWaterActorTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_wateract_cpp_CWaterActor_ctor_FUN_005aa5d0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_wateract_cpp_CWaterActor_dtor_FUN_005ab7f0,
    .instance_size = (int)sizeof(CWaterActor),
    .class_name = (char *)s_CWaterActor_00625ffc
};
WatcomTypeInfo g_CWayPointTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_waypoint_cpp_CWayPoint_ctor_FUN_005ab9c0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_waypoint_cpp_CWayPoint_dtor_FUN_005abd30,
    .instance_size = (int)sizeof(CWayPoint),
    .class_name = (char *)s_CWayPoint_00626028
};
WatcomTypeInfo g_CWeaponTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_weapon_cpp_CWeapon_ctor_FUN_005ad4c0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_weapon_cpp_CWeapon_dtor_FUN_005ad5d0,
    .instance_size = (int)sizeof(CWeapon),
    .class_name = (char *)s_CWeapon_00626040
};
WatcomTypeInfo g_CWerewolfTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_werewolf_cpp_CWerewolf_ctor_FUN_005af2d0,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_werewolf_cpp_CWerewolf_dtor_FUN_005b1a40,
    .instance_size = (int)sizeof(CWerewolf),
    .class_name = (char *)s_CWerewolf_006260b8
};
WatcomTypeInfo g_CWinFontTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = nullptr,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)engine_winfont_cpp_CWinFont_dtor_FUN_005b1b90,
    .instance_size = (int)sizeof(CWinFont),
    .class_name = (char *)s_CWinFont_006260c9
};
WatcomTypeInfo g_CYowTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_yow_cpp_CYow_ctor_FUN_005b8160,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_yow_cpp_CYow_dtor_FUN_005b95a0,
    .instance_size = (int)sizeof(CYow),
    .class_name = (char *)s_CYow_006260f8
};
WatcomTypeInfo g_CZombieTypeInfo = {
    .type_flags = 0x00020100,
    .ctor = (WATCOM_DEFAULT_CONSTRUCTOR_FUNC *)core_zombie_cpp_CZombie_ctor_FUN_005bab10,
    .copy = (WATCOM_COPY_CONSTRUCTOR_FUNC *)crt_cpp_c_pureVirtualStub_FUN_005bfae6,
    .dtor = (WATCOM_VIRTUAL_DESTRUCTOR_FUNC *)core_zombie_cpp_CZombie_dtor_FUN_005bedf0,
    .instance_size = (int)sizeof(CZombie),
    .class_name = (char *)s_CZombie_00626108
};

// int
int g_DefaultStreamBufferSize = 0x1A4;
int g_INT_0060852e = 0x3B001F;

// short
short g_DaysInMonth_Normal = 0;
short g_SHORT_00608544 = 0x16D;
short g_DaysInMonth_Leap = 0;

// void*
void* g_SPageResourceVTable = (void*)core_fldnotes_cpp_SPageResource_dtor_FUN_004ba760;
void* g_SPageResourceTextVTable = (void*)core_fldnotes_cpp_SPageResourceText_dtor_FUN_004ba8d0;
void* g_SPageResourceBitmapVTable = (void*)core_fldnotes_cpp_SPageResourceBitmap_dtor_FUN_004baad0;
void* g_SPageResourceTwanaCharacterVTable = (void*)core_fldnotes_cpp_SPageResourceTwanaCharacter_dtor_FUN_004babf0;
void* g_SPageResourceTwanaEntryVTable = (void*)core_fldnotes_cpp_SPageResourceTwanaEntry_dtor_FUN_004bad40;
void* g_SPageResourceMapVTable = (void*)core_fldnotes_cpp_SPageResourceMap_dtor_FUN_004bf670;
void* g_CDeformableModelInstanceVTable = (void*)core_skeleton_cpp_CDeformableModelInstance_dtor_FUN_005673f0;

// void*[10]
void* g_COutStreamFileVTable[10] = {
    (void*)support_trstream_cpp_COutStreamFile_dtor_FUN_005a1860, (void*)support_trstream_cpp_COutStreamFile_putChar_FUN_005a18c0, (void*)support_trstream_cpp_COutStreamFile_write_FUN_005a18f0, (void*)support_trstream_cpp_COutStreamFile_seek_FUN_005a1940,
    (void*)support_trstream_cpp_COutStreamFile_tell_FUN_005a1970, (void*)support_trstream_cpp_COutStreamFile_isOpen_FUN_005a1990, (void*)support_trstream_cpp_COutStreamFile_close_FUN_005a19b0, (void*)support_trstream_cpp_COutStreamFile_open_FUN_005a19e0,
    (void*)support_trstream_cpp_COutStreamFile_openInDirectory_FUN_005a1a20, (void*)support_trstream_cpp_COutStreamFile_attach_FUN_005a1a70
};

// void*[12]
void* g_CInStreamMemoryVTable[12] = {
    (void*)support_trstream_cpp_CInStreamMemory_dtor_FUN_005a11e0, (void*)support_trstream_cpp_CInStreamMemory_getChar_FUN_005a1240, (void*)support_trstream_cpp_CInStreamMemory_ungetChar_FUN_005a1290, (void*)support_trstream_cpp_CInStreamMemory_peekChar_FUN_005a12d0,
    (void*)support_trstream_cpp_CInStreamMemory_read_FUN_005a1300, (void*)support_trstream_cpp_CInStreamMemory_seek_FUN_005a1360, (void*)support_trstream_cpp_CInStreamMemory_tell_FUN_005a13b0, (void*)support_trstream_cpp_CInStreamFile_isOpen_FUN_005a0d70,
    (void*)support_trstream_cpp_CInStreamMemory_isEof_FUN_005a13d0, (void*)support_trstream_cpp_CInStreamMemory_close_FUN_005a1400, (void*)support_trstream_cpp_CInStreamMemory_open_FUN_005a1450, (void*)support_trstream_cpp_CInStreamMemory_openOwned_FUN_005a1480
};

// void*[2]
void* g_ARRAY_PTR_00600f94[2] = {(void*)core_game_cpp_CGame_setGogglesActive_FUN_004d1760, (void*)core_game_cpp_CGame_setSpecialViewActive_FUN_004d17c0};

// void*[3]
void* g_ARRAY_PTR_00602bcc[3] = {(void*)engine_keys_cpp_CKeys_getKeyState_FUN_004fd220, (void*)engine_keys_cpp_CKeys_getAndClearKeyState_FUN_004fd230, (void*)engine_keys_cpp_clearKeypresses_FUN_004fd250};

// void*[5]
void* g_ARRAY_PTR_006045b0[5] = {
    (void*)engine_palette_cpp_CFont_dtor_FUN_00531ed0, (void*)crt_unknown_c_FUN_005c10a1, (void*)crt_unknown_c_FUN_005c10a1, (void*)crt_unknown_c_FUN_005c10a1,
    (void*)engine_palette_cpp_CFont_getLineSpacing_FUN_00532120
};
void* g_ARRAY_PTR_00607404[5] = {
    (void*)support_trstream_cpp_COutStream_dtor_FUN_005a14b0, (void*)crt_unknown_c_FUN_005c10a1, (void*)crt_unknown_c_FUN_005c10a1, (void*)support_trstream_cpp_COutStream_seek_FUN_005a1390,
    (void*)support_trstream_cpp_COutStream_tell_FUN_005a13c0
};
void* g_COutStreamDebugVTable[5] = {
    (void*)support_trstream_cpp_COutStreamDebug_dtor_FUN_005a1e30, (void*)support_trstream_cpp_COutStreamDebug_putChar_FUN_005a1e90, (void*)support_trstream_cpp_COutStreamDebug_write_FUN_005a1ec0, (void*)support_trstream_cpp_COutStreamDebug_seek_FUN_005a1f80,
    (void*)support_trstream_cpp_COutStreamDebug_tell_FUN_005a1fb0
};

// void*[6]
void* g_CDemonPodVTable[6] = {
    (void*)core_podmain_cpp_CDemonPod_dtor_FUN_0053d730, (void*)core_podmain_cpp_CDemonPod_load_FUN_0053d580, (void*)engine_pod_cpp_CPod_findFile_FUN_0053cf50, (void*)engine_pod_cpp_CPod_mount_FUN_0053c650,
    (void*)engine_pod_cpp_CPod_dismount_FUN_0053c800, (void*)engine_pod_cpp_CPod_remount_FUN_0053c750
};

// void*[7]
void* g_COutStreamMemoryVTable[7] = {
    (void*)support_trstream_cpp_COutStreamMemory_dtor_FUN_005a1b60, (void*)support_trstream_cpp_COutStreamMemory_putChar_FUN_005a1bc0, (void*)support_trstream_cpp_COutStreamMemory_write_FUN_005a1c30, (void*)support_trstream_cpp_COutStreamMemory_seek_FUN_005a1cc0,
    (void*)support_trstream_cpp_COutStreamMemory_tell_FUN_005a1d10, (void*)support_trstream_cpp_COutStreamMemory_close_FUN_005a1d20, (void*)support_trstream_cpp_COutStreamMemory_open_FUN_005a1d60
};

// void*[9]
void* g_ARRAY_PTR_00607354[9] = {
    (void*)support_trstream_cpp_CInStream_dtor_FUN_0059f550, (void*)crt_unknown_c_FUN_005c10a1, (void*)support_trstream_cpp_CInStream_ungetChar_FUN_0059f580, (void*)crt_unknown_c_FUN_005c10a1,
    (void*)crt_unknown_c_FUN_005c10a1, (void*)support_trstream_cpp_CInStream_ungetChar_FUN_0059f580, (void*)support_trstream_cpp_CInStream_tell_FUN_0059f590, (void*)crt_unknown_c_FUN_005c10a1,
    (void*)crt_unknown_c_FUN_005c10a1
};

