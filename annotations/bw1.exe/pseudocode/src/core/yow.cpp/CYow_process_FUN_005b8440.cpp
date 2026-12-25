// Name: core_yow.cpp_CYow_process_FUN_005b8440
// Address: 005b8440
// Address Range: [[005b8440, 005b8e9f]]
// Convention: __cdecl
// Signature: void __cdecl core_yow_cpp_CYow_process_FUN_005b8440(CYow *this_ptr,float delta_time)

#include "nocturne.h"

/* WARNING: Type propagation algorithm not settling */

void __cdecl core_yow_cpp_CYow_process_FUN_005b8440(CYow *this_ptr,float delta_time)

{
  CDeformableModelInstance *pCVar1;
  CVector3f *pCVar2;
  EWalkState EVar3;
  CCharacter *pCVar4;
  CEventList *this_ptr_00;
  CSound *pCVar5;
  int iVar6;
  EDeathState EVar7;
  SMotion *pSVar8;
  CYow *pCVar9;
  uint uVar10;
  CPathMap *path_map;
  byte bVar11;
  float afStackY_1108 [997];
  CGore *this_ptr_01;
  CVector3f *pCVar12;
  float fVar13;
  int iVar14;
  SDamageInfo *damage_info;
  EBloodType blood_type;
  float max_distance;
  SDamageInfo SStack_15c;
  float fStack_120;
  float afStack_11c [4];
  float fStack_10c;
  CVector3f CStack_108;
  CVector3f CStack_fc;
  CVector3f CStack_f0;
  float fStack_e4;
  float afStack_e0 [4];
  float fStack_d0;
  CVector3f CStack_cc;
  CVector3f CStack_c0;
  CVector3f CStack_b4;
  CVector3f CStack_a8;
  float fStack_9c;
  float afStack_98 [2];
  CVector3f CStack_90;
  float fStack_84;
  float afStack_80 [2];
  CVector3f CStack_78;
  float fStack_6c;
  float afStack_68 [4];
  float fStack_58;
  CVector3f CStack_54;
  float fStack_48;
  float afStack_44 [4];
  float fStack_34;
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  CMotionController *pCStack_24;
  int iStack_20;
  float fStack_1c;
  float fStack_18;
  float fStack_14;
  
  bVar11 = 0;
  iVar6 = core_charactr_cpp_CCharacter_processCharacter_FUN_0042e1a0
                    ((CCharacter *)this_ptr,delta_time);
  if (iVar6 == 0) {
    return;
  }
  if ((((this_ptr->base).base.model.part_data.visibility_flags[this_ptr->part_indices[5]] == 0) ||
      ((this_ptr->base).base.model.part_data.visibility_flags[this_ptr->part_indices[6]] == 0)) &&
     (EVar7 = (*(((this_ptr->base).base.base.vtable._uc)->_uc).getDeathState)
                        ((CCharacter *)this_ptr), EVar7 == DEATH_STATE_ALIVE)) {
    core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
              (&(this_ptr->base).base.model.base,0x10,1);
  }
  core_charactr_cpp_CCharacter_processSmoking_FUN_00434790((CCharacter *)this_ptr,delta_time);
  core_charactr_cpp_CCharacter_findSomethingToLookAt_FUN_00432f10
            ((CCharacter *)this_ptr,delta_time,(uint)((this_ptr->base).pool_me == 1));
  (this_ptr->base).base.model.accumulated_root_motion.z = 0.0;
  (this_ptr->base).base.model.accumulated_root_motion.y =
       (this_ptr->base).base.model.accumulated_root_motion.z;
  (this_ptr->base).base.model.accumulated_root_motion.x =
       (this_ptr->base).base.model.accumulated_root_motion.y;
  fStack_2c = delta_time * (this_ptr->base).speed * this_ptr->difficulty_speed_scale;
  pCVar1 = &(this_ptr->base).base.model;
  while (0.0 < fStack_2c) {
    iVar6 = core_motion_cpp_CMotionController_advance_FUN_00524270(&pCVar1->base,&fStack_2c);
    core_charactr_cpp_CCharacter_processMotion_FUN_00434a80((CCharacter *)this_ptr,iVar6);
  }
  pSVar8 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_00524770(&pCVar1->base);
  fVar13 = (this_ptr->base).speed;
  iVar6 = pSVar8->state_index;
  (this_ptr->base).base.walk_step_speed = (this_ptr->base).base.model.accumulated_root_motion.z;
  iStack_20 = iVar6;
  core_charactr_cpp_CCharacter_updateTurnSpeed_FUN_00435320
            ((CCharacter *)this_ptr,delta_time * fVar13);
  if (iVar6 == 8) {
    (this_ptr->base).base.turn_speed = (this_ptr->base).base.turn_speed * (float)2;
  }
  iVar6 = core_charactr_cpp_CCharacter_processWalking_FUN_00432240
                    ((CCharacter *)this_ptr,delta_time);
  if (iVar6 == 0) {
    switch(iStack_20) {
    case 0:
    case 1:
    case 2:
    case 3:
      iVar6 = core_enemy_cpp_CEnemy_updatePatrol_FUN_004a0fe0(&this_ptr->base,delta_time);
      pCStack_24 = &(this_ptr->base).base.model.base;
      if (iVar6 == 0) {
        (*(((this_ptr->base).base.base.vtable._ue)->_ue).updateVictim)(&this_ptr->base,delta_time);
        pCVar4 = (this_ptr->base).victim;
        if (pCVar4 != (CCharacter *)0x0) {
          afStack_e0[2] =
               (pCVar4->base).location.position.x - (this_ptr->base).base.base.location.position.x;
          afStack_e0[3] =
               (pCVar4->base).location.position.y - (this_ptr->base).base.base.location.position.y;
          fStack_d0 = (pCVar4->base).location.position.z -
                      (this_ptr->base).base.base.location.position.z;
          fStack_120 = afStack_e0[2];
          afStack_11c[(uint)bVar11 * -2] = afStack_e0[(uint)bVar11 * -2 + 3];
          afStack_11c[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
               afStack_e0[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 4];
          fStack_34 = afStack_11c[1] * afStack_11c[1] +
                      fStack_120 * fStack_120 + afStack_11c[0] * afStack_11c[0];
          fStack_30 = (float)(((int)fStack_34 >> 1) + g_FastSqrtMagic);
          if (fStack_30 < 9.0f) {
            iVar14 = 1;
            iVar6 = core_actor_cpp_getRandomInt_FUN_0040cc60(0,2);
            iVar6 = iVar6 + 5;
          }
          else {
            iVar14 = 1;
            iVar6 = core_actor_cpp_getRandomInt_FUN_0040cc60(0,0);
            iVar6 = iVar6 + 8;
          }
          core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0(pCStack_24,iVar6,iVar14);
          iVar6 = core_sound_cpp_CSound_isSoundPlaying_FUN_0057d9c0
                            (g_CSound_PTR_006236b8,this_ptr->sfx_handle);
          if (iVar6 == 0) {
            uVar10 = (*((this_ptr->base).base.base.vtable._ub)->playSound)
                               ((CDemonActor *)this_ptr,"dog-alert?.wav");
            this_ptr->sfx_handle = uVar10;
          }
        }
      }
      else {
        fStack_14 = core_motion_cpp_CMotionController_frameToMarkerPosition_FUN_00525020(pCStack_24)
        ;
        if ((float)0.90000000000000002 < fStack_14) {
          iVar14 = 1;
          iVar6 = core_actor_cpp_getRandomInt_FUN_0040cc60(0,2);
          core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                    (pCStack_24,iVar6 + 5,iVar14);
        }
      }
      break;
    case 5:
    case 6:
    case 7:
    case 8:
      iVar6 = core_actor_cpp_randomChance_FUN_0040cd00(0.01);
      if ((iVar6 != 0) &&
         (iVar6 = core_sound_cpp_CSound_isSoundPlaying_FUN_0057d9c0
                            (g_CSound_PTR_006236b8,this_ptr->sfx_handle), iVar6 == 0)) {
        uVar10 = (*((this_ptr->base).base.base.vtable._ub)->playSound)
                           ((CDemonActor *)this_ptr,"dog-alert?.wav");
        this_ptr->sfx_handle = uVar10;
      }
      (*(((this_ptr->base).base.base.vtable._ue)->_ue).updateVictim)(&this_ptr->base,delta_time);
      pCVar4 = (this_ptr->base).victim;
      if (pCVar4 == (CCharacter *)0x0) {
        iVar6 = core_enemy_cpp_CEnemy_updatePatrol_FUN_004a0fe0(&this_ptr->base,delta_time);
        pCVar1 = &(this_ptr->base).base.model;
        if (iVar6 == 0) {
          iVar14 = 1;
          iVar6 = core_actor_cpp_getRandomInt_FUN_0040cc60(0,3);
          core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0(&pCVar1->base,iVar6,iVar14)
          ;
        }
        else {
          fStack_14 = core_motion_cpp_CMotionController_frameToMarkerPosition_FUN_00525020
                                (&pCVar1->base);
          if ((float)0.90000000000000002 < fStack_14) {
            iVar14 = 1;
            iVar6 = core_actor_cpp_getRandomInt_FUN_0040cc60(0,2);
            core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                      (&pCVar1->base,iVar6 + 5,iVar14);
          }
        }
        break;
      }
      fStack_84 = (this_ptr->base).base.base.location.position.x -
                  (pCVar4->base).location.position.x;
      afStack_80[0] =
           (this_ptr->base).base.base.location.position.y - (pCVar4->base).location.position.y;
      afStack_80[1] =
           (this_ptr->base).base.base.location.position.z - (pCVar4->base).location.position.z;
      afStack_11c[2] = fStack_84;
      afStack_11c[(uint)bVar11 * -2 + 3] = afStack_80[(uint)bVar11 * -2];
      afStack_11c[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 4] =
           afStack_80[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
      fStack_28 = SQRT(fStack_10c * fStack_10c +
                       afStack_11c[2] * afStack_11c[2] + afStack_11c[3] * afStack_11c[3]);
      fStack_18 = fStack_28;
      if ((((9.0f < fStack_28) && (iStack_20 == 5)) || (iStack_20 == 6)) ||
         (iStack_20 == 7)) {
        pCVar1 = &(this_ptr->base).base.model;
        if ((this_ptr->base).attack_cooldown <= (float)0.5) {
          fStack_14 = core_motion_cpp_CMotionController_frameToMarkerPosition_FUN_00525020
                                (&pCVar1->base);
          if ((float)0.90000000000000002 < fStack_14) {
            iVar14 = 1;
            iVar6 = core_actor_cpp_getRandomInt_FUN_0040cc60(0,0);
            iVar6 = iVar6 + 8;
            goto LAB_005b8bfc;
          }
        }
        else {
          fStack_14 = core_motion_cpp_CMotionController_frameToMarkerPosition_FUN_00525020
                                (&pCVar1->base);
          if ((float)0.90000000000000002 < fStack_14) {
            iVar14 = 1;
            iVar6 = core_actor_cpp_getRandomInt_FUN_0040cc60(0,2);
            iVar6 = iVar6 + 5;
LAB_005b8bfc:
            core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                      (&pCVar1->base,iVar6,iVar14);
          }
        }
      }
      if (((8.0f < fStack_28) && (fStack_28 < 12.0f)) &&
         (iVar6 = core_actor_cpp_getRandomInt_FUN_0040cc60(0,10), iVar6 == 5)) {
        iVar14 = 1;
        iVar6 = core_actor_cpp_getRandomInt_FUN_0040cc60(0,1);
        core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                  (&(this_ptr->base).base.model.base,iVar6 + 9,iVar14);
        pCVar5 = g_CSound_PTR_006236b8;
        uVar10 = this_ptr->sfx_handle;
        (this_ptr->base).attack_cooldown = 2.5;
        iVar6 = core_sound_cpp_CSound_isSoundPlaying_FUN_0057d9c0(pCVar5,uVar10);
        if (iVar6 == 0) {
          uVar10 = (*((this_ptr->base).base.base.vtable._ub)->playSound)
                             ((CDemonActor *)this_ptr,"dog-attack?.wav");
          this_ptr->sfx_handle = uVar10;
        }
      }
      CStack_78.z = 0x40800000;
      max_distance = 0.5235988;
      fStack_1c = 0x40800000;
      fVar13 = 1.5;
      (this_ptr->base).base.model.accumulated_root_motion.z = 0.0;
      (this_ptr->base).base.model.accumulated_root_motion.y =
           (this_ptr->base).base.model.accumulated_root_motion.z;
      (this_ptr->base).base.model.accumulated_root_motion.x =
           (this_ptr->base).base.model.accumulated_root_motion.y;
      CStack_78.x = 0.0;
      pCVar12 = &CStack_78;
      CStack_78.y = 0.0;
      pCVar4 = (this_ptr->base).victim;
      path_map = (*((pCVar4->base).vtable._ub)->getPathMap)(&pCVar4->base);
      iVar6 = core_charactr_cpp_CCharacter_walkToPoint_FUN_0042ccf0
                        ((CCharacter *)this_ptr,&(((this_ptr->base).victim)->base).location.position
                         ,path_map,pCVar12,fVar13,max_distance);
      pCVar1 = &(this_ptr->base).base.model;
      if (iVar6 < 0) {
        engine_console_cpp_CConsole_printf_FUN_00445430
                  (g_CConsolePtr,"%s gave up chase - I'm confused\n",this_ptr);
        core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0(&pCVar1->base,0,1);
      }
      else if ((0 < iVar6) && ((this_ptr->base).attack_cooldown <= 0.0)) {
        iVar14 = 1;
        iVar6 = core_actor_cpp_getRandomInt_FUN_0040cc60(2,3);
        core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                  (&pCVar1->base,iVar6 + 9,iVar14);
        pCVar5 = g_CSound_PTR_006236b8;
        uVar10 = this_ptr->sfx_handle;
        (this_ptr->base).attack_cooldown = 2.5;
        iVar6 = core_sound_cpp_CSound_isSoundPlaying_FUN_0057d9c0(pCVar5,uVar10);
        if (iVar6 == 0) {
          uVar10 = (*((this_ptr->base).base.base.vtable._ub)->playSound)
                             ((CDemonActor *)this_ptr,"dog-attack?.wav");
          this_ptr->sfx_handle = uVar10;
        }
      }
      break;
    case 9:
    case 10:
    case 0xb:
    case 0xc:
      core_charactr_cpp_SDamageInfo_ctor_FUN_0042c010(&SStack_15c);
      SStack_15c.damage_amount = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(7.0,15.0);
      SStack_15c.attacker = (CDemonActor *)this_ptr;
      SStack_15c.wielder = (CDemonActor *)this_ptr;
      damage_info = &SStack_15c;
      fVar13 = 0.7;
      fStack_14 = SStack_15c.damage_amount;
      core_xform_cpp_transformVector3x4_FUN_005b5080
                (&g_ZeroVector,
                 (this_ptr->base).base.model.bone_transform.bone_model_matrices +
                 this_ptr->bone_indices[1],&CStack_c0);
      pCVar12 = &CStack_fc;
      CStack_fc.x = CStack_c0.x;
      *(uint *)((int)&CStack_fc + (uint)bVar11 * -8 + 4) =
           *(uint *)((int)&CStack_c0 + (uint)bVar11 * -8 + 4);
      *(uint *)((int)&CStack_fc + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
           *(uint *)((int)&CStack_c0 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                ((CDemonActor *)this_ptr,pCVar12,&CStack_108);
      pCVar12 = &CStack_90;
      CStack_90.x = CStack_108.x;
      *(uint *)((int)&CStack_90 + (uint)bVar11 * -8 + 4) =
           *(uint *)((int)&CStack_108 + (uint)bVar11 * -8 + 4);
      pCVar9 = this_ptr;
      *(uint *)((int)&CStack_90 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
           *(uint *)((int)&CStack_108 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
      core_enemy_cpp_CEnemy_testAttackRadius_FUN_004a0770(&pCVar9->base,pCVar12,fVar13,damage_info);
      iVar6 = core_sound_cpp_CSound_isSoundPlaying_FUN_0057d9c0
                        (g_CSound_PTR_006236b8,this_ptr->sfx_handle);
      if (iVar6 == 0) {
        uVar10 = (*((this_ptr->base).base.base.vtable._ub)->playSound)
                           ((CDemonActor *)this_ptr,"dog-attack?.wav");
        this_ptr->sfx_handle = uVar10;
      }
      break;
    case 0x13:
    case 0x14:
    case 0x15:
      if (((this_ptr->base).pool_me == 0) &&
         ((this_ptr->base).base.base.standing_platform == (CPlatform *)0x0)) {
        core_skeleton_cpp_CDeformableModelInstance_getBoneModelPosition_FUN_00569040
                  (&(this_ptr->base).base.model,0,&CStack_b4);
        pCVar12 = &CStack_cc;
        CStack_cc.x = CStack_b4.x;
        *(uint *)((int)&CStack_cc + (uint)bVar11 * -8 + 4) =
             *(uint *)((int)&CStack_b4 + (uint)bVar11 * -8 + 4);
        *(uint *)((int)&CStack_cc + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
             *(uint *)((int)&CStack_b4 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
        core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                  ((CDemonActor *)this_ptr,pCVar12,&CStack_a8);
        blood_type = BLOOD_TYPE_RED;
        pCVar12 = &CStack_54;
        CStack_54.x = CStack_a8.x;
        *(uint *)((int)&CStack_54 + (uint)bVar11 * -8 + 4) =
             *(uint *)((int)&CStack_a8 + (uint)bVar11 * -8 + 4);
        this_ptr_01 = g_CGorePtr;
        *(uint *)((int)&CStack_54 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
             *(uint *)((int)&CStack_a8 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
        core_gore_cpp_CGore_createBloodPool_FUN_004e62e0(this_ptr_01,pCVar12,blood_type);
        this_ptr_00 = g_CEventListPtr;
        (this_ptr->base).pool_me = 1;
        core_event_cpp_CEventList_executeCommands_FUN_004a1b70(this_ptr_00,"YowDead");
      }
    }
    goto switchD_005b8e99_caseD_4;
  }
  EVar3 = (this_ptr->base).base.walk_state;
  pCVar1 = &(this_ptr->base).base.model;
  if (EVar3 < 2) {
    if (EVar3 == WALK_STATE_WALKING) {
      fStack_14 = core_motion_cpp_CMotionController_frameToMarkerPosition_FUN_00525020
                            (&pCVar1->base);
      if ((float)0.90000000000000002 < fStack_14) {
        iVar14 = 1;
        iVar6 = core_actor_cpp_getRandomInt_FUN_0040cc60(0,2);
        iVar6 = iVar6 + 5;
LAB_005b8604:
        core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                  (&(this_ptr->base).base.model.base,iVar6,iVar14);
      }
    }
    else {
LAB_005b87f4:
      fStack_14 = core_motion_cpp_CMotionController_frameToMarkerPosition_FUN_00525020
                            (&(this_ptr->base).base.model.base);
      if ((float)0.90000000000000002 < fStack_14) {
        iVar14 = 1;
        iVar6 = core_actor_cpp_getRandomInt_FUN_0040cc60(0,3);
        goto LAB_005b8604;
      }
    }
  }
  else if (EVar3 < WALK_STATE_NO_PATH) {
    fStack_14 = core_motion_cpp_CMotionController_frameToMarkerPosition_FUN_00525020(&pCVar1->base);
    if ((float)0.90000000000000002 < fStack_14) {
      iVar14 = 1;
      iVar6 = core_actor_cpp_getRandomInt_FUN_0040cc60(0,0);
      iVar6 = iVar6 + 8;
      goto LAB_005b8604;
    }
  }
  else {
    if (EVar3 != WALK_STATE_NO_PATH) goto LAB_005b87f4;
    core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0(&pCVar1->base,0,1);
    engine_console_cpp_CConsole_printf_FUN_00445430
              (g_CConsolePtr,"%s confused while walking to scriptDest!\n",this_ptr);
  }
  (this_ptr->base).base.model.accumulated_root_motion.z = 0.0;
  (this_ptr->base).base.model.accumulated_root_motion.y =
       (this_ptr->base).base.model.accumulated_root_motion.z;
  (this_ptr->base).base.model.accumulated_root_motion.x =
       (this_ptr->base).base.model.accumulated_root_motion.y;
switchD_005b8e99_caseD_4:
  if (0.0 < (this_ptr->base).attack_cooldown) {
    (this_ptr->base).attack_cooldown = (this_ptr->base).attack_cooldown - delta_time;
  }
  iVar6 = core_charactr_cpp_CCharacter_needsPhysicsUpdate_FUN_0042e120((CCharacter *)this_ptr);
  if (iVar6 != 0) {
    pCVar4 = (this_ptr->base).victim;
    if ((pCVar4 != (CCharacter *)0x0) &&
       (pCVar9 = (CYow *)(*(((pCVar4->base).vtable._uc)->_uc).getGrabber)(pCVar4),
       pCVar9 == this_ptr)) {
      core_setcolid_cpp_CDemonSet_ignore_FUN_00559250
                (g_CDemonSetPtr,&((this_ptr->base).victim)->base);
    }
    core_charactr_cpp_CCharacter_applyGravity_FUN_0042d700((CCharacter *)this_ptr,delta_time);
    fStack_e4 = (this_ptr->base).base.velocity.x * delta_time;
    afStack_e0[0] = (this_ptr->base).base.velocity.y * delta_time;
    afStack_e0[1] = (this_ptr->base).base.velocity.z * delta_time;
    fStack_48 = fStack_e4;
    afStack_44[(uint)bVar11 * -2] = afStack_e0[(uint)bVar11 * -2];
    afStack_44[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
         afStack_e0[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
    pCVar12 = &(this_ptr->base).base.position_delta;
    fStack_9c = fStack_48 + pCVar12->x;
    afStack_98[0] = afStack_44[0] + (this_ptr->base).base.position_delta.y;
    afStack_98[1] = afStack_44[1] + (this_ptr->base).base.position_delta.z;
    fStack_6c = fStack_9c;
    afStack_68[(uint)bVar11 * -2] = afStack_98[(uint)bVar11 * -2];
    afStack_68[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
         afStack_98[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
    pCVar2 = &(this_ptr->base).base.model.accumulated_root_motion;
    afStack_68[2] = fStack_6c + pCVar2->x;
    afStack_68[3] = afStack_68[0] + (this_ptr->base).base.model.accumulated_root_motion.y;
    fStack_58 = afStack_68[1] + (this_ptr->base).base.model.accumulated_root_motion.z;
    CStack_f0.x = afStack_68[2];
    *(float *)((int)&CStack_f0 + (uint)bVar11 * -8 + 4) = afStack_68[(uint)bVar11 * -2 + 3];
    *(float *)((int)&CStack_f0 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
         afStack_68[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 4];
    (this_ptr->base).base.position_delta.z = 0.0;
    (this_ptr->base).base.position_delta.y = (this_ptr->base).base.position_delta.z;
    pCVar12->x = (this_ptr->base).base.position_delta.y;
    (this_ptr->base).base.model.accumulated_root_motion.z = 0.0;
    (this_ptr->base).base.model.accumulated_root_motion.y =
         (this_ptr->base).base.model.accumulated_root_motion.z;
    pCVar2->x = (this_ptr->base).base.model.accumulated_root_motion.y;
    core_charactr_cpp_CCharacter_moveAndCollide_FUN_0042d750((CCharacter *)this_ptr,&CStack_f0);
  }
  core_charactr_cpp_CCharacter_preProcess_FUN_0042e160((CCharacter *)this_ptr);
  core_skeleton_cpp_CDeformableModelInstance_updateAnimation_FUN_005675a0
            (&(this_ptr->base).base.model);
  core_charactr_cpp_CCharacter_applyGestureLookAt_FUN_00433e80((CCharacter *)this_ptr,delta_time);
  return;
}
