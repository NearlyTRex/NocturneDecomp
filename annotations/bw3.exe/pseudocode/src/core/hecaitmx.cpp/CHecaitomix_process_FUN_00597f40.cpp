// Name: core_hecaitmx.cpp_CHecaitomix_process_FUN_00597f40
// Address: 00597f40
// Address Range: [[00597f40, 00598477]]
// Convention: __cdecl
// Signature: void __cdecl core_hecaitmx_cpp_CHecaitomix_process_FUN_00597f40(CHecaitomix *this_ptr,float delta_time)

#include "nocturne.h"

void __cdecl core_hecaitmx_cpp_CHecaitomix_process_FUN_00597f40(CHecaitomix *this_ptr,float delta_time)

{
  CDeformableModelInstance *pCVar1;
  CVector3f *pCVar2;
  double dVar3;
  EWalkState EVar4;
  CCharacter *this_ptr_00;
  uint uVar5;
  uint uVar6;
  int iVar7;
  SMotion *pSVar8;
  int iVar9;
  CPathMap *path_map;
  byte bVar10;
  float afStackY_1080 [1012];
  CVector3f *pCVar11;
  float fVar12;
  float max_distance;
  CVector3f CStack_98;
  float fStack_8c;
  float afStack_88 [2];
  CVector3f CStack_80;
  CVector3f CStack_74;
  float fStack_68;
  float afStack_64 [4];
  float fStack_54;
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  float fStack_40;
  float fStack_3c;
  CVector3f CStack_38;
  CVector3f CStack_2c;
  ulonglong uStack_20;
  float fStack_18;
  float fStack_14;
  
  bVar10 = 0;
  iVar7 = (*(((this_ptr->base).base.base.vtable._ue)->_ue).randomize)(&this_ptr->base);
  if (iVar7 == 0) {
    return;
  }
  pCVar1 = &(this_ptr->base).base.model;
  pSVar8 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_004fc070(&pCVar1->base);
  iVar7 = pSVar8->state_index;
  core_motion_cpp_CMotionController_getCurrentMotion_FUN_004fc070(&pCVar1->base);
  core_charactr_cpp_CCharacter_processSmoking_FUN_00433c60((CCharacter *)this_ptr,delta_time);
  core_charactr_cpp_CCharacter_findSomethingToLookAt_FUN_00432330
            ((CCharacter *)this_ptr,delta_time,(uint)((this_ptr->base).pool_me == 1));
  (this_ptr->base).base.model.accumulated_root_motion.z = 0.0;
  (this_ptr->base).base.model.accumulated_root_motion.y =
       (this_ptr->base).base.model.accumulated_root_motion.z;
  (this_ptr->base).base.model.accumulated_root_motion.x =
       (this_ptr->base).base.model.accumulated_root_motion.y;
  fStack_18 = delta_time * (this_ptr->base).speed * this_ptr->anim_speed;
  while (0.0 < fStack_18) {
    iVar9 = core_motion_cpp_CMotionController_advance_FUN_004fbb70
                      (&(this_ptr->base).base.model.base,&fStack_18);
    core_charactr_cpp_CCharacter_processMotion_FUN_00433fb0((CCharacter *)this_ptr,iVar9);
  }
  fVar12 = (this_ptr->base).speed;
  (this_ptr->base).base.walk_step_speed = (this_ptr->base).base.model.accumulated_root_motion.z;
  core_charactr_cpp_CCharacter_updateTurnSpeed_FUN_00434850
            ((CCharacter *)this_ptr,delta_time * fVar12);
  iVar9 = core_charactr_cpp_CCharacter_processWalking_FUN_00431660
                    ((CCharacter *)this_ptr,delta_time);
  if (iVar9 != 0) {
    EVar4 = (this_ptr->base).base.walk_state;
    pCVar1 = &(this_ptr->base).base.model;
    if (EVar4 < 2) {
      if (EVar4 == WALK_STATE_WALKING) {
        fStack_14 = core_motion_cpp_CMotionController_frameToMarkerPosition_FUN_004fc930
                              (&pCVar1->base);
        if ((float)0.90000000000000002 < fStack_14) {
          iVar7 = 2;
LAB_0059809b:
          core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                    (&(this_ptr->base).base.model.base,iVar7,1);
        }
      }
      else {
LAB_00598246:
        fStack_14 = core_motion_cpp_CMotionController_frameToMarkerPosition_FUN_004fc930
                              (&(this_ptr->base).base.model.base);
        if ((float)0.90000000000000002 < fStack_14) {
          iVar7 = 1;
          goto LAB_0059809b;
        }
      }
    }
    else if (EVar4 < WALK_STATE_NO_PATH) {
      fStack_14 = core_motion_cpp_CMotionController_frameToMarkerPosition_FUN_004fc930
                            (&pCVar1->base);
      if ((float)0.90000000000000002 < fStack_14) {
        iVar7 = 2;
        goto LAB_0059809b;
      }
    }
    else {
      if (EVar4 != WALK_STATE_NO_PATH) goto LAB_00598246;
      core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0(&pCVar1->base,1,1);
      engine_console_cpp_CConsole_printf_FUN_00441ff0
                (g_CConsolePtr,"%s confused while walking to scriptDest!\n",this_ptr);
    }
    (this_ptr->base).base.model.accumulated_root_motion.z = 0.0;
    (this_ptr->base).base.model.accumulated_root_motion.y =
         (this_ptr->base).base.model.accumulated_root_motion.z;
    (this_ptr->base).base.model.accumulated_root_motion.x =
         (this_ptr->base).base.model.accumulated_root_motion.y;
    goto switchD_00598471_caseD_1;
  }
  switch(iVar7) {
  default:
    goto switchD_00598471_caseD_1;
  case 2:
    (*(((this_ptr->base).base.base.vtable._ue)->_ue).updateVictim)(&this_ptr->base,delta_time);
    pCVar1 = &(this_ptr->base).base.model;
    if ((this_ptr->base).victim != (CCharacter *)0x0) {
      max_distance = 0.17453292;
      fVar12 = 0.2;
      (this_ptr->base).base.model.accumulated_root_motion.z = 0.0;
      (this_ptr->base).base.model.accumulated_root_motion.y =
           (this_ptr->base).base.model.accumulated_root_motion.z;
      (this_ptr->base).base.model.accumulated_root_motion.x =
           (this_ptr->base).base.model.accumulated_root_motion.y;
      CStack_80.x = 0.0;
      CStack_80.z = 0x41400000;
      pCVar11 = &CStack_80;
      CStack_80.y = 0.0;
      this_ptr_00 = (this_ptr->base).victim;
      path_map = (*((this_ptr_00->base).vtable._ub)->getPathMap)(&this_ptr_00->base);
      iVar7 = core_charactr_cpp_CCharacter_walkToPoint_FUN_0042b9e0
                        ((CCharacter *)this_ptr,&(((this_ptr->base).victim)->base).location.position
                         ,path_map,pCVar11,fVar12,max_distance);
      if (iVar7 < 0) {
        engine_console_cpp_CConsole_printf_FUN_00441ff0
                  (g_CConsolePtr,"%s gave up chase - I'm confused\n",this_ptr);
        core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0(&pCVar1->base,1,1);
      }
      else if ((0 < iVar7) && ((this_ptr->base).attack_cooldown <= 0.0)) {
        iVar7 = core_actor_cpp_getRandomInt_FUN_0040cea0(0,100);
        if (iVar7 < 0x4b) {
          iVar7 = 3;
        }
        else {
          iVar7 = 5;
        }
        core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0(&pCVar1->base,iVar7,1);
        (this_ptr->base).attack_cooldown = 2.5;
      }
      goto switchD_00598471_caseD_1;
    }
    iVar7 = core_enemy_cpp_CEnemy_updatePatrol_FUN_00489ff0(&this_ptr->base,delta_time);
    if (iVar7 != 0) {
      fStack_14 = core_motion_cpp_CMotionController_frameToMarkerPosition_FUN_004fc930
                            (&pCVar1->base);
      if ((float)0.90000000000000002 < fStack_14) {
        core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0(&pCVar1->base,2,1);
      }
      goto switchD_00598471_caseD_1;
    }
    break;
  case 3:
  case 4:
  case 5:
    fStack_14 = core_motion_cpp_CMotionController_frameToMarkerPosition_FUN_004fc930
                          (&(this_ptr->base).base.model.base);
    dVar3 = (double)fStack_14;
    uStack_20._4_4_ = (uint)((ulonglong)dVar3 >> 0x20);
    uVar5 = uStack_20._4_4_;
    uStack_20._0_4_ = SUB84(__BITCAST_UINT64(dVar3),0);
    uVar6 = (uint)uStack_20;
    uStack_20 = dVar3;
    engine_console_cpp_CConsole_printf_FUN_00441ff0(g_CConsolePtr,"Zone: %f\n",uVar6,uVar5);
    if (uStack_20 <= 0.92000000000000004) goto switchD_00598471_caseD_1;
    break;
  case 7:
    if (((this_ptr->base).pool_me == 0) &&
       ((this_ptr->base).base.base.standing_platform == (CPlatform *)0x0)) {
      core_skeleton_cpp_CDeformableModelInstance_getBoneModelPosition_FUN_0054dbd0
                (&(this_ptr->base).base.model,0,&CStack_38);
      pCVar11 = &CStack_74;
      CStack_74.x = CStack_38.x;
      *(uint *)((int)&CStack_74 + (uint)bVar10 * -8 + 4) =
           *(uint *)((int)&CStack_38 + (uint)bVar10 * -8 + 4);
      *(uint *)((int)&CStack_74 + (uint)bVar10 * -8 + (uint)bVar10 * -8 + 8) =
           *(uint *)((int)&CStack_38 + (uint)bVar10 * -8 + (uint)bVar10 * -8 + 8);
      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                ((CDemonActor *)this_ptr,pCVar11,&CStack_2c);
      (this_ptr->base).pool_me = 1;
    }
    goto switchD_00598471_caseD_1;
  }
  core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
            (&(this_ptr->base).base.model.base,1,1);
switchD_00598471_caseD_1:
  if (0.0 < (this_ptr->base).attack_cooldown) {
    (this_ptr->base).attack_cooldown = (this_ptr->base).attack_cooldown - delta_time;
  }
  iVar7 = core_charactr_cpp_CCharacter_needsPhysicsUpdate_FUN_0042ccf0((CCharacter *)this_ptr);
  if (iVar7 != 0) {
    core_charactr_cpp_CCharacter_applyGravity_FUN_0042c1e0((CCharacter *)this_ptr,delta_time);
    fStack_50 = (this_ptr->base).base.velocity.x * delta_time;
    fStack_4c = (this_ptr->base).base.velocity.y * delta_time;
    fStack_48 = (this_ptr->base).base.velocity.z * delta_time;
    fStack_44 = fStack_50;
    afStack_64[(uint)bVar10 * -2 + 9] = afStack_64[(uint)bVar10 * -2 + 6];
    afStack_64[(uint)bVar10 * -2 + (uint)bVar10 * -2 + 10] =
         afStack_64[(uint)bVar10 * -2 + (uint)bVar10 * -2 + 7];
    pCVar11 = &(this_ptr->base).base.position_delta;
    fStack_8c = fStack_44 + pCVar11->x;
    afStack_88[0] = fStack_40 + (this_ptr->base).base.position_delta.y;
    afStack_88[1] = fStack_3c + (this_ptr->base).base.position_delta.z;
    afStack_64[2] = fStack_8c;
    afStack_64[(uint)bVar10 * -2 + 3] = afStack_88[(uint)bVar10 * -2];
    afStack_64[(uint)bVar10 * -2 + (uint)bVar10 * -2 + 4] =
         afStack_88[(uint)bVar10 * -2 + (uint)bVar10 * -2 + 1];
    pCVar2 = &(this_ptr->base).base.model.accumulated_root_motion;
    fStack_68 = afStack_64[2] + pCVar2->x;
    afStack_64[0] = afStack_64[3] + (this_ptr->base).base.model.accumulated_root_motion.y;
    afStack_64[1] = fStack_54 + (this_ptr->base).base.model.accumulated_root_motion.z;
    CStack_98.x = fStack_68;
    *(float *)((int)&CStack_98 + (uint)bVar10 * -8 + 4) = afStack_64[(uint)bVar10 * -2];
    *(float *)((int)&CStack_98 + (uint)bVar10 * -8 + (uint)bVar10 * -8 + 8) =
         afStack_64[(uint)bVar10 * -2 + (uint)bVar10 * -2 + 1];
    (this_ptr->base).base.position_delta.z = 0.0;
    (this_ptr->base).base.position_delta.y = (this_ptr->base).base.position_delta.z;
    pCVar11->x = (this_ptr->base).base.position_delta.y;
    (this_ptr->base).base.model.accumulated_root_motion.z = 0.0;
    fVar12 = (this_ptr->base).base.model.accumulated_root_motion.z;
    (this_ptr->base).base.model.accumulated_root_motion.y = fVar12;
    pCVar2->x = fVar12;
    core_charactr_cpp_CCharacter_moveAndCollide_FUN_0042c230((CCharacter *)this_ptr,&CStack_98);
  }
  core_charactr_cpp_CCharacter_preProcess_FUN_0042cd30((CCharacter *)this_ptr);
  core_skeleton_cpp_CDeformableModelInstance_updateAnimation_FUN_0054c130
            (&(this_ptr->base).base.model);
  core_charactr_cpp_CCharacter_applyGestureLookAt_FUN_00433350((CCharacter *)this_ptr,delta_time);
  return;
}
