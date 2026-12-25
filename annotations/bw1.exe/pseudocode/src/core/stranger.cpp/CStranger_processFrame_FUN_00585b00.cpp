// Name: core_stranger.cpp_CStranger_processFrame_FUN_00585b00
// Address: 00585b00
// Address Range: [[00585b00, 005881c1]]
// Convention: __cdecl
// Signature: void __cdecl core_stranger_cpp_CStranger_processFrame_FUN_00585b00(CStranger *this_ptr,float delta_time)

#include "nocturne.h"

void __cdecl core_stranger_cpp_CStranger_processFrame_FUN_00585b00(CStranger *this_ptr,float delta_time)

{
  CLocation *pCVar1;
  CDeformableModelInstance *pCVar2;
  CVector3f *pCVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  CDemonActor *pCVar10;
  CLadder *pCVar11;
  CWeapon *pCVar12;
  CBoxActor *pCVar13;
  EWalkState EVar14;
  int iVar15;
  CCharacter_full_vtable *pCVar16;
  float fVar17;
  float fVar18;
  CGame *pCVar19;
  SMotion *pSVar20;
  CAmmoBox *this_ptr_00;
  float fVar21;
  uint uVar22;
  int iVar23;
  uint *puVar24;
  CBoundingBox3D *pCVar25;
  int desired_state_index;
  CMotionController **ppCVar26;
  float *pfVar27;
  byte bVar28;
  float afStackY_138c [160];
  SMotionTransition *apSStackY_110c [5];
  float afStackY_10f8 [789];
  CCharacter *this_ptr_01;
  CStranger *pCVar29;
  CVector3f *pCVar30;
  CStranger *in_stack_fffffb78;
  int in_stack_fffffb7c;
  float fStack_478;
  float fStack_470;
  float fStack_464;
  float fStack_458;
  byte auStack_450 [52];
  CDemonActor *pCStack_41c;
  CStranger *pCStack_418;
  float fStack_40c;
  float fStack_408;
  CMotionController *local_404;
  CMotionController *pCStack_400;
  float fStack_3fc;
  float fStack_3f8;
  float fStack_3f4;
  float fStack_3f0;
  CBoundingBox3D local_3ec;
  float fStack_3d4;
  float fStack_3d0;
  float fStack_3cc;
  float fStack_3c8;
  float fStack_3c4;
  float fStack_3c0;
  CBoundingBox3D CStack_3bc;
  float fStack_3a4;
  float fStack_3a0;
  float afStack_39c [5];
  float fStack_388;
  float fStack_384;
  float afStack_380 [4];
  float fStack_370;
  float fStack_36c;
  CVector3f CStack_368;
  float fStack_35c;
  float afStack_358 [4];
  float fStack_348;
  CVector3f CStack_344;
  CVector3f CStack_338;
  float fStack_32c;
  float fStack_328;
  float afStack_324 [4];
  float fStack_314;
  CVector3f aCStack_310 [2];
  CVector3f CStack_2f8;
  CVector3f aCStack_2ec [2];
  byte auStack_2d4 [8];
  CVector3f aCStack_2cc [2];
  CVector3f CStack_2b0;
  float fStack_2a0;
  float afStack_29c [3];
  byte auStack_290 [12];
  float afStack_284 [5];
  byte auStack_270 [8];
  float afStack_268 [5];
  float fStack_254;
  CVector3f CStack_250;
  float fStack_23c;
  CVector3f aCStack_238 [2];
  float fStack_21c;
  float afStack_218 [2];
  byte auStack_210 [8];
  float afStack_208 [4];
  float fStack_1f8;
  CVector3f CStack_1e8;
  float afStack_1dc [6];
  CVector3f CStack_1c4;
  CVector3f aCStack_1b8 [2];
  float fStack_19c;
  float afStack_198 [4];
  CVector3f CStack_188;
  CVector3f CStack_17c;
  float fStack_170;
  float fStack_16c;
  byte auStack_168 [8];
  float afStack_160 [2];
  CVector3f aCStack_158 [2];
  byte auStack_140 [12];
  float fStack_134;
  float fStack_130;
  float fStack_128;
  float afStack_124 [2];
  SMotionTransition *apSStack_11c [3];
  float fStack_110;
  CVector3f CStack_10c;
  float afStack_100 [2];
  CVector3f CStack_f8;
  float fStack_ec;
  float fStack_e8;
  float afStack_e4 [5];
  float fStack_d0;
  float fStack_cc;
  byte auStack_c8 [12];
  CVector3f aCStack_bc [2];
  float fStack_9c;
  byte auStack_98 [8];
  float fStack_90;
  CVector3f CStack_8c;
  CMotionController *pCStack_78;
  float fStack_70;
  float fStack_6c;
  float fStack_68;
  CBoxActor *pCStack_64;
  float fStack_5c;
  CDeformableModelInstance *pCStack_58;
  float fStack_50;
  CMotionController *pCStack_4c;
  float fStack_48;
  CCharacter *pCStack_44;
  float fStack_3c;
  float fStack_38;
  float local_34;
  float fStack_30;
  float fStack_2c;
  CLadder *pCStack_28;
  float fStack_24;
  CCharacter_full_vtable *pCStack_20;
  float fStack_1c;
  float fStack_18;
  float fStack_14;
  
  bVar28 = 0;
  local_34 = (float)core_event_cpp_CEventList_evaluateCondition_FUN_004a6c30
                              (g_CEventListPtr,"DebugActionPending");
  pCVar10 = (this_ptr->base).base.carry_hands[1].carry_actor;
  if ((pCVar10 != (CDemonActor *)0x0) && ((this_ptr->carry_object_bbox).max.x < -999999.0f)) {
    (*((pCVar10->vtable)._ub)->getBoundingBox)(pCVar10,&local_3ec);
    pCVar25 = &local_3ec;
    ppCVar26 = &local_404;
    for (iVar23 = 6; iVar23 != 0; iVar23 = iVar23 + -1) {
      *ppCVar26 = (CMotionController *)(pCVar25->min).x;
      pCVar25 = (CBoundingBox3D *)((int)pCVar25 + ((uint)bVar28 * -2 + 1) * 4);
      ppCVar26 = ppCVar26 + (uint)bVar28 * -2 + 1;
    }
    if (&this_ptr->carry_object_bbox != (CBoundingBox3D *)&local_404) {
      (this_ptr->carry_object_bbox).min.x = (float)local_404;
      (this_ptr->carry_object_bbox).min.y = (float)pCStack_400;
      (this_ptr->carry_object_bbox).min.z = fStack_3fc;
    }
    pCVar30 = &(this_ptr->carry_object_bbox).max;
    if (pCVar30 != (CVector3f *)&fStack_3f8) {
      pCVar30->x = fStack_3f8;
      (this_ptr->carry_object_bbox).max.y = fStack_3f4;
      (this_ptr->carry_object_bbox).max.z = fStack_3f0;
    }
    fStack_3a4 = (this_ptr->carry_object_bbox).min.x + (this_ptr->carry_object_bbox).max.x;
    fStack_3a0 = (this_ptr->carry_object_bbox).min.y + (this_ptr->carry_object_bbox).max.y;
    afStack_39c[0] = (this_ptr->carry_object_bbox).min.z + (this_ptr->carry_object_bbox).max.z;
    fStack_128 = fStack_3a4;
    afStack_124[(uint)bVar28 * -2] = afStack_39c[(uint)bVar28 * -2 + -1];
    afStack_124[(uint)bVar28 * -2 + (uint)bVar28 * -2 + 1] =
         afStack_39c[(uint)bVar28 * -2 + (uint)bVar28 * -2];
    fStack_170 = fStack_128 * 0.5f;
    fStack_16c = afStack_124[0] * 0.5f;
    auStack_168._0_4_ = afStack_124[1] * 0.5f;
    aCStack_2cc[0].x = fStack_128 * 0.5f;
    *(float *)((int)aCStack_2cc + (uint)bVar28 * -8 + 4) = (&fStack_16c)[(uint)bVar28 * -2];
    *(uint *)((int)aCStack_2cc + (uint)bVar28 * -8 + (uint)bVar28 * -8 + 8) =
         *(uint *)(auStack_168 + ((uint)bVar28 * -2 + (uint)bVar28 * -2) * 4);
    core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
              ((this_ptr->base).base.carry_hands[1].carry_actor,aCStack_2cc,&CStack_344);
    pCVar30 = &CStack_1c4;
    CStack_1c4.x = CStack_344.x;
    *(uint *)((int)aCStack_1b8 + (uint)bVar28 * -8 + -8) =
         *(uint *)((int)&CStack_344 + (uint)bVar28 * -8 + 4);
    *(uint *)((int)aCStack_1b8 + ((uint)bVar28 * -2 + (uint)bVar28 * -2) * 4 + -4) =
         *(uint *)((int)&CStack_344 + (uint)bVar28 * -8 + (uint)bVar28 * -8 + 8);
    core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
              ((CDemonActor *)this_ptr,pCVar30,&CStack_368);
    fStack_32c = CStack_368.x;
    afStack_324[(uint)bVar28 * -2 + -1] = *(float *)((int)&CStack_368 + (uint)bVar28 * -8 + 4);
    afStack_324[(uint)bVar28 * -2 + (uint)bVar28 * -2] =
         *(float *)((int)&CStack_368 + (uint)bVar28 * -8 + (uint)bVar28 * -8 + 8);
    if (&this_ptr->carry_object_world_center != (CVector3f *)&fStack_32c) {
      (this_ptr->carry_object_world_center).x = fStack_32c;
      (this_ptr->carry_object_world_center).y = fStack_328;
      (this_ptr->carry_object_world_center).z = afStack_324[0];
    }
  }
  core_charactr_cpp_CCharacter_processSmoking_FUN_00434790((CCharacter *)this_ptr,delta_time);
  core_game_cpp_CGame_slamDT_FUN_004d7f50(g_CGamePtr,delta_time);
  fVar21 = (this_ptr->base).invincibility_timer - delta_time;
  (this_ptr->base).invincibility_timer = fVar21;
  if (fVar21 < 0.0) {
    (this_ptr->base).invincibility_timer = 0.0;
  }
  fVar21 = this_ptr->action_timer - delta_time;
  this_ptr->action_timer = fVar21;
  if (fVar21 < 0.0) {
    this_ptr->action_timer = 0.0;
  }
  (this_ptr->base).base.model.accumulated_root_motion.z = 0.0;
  (this_ptr->base).base.model.accumulated_root_motion.y =
       (this_ptr->base).base.model.accumulated_root_motion.z;
  (this_ptr->base).base.model.accumulated_root_motion.x =
       (this_ptr->base).base.model.accumulated_root_motion.y;
  core_stranger_cpp_CStranger_getHandsMidpoint_FUN_00588a10(this_ptr,&CStack_338);
  pCVar30 = aCStack_bc;
  aCStack_bc[0].x = CStack_338.x;
  *(uint *)((int)aCStack_bc + (uint)bVar28 * -8 + 4) =
       *(uint *)((int)&CStack_338 + (uint)bVar28 * -8 + 4);
  *(uint *)((int)aCStack_bc + (uint)bVar28 * -8 + (uint)bVar28 * -8 + 8) =
       *(uint *)((int)&CStack_338 + (uint)bVar28 * -8 + (uint)bVar28 * -8 + 8);
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
            ((CDemonActor *)this_ptr,pCVar30,(CVector3f *)(auStack_210 + 4));
  apSStack_11c[0] = (SMotionTransition *)auStack_210._4_4_;
  apSStack_11c[(uint)bVar28 * -2 + 1] = (SMotionTransition *)afStack_208[(uint)bVar28 * -2];
  pCVar29 = this_ptr;
  fVar21 = delta_time;
  apSStack_11c[(uint)bVar28 * -2 + (uint)bVar28 * -2 + 2] =
       (SMotionTransition *)afStack_208[(uint)bVar28 * -2 + (uint)bVar28 * -2 + 1];
  core_stranger_cpp_CStranger_processMotionEvents_FUN_005881d0(pCVar29,fVar21);
  fStack_3c = 1.4013e-45;
  fStack_48 = 1.4013e-45;
  pCStack_4c = (CMotionController *)0x1;
  fStack_2c = 1.4013e-45;
  fStack_30 = 1.4013e-45;
  pCVar10 = (this_ptr->base).base.grabbed_by;
  if (pCVar10 != (CDemonActor *)0x0) {
    fStack_3c = 0.0;
    pCStack_4c = (CMotionController *)0x0;
    fStack_2c = 0.0;
    fStack_30 = 0.0;
    fStack_48 = 0.0;
    if (local_34 != 0.0) {
      engine_console_cpp_CConsole_printf_FUN_00445430(g_CConsolePtr,"grabbedBy=%s\n",pCVar10);
    }
  }
  if ((this_ptr->base).pushed_object != (CBoxActor *)0x0) {
    fStack_2c = 0.0;
    fStack_30 = 0.0;
    fStack_3c = 0.0;
    pCStack_4c = (CMotionController *)0x0;
    if (local_34 != 0.0) {
      engine_console_cpp_CConsole_printf_FUN_00445430
                (g_CConsolePtr,"pushedObject=%s\n",(this_ptr->base).pushed_object);
    }
  }
  if (((this_ptr->base).ladder_to_climb != (CLadder *)0x0) ||
     (this_ptr->ladder_to_descend != (CLadder *)0x0)) {
    fStack_48 = 0.0;
    pCStack_4c = (CMotionController *)0x0;
    fStack_2c = 0.0;
    fStack_30 = 0.0;
    fStack_3c = 0.0;
    if (local_34 != 0.0) {
      engine_console_cpp_CConsole_printf_FUN_00445430(g_CConsolePtr,"ladder\n");
    }
  }
  if (((this_ptr->base).object_to_pick_up != (CDemonActor *)0x0) ||
     ((this_ptr->base).action_pending == 4)) {
    fStack_2c = 0.0;
    fStack_30 = 0.0;
    fStack_3c = 0.0;
    if (local_34 != 0.0) {
      engine_console_cpp_CConsole_printf_FUN_00445430(g_CConsolePtr,"pickup\n");
    }
  }
  pCVar2 = &(this_ptr->base).base.model;
  fStack_18 = core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40(&pCVar2->base,0x31)
  ;
  if ((((0.0 < fStack_18) ||
       (fStack_18 = core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40
                              (&pCVar2->base,0x35), 0.0 < fStack_18)) ||
      (fStack_18 = core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40
                             (&pCVar2->base,0x36), 0.0 < fStack_18)) ||
     ((this_ptr->base).base.hit_points <= 0.0)) {
    pCStack_4c = (CMotionController *)0x0;
    fStack_2c = 0.0;
    fStack_30 = 0.0;
    fStack_3c = 0.0;
    if (local_34 != 0.0) {
      engine_console_cpp_CConsole_printf_FUN_00445430(g_CConsolePtr,"hurt\n");
    }
  }
  pCVar2 = &(this_ptr->base).base.model;
  fStack_18 = core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40(&pCVar2->base,0x27)
  ;
  if (((0.0 < fStack_18) ||
      (fStack_18 = core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40
                             (&pCVar2->base,0x28), 0.0 < fStack_18)) ||
     ((fStack_18 = core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40
                             (&pCVar2->base,0x29), 0.0 < fStack_18 ||
      (((this_ptr->base).action_pending == 5 || ((this_ptr->base).door_to_open != (CDoor *)0x0))))))
  {
    fStack_30 = 0.0;
    fStack_3c = 0.0;
    fStack_2c = 0.0;
    if (local_34 != 0.0) {
      engine_console_cpp_CConsole_printf_FUN_00445430(g_CConsolePtr,"door\n");
    }
  }
  fStack_18 = core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40
                        (&(this_ptr->base).base.model.base,0x3b);
  if (0.0 < fStack_18) {
    pCStack_4c = (CMotionController *)0x0;
    fStack_2c = 0.0;
    fStack_48 = 0.0;
    fStack_30 = 0.0;
    fStack_3c = 0.0;
    if (local_34 != 0.0) {
      engine_console_cpp_CConsole_printf_FUN_00445430(g_CConsolePtr,"sitting\n");
    }
  }
  if ((this_ptr->base).action_pending == 1) {
    fStack_30 = 0.0;
    fStack_2c = 0.0;
    if (local_34 != 0.0) {
      engine_console_cpp_CConsole_printf_FUN_00445430(g_CConsolePtr,"stashinventory\n");
    }
  }
  if ((this_ptr->base).action_pending == 2) {
    fStack_30 = 0.0;
    fStack_2c = 0.0;
    if (local_34 != 0.0) {
      engine_console_cpp_CConsole_printf_FUN_00445430(g_CConsolePtr,"placeobject\n");
    }
  }
  if ((this_ptr->base).action_pending == 6) {
    fStack_30 = 0.0;
    fStack_2c = 0.0;
    if (local_34 != 0.0) {
      engine_console_cpp_CConsole_printf_FUN_00445430(g_CConsolePtr,"putdownobject\n");
    }
  }
  if ((this_ptr->base).action_pending == 3) {
    fStack_30 = 0.0;
    fStack_2c = 0.0;
    if (local_34 != 0.0) {
      engine_console_cpp_CConsole_printf_FUN_00445430(g_CConsolePtr,"toss\n");
    }
  }
  if ((this_ptr->base).action_pending == 7) {
    fStack_30 = 0.0;
    fStack_2c = 0.0;
    if (local_34 != 0.0) {
      engine_console_cpp_CConsole_printf_FUN_00445430(g_CConsolePtr,"attackmelee\n");
    }
  }
  if ((this_ptr->base).base.grabbed_by == (CDemonActor *)0x0) {
    if ((this_ptr->base).base.base.standing_platform != (CPlatform *)0x0) {
      fStack_48 = 1.4013e-45;
    }
    if ((this_ptr->base).base.base.location.position.y !=
        (this_ptr->base).base.closest_distance_threshold) {
      fStack_48 = 1.4013e-45;
    }
  }
  (this_ptr->base).base.walk_step_speed = (this_ptr->base).base.model.accumulated_root_motion.z;
  core_charactr_cpp_CCharacter_updateTurnSpeed_FUN_00435320((CCharacter *)this_ptr,delta_time);
  pCVar2 = &(this_ptr->base).base.model;
  pSVar20 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_00524770(&pCVar2->base);
  if ((pSVar20->state_index == 5) ||
     (pSVar20 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_00524770(&pCVar2->base),
     pSVar20->state_index == 6)) {
    (this_ptr->base).base.model.accumulated_root_motion.x =
         (this_ptr->base).base.model.accumulated_root_motion.x * (float)2;
  }
  if ((this_ptr->base).nearby_interactive_actor == (CDemonActor *)0x0) {
    fVar21 = this_ptr->interact_blend - delta_time * (float)2;
    this_ptr->interact_blend = fVar21;
    if (fVar21 < 0.0) {
      this_ptr->interact_blend = 0.0;
    }
  }
  else {
    fVar21 = delta_time * (float)2 + this_ptr->interact_blend;
    this_ptr->interact_blend = fVar21;
    if (1.0 < fVar21) {
      this_ptr->interact_blend = 1.0;
    }
  }
  pCVar11 = (this_ptr->base).ladder_to_climb;
  fStack_24 = 1.4013e-45;
  if (pCVar11 == (CLadder *)0x0) {
    if (this_ptr->ladder_to_descend == (CLadder *)0x0) {
      pCVar10 = (this_ptr->base).nearby_interactive_actor;
      if (pCVar10 == (CDemonActor *)0x0) {
        pCVar10 = (this_ptr->base).base.grabbed_by;
        if (pCVar10 == (CDemonActor *)0x0) {
          pCVar13 = (this_ptr->base).pushed_object;
          if (pCVar13 == (CBoxActor *)0x0) {
            iVar23 = core_charactr_cpp_CCharacter_processWalking_FUN_00432240
                               ((CCharacter *)this_ptr,delta_time);
            pCVar2 = &(this_ptr->base).base.model;
            if (iVar23 == 0) {
              if (fStack_3c != 0.0) {
                pSVar20 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_00524770
                                    (&pCVar2->base);
                uVar22 = pSVar20->state_index;
                if (uVar22 < 0x12) {
                  if ((uVar22 < 2) || (uVar22 < 3)) {
LAB_005876d2:
                    if ((this_ptr->base).base.is_on_ground != 0) {
                      desired_state_index = 0;
                      pSVar20 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_00524770
                                          (&(this_ptr->base).base.model.base);
                      iVar23 = pSVar20->state_index;
                      if ((this_ptr->base).player_input.action_state.walk == 0) {
                        if ((this_ptr->base).player_input.action_state.backup == 0) {
                          fVar21 = (this_ptr->base).player_input.strafe_speed;
                          if ((float)-0.01 <= fVar21) {
                            if (0.01 < (double)fVar21) {
                              desired_state_index = 6;
                            }
                          }
                          else {
                            desired_state_index = 5;
                          }
                        }
                        else {
                          desired_state_index = 2;
                        }
                      }
                      else if ((this_ptr->base).player_input.action_state.run == 0) {
                        desired_state_index = 1;
                      }
                      else {
                        desired_state_index = 4;
                      }
                      pCStack_78 = &(this_ptr->base).base.model.base;
                      fStack_18 = core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40
                                            (pCStack_78,1);
                      pCStack_20 = (CCharacter_full_vtable *)(fStack_18 * 2.5f);
                      fStack_18 = core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40
                                            (pCStack_78,4);
                      pCStack_20 = (CCharacter_full_vtable *)
                                   (fStack_18 * 3.5f + (float)pCStack_20);
                      fStack_18 = core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40
                                            (pCStack_78,2);
                      fVar18 = fStack_18 * 1.5f;
                      fVar21 = (this_ptr->base).player_input.strafe_speed;
                      fVar17 = (this_ptr->base).player_input.turn_speed *
                               (this_ptr->base).base.turn_speed;
                      iVar15 = (this_ptr->base).player_input.action_state.jump;
                      (this_ptr->base).base.turn_angle_accumulator = fVar17;
                      fVar4 = (this_ptr->base).base.turn_angle_accumulator;
                      fVar5 = (this_ptr->base).base.turn_angle_accumulator;
                      fVar6 = (this_ptr->right_arm_aim).aim_yaw;
                      fVar7 = (this_ptr->left_arm_aim).aim_yaw;
                      fVar8 = (this_ptr->right_arm_aim).target_yaw;
                      fVar9 = (this_ptr->left_arm_aim).target_yaw;
                      this_ptr->turn_angle = this_ptr->turn_angle - fVar17;
                      (this_ptr->right_arm_aim).aim_yaw = fVar6 - fVar17;
                      (this_ptr->left_arm_aim).aim_yaw = fVar7 - fVar4;
                      (this_ptr->right_arm_aim).target_yaw = fVar8 - fVar4;
                      fVar4 = (this_ptr->base).base.position_delta.x;
                      (this_ptr->left_arm_aim).target_yaw = fVar9 - fVar5;
                      (this_ptr->base).base.position_delta.x =
                           fVar21 * delta_time * (fVar18 + (float)pCStack_20) + fVar4;
                      if ((iVar15 != 0) && ((this_ptr->base).base.layer_action_index != 0xe)) {
                        switch(iVar23) {
                        case 0:
                        case 1:
                        case 2:
                        case 5:
                        case 6:
                          desired_state_index = 0x16;
                          break;
                        default:
                          goto switchD_0058784a_caseD_3;
                        case 4:
                          desired_state_index = 0x12;
                        }
                        (this_ptr->base).base.is_on_ground = 0;
                      }
switchD_0058784a_caseD_3:
                      if (desired_state_index != iVar23) {
                        core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                                  (&(this_ptr->base).base.model.base,desired_state_index,1);
                      }
                      if ((this_ptr->base).player_input.action_state.use_item != 0) {
                        core_hero_cpp_CHero_tryUseSelectedItem_FUN_004ec020(&this_ptr->base);
                      }
                    }
                    fStack_24 = 0.0;
                  }
                  else if (uVar22 < 5) {
                    if (uVar22 == 4) goto LAB_005876d2;
                  }
                  else if ((uVar22 < 6) || (uVar22 == 6)) goto LAB_005876d2;
                }
                else if ((((uVar22 < 0x13) || (uVar22 < 0x16)) || (uVar22 < 0x17)) ||
                        (((uVar22 < 0x18 || (uVar22 < 0x19)) || (uVar22 == 0x19)))) {
                  (this_ptr->base).base.is_on_ground = 0;
                }
              }
            }
            else {
              EVar14 = (this_ptr->base).base.walk_state;
              if (EVar14 < 2) {
                if (EVar14 == WALK_STATE_WALKING) {
                  iVar23 = 1;
                }
                else {
                  iVar23 = 0;
                }
LAB_0058763b:
                core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                          (&(this_ptr->base).base.model.base,iVar23,1);
              }
              else {
                if (EVar14 < WALK_STATE_NO_PATH) {
                  iVar23 = 4;
                  goto LAB_0058763b;
                }
                if (EVar14 != WALK_STATE_NO_PATH) {
                  iVar23 = 0;
                  goto LAB_0058763b;
                }
                core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0(&pCVar2->base,0,1);
                engine_console_cpp_CConsole_printf_FUN_00445430
                          (g_CConsolePtr,"%s confused while walking to scriptDest!\n",this_ptr);
              }
              (this_ptr->base).base.model.accumulated_root_motion.z = 0.0;
              (this_ptr->base).base.model.accumulated_root_motion.y =
                   (this_ptr->base).base.model.accumulated_root_motion.z;
              (this_ptr->base).base.model.accumulated_root_motion.x =
                   (this_ptr->base).base.model.accumulated_root_motion.y;
            }
          }
          else {
            pCStack_28 = pCVar11;
            if ((this_ptr->base).player_input.action_state.fire != 0) {
              (*((pCVar13->base).vtable._ub)->getBoundingBox)(&pCVar13->base,&CStack_3bc);
              pCVar25 = &CStack_3bc;
              pfVar27 = &fStack_3d4;
              for (iVar23 = 6; iVar23 != 0; iVar23 = iVar23 + -1) {
                *pfVar27 = (pCVar25->min).x;
                pCVar25 = (CBoundingBox3D *)((int)pCVar25 + ((uint)bVar28 * -2 + 1) * 4);
                pfVar27 = pfVar27 + (uint)bVar28 * -2 + 1;
              }
              CStack_10c.z = fStack_3d4 + fStack_3c8;
              afStack_100[0] = fStack_3d0 + fStack_3c4;
              afStack_100[1] = fStack_3cc + fStack_3c0;
              fStack_254 = fStack_3d4 + fStack_3c8;
              *(float *)((int)&CStack_250 + (uint)bVar28 * -8) = afStack_100[(uint)bVar28 * -2];
              *(float *)((int)&CStack_250 + (uint)bVar28 * -8 + (uint)bVar28 * -8 + 4) =
                   afStack_100[(uint)bVar28 * -2 + (uint)bVar28 * -2 + 1];
              fStack_110 = fStack_254 * 0.5f;
              CStack_10c.x = CStack_250.x * 0.5f;
              CStack_10c.y = CStack_250.y * 0.5f;
              CStack_17c.x = fStack_254 * 0.5f;
              *(uint *)((int)&CStack_17c + (uint)bVar28 * -8 + 4) =
                   *(uint *)((int)&CStack_10c + (uint)bVar28 * -8);
              *(float *)((int)&CStack_17c + (uint)bVar28 * -8 + (uint)bVar28 * -8 + 8) =
                   afStack_100[(uint)bVar28 * -2 + (uint)bVar28 * -2 + -2];
              core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                        (&((this_ptr->base).pushed_object)->base,&CStack_17c,aCStack_1b8);
              pCVar30 = &CStack_f8;
              CStack_f8.x = aCStack_1b8[0].x;
              *(uint *)((int)&CStack_f8 + (uint)bVar28 * -8 + 4) =
                   *(uint *)((int)aCStack_1b8 + (uint)bVar28 * -8 + 4);
              *(uint *)((int)&CStack_f8 + (uint)bVar28 * -8 + (uint)bVar28 * -8 + 8) =
                   *(uint *)((int)aCStack_1b8 + (uint)bVar28 * -8 + (uint)bVar28 * -8 + 8);
              core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
                        ((CDemonActor *)this_ptr,pCVar30,aCStack_158);
              auStack_168._4_4_ = aCStack_158[0].x;
              afStack_160[(uint)bVar28 * -2] = *(float *)((int)aCStack_158 + (uint)bVar28 * -8 + 4);
              afStack_160[(uint)bVar28 * -2 + (uint)bVar28 * -2 + 1] =
                   *(float *)((int)aCStack_158 + (uint)bVar28 * -8 + (uint)bVar28 * -8 + 8);
              core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_005a7520
                        ((CVector3f *)(auStack_168 + 4),&CStack_8c);
              afStack_1dc[0] = CStack_8c.x;
              afStack_1dc[(uint)bVar28 * -2 + 1] =
                   *(float *)((int)&CStack_8c + (uint)bVar28 * -8 + 4);
              afStack_1dc[(uint)bVar28 * -2 + (uint)bVar28 * -2 + 2] =
                   *(float *)((int)&CStack_8c + (uint)bVar28 * -8 + (uint)bVar28 * -8 + 8);
              fStack_470 = core_actor_cpp_normalizeAngleToPi_FUN_0040cd60(afStack_1dc[1]);
              fStack_18 = fStack_470;
              fStack_35c = fStack_3c8 - fStack_3d4;
              afStack_358[0] = fStack_3c4 - fStack_3d0;
              afStack_358[1] = fStack_3c0 - fStack_3cc;
              fStack_314 = fStack_3c8 - fStack_3d4;
              *(float *)((int)aCStack_310 + (uint)bVar28 * -8) = afStack_358[(uint)bVar28 * -2];
              *(float *)((int)aCStack_310 + (uint)bVar28 * -8 + (uint)bVar28 * -8 + 4) =
                   afStack_358[(uint)bVar28 * -2 + (uint)bVar28 * -2 + 1];
              afStack_208[2] = fStack_314 * 0.5f;
              afStack_208[3] = aCStack_310[0].x * 0.5f;
              fStack_1f8 = aCStack_310[0].y * 0.5f;
              fStack_23c = fStack_314 * 0.5f;
              *(float *)((int)aCStack_238 + (uint)bVar28 * -8) = afStack_208[(uint)bVar28 * -2 + 3];
              *(float *)((int)aCStack_238 + (uint)bVar28 * -8 + (uint)bVar28 * -8 + 4) =
                   afStack_208[(uint)bVar28 * -2 + (uint)bVar28 * -2 + 4];
              aCStack_238[0].x = 0.0;
              if ((((afStack_160[1] -
                     SQRT(aCStack_238[0].y * aCStack_238[0].y + fStack_23c * fStack_23c) <
                     (float)3) && (1.0 < (double)afStack_160[0])) &&
                  ((double)afStack_160[0] < 5)) &&
                 (ABS(fStack_470) < (float)0.78539816337500001)) {
                fStack_5c = delta_time * 3.141593f;
                if (fStack_470 < -fStack_5c) {
                  fStack_470 = -fStack_5c;
                }
                if (fStack_5c < fStack_470) {
                  fStack_470 = fStack_5c;
                }
                (this_ptr->base).base.base.orient.vec.y =
                     (this_ptr->base).base.base.orient.vec.y + fStack_470;
                core_charactr_cpp_CCharacter_setOrientation_FUN_00433d50
                          ((CCharacter *)this_ptr,&(this_ptr->base).base.base.orient);
                goto LAB_0058636e;
              }
            }
            if (pCStack_28 == (CLadder *)0x0) {
              core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                        (&(this_ptr->base).base.model.base,0,1);
              core_hero_cpp_CHero_stopPushingBox_FUN_004ebbe0(&this_ptr->base);
            }
          }
        }
        else {
          if ((this_ptr->base).base.grabbed_type == 0) {
            core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
                      ((CDemonActor *)this_ptr,&(pCVar10->location).position,
                       (CVector3f *)auStack_140);
            CStack_1e8.x = (float)auStack_140._0_4_;
            afStack_1dc[(uint)bVar28 * -2 + -2] = *(float *)(auStack_140 + (uint)bVar28 * -8 + 4);
            afStack_1dc[(uint)bVar28 * -2 + (uint)bVar28 * -2 + -1] =
                 *(float *)(auStack_140 + ((uint)bVar28 * -2 + (uint)bVar28 * -2) * 4 + 8);
            core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_005a7520
                      (&CStack_1e8,&CStack_188);
            auStack_270._4_4_ = CStack_188.x;
            *(uint *)(auStack_270 + (uint)bVar28 * -8 + 8) =
                 *(uint *)((int)&CStack_188 + (uint)bVar28 * -8 + 4);
            afStack_268[(uint)bVar28 * -2 + (uint)bVar28 * -2 + 1] =
                 *(float *)((int)&CStack_188 + (uint)bVar28 * -8 + (uint)bVar28 * -8 + 8);
            fStack_18 = core_actor_cpp_normalizeAngleToPi_FUN_0040cd60(afStack_268[0]);
            fStack_38 = fStack_18;
            if (fStack_18 < -1.570796f) {
              fStack_38 = fStack_18 + 3.141593f;
            }
            if (1.570796f < fStack_38) {
              fStack_38 = fStack_38 + -3.141593f;
            }
            fStack_6c = delta_time * 3.141593f;
            fStack_70 = -fStack_6c;
            if (fStack_38 < fStack_70) {
              fStack_38 = fStack_70;
            }
            if (fStack_6c < fStack_38) {
              fStack_38 = fStack_6c;
            }
            (this_ptr->base).base.base.orient.vec.y =
                 (this_ptr->base).base.base.orient.vec.y + fStack_38;
            core_charactr_cpp_CCharacter_setOrientation_FUN_00433d50
                      ((CCharacter *)this_ptr,&(this_ptr->base).base.base.orient);
          }
          pCStack_44 = (CCharacter *)(this_ptr->base).base.grabbed_by;
          pCStack_20 = (pCStack_44->base).vtable._uc;
          pCStack_58 = &(this_ptr->base).base.model;
          core_skeleton_cpp_CDeformableModelInstance_getBoneCachedModelPosition_FUN_00569130
                    (pCStack_58,0,(CVector3f *)auStack_98);
          pCVar16 = pCStack_20;
          this_ptr_01 = pCStack_44;
          pCVar30 = (CVector3f *)auStack_c8;
          auStack_c8._0_4_ = auStack_98._0_4_;
          *(uint *)(auStack_c8 + (uint)bVar28 * -8 + 4) =
               *(uint *)(auStack_98 + (uint)bVar28 * -8 + 4);
          pCVar29 = this_ptr;
          *(float *)(auStack_c8 + ((uint)bVar28 * -2 + (uint)bVar28 * -2) * 4 + 8) =
               (&fStack_90)[(uint)bVar28 * -2 + (uint)bVar28 * -2];
          iVar23 = (*(pCVar16->_uc).attractActorToward)(this_ptr_01,(CDemonActor *)pCVar29,pCVar30);
          if (iVar23 == 0) {
            (this_ptr->base).base.grabbed_by = (CDemonActor *)0x0;
          }
          else if ((this_ptr->base).base.grabbed_by != (CDemonActor *)0x0) {
            fVar21 = this_ptr->grab_timer + delta_time;
            this_ptr->grab_timer = fVar21;
            if ((1.5f <= fVar21) && ((this_ptr->base).base.grabbed_type != 1)) {
              fStack_14 = core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40
                                    (pCStack_4c,0x2f);
              fVar21 = core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40
                                 (pCStack_4c,0x30);
              if (fVar21 + fStack_14 <= 0.0) {
                (*(((this_ptr->base).base.base.vtable._uc)->_uc).releaseFromGrab)
                          ((CCharacter *)this_ptr);
              }
              else if ((this_ptr->base).player_input.action_state.fire != 0) {
                core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0(pCStack_4c,0x30,1);
                (this_ptr->base).player_input.action_state.fire = 0;
              }
            }
            goto LAB_0058636e;
          }
          core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                    (&(this_ptr->base).base.model.base,0,1);
        }
      }
      else {
        (*((pCVar10->vtable)._ub)->getInteractionInfo)
                  (pCVar10,(SInteractionInfo *)(auStack_450 + 0x2c));
        if ((pCStack_41c == (CDemonActor *)0x0) || (this_ptr != pCStack_418)) {
          core_hero_cpp_CHero_stopNearbyInteraction_FUN_004ebe80(&this_ptr->base);
        }
        else {
          pCVar10 = (pCStack_418->base).nearby_interactive_actor;
          puVar24 = (uint *)((int)pCVar10 + (uint)bVar28 * -8 + 0x34);
          auStack_2d4._4_4_ = (pCVar10->orient).vec.x;
          *(uint *)((int)aCStack_2cc + (uint)bVar28 * -8) = *puVar24;
          *(uint *)((int)aCStack_2cc + (uint)bVar28 * -8 + (uint)bVar28 * -8 + 4) =
               puVar24[(uint)bVar28 * -2 + 1];
          fStack_48 = (pCStack_418->base).player_input.turn_speed * 3.141593f *
                      (float)0.5 * delta_time;
          if (fStack_48 < fStack_408) {
            fStack_48 = fStack_408;
          }
          if (fStack_40c < fStack_48) {
            fStack_48 = fStack_40c;
          }
          aCStack_2cc[0].x =
               core_actor_cpp_normalizeAngleToPi_FUN_0040cd60(aCStack_2cc[0].x + fStack_48);
          pCStack_4c = (CMotionController *)
                       ((this_ptr->base).player_input.look_up_down_speed * 3.141593f *
                        (float)0.5 * delta_time);
          if ((float)pCStack_4c < (float)pCStack_400) {
            pCStack_4c = pCStack_400;
          }
          if ((float)local_404 < (float)pCStack_4c) {
            pCStack_4c = local_404;
          }
          auStack_2d4._4_4_ =
               core_actor_cpp_normalizeAngleToPi_FUN_0040cd60
                         ((float)auStack_2d4._4_4_ + (float)pCStack_4c);
          pCVar10 = (this_ptr->base).nearby_interactive_actor;
          pCVar2 = &(this_ptr->base).base.model;
          fStack_18 = (float)auStack_2d4._4_4_;
          iVar23 = (*((pCVar10->vtable)._ub)->updateInteraction)
                             (pCVar10,(UOrientationVector *)(auStack_2d4 + 4),
                              &(this_ptr->base).player_input);
          if (iVar23 == 0) {
            core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0(&pCVar2->base,0,1);
            in_stack_fffffb78 = this_ptr;
            core_hero_cpp_CHero_stopNearbyInteraction_FUN_004ebe80(&this_ptr->base);
          }
          else {
            fVar21 = core_actor_cpp_normalizeAngleToPi_FUN_0040cd60
                               ((((this_ptr->base).nearby_interactive_actor)->orient).vec.y -
                                (this_ptr->base).base.base.orient.vec.y);
            in_stack_fffffb7c = SUB84(__BITCAST_UINT64((double)fVar21),0);
            if ((float)-0.01 <= fVar21) {
              if ((double)fVar21 <= 0.01) {
                iVar23 = 0;
              }
              else {
                iVar23 = 5;
              }
            }
            else {
              iVar23 = 6;
            }
            core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0(&pCVar2->base,iVar23,1);
            puVar24 = (uint *)((int)this_ptr + (uint)bVar28 * -8 + 0x34);
            auStack_c8._8_4_ = (this_ptr->base).base.base.orient.vec.x;
            *(uint *)((int)aCStack_bc + (uint)bVar28 * -8) = *puVar24;
            *(uint *)((int)aCStack_bc + (uint)bVar28 * -8 + (uint)bVar28 * -8 + 4) =
                 puVar24[(uint)bVar28 * -2 + 1];
            aCStack_bc[0].x = fVar21 * this_ptr->interact_blend + aCStack_bc[0].x;
            core_charactr_cpp_CCharacter_setOrientation_FUN_00433d50
                      ((CCharacter *)this_ptr,(UOrientationVector *)(auStack_c8 + 8));
            fStack_130 = fStack_408 + (float)-1;
            auStack_140._8_4_ = 0.0;
            fStack_134 = 0.0;
            core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                      ((this_ptr->base).nearby_interactive_actor,(CVector3f *)(auStack_140 + 8),
                       (CVector3f *)auStack_210);
            fStack_9c = (float)auStack_210._0_4_;
            *(uint *)(auStack_98 + (uint)bVar28 * -8) =
                 *(uint *)(auStack_210 + (uint)bVar28 * -8 + 4);
            *(float *)(auStack_98 + (uint)bVar28 * -8 + (uint)bVar28 * -8 + 4) =
                 afStack_208[(uint)bVar28 * -2 + (uint)bVar28 * -2];
            pfVar27 = &this_ptr->interact_blend;
            CStack_1e8.z = fStack_9c - (this_ptr->base).base.base.location.position.x;
            afStack_1dc[0] =
                 (float)auStack_98._0_4_ - (this_ptr->base).base.base.location.position.y;
            in_stack_fffffb78 = (CStranger *)&fStack_2a0;
            afStack_1dc[1] =
                 (float)auStack_98._4_4_ - (this_ptr->base).base.base.location.position.z;
            fStack_2a0 = CStack_1e8.z;
            afStack_29c[(uint)bVar28 * -2] = afStack_1dc[(uint)bVar28 * -2];
            afStack_29c[(uint)bVar28 * -2 + (uint)bVar28 * -2 + 1] =
                 afStack_1dc[(uint)bVar28 * -2 + (uint)bVar28 * -2 + 1];
            core_actor_cpp_CDemonActor_inverseTransformVector_FUN_00408b00
                      ((CDemonActor *)this_ptr,(CVector3f *)in_stack_fffffb78,
                       (CVector3f *)(auStack_290 + 8));
            fStack_21c = (float)auStack_290._8_4_;
            afStack_218[(uint)bVar28 * -2] = afStack_284[(uint)bVar28 * -2];
            afStack_218[(uint)bVar28 * -2 + (uint)bVar28 * -2 + 1] =
                 afStack_284[(uint)bVar28 * -2 + (uint)bVar28 * -2 + 1];
            pCVar30 = &(this_ptr->base).base.model.accumulated_root_motion;
            afStack_380[2] = fStack_21c * *pfVar27;
            afStack_380[3] = afStack_218[0] * *pfVar27;
            fStack_370 = afStack_218[1] * *pfVar27;
            auStack_270._0_4_ = fStack_21c * *pfVar27;
            *(float *)(auStack_270 + (uint)bVar28 * -8 + 4) = afStack_380[(uint)bVar28 * -2 + 3];
            *(float *)(auStack_270 + ((uint)bVar28 * -2 + (uint)bVar28 * -2) * 4 + 8) =
                 afStack_380[(uint)bVar28 * -2 + (uint)bVar28 * -2 + 4];
            if (pCVar30 != (CVector3f *)auStack_270) {
              pCVar30->x = (float)auStack_270._0_4_;
              (this_ptr->base).base.model.accumulated_root_motion.y = (float)auStack_270._4_4_;
              (this_ptr->base).base.model.accumulated_root_motion.z = afStack_268[0];
            }
            (this_ptr->base).base.model.accumulated_root_motion.y = 0.0;
          }
        }
      }
    }
    else {
      fStack_18 = core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40
                            (&(this_ptr->base).base.model.base,0x38);
      if (0.0 < fStack_18) {
        if ((this_ptr->base).base.base.location.position.y <
            (this_ptr->ladder_to_descend->base).location.position.y + 1.0) {
          core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                    (&(this_ptr->base).base.model.base,0,1);
        }
      }
      else {
        this_ptr->ladder_to_descend = (CLadder *)0x0;
      }
      if (0.0 < this_ptr->ladder_blend_time) {
        if (this_ptr->ladder_blend_time <= delta_time) {
          this_ptr->ladder_blend_time = 0.0;
          fStack_464 = 1.0;
        }
        else {
          fStack_464 = delta_time / this_ptr->ladder_blend_time;
          this_ptr->ladder_blend_time = this_ptr->ladder_blend_time - delta_time;
        }
        pCVar30 = &this_ptr->ladder_offset;
        CStack_2f8.z = pCVar30->x * fStack_464;
        pCVar1 = &(this_ptr->base).base.base.location;
        fVar5 = 1.0 - fStack_464;
        aCStack_2ec[0].x = (this_ptr->ladder_offset).y * fStack_464;
        aCStack_2ec[0].y = (this_ptr->ladder_offset).z * fStack_464;
        afStack_358[2] = CStack_2f8.z;
        afStack_358[(uint)bVar28 * -2 + 3] = *(float *)((int)aCStack_2ec + (uint)bVar28 * -8);
        afStack_358[(uint)bVar28 * -2 + (uint)bVar28 * -2 + 4] =
             *(float *)((int)aCStack_2ec + (uint)bVar28 * -8 + (uint)bVar28 * -8 + 4);
        fVar21 = (this_ptr->base).base.base.location.position.y;
        fVar4 = (this_ptr->base).base.base.location.position.z;
        (pCVar1->position).x = (pCVar1->position).x + afStack_358[2];
        (this_ptr->base).base.base.location.position.y = fVar21 + afStack_358[3];
        (this_ptr->base).base.base.location.position.z = fVar4 + fStack_348;
        pCVar30->x = pCVar30->x * fVar5;
        (this_ptr->ladder_offset).y = (this_ptr->ladder_offset).y * fVar5;
        (this_ptr->ladder_offset).z = (this_ptr->ladder_offset).z * fVar5;
        fStack_68 = fVar5;
        fStack_18 = core_actor_cpp_normalizeAngleToPi_FUN_0040cd60
                              (this_ptr->ladder_facing_angle -
                               (this_ptr->base).base.base.orient.vec.y);
        (this_ptr->base).base.turn_angle_accumulator = fStack_18 * fStack_464;
      }
      fVar21 = (*((this_ptr->base).base.base.vtable._ub)->cylinderGroundCheck)
                         ((CDemonActor *)this_ptr,(this_ptr->base).base.collision_cylinder_height,
                          (CVector3f *)0x0);
      (this_ptr->base).base.closest_distance_threshold = fVar21;
    }
  }
  else {
    fStack_18 = core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40
                          (&(this_ptr->base).base.model.base,0x37);
    if (0.0 < fStack_18) {
      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                (&((this_ptr->base).ladder_to_climb)->base,
                 &((this_ptr->base).ladder_to_climb)->ladder_size,(CVector3f *)auStack_290);
      afStack_198[1] = (float)auStack_290._0_4_;
      afStack_198[(uint)bVar28 * -2 + 2] = *(float *)(auStack_290 + (uint)bVar28 * -8 + 4);
      afStack_198[(uint)bVar28 * -2 + (uint)bVar28 * -2 + 3] =
           afStack_284[(uint)bVar28 * -2 + (uint)bVar28 * -2 + -1];
      if (afStack_198[2] + (float)-4 < (this_ptr->base).base.base.location.position.y
         ) {
        core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                  (&(this_ptr->base).base.model.base,0,1);
      }
    }
    else {
      (this_ptr->base).ladder_to_climb = (CLadder *)0x0;
    }
    if (0.0 < this_ptr->ladder_blend_time) {
      if (this_ptr->ladder_blend_time <= delta_time) {
        this_ptr->ladder_blend_time = 0.0;
        fStack_478 = 1.0;
      }
      else {
        fStack_478 = delta_time / this_ptr->ladder_blend_time;
        this_ptr->ladder_blend_time = this_ptr->ladder_blend_time - delta_time;
      }
      pCVar30 = &this_ptr->ladder_offset;
      fStack_ec = pCVar30->x * fStack_478;
      pCVar1 = &(this_ptr->base).base.base.location;
      pCVar13 = (CBoxActor *)(1.0 - fStack_478);
      fStack_e8 = (this_ptr->ladder_offset).y * fStack_478;
      afStack_e4[0] = (this_ptr->ladder_offset).z * fStack_478;
      afStack_380[3] = fStack_ec;
      afStack_380[(uint)bVar28 * -2 + 4] = afStack_e4[(uint)bVar28 * -2 + -1];
      afStack_380[(uint)bVar28 * -2 + (uint)bVar28 * -2 + 5] =
           afStack_e4[(uint)bVar28 * -2 + (uint)bVar28 * -2];
      fVar21 = (this_ptr->base).base.base.location.position.y;
      fVar4 = (this_ptr->base).base.base.location.position.z;
      (pCVar1->position).x = (pCVar1->position).x + afStack_380[3];
      (this_ptr->base).base.base.location.position.y = fVar21 + fStack_370;
      (this_ptr->base).base.base.location.position.z = fVar4 + fStack_36c;
      pCVar30->x = pCVar30->x * (float)pCVar13;
      (this_ptr->ladder_offset).y = (this_ptr->ladder_offset).y * (float)pCVar13;
      (this_ptr->ladder_offset).z = (this_ptr->ladder_offset).z * (float)pCVar13;
      pCStack_64 = pCVar13;
      fStack_18 = core_actor_cpp_normalizeAngleToPi_FUN_0040cd60
                            (this_ptr->ladder_facing_angle - (this_ptr->base).base.base.orient.vec.y
                            );
      (this_ptr->base).base.turn_angle_accumulator = fStack_18 * fStack_478;
    }
  }
LAB_0058636e:
  pCVar2 = &(this_ptr->base).base.model;
  pSVar20 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_00524770(&pCVar2->base);
  if ((pSVar20->state_index == 0x26) &&
     (this_ptr_00 = (CAmmoBox *)
                    core_actor_cpp_castToClassHash_FUN_0040c600
                              ((this_ptr->base).object_to_pick_up,g_CAmmoBoxClassInfo.name_hash),
     this_ptr_00 != (CAmmoBox *)0x0)) {
    fVar21 = core_motion_cpp_CMotionController_frameToMarkerPosition_FUN_00525020(&pCVar2->base);
    core_ammobox_cpp_CAmmoBox_openBox_FUN_0040e1a0(this_ptr_00,fVar21);
  }
  core_charactr_cpp_CCharacter_preProcess_FUN_0042e160((CCharacter *)this_ptr);
  core_stranger_cpp_CStranger_updateTurnBlending_FUN_0058a010(this_ptr,delta_time);
  if (fStack_14 != 0.0) {
    (this_ptr->pending_velocity).z = 0.0;
    (this_ptr->pending_velocity).y = (this_ptr->pending_velocity).z;
    (this_ptr->pending_velocity).x = (this_ptr->pending_velocity).y;
  }
  if (((this_ptr->base).ladder_to_climb == (CLadder *)0x0) &&
     (this_ptr->ladder_to_descend == (CLadder *)0x0)) {
    if (fStack_38 == 0.0) goto LAB_0058648f;
    pCVar2 = &(this_ptr->base).base.model;
    pSVar20 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_00524770(&pCVar2->base);
    fVar4 = 18.0f * delta_time;
    pCVar30 = &(this_ptr->base).base.model.accumulated_root_motion;
    fVar21 = (float)pSVar20->state_index;
    pCVar3 = &(this_ptr->base).base.position_delta;
    afStack_29c[1] = pCVar30->x + pCVar3->x;
    afStack_29c[2] =
         (this_ptr->base).base.model.accumulated_root_motion.y +
         (this_ptr->base).base.position_delta.y;
    auStack_290._0_4_ =
         (this_ptr->base).base.model.accumulated_root_motion.z +
         (this_ptr->base).base.position_delta.z;
    auStack_2d4._0_4_ = afStack_29c[1];
    *(float *)(auStack_2d4 + (uint)bVar28 * -8 + 4) = afStack_29c[(uint)bVar28 * -2 + 2];
    *(uint *)((int)aCStack_2cc + (uint)bVar28 * -8 + (uint)bVar28 * -8) =
         *(uint *)(auStack_290 + (uint)bVar28 * -8 + (uint)bVar28 * -8);
    (this_ptr->base).base.model.accumulated_root_motion.z = 0.0;
    (this_ptr->base).base.model.accumulated_root_motion.y =
         (this_ptr->base).base.model.accumulated_root_motion.z;
    pCVar30->x = (this_ptr->base).base.model.accumulated_root_motion.y;
    (this_ptr->base).base.position_delta.z = 0.0;
    (this_ptr->base).base.position_delta.y = (this_ptr->base).base.position_delta.z;
    pCVar3->x = (this_ptr->base).base.position_delta.y;
    fStack_50 = fVar4;
    fStack_30 = fVar21;
    if (fVar21 == 2.52234e-44) {
      auStack_2d4._0_4_ = 0.0;
      auStack_2d4._4_4_ = 0.0;
      this_ptr->jump_speed = 18.0f;
      this_ptr->airborne_timer = 0.0;
      aCStack_2cc[0].x = fVar4;
    }
    else {
      if (fVar21 == 2.66247e-44) {
        fVar5 = (float)32;
        fVar21 = (this_ptr->base).base.velocity.y;
        this_ptr->jump_speed = 18.0f;
        fVar21 = fVar21 - delta_time * fVar5;
        this_ptr->airborne_timer = 0.0;
        aCStack_2cc[0].x = fVar4;
        goto LAB_00587a5e;
      }
      if (fVar21 == 2.8026e-44) {
        fVar5 = (float)32;
        auStack_2d4._0_4_ = 0.0;
        auStack_2d4._4_4_ = 0.0;
        fVar4 = 0.5f * 18.0f;
        aCStack_2cc[0].x = this_ptr->jump_speed * delta_time;
        this_ptr->airborne_timer = 0.0;
        fVar21 = (this_ptr->base).base.velocity.y;
        this_ptr->jump_speed = this_ptr->jump_speed - fVar4 * delta_time;
        fVar4 = this_ptr->jump_speed;
        (this_ptr->base).base.velocity.y = fVar21 - delta_time * fVar5;
        if (fVar4 < 0.0) {
          this_ptr->jump_speed = 0.0;
          core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0(&pCVar2->base,0x1a,1);
        }
      }
      else if (fVar21 == 2.94273e-44) {
        auStack_2d4._4_4_ = 0.0;
        auStack_2d4._0_4_ = 0.0;
        aCStack_2cc[0].x = fVar4;
      }
      else if (fVar21 == 3.08286e-44) {
        this_ptr->airborne_timer = 0.0;
        this_ptr->jump_speed = 10.0f;
      }
      else if (fVar21 == 3.22299e-44) {
        aCStack_2cc[0].x = 10.0f * delta_time;
        fVar4 = (float)32;
        fVar21 = (this_ptr->base).base.velocity.y;
        this_ptr->jump_speed = 10.0f;
        fVar21 = fVar21 - delta_time * fVar4;
        this_ptr->airborne_timer = 0.0;
LAB_00587a5e:
        auStack_2d4._4_4_ = 0.0;
        auStack_2d4._0_4_ = 0.0;
LAB_00587a60:
        (this_ptr->base).base.velocity.y = fVar21;
      }
      else if (fVar21 == 3.36312e-44) {
        fVar5 = (float)32;
        auStack_2d4._0_4_ = 0.0;
        auStack_2d4._4_4_ = 0.0;
        fVar4 = 0.5f * 10.0f;
        aCStack_2cc[0].x = this_ptr->jump_speed * delta_time;
        this_ptr->airborne_timer = 0.0;
        fVar21 = (this_ptr->base).base.velocity.y;
        this_ptr->jump_speed = this_ptr->jump_speed - fVar4 * delta_time;
        fVar4 = this_ptr->jump_speed;
        (this_ptr->base).base.velocity.y = fVar21 - delta_time * fVar5;
        if (fVar4 < 0.0) {
          this_ptr->jump_speed = 0.0;
          core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0(&pCVar2->base,0x1a,1);
        }
      }
      else {
        if (fVar21 != 3.50325e-44) {
          if (fVar21 == 3.64338e-44) {
            aCStack_2cc[0].x = 0.0;
            fVar21 = (this_ptr->base).base.velocity.y - delta_time * (float)32;
            this_ptr->airborne_timer = 9999.9;
            goto LAB_00587a5e;
          }
          if (fVar21 == 3.78351e-44) {
            aCStack_2cc[0].x = 0.0;
            auStack_2d4._4_4_ = 0.0;
            auStack_2d4._0_4_ = 0.0;
            fVar21 = (this_ptr->base).base.velocity.y - delta_time * (float)32;
          }
          else {
            fVar21 = (this_ptr->base).base.velocity.y - delta_time * (float)32;
          }
          goto LAB_00587a60;
        }
        auStack_2d4._4_4_ = 0.0;
      }
    }
    core_actor_cpp_CDemonActor_inverseTransformVector_FUN_00408b00
              ((CDemonActor *)this_ptr,&this_ptr->pending_velocity,&CStack_250);
    fStack_19c = CStack_250.x;
    afStack_198[(uint)bVar28 * -2] = *(float *)((int)&CStack_250 + (uint)bVar28 * -8 + 4);
    afStack_198[(uint)bVar28 * -2 + (uint)bVar28 * -2 + 1] =
         *(float *)((int)&CStack_250 + (uint)bVar28 * -8 + (uint)bVar28 * -8 + 8);
    fStack_370 = (this_ptr->base).base.velocity.x * delta_time;
    pCVar30 = (CVector3f *)auStack_2d4;
    fStack_36c = (this_ptr->base).base.velocity.y * delta_time;
    CStack_368.x = (this_ptr->base).base.velocity.z * delta_time;
    fStack_d0 = fStack_370;
    (&fStack_cc)[(uint)bVar28 * -2] = afStack_380[(uint)bVar28 * -2 + 5];
    *(uint *)(auStack_c8 + (uint)bVar28 * -8 + (uint)bVar28 * -8) =
         *(uint *)((int)&CStack_368 + (uint)bVar28 * -8 + (uint)bVar28 * -8);
    CStack_1c4.y = fStack_d0 + fStack_19c;
    CStack_1c4.z = fStack_cc + afStack_198[0];
    aCStack_1b8[0].x = (float)((float)auStack_c8._0_4_ + afStack_198[1]);
    afStack_208[0] = fStack_d0 + fStack_19c;
    afStack_208[(uint)bVar28 * -2 + 1] = *(float *)((int)aCStack_1b8 + (uint)bVar28 * -8 + -4);
    afStack_208[(uint)bVar28 * -2 + (uint)bVar28 * -2 + 2] =
         *(float *)((int)aCStack_1b8 + (uint)bVar28 * -8 + (uint)bVar28 * -8);
    auStack_2d4._0_4_ = (float)auStack_2d4._0_4_ + afStack_208[0];
    auStack_2d4._4_4_ = (float)auStack_2d4._4_4_ + afStack_208[1];
    aCStack_2cc[0].x = aCStack_2cc[0].x + afStack_208[2];
    this_ptr->fall_velocity_snapshot = (this_ptr->base).base.velocity.y;
    core_charactr_cpp_CCharacter_moveAndCollide_FUN_0042d750((CCharacter *)this_ptr,pCVar30);
    if ((this_ptr->base).base.base.location.position.y <
        (this_ptr->base).base.closest_distance_threshold + (float)0.10000000000000001) {
      (this_ptr->base).base.is_on_ground = 1;
    }
    if (((fStack_30 == 3.64338e-44) || (fStack_30 == 2.8026e-44)) || (fStack_30 == 3.36312e-44)) {
      if ((this_ptr->base).base.is_on_ground != 0) {
        engine_console_cpp_CConsole_printf_FUN_00445430
                  (g_CConsolePtr,"Splat at %3.2f fps\n",
                   (double)(this_ptr->base).base.velocity.y);
        fVar21 = -this_ptr->fall_velocity_snapshot;
        if (fVar21 < (float)20) {
          if (((fStack_30 == 3.36312e-44) || (fStack_30 == 2.8026e-44)) ||
             (fStack_30 == 3.64338e-44)) goto LAB_00587c25;
        }
        else {
          core_charactr_cpp_SDamageInfo_ctor_FUN_0042c010((SDamageInfo *)auStack_450);
          fVar4 = (fVar21 + (float)-20) * (float)0.050000000000000003 *
                  (float)100;
          auStack_450._4_4_ = fVar4;
          if (0x42c80000 < (int)fVar4) {
            auStack_450._4_4_ = 9999.0;
          }
          pCVar16 = (this_ptr->base).base.base.vtable._uc;
          (this_ptr->base).invincibility_timer = 0.0;
          (*(pCVar16->_uc).processDamage)((CCharacter *)this_ptr,(SDamageInfo *)auStack_450);
          if (((this_ptr->base).base.hit_points <= 0.0) || (0x42c80000 < (int)fVar4)) {
            core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                      (&(this_ptr->base).base.model.base,0x1d,1);
            (*((this_ptr->base).base.base.vtable._ub)->playSound)
                      ((CDemonActor *)this_ptr,"fall-?.wav");
            iVar23 = (this_ptr->base).base.is_on_ground;
            fStack_458 = 0.5f;
            goto joined_r0x00587fec;
          }
          in_stack_fffffb7c = 1;
          in_stack_fffffb78 = (CStranger *)0x1c;
LAB_00587c25:
          core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                    (&(this_ptr->base).base.model.base,(int)in_stack_fffffb78,in_stack_fffffb7c);
        }
        (*((this_ptr->base).base.base.vtable._ub)->processFootstepAtOffset)
                  ((CDemonActor *)this_ptr,&g_ZeroVector,fVar21 * 0.025f + 1.0);
      }
      iVar23 = (this_ptr->base).base.is_on_ground;
      fStack_458 = 0.5f;
    }
    else {
      iVar23 = (this_ptr->base).base.is_on_ground;
      fStack_458 = 0.5f;
    }
joined_r0x00587fec:
    0.5f = fStack_458;
    if (iVar23 == 0) {
      this_ptr->airborne_timer = this_ptr->airborne_timer + delta_time;
      if (fStack_30 == 5.60519e-45) {
        fStack_458 = fStack_458 * (float)2;
      }
      if ((fStack_458 < this_ptr->airborne_timer) ||
         (this_ptr->fall_velocity_snapshot < (float)-20)) {
        if (fStack_30 != 3.64338e-44) {
          core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                    (&(this_ptr->base).base.model.base,0x1a,1);
        }
        (this_ptr->base).base.is_on_ground = 0;
      }
      goto LAB_0058648f;
    }
  }
  else {
    pCVar30 = &(this_ptr->base).base.model.accumulated_root_motion;
    core_actor_cpp_CDemonActor_transformVector_FUN_00408ac0
              ((CDemonActor *)this_ptr,pCVar30,aCStack_2ec);
    pCVar1 = &(this_ptr->base).base.base.location;
    afStack_268[0] = aCStack_2ec[0].x;
    afStack_268[(uint)bVar28 * -2 + 1] = *(float *)((int)aCStack_2ec + (uint)bVar28 * -8 + 4);
    afStack_268[(uint)bVar28 * -2 + (uint)bVar28 * -2 + 2] =
         *(float *)((int)aCStack_2ec + (uint)bVar28 * -8 + (uint)bVar28 * -8 + 8);
    fVar21 = (this_ptr->base).base.base.location.position.y;
    fVar4 = (this_ptr->base).base.base.location.position.z;
    (pCVar1->position).x = (pCVar1->position).x + afStack_268[0];
    (this_ptr->base).base.base.location.position.y = fVar21 + afStack_268[1];
    (this_ptr->base).base.base.location.position.z = fVar4 + afStack_268[2];
    (this_ptr->base).base.model.accumulated_root_motion.z = 0.0;
    (this_ptr->base).base.model.accumulated_root_motion.y =
         (this_ptr->base).base.model.accumulated_root_motion.z;
    pCVar30->x = (this_ptr->base).base.model.accumulated_root_motion.y;
  }
  this_ptr->airborne_timer = 0.0;
LAB_0058648f:
  (this_ptr->pending_velocity).z = 0.0;
  (this_ptr->pending_velocity).y = (this_ptr->pending_velocity).z;
  (this_ptr->pending_velocity).x = (this_ptr->pending_velocity).y;
  pCVar19 = g_CGamePtr;
  if (fStack_2c != 0.0) {
    if ((this_ptr->base).player_input.action_state.draw != 0) {
      if (this_ptr->guns_drawn == 0) {
        this_ptr->guns_drawn = 1;
      }
      else {
        this_ptr->guns_drawn = 0;
        if (pCVar19->flashlight_active != 0) {
          pCVar19->flashlight_active = 0;
          (*((this_ptr->base).base.base.vtable._ub)->playSound)
                    ((CDemonActor *)this_ptr,"flashlit.wav");
        }
      }
    }
    if ((((this_ptr->base).player_input.action_state.light != 0) &&
        (pCVar12 = (this_ptr->base).inventory.selected_weapon, pCVar12 != (CWeapon *)0x0)) &&
       (pCVar12->can_attach_light != 0)) {
      uVar22 = (uint)(g_CGamePtr->flashlight_active == 0);
      g_CGamePtr->flashlight_active = uVar22;
      if (uVar22 != 0) {
        this_ptr->guns_drawn = 1;
      }
      (*((this_ptr->base).base.base.vtable._ub)->playSound)
                ((CDemonActor *)this_ptr,"flashlit.wav");
    }
  }
  pCVar12 = (this_ptr->base).inventory.selected_weapon;
  if (pCVar12 == (CWeapon *)0x0) {
    g_CGamePtr->flashlight_active = 0;
  }
  else if (pCVar12->can_attach_light == 0) {
    g_CGamePtr->flashlight_active = 0;
  }
  if (fStack_3c != 0.0) {
    core_stranger_cpp_CStranger_updateWeaponLayerActions_FUN_005907a0(this_ptr,delta_time);
  }
  if (this_ptr->guns_drawn == 0) {
    fVar21 = this_ptr->guns_drawn_blend - delta_time / 1.2f;
    this_ptr->guns_drawn_blend = fVar21;
    if (fVar21 < 0.0) {
      this_ptr->guns_drawn_blend = 0.0;
    }
  }
  else {
    fVar21 = delta_time / 1.1f + this_ptr->guns_drawn_blend;
    this_ptr->guns_drawn_blend = fVar21;
    if (1.0 < fVar21) {
      this_ptr->guns_drawn_blend = 1.0;
    }
  }
  fVar21 = (this_ptr->right_arm_aim).recoil_timer - delta_time / 0.2f;
  this_ptr->frame_cleared = 0.0;
  (this_ptr->right_arm_aim).recoil_timer = fVar21;
  if (fVar21 <= 0.0) {
    (this_ptr->right_arm_aim).recoil_timer = 0.0;
  }
  fVar21 = (this_ptr->left_arm_aim).recoil_timer - delta_time / 0.2f;
  (this_ptr->left_arm_aim).recoil_timer = fVar21;
  if (fVar21 <= 0.0) {
    (this_ptr->left_arm_aim).recoil_timer = 0.0;
  }
  if (fStack_1c != 0.0) {
    core_stranger_cpp_CStranger_handleActionButton_FUN_00591120(this_ptr);
  }
  core_stranger_cpp_CStranger_updateProceduralAnimation_FUN_00588ad0(this_ptr);
  if ((((this_ptr->base).aim_mode == AIM_MODE_MANUAL) && (this_ptr->weapon != (CWeapon *)0x0)) &&
     (this_ptr->weapon->weapon_type == WEAPON_TYPE_GUN)) {
    core_skeleton_cpp_CDeformableModelInstance_computeBoneTransforms_FUN_00569180
              (&(this_ptr->base).base.model);
    core_stranger_cpp_CStranger_updateWeaponPosition_FUN_0058aeb0(this_ptr,0);
    core_stranger_cpp_CStranger_aimLeftPistol_FUN_0058f660(this_ptr);
    core_stranger_cpp_CStranger_updateProceduralAnimation_FUN_00588ad0(this_ptr);
  }
  core_stranger_cpp_CStranger_updateArmRecoilBlend_FUN_00590020(this_ptr,delta_time,(int)pCStack_20)
  ;
  core_stranger_cpp_CStranger_updateClothSimulation_FUN_005917b0(this_ptr);
  core_charactr_cpp_CCharacter_applyGestureLookAt_FUN_00433e80((CCharacter *)this_ptr,delta_time);
  pCVar2 = &(this_ptr->base).base.model;
  fVar21 = core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40(&pCVar2->base,0x11);
  if (fVar21 <= 0.0) {
    core_hero_cpp_CHero_stopPushingBox_FUN_004ebbe0(&this_ptr->base);
  }
  else {
    fVar21 = core_motion_cpp_CMotionController_frameToMarkerPosition_FUN_00525020(&pCVar2->base);
    if ((1.0 < fVar21) &&
       (pCStack_64 = (CBoxActor *)
                     core_actor_cpp_castToClassHash_FUN_0040c600
                               (&((this_ptr->base).pushed_object)->base,
                                g_CBoxActorClassInfo.name_hash), pCStack_64 != (CBoxActor *)0x0)) {
      core_stranger_cpp_CStranger_getHandsMidpoint_FUN_00588a10(this_ptr,aCStack_310);
      pCVar30 = &CStack_2b0;
      CStack_2b0.x = aCStack_310[0].x;
      *(uint *)((int)&CStack_2b0 + (uint)bVar28 * -8 + 4) =
           *(uint *)((int)aCStack_310 + (uint)bVar28 * -8 + 4);
      *(uint *)((int)&CStack_2b0 + (uint)bVar28 * -8 + (uint)bVar28 * -8 + 8) =
           *(uint *)((int)aCStack_310 + (uint)bVar28 * -8 + (uint)bVar28 * -8 + 8);
      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                ((CDemonActor *)this_ptr,pCVar30,(CVector3f *)(auStack_98 + 4));
      pCVar30 = aCStack_238;
      fStack_388 = (float)auStack_98._4_4_;
      afStack_380[(uint)bVar28 * -2 + -1] = (&fStack_90)[(uint)bVar28 * -2];
      afStack_380[(uint)bVar28 * -2 + (uint)bVar28 * -2] =
           *(float *)((int)&CStack_8c + (uint)bVar28 * -8 + (uint)bVar28 * -8);
      afStack_198[2] = fStack_388 - CStack_10c.x;
      afStack_198[3] = fStack_384 - CStack_10c.y;
      CStack_188.x = afStack_380[0] - CStack_10c.z;
      aCStack_238[0].x = fStack_388 - CStack_10c.x;
      *(float *)((int)aCStack_238 + (uint)bVar28 * -8 + 4) = afStack_198[(uint)bVar28 * -2 + 3];
      *(uint *)((int)aCStack_238 + (uint)bVar28 * -8 + (uint)bVar28 * -8 + 8) =
           *(uint *)((int)&CStack_188 + (uint)bVar28 * -8 + (uint)bVar28 * -8);
      aCStack_238[0].y = 0.0;
      core_actor_cpp_CDemonActor_inverseTransformVector_FUN_00408b00
                ((CDemonActor *)this_ptr,pCVar30,&CStack_2f8);
      afStack_124[0] = CStack_2f8.x;
      afStack_124[(uint)bVar28 * -2 + 1] = *(float *)((int)aCStack_2ec + (uint)bVar28 * -8 + -8);
      apSStack_11c[(uint)bVar28 * -2 + (uint)bVar28 * -2] =
           *(SMotionTransition **)
            ((int)aCStack_2ec + ((uint)bVar28 * -2 + (uint)bVar28 * -2) * 4 + -4);
      if (0.0 < (float)apSStack_11c[0]) {
        core_boxactor_cpp_CBoxActor_resolveRayPush_FUN_00422ab0(pCStack_64,&CStack_10c,aCStack_238);
      }
    }
  }
  core_stranger_cpp_CStranger_updateWeaponPosition_FUN_0058aeb0(this_ptr,0);
  core_stranger_cpp_CStranger_autoAimAtThreat_FUN_0058eb50(this_ptr,0,delta_time);
  core_stranger_cpp_CStranger_autoAimAtThreat_FUN_0058eb50(this_ptr,1,delta_time);
  core_stranger_cpp_CStranger_handleFireButton_FUN_005914a0(this_ptr,delta_time);
  core_inv_cpp_CInventory_updateInventory_FUN_004f9f10(&(this_ptr->base).inventory);
  core_stranger_cpp_CStranger_processWeaponTick_FUN_00591b20(this_ptr,delta_time);
  if ((this_ptr->weapon != (CWeapon *)0x0) && ((this_ptr->weapon->base).is_transparent != 0)) {
    (this_ptr->base).base.base.is_transparent = 1;
  }
  iVar23 = sound_sndmain_cpp_isSfxPlaying_FUN_005735a0(this_ptr->goggle_sfx_handles[0]);
  if (iVar23 == 0) {
    if (g_CGamePtr->goggles_active != 0) {
      sound_sndmain_cpp_killSfx_FUN_00573a80(this_ptr->goggle_sfx_handles[1]);
      sound_sndmain_cpp_pushSfxOptions_FUN_00572ac0();
      sound_sndmain_cpp_setNextSfxFlagBits_FUN_00572a10(1);
      uVar22 = sound_sndmain_cpp_startSfx_FUN_00572d20("goggle-on.wav");
      this_ptr->goggle_sfx_handles[1] = uVar22;
      sound_sndmain_cpp_setNextSfxVolume_FUN_005728e0(0.0);
      uVar22 = sound_sndmain_cpp_startSfx_FUN_00572d20("goggle-loop.wav");
      this_ptr->goggle_sfx_handles[0] = uVar22;
      sound_sndmain_cpp_popSfxOptions_FUN_00572b40();
      sound_sndmain_cpp_setSfxFade_FUN_00573ab0(this_ptr->goggle_sfx_handles[0],1.0,1.0,0);
      return;
    }
  }
  else if (g_CGamePtr->goggles_active == 0) {
    sound_sndmain_cpp_killSfx_FUN_00573a80(this_ptr->goggle_sfx_handles[1]);
    sound_sndmain_cpp_killSfx_FUN_00573a80(this_ptr->goggle_sfx_handles[0]);
    sound_sndmain_cpp_pushSfxOptions_FUN_00572ac0();
    sound_sndmain_cpp_setNextSfxFlagBits_FUN_00572a10(1);
    sound_sndmain_cpp_startSfx_FUN_00572d20("goggle-off.wav");
    sound_sndmain_cpp_popSfxOptions_FUN_00572b40();
    return;
  }
  return;
}
