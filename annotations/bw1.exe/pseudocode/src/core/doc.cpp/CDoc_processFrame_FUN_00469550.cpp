// Name: core_doc.cpp_CDoc_processFrame_FUN_00469550
// Address: 00469550
// Address Range: [[00469550, 0046bdd0]]
// Convention: __cdecl
// Signature: void __cdecl core_doc_cpp_CDoc_processFrame_FUN_00469550(CDoc *this_ptr,float delta_time)

#include "nocturne.h"

void __cdecl core_doc_cpp_CDoc_processFrame_FUN_00469550(CDoc *this_ptr,float delta_time)

{
  CLocation *pCVar1;
  CDeformableModelInstance *pCVar2;
  CInventory *this_ptr_00;
  float fVar3;
  CBoxActor *pCVar4;
  CWeapon *pCVar5;
  CBoxActor *this_ptr_01;
  EWalkState EVar6;
  CCharacter_full_vtable *pCVar7;
  float fVar8;
  CGame *pCVar9;
  float fVar10;
  SMotion *pSVar11;
  CAmmoBox *this_ptr_02;
  CDemonActor *pCVar12;
  uint uVar13;
  int iVar14;
  float unaff_EBP;
  uint *puVar15;
  CBoundingBox3D *pCVar16;
  int desired_state_index;
  CInventory *pCVar17;
  float *pfVar18;
  byte bVar19;
  float afStackY_13b8 [945];
  CDoc *this_ptr_03;
  CVector3f *pCVar20;
  CVector3f *pCVar21;
  double in_stack_fffffb28;
  uint uVar22;
  float fStack_49c;
  float fStack_494;
  CCharacter_full_vtable *pCStack_490;
  float fStack_488;
  byte auStack_47c [52];
  CDemonActor *pCStack_448;
  CDoc *pCStack_444;
  float fStack_438;
  float fStack_434;
  CBoundingBox3D CStack_430;
  float fStack_418;
  float fStack_414;
  float fStack_410;
  float fStack_40c;
  float fStack_408;
  float fStack_404;
  float local_400;
  float fStack_3fc;
  float fStack_3f8;
  float fStack_3f4;
  float fStack_3f0;
  float fStack_3ec;
  CBoundingBox3D local_3e8;
  float fStack_3d0;
  float afStack_3cc [2];
  CVector3f aCStack_3c4 [2];
  float fStack_3ac;
  byte auStack_3a8 [12];
  byte auStack_39c [12];
  float afStack_390 [5];
  float fStack_37c;
  float fStack_378;
  float fStack_374;
  CVector3f aCStack_370 [2];
  CVector3f CStack_354;
  float fStack_348;
  float afStack_344 [2];
  CVector3f CStack_33c;
  byte auStack_32c [8];
  float afStack_324 [2];
  CVector3f aCStack_31c [2];
  float fStack_2fc;
  float afStack_2f8 [5];
  float fStack_2e4;
  float fStack_2e0;
  float fStack_2dc;
  float fStack_2d8;
  float fStack_2d4;
  float fStack_2c4;
  float afStack_2c0 [2];
  CVector3f CStack_2b8;
  float afStack_2ac [8];
  float fStack_28c;
  float afStack_288 [7];
  byte auStack_26c [8];
  float afStack_264 [4];
  float fStack_254;
  byte auStack_244 [12];
  CVector3f aCStack_238 [2];
  float fStack_21c;
  float afStack_218 [4];
  float fStack_208;
  float fStack_204;
  float fStack_200;
  UOrientationVector UStack_1f4;
  float fStack_1e4;
  float afStack_1e0 [5];
  float fStack_1cc;
  float fStack_1c8;
  float fStack_1c4;
  CVector3f aCStack_1c0 [2];
  CVector3f CStack_1a4;
  float fStack_194;
  float afStack_190 [4];
  float fStack_180;
  float fStack_17c;
  byte auStack_16c [8];
  float afStack_164 [4];
  byte auStack_154 [8];
  float afStack_14c [4];
  CVector3f CStack_13c;
  CVector3f CStack_130;
  float fStack_124;
  float afStack_120 [2];
  CVector3f aCStack_118 [2];
  byte auStack_100 [8];
  float afStack_f8 [4];
  CVector3f CStack_e8;
  float afStack_dc [6];
  byte auStack_c4 [8];
  float afStack_bc [4];
  byte auStack_ac [8];
  float afStack_a4 [9];
  CVector3f CStack_80;
  float fStack_74;
  CCharacter *pCStack_70;
  float afStack_6c [3];
  float *pfStack_60;
  float fStack_5c;
  CBoxActor *pCStack_58;
  float fStack_54;
  CDeformableModelInstance *pCStack_4c;
  CCharacter_full_vtable *pCStack_48;
  CMotionController *pCStack_40;
  float fStack_38;
  float fStack_34;
  int iStack_30;
  float fStack_2c;
  int local_28;
  int iStack_24;
  int iStack_20;
  CCharacter_full_vtable *pCStack_18;
  int iStack_14;
  
  bVar19 = 0;
  local_28 = core_event_cpp_CEventList_evaluateCondition_FUN_004a6c30
                       (g_CEventListPtr,"DebugActionPending");
  pCVar12 = (this_ptr->base).base.carry_hands[1].carry_actor;
  if ((pCVar12 != (CDemonActor *)0x0) && ((this_ptr->carry_object_bbox).max.x < -999999.0f)) {
    (*((pCVar12->vtable)._ub)->getBoundingBox)(pCVar12,&local_3e8);
    pCVar16 = &local_3e8;
    pfVar18 = &local_400;
    for (iVar14 = 6; iVar14 != 0; iVar14 = iVar14 + -1) {
      *pfVar18 = (pCVar16->min).x;
      pCVar16 = (CBoundingBox3D *)((int)pCVar16 + ((uint)bVar19 * -2 + 1) * 4);
      pfVar18 = pfVar18 + (uint)bVar19 * -2 + 1;
    }
    if (&this_ptr->carry_object_bbox != (CBoundingBox3D *)&local_400) {
      (this_ptr->carry_object_bbox).min.x = local_400;
      (this_ptr->carry_object_bbox).min.y = fStack_3fc;
      (this_ptr->carry_object_bbox).min.z = fStack_3f8;
    }
    pCVar20 = &(this_ptr->carry_object_bbox).max;
    if (pCVar20 != (CVector3f *)&fStack_3f4) {
      pCVar20->x = fStack_3f4;
      (this_ptr->carry_object_bbox).max.y = fStack_3f0;
      (this_ptr->carry_object_bbox).max.z = fStack_3ec;
    }
    afStack_dc[0] = (this_ptr->carry_object_bbox).min.x + (this_ptr->carry_object_bbox).max.x;
    afStack_dc[1] = (this_ptr->carry_object_bbox).min.y + (this_ptr->carry_object_bbox).max.y;
    afStack_dc[2] = (this_ptr->carry_object_bbox).min.z + (this_ptr->carry_object_bbox).max.z;
    afStack_190[3] = afStack_dc[0];
    afStack_190[(uint)bVar19 * -2 + 4] = afStack_dc[(uint)bVar19 * -2 + 1];
    afStack_190[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 5] =
         afStack_dc[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 2];
    fStack_124 = afStack_190[3] * 0.5f;
    afStack_120[0] = fStack_180 * 0.5f;
    afStack_120[1] = fStack_17c * 0.5f;
    aCStack_31c[0].x = afStack_190[3] * 0.5f;
    *(float *)((int)aCStack_31c + (uint)bVar19 * -8 + 4) = afStack_120[(uint)bVar19 * -2];
    *(float *)((int)aCStack_31c + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 8) =
         afStack_120[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1];
    core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
              ((this_ptr->base).base.carry_hands[1].carry_actor,aCStack_31c,aCStack_370);
    pCVar20 = (CVector3f *)(auStack_3a8 + 8);
    auStack_3a8._8_4_ = aCStack_370[0].x;
    *(uint *)(auStack_39c + (uint)bVar19 * -8) =
         *(uint *)((int)aCStack_370 + (uint)bVar19 * -8 + 4);
    afStack_390[(uint)bVar19 * -2 + (uint)bVar19 * -2 + -2] =
         *(float *)((int)aCStack_370 + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 8);
    core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
              ((CDemonActor *)this_ptr,pCVar20,(CVector3f *)(auStack_32c + 4));
    fStack_1cc = (float)auStack_32c._4_4_;
    afStack_1e0[(uint)bVar19 * -2 + 6] = afStack_324[(uint)bVar19 * -2];
    afStack_1e0[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 7] =
         afStack_324[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1];
    if (&this_ptr->carry_object_world_center != (CVector3f *)(afStack_1e0 + 5)) {
      (this_ptr->carry_object_world_center).x = fStack_1cc;
      (this_ptr->carry_object_world_center).y = fStack_1c8;
      (this_ptr->carry_object_world_center).z = fStack_1c4;
    }
  }
  core_game_cpp_CGame_slamDT_FUN_004d7f50(g_CGamePtr,delta_time);
  core_charactr_cpp_CCharacter_processSmoking_FUN_00434790((CCharacter *)this_ptr,delta_time);
  fVar10 = (this_ptr->base).invincibility_timer - delta_time;
  (this_ptr->base).invincibility_timer = fVar10;
  if (fVar10 < 0.0) {
    (this_ptr->base).invincibility_timer = 0.0;
  }
  (this_ptr->base).base.model.accumulated_root_motion.z = 0.0;
  (this_ptr->base).base.model.accumulated_root_motion.y =
       (this_ptr->base).base.model.accumulated_root_motion.z;
  (this_ptr->base).base.model.accumulated_root_motion.x =
       (this_ptr->base).base.model.accumulated_root_motion.y;
  core_doc_cpp_CDoc_getHandsMidpoint_FUN_0046c9e0(this_ptr,(CVector3f *)(auStack_39c + 8));
  pCVar20 = (CVector3f *)auStack_244;
  auStack_244._0_4_ = auStack_39c._8_4_;
  *(float *)(auStack_244 + (uint)bVar19 * -8 + 4) = afStack_390[(uint)bVar19 * -2];
  *(float *)(auStack_244 + ((uint)bVar19 * -2 + (uint)bVar19 * -2) * 4 + 8) =
       afStack_390[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1];
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
            ((CDemonActor *)this_ptr,pCVar20,(CVector3f *)(auStack_26c + 4));
  fStack_3ac = (float)auStack_26c._4_4_;
  *(float *)(auStack_3a8 + (uint)bVar19 * -8) = afStack_264[(uint)bVar19 * -2];
  this_ptr_03 = this_ptr;
  fVar10 = delta_time;
  *(float *)(auStack_3a8 + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 4) =
       afStack_264[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1];
  core_doc_cpp_CDoc_processMotionEvents_FUN_0046bde0(this_ptr_03,fVar10);
  iStack_30 = 1;
  fStack_38 = 1.4013e-45;
  fStack_34 = 1.4013e-45;
  iStack_20 = 1;
  iStack_24 = 1;
  pCVar12 = (this_ptr->base).base.grabbed_by;
  if (pCVar12 != (CDemonActor *)0x0) {
    iStack_30 = 0;
    fStack_34 = 0.0;
    iStack_20 = 0;
    iStack_24 = 0;
    fStack_38 = 0.0;
    if (local_28 != 0) {
      engine_console_cpp_CConsole_printf_FUN_00445430(g_CConsolePtr,"grabbedBy=%s\n",pCVar12);
    }
  }
  if ((this_ptr->base).pushed_object != (CBoxActor *)0x0) {
    iStack_20 = 0;
    iStack_24 = 0;
    iStack_30 = 0;
    fStack_34 = 0.0;
    if (local_28 != 0) {
      engine_console_cpp_CConsole_printf_FUN_00445430
                (g_CConsolePtr,"pushedObject=%s\n",(this_ptr->base).pushed_object);
    }
  }
  if (((this_ptr->base).ladder_to_climb != (CLadder *)0x0) ||
     (this_ptr->ladder_to_descend != (CLadder *)0x0)) {
    fStack_38 = 0.0;
    fStack_34 = 0.0;
    iStack_20 = 0;
    iStack_24 = 0;
    iStack_30 = 0;
    if (local_28 != 0) {
      engine_console_cpp_CConsole_printf_FUN_00445430(g_CConsolePtr,"ladder\n");
    }
  }
  if (((this_ptr->base).object_to_pick_up != (CDemonActor *)0x0) ||
     ((this_ptr->base).action_pending == 4)) {
    iStack_20 = 0;
    iStack_24 = 0;
    iStack_30 = 0;
    if (local_28 != 0) {
      engine_console_cpp_CConsole_printf_FUN_00445430(g_CConsolePtr,"pickup\n");
    }
  }
  pCVar2 = &(this_ptr->base).base.model;
  pCStack_18 = (CCharacter_full_vtable *)
               core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40
                         (&pCVar2->base,0x82);
  if (((((0.0 < (float)pCStack_18) ||
        (pCStack_18 = (CCharacter_full_vtable *)
                      core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40
                                (&pCVar2->base,0x83), 0.0 < (float)pCStack_18)) ||
       (pCStack_18 = (CCharacter_full_vtable *)
                     core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40
                               (&pCVar2->base,0x29), 0.0 < (float)pCStack_18)) ||
      ((pCStack_18 = (CCharacter_full_vtable *)
                     core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40
                               (&pCVar2->base,0x2d), 0.0 < (float)pCStack_18 ||
       (pCStack_18 = (CCharacter_full_vtable *)
                     core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40
                               (&pCVar2->base,0x2e), 0.0 < (float)pCStack_18)))) ||
     ((this_ptr->base).base.hit_points <= 0.0)) {
    fStack_34 = 0.0;
    iStack_20 = 0;
    iStack_24 = 0;
    iStack_30 = 0;
    if (local_28 != 0) {
      engine_console_cpp_CConsole_printf_FUN_00445430(g_CConsolePtr,"hurt\n");
    }
  }
  pCStack_18 = (CCharacter_full_vtable *)
               core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40
                         (&(this_ptr->base).base.model.base,0x22);
  if (((0.0 < (float)pCStack_18) || ((this_ptr->base).action_pending == 5)) ||
     ((this_ptr->base).door_to_open != (CDoor *)0x0)) {
    iStack_24 = 0;
    iStack_30 = 0;
    iStack_20 = 0;
    if (local_28 != 0) {
      engine_console_cpp_CConsole_printf_FUN_00445430(g_CConsolePtr,"door\n");
    }
  }
  pCStack_18 = (CCharacter_full_vtable *)
               core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40
                         (&(this_ptr->base).base.model.base,0x23);
  if (((0.0 < (float)pCStack_18) || ((this_ptr->base).action_pending == 5)) ||
     ((this_ptr->base).door_to_open != (CDoor *)0x0)) {
    iStack_24 = 0;
    iStack_30 = 0;
    iStack_20 = 0;
    if (local_28 != 0) {
      engine_console_cpp_CConsole_printf_FUN_00445430(g_CConsolePtr,"door\n");
    }
  }
  pCStack_18 = (CCharacter_full_vtable *)
               core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40
                         (&(this_ptr->base).base.model.base,0x33);
  if (0.0 < (float)pCStack_18) {
    fStack_34 = 0.0;
    iStack_20 = 0;
    fStack_38 = 0.0;
    iStack_24 = 0;
    iStack_30 = 0;
    if (local_28 != 0) {
      engine_console_cpp_CConsole_printf_FUN_00445430(g_CConsolePtr,"sitting\n");
    }
  }
  if ((this_ptr->base).action_pending == 1) {
    iStack_24 = 0;
    iStack_20 = 0;
    if (local_28 != 0) {
      engine_console_cpp_CConsole_printf_FUN_00445430(g_CConsolePtr,"stashinventory\n");
    }
  }
  if ((this_ptr->base).action_pending == 2) {
    iStack_24 = 0;
    iStack_20 = 0;
    if (local_28 != 0) {
      engine_console_cpp_CConsole_printf_FUN_00445430(g_CConsolePtr,"placeobject\n");
    }
  }
  if ((this_ptr->base).action_pending == 6) {
    iStack_24 = 0;
    iStack_20 = 0;
    if (local_28 != 0) {
      engine_console_cpp_CConsole_printf_FUN_00445430(g_CConsolePtr,"putdownobject\n");
    }
  }
  if ((this_ptr->base).action_pending == 3) {
    iStack_24 = 0;
    iStack_20 = 0;
    if (local_28 != 0) {
      engine_console_cpp_CConsole_printf_FUN_00445430(g_CConsolePtr,"toss\n");
    }
  }
  if ((this_ptr->base).action_pending == 7) {
    iStack_24 = 0;
    iStack_20 = 0;
    if (local_28 != 0) {
      engine_console_cpp_CConsole_printf_FUN_00445430(g_CConsolePtr,"attackmelee\n");
    }
  }
  if (((this_ptr->base).lever_to_pull != (CLever *)0x0) ||
     (pCStack_18 = (CCharacter_full_vtable *)
                   core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40
                             (&(this_ptr->base).base.model.base,0x24), 0.0 < (float)pCStack_18)) {
    iStack_20 = 0;
    iStack_24 = 0;
    iStack_30 = 0;
    fStack_34 = 0.0;
    if (local_28 != 0) {
      engine_console_cpp_CConsole_printf_FUN_00445430
                (g_CConsolePtr,"leverToPull=%s\n",(this_ptr->base).lever_to_pull);
    }
  }
  if ((this_ptr->base).base.grabbed_by == (CDemonActor *)0x0) {
    if ((this_ptr->base).base.base.standing_platform != (CPlatform *)0x0) {
      fStack_38 = 1.4013e-45;
    }
    if ((this_ptr->base).base.base.location.position.y !=
        (this_ptr->base).base.closest_distance_threshold) {
      fStack_38 = 1.4013e-45;
    }
  }
  (this_ptr->base).base.walk_step_speed = (this_ptr->base).base.model.accumulated_root_motion.z;
  core_charactr_cpp_CCharacter_updateTurnSpeed_FUN_00435320((CCharacter *)this_ptr,delta_time);
  if ((this_ptr->base).nearby_interactive_actor == (CDemonActor *)0x0) {
    fVar10 = this_ptr->interact_blend -
             delta_time * (float)2 * (float)2;
    this_ptr->interact_blend = fVar10;
    if (fVar10 < 0.0) {
      this_ptr->interact_blend = 0.0;
    }
  }
  else {
    fVar10 = delta_time * (float)2 + this_ptr->interact_blend;
    this_ptr->interact_blend = fVar10;
    if (1.0 < fVar10) {
      this_ptr->interact_blend = 1.0;
    }
  }
  pCVar4 = (CBoxActor *)(this_ptr->base).ladder_to_climb;
  afStack_6c[0] = 1.4013e-45;
  if (pCVar4 == (CBoxActor *)0x0) {
    if (this_ptr->ladder_to_descend == (CLadder *)0x0) {
      pCVar12 = (this_ptr->base).nearby_interactive_actor;
      if (pCVar12 == (CDemonActor *)0x0) {
        pCVar12 = (this_ptr->base).base.grabbed_by;
        if (pCVar12 == (CDemonActor *)0x0) {
          this_ptr_01 = (this_ptr->base).pushed_object;
          if (this_ptr_01 == (CBoxActor *)0x0) {
            iVar14 = core_charactr_cpp_CCharacter_processWalking_FUN_00432240
                               ((CCharacter *)this_ptr,delta_time);
            pCVar2 = &(this_ptr->base).base.model;
            if (iVar14 == 0) {
              if (iStack_30 != 0) {
                pSVar11 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_00524770
                                    (&pCVar2->base);
                uVar13 = pSVar11->state_index;
                if ((((uVar13 < 9) || (uVar13 < 10)) || (uVar13 < 0xe)) || (uVar13 < 0xf)) {
LAB_0046b39a:
                  if ((this_ptr->base).base.is_on_ground != 0) {
                    desired_state_index = 0;
                    pSVar11 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_00524770
                                        (&(this_ptr->base).base.model.base);
                    iVar14 = pSVar11->state_index;
                    if ((this_ptr->base).player_input.action_state.walk == 0) {
                      if ((this_ptr->base).player_input.action_state.backup == 0) {
                        fVar10 = (this_ptr->base).player_input.strafe_speed;
                        if ((float)-0.01 <= fVar10) {
                          if (0.01 < (double)fVar10) {
                            if ((this_ptr->base).player_input.action_state.run == 0) {
                              desired_state_index = 6;
                            }
                            else {
                              desired_state_index = 8;
                            }
                          }
                        }
                        else if ((this_ptr->base).player_input.action_state.run == 0) {
                          desired_state_index = 5;
                        }
                        else {
                          desired_state_index = 7;
                        }
                      }
                      else if ((this_ptr->base).player_input.action_state.run == 0) {
                        fVar10 = (this_ptr->base).player_input.strafe_speed;
                        if ((float)-0.01 <= fVar10) {
                          if ((double)fVar10 <= 0.01) {
                            desired_state_index = 2;
                          }
                          else {
                            desired_state_index = 0x10;
                          }
                        }
                        else {
                          desired_state_index = 0xf;
                        }
                      }
                      else {
                        fVar10 = (this_ptr->base).player_input.strafe_speed;
                        in_stack_fffffb28 = (double)fVar10;
                        if ((float)-0.01 <= fVar10) {
                          if (in_stack_fffffb28 <= 0.01) {
                            desired_state_index = 3;
                          }
                          else {
                            desired_state_index = 0xe;
                          }
                        }
                        else {
                          desired_state_index = 0xd;
                        }
                      }
                    }
                    else if ((this_ptr->base).player_input.action_state.run == 0) {
                      fVar10 = (this_ptr->base).player_input.strafe_speed;
                      if ((float)-0.01 <= fVar10) {
                        if ((double)fVar10 <= 0.01) {
                          desired_state_index = 1;
                        }
                        else {
                          desired_state_index = 0xc;
                        }
                      }
                      else {
                        desired_state_index = 0xb;
                      }
                    }
                    else {
                      fVar10 = (this_ptr->base).player_input.strafe_speed;
                      if ((float)-0.01 <= fVar10) {
                        if ((double)fVar10 <= 0.01) {
                          desired_state_index = 4;
                        }
                        else {
                          desired_state_index = 10;
                        }
                      }
                      else {
                        desired_state_index = 9;
                      }
                    }
                    if (((this_ptr->base).player_input.action_state.quick_turn != 0) &&
                       ((this_ptr->base).base.layer_action_index != 0xe)) {
                      this_ptr->quick_turn_angle = 0.0;
                      this_ptr->quick_turn_active = 1;
                    }
                    if (this_ptr->quick_turn_active == 0) {
                      fVar10 = (this_ptr->base).player_input.turn_speed *
                               (this_ptr->base).base.turn_speed;
                      (this_ptr->base).base.turn_angle_accumulator = fVar10;
                      this_ptr->turn_angle = this_ptr->turn_angle - fVar10;
                    }
                    if (desired_state_index != iVar14) {
                      core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                                (&(this_ptr->base).base.model.base,desired_state_index,1);
                    }
                    if ((this_ptr->base).player_input.action_state.use_item != 0) {
                      core_hero_cpp_CHero_tryUseSelectedItem_FUN_004ec020(&this_ptr->base);
                    }
                  }
                  afStack_6c[0] = 0.0;
                }
                else if (uVar13 < 0x75) {
                  if ((uVar13 < 0x10) || (uVar13 == 0x10)) goto LAB_0046b39a;
                }
                else if (((0x75 < uVar13) && (0x77 < uVar13)) &&
                        ((uVar13 < 0x79 || (uVar13 == 0x79)))) {
                  pSVar11 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_00524770
                                      (&(this_ptr->base).base.model.base);
                  iVar14 = 0x78;
                  if ((this_ptr->base).player_input.action_state.walk != 0) {
                    iVar14 = 0x79;
                  }
                  if (iVar14 != pSVar11->state_index) {
                    core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                              (&(this_ptr->base).base.model.base,iVar14,1);
                  }
                  if (this_ptr->quick_turn_active == 0) {
                    fVar10 = (this_ptr->base).player_input.turn_speed *
                             (this_ptr->base).base.turn_speed;
                    (this_ptr->base).base.turn_angle_accumulator = fVar10;
                    this_ptr->turn_angle = this_ptr->turn_angle - fVar10;
                  }
                }
              }
            }
            else {
              EVar6 = (this_ptr->base).base.walk_state;
              if (EVar6 < 2) {
                if (EVar6 == WALK_STATE_WALKING) {
                  iVar14 = 1;
                }
                else {
                  iVar14 = 0;
                }
LAB_0046b2fb:
                core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                          (&(this_ptr->base).base.model.base,iVar14,1);
              }
              else {
                if (EVar6 < WALK_STATE_NO_PATH) {
                  iVar14 = 4;
                  goto LAB_0046b2fb;
                }
                if (EVar6 != WALK_STATE_NO_PATH) {
                  iVar14 = 0;
                  goto LAB_0046b2fb;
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
            pCStack_58 = pCVar4;
            if ((this_ptr->base).player_input.action_state.fire != 0) {
              (*((this_ptr_01->base).vtable._ub)->getBoundingBox)(&this_ptr_01->base,&CStack_430);
              pCVar16 = &CStack_430;
              pfVar18 = &fStack_418;
              for (iVar14 = 6; iVar14 != 0; iVar14 = iVar14 + -1) {
                *pfVar18 = (pCVar16->min).x;
                pCVar16 = (CBoundingBox3D *)((int)pCVar16 + ((uint)bVar19 * -2 + 1) * 4);
                pfVar18 = pfVar18 + (uint)bVar19 * -2 + 1;
              }
              fStack_37c = fStack_418 + fStack_40c;
              fStack_378 = fStack_414 + fStack_408;
              fStack_374 = fStack_410 + fStack_404;
              fStack_1e4 = fStack_418 + fStack_40c;
              afStack_1e0[(uint)bVar19 * -2] = afStack_390[(uint)bVar19 * -2 + 6];
              afStack_1e0[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1] =
                   afStack_390[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 7];
              afStack_a4[1] = fStack_1e4 * 0.5f;
              afStack_a4[2] = afStack_1e0[0] * 0.5f;
              afStack_a4[3] = afStack_1e0[1] * 0.5f;
              CStack_130.x = fStack_1e4 * 0.5f;
              *(float *)((int)&CStack_130 + (uint)bVar19 * -8 + 4) =
                   afStack_a4[(uint)bVar19 * -2 + 2];
              *(float *)((int)&CStack_130 + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 8) =
                   afStack_a4[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 3];
              core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                        (&((this_ptr->base).pushed_object)->base,&CStack_130,(CVector3f *)auStack_c4
                        );
              pCVar20 = &CStack_13c;
              CStack_13c.x = (float)auStack_c4._0_4_;
              *(float *)((int)&CStack_13c + (uint)bVar19 * -8 + 4) =
                   afStack_bc[(uint)bVar19 * -2 + -1];
              *(float *)((int)&CStack_13c + ((uint)bVar19 * -2 + (uint)bVar19 * -2) * 4 + 8) =
                   afStack_bc[(uint)bVar19 * -2 + (uint)bVar19 * -2];
              core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
                        ((CDemonActor *)this_ptr,pCVar20,(CVector3f *)auStack_154);
              auStack_100._0_4_ = auStack_154._0_4_;
              *(float *)(auStack_100 + (uint)bVar19 * -8 + 4) = afStack_14c[(uint)bVar19 * -2 + -1];
              afStack_f8[(uint)bVar19 * -2 + (uint)bVar19 * -2] =
                   afStack_14c[(uint)bVar19 * -2 + (uint)bVar19 * -2];
              core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_005a7520
                        ((CVector3f *)auStack_100,(CVector3f *)auStack_ac);
              afStack_2ac[2] = (float)auStack_ac._0_4_;
              afStack_2ac[(uint)bVar19 * -2 + 3] = afStack_a4[(uint)bVar19 * -2 + -1];
              afStack_2ac[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 4] =
                   afStack_a4[(uint)bVar19 * -2 + (uint)bVar19 * -2];
              pCStack_490 = (CCharacter_full_vtable *)
                            core_actor_cpp_normalizeAngleToPi_FUN_0040cd60(afStack_2ac[3]);
              pCStack_18 = pCStack_490;
              fStack_208 = fStack_40c - fStack_418;
              fStack_204 = fStack_408 - fStack_414;
              fStack_200 = fStack_404 - fStack_410;
              fStack_2e0 = fStack_40c - fStack_418;
              afStack_2f8[(uint)bVar19 * -2 + 7] = afStack_218[(uint)bVar19 * -2 + 5];
              afStack_2f8[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 8] =
                   afStack_218[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 6];
              CStack_2b8.z = fStack_2e0 * 0.5f;
              afStack_2ac[0] = fStack_2dc * 0.5f;
              afStack_2ac[1] = fStack_2d8 * 0.5f;
              afStack_1e0[2] = fStack_2e0 * 0.5f;
              afStack_1e0[(uint)bVar19 * -2 + 3] = afStack_2ac[(uint)bVar19 * -2];
              afStack_1e0[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 4] =
                   afStack_2ac[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1];
              afStack_1e0[3] = 0.0;
              if ((((afStack_f8[0] -
                     SQRT(afStack_1e0[4] * afStack_1e0[4] + afStack_1e0[2] * afStack_1e0[2]) <
                     (float)3) && (1.0 < (double)(float)auStack_100._4_4_)) &&
                  ((double)(float)auStack_100._4_4_ < 5)) &&
                 (ABS((float)pCStack_490) < (float)0.78539816337500001)) {
                pCStack_48 = (CCharacter_full_vtable *)(delta_time * 3.141593f);
                if ((float)pCStack_490 < -(float)pCStack_48) {
                  pCStack_490 = (CCharacter_full_vtable *)-(float)pCStack_48;
                }
                if ((float)pCStack_48 < (float)pCStack_490) {
                  pCStack_490 = pCStack_48;
                }
                (this_ptr->base).base.base.orient.vec.y =
                     (this_ptr->base).base.base.orient.vec.y + (float)pCStack_490;
                core_charactr_cpp_CCharacter_setOrientation_FUN_00433d50
                          ((CCharacter *)this_ptr,&(this_ptr->base).base.base.orient);
                goto LAB_00469e25;
              }
            }
            if (pCStack_58 == (CBoxActor *)0x0) {
              core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                        (&(this_ptr->base).base.model.base,0,1);
              core_hero_cpp_CHero_stopPushingBox_FUN_004ebbe0(&this_ptr->base);
            }
          }
        }
        else {
          if ((this_ptr->base).base.grabbed_type == 0) {
            core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
                      ((CDemonActor *)this_ptr,&(pCVar12->location).position,&CStack_e8);
            aCStack_3c4[0].x = CStack_e8.x;
            *(float *)((int)aCStack_3c4 + (uint)bVar19 * -8 + 4) =
                 afStack_dc[(uint)bVar19 * -2 + -2];
            *(float *)((int)aCStack_3c4 + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 8) =
                 afStack_dc[(uint)bVar19 * -2 + (uint)bVar19 * -2 + -1];
            core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_005a7520
                      (aCStack_3c4,(CVector3f *)auStack_16c);
            afStack_218[1] = (float)auStack_16c._0_4_;
            afStack_218[(uint)bVar19 * -2 + 2] = afStack_164[(uint)bVar19 * -2 + -1];
            afStack_218[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 3] =
                 afStack_164[(uint)bVar19 * -2 + (uint)bVar19 * -2];
            pCStack_18 = (CCharacter_full_vtable *)
                         core_actor_cpp_normalizeAngleToPi_FUN_0040cd60(afStack_218[2]);
            fStack_2c = (float)pCStack_18;
            if ((float)pCStack_18 < -1.570796f) {
              fStack_2c = (float)pCStack_18 + 3.141593f;
            }
            if (1.570796f < fStack_2c) {
              fStack_2c = fStack_2c + -3.141593f;
            }
            fStack_54 = delta_time * 3.141593f;
            afStack_6c[2] = -fStack_54;
            if (fStack_2c < afStack_6c[2]) {
              fStack_2c = afStack_6c[2];
            }
            if (fStack_54 < fStack_2c) {
              fStack_2c = fStack_54;
            }
            (this_ptr->base).base.base.orient.vec.y =
                 (this_ptr->base).base.base.orient.vec.y + fStack_2c;
            core_charactr_cpp_CCharacter_setOrientation_FUN_00433d50
                      ((CCharacter *)this_ptr,&(this_ptr->base).base.base.orient);
          }
          pCStack_70 = (CCharacter *)(this_ptr->base).base.grabbed_by;
          pCStack_18 = (pCStack_70->base).vtable._uc;
          pCStack_4c = &(this_ptr->base).base.model;
          core_skeleton_cpp_CDeformableModelInstance_getBoneCachedModelPosition_FUN_00569130
                    (pCStack_4c,0,aCStack_1c0);
          pCVar20 = aCStack_238;
          aCStack_238[0].x = aCStack_1c0[0].x;
          *(uint *)((int)aCStack_238 + (uint)bVar19 * -8 + 4) =
               *(uint *)((int)aCStack_1c0 + (uint)bVar19 * -8 + 4);
          *(uint *)((int)aCStack_238 + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 8) =
               *(uint *)((int)aCStack_1c0 + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 8);
          iVar14 = (*(pCStack_18->_uc).attractActorToward)
                             (pCStack_70,(CDemonActor *)this_ptr,pCVar20);
          if (iVar14 == 0) {
            (this_ptr->base).base.grabbed_by = (CDemonActor *)0x0;
          }
          else if ((this_ptr->base).base.grabbed_by != (CDemonActor *)0x0) {
            fVar10 = this_ptr->grab_timer + delta_time;
            this_ptr->grab_timer = fVar10;
            if ((1.5f <= fVar10) && ((this_ptr->base).base.grabbed_type != 1)) {
              afStack_6c[1] =
                   core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40
                             (pCStack_40,0x27);
              fVar10 = core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40
                                 (pCStack_40,0x28);
              if (fVar10 + afStack_6c[1] <= 0.0) {
                (*(((this_ptr->base).base.base.vtable._uc)->_uc).releaseFromGrab)
                          ((CCharacter *)this_ptr);
              }
              else if (((this_ptr->base).player_input.action_state.fire != 0) ||
                      (g_MouseButtonFlags.dword != 0)) {
                core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                          (&(this_ptr->base).base.model.base,0x28,1);
                (this_ptr->base).player_input.action_state.fire = 0;
              }
            }
            goto LAB_00469e25;
          }
          core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                    (&(this_ptr->base).base.model.base,0,1);
        }
      }
      else {
        (*((pCVar12->vtable)._ub)->getInteractionInfo)
                  (pCVar12,(SInteractionInfo *)(auStack_47c + 0x2c));
        if ((pCStack_448 == (CDemonActor *)0x0) || (this_ptr != pCStack_444)) {
          core_hero_cpp_CHero_stopNearbyInteraction_FUN_004ebe80(&this_ptr->base);
        }
        else {
          pCVar12 = (pCStack_444->base).nearby_interactive_actor;
          puVar15 = (uint *)((int)pCVar12 + (uint)bVar19 * -8 + 0x34);
          UStack_1f4.vec.x = (pCVar12->orient).vec.x;
          *(uint *)((int)&UStack_1f4 + (uint)bVar19 * -8 + 4) = *puVar15;
          *(uint *)((int)&UStack_1f4 + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 8) =
               puVar15[(uint)bVar19 * -2 + 1];
          uVar22 = (uint)((ulonglong)in_stack_fffffb28 >> 0x20);
          fStack_34 = (pCStack_444->base).player_input.turn_speed * 3.141593f *
                      (float)0.5 * delta_time;
          if (fStack_34 < fStack_434) {
            fStack_34 = fStack_434;
          }
          if (fStack_438 < fStack_34) {
            fStack_34 = fStack_438;
          }
          UStack_1f4.vec.y =
               core_actor_cpp_normalizeAngleToPi_FUN_0040cd60(UStack_1f4.vec.y + fStack_34);
          fStack_38 = (this_ptr->base).player_input.look_up_down_speed * 3.141593f *
                      (float)0.5 * delta_time;
          if (fStack_38 < CStack_430.min.y) {
            fStack_38 = CStack_430.min.y;
          }
          if (CStack_430.min.x < fStack_38) {
            fStack_38 = CStack_430.min.x;
          }
          unaff_EBP = core_actor_cpp_normalizeAngleToPi_FUN_0040cd60(UStack_1f4.vec.x + fStack_38);
          pCVar12 = (this_ptr->base).nearby_interactive_actor;
          pCVar2 = &(this_ptr->base).base.model;
          UStack_1f4.vec.x = unaff_EBP;
          iVar14 = (*((pCVar12->vtable)._ub)->updateInteraction)
                             (pCVar12,&UStack_1f4,&(this_ptr->base).player_input);
          if (iVar14 == 0) {
            core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0(&pCVar2->base,0,1);
            in_stack_fffffb28 = __BITCAST_DOUBLE(CONCAT44(uVar22,this_ptr));
            core_hero_cpp_CHero_stopNearbyInteraction_FUN_004ebe80(&this_ptr->base);
          }
          else {
            fVar10 = core_actor_cpp_normalizeAngleToPi_FUN_0040cd60
                               ((((this_ptr->base).nearby_interactive_actor)->orient).vec.y -
                                (this_ptr->base).base.base.orient.vec.y);
            if ((float)-0.01 <= fVar10) {
              if ((double)fVar10 <= 0.01) {
                iVar14 = 0;
              }
              else {
                iVar14 = 5;
              }
            }
            else {
              iVar14 = 6;
            }
            core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0(&pCVar2->base,iVar14,1);
            puVar15 = (uint *)((int)this_ptr + (uint)bVar19 * -8 + 0x34);
            auStack_32c._0_4_ = (this_ptr->base).base.base.orient.vec.x;
            *(uint *)(auStack_32c + (uint)bVar19 * -8 + 4) = *puVar15;
            afStack_324[(uint)bVar19 * -2 + (uint)bVar19 * -2] =
                 (float)puVar15[(uint)bVar19 * -2 + 1];
            auStack_32c._4_4_ = fVar10 * this_ptr->interact_blend + (float)auStack_32c._4_4_;
            core_charactr_cpp_CCharacter_setOrientation_FUN_00433d50
                      ((CCharacter *)this_ptr,(UOrientationVector *)auStack_32c);
            CStack_80.z = fStack_434 + (float)-1;
            CStack_80.x = 0.0;
            CStack_80.y = 0.0;
            core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                      ((this_ptr->base).nearby_interactive_actor,&CStack_80,(CVector3f *)auStack_26c
                      );
            fStack_74 = (float)auStack_26c._0_4_;
            (&pCStack_70)[(uint)bVar19 * -2] = (CCharacter *)afStack_264[(uint)bVar19 * -2 + -1];
            afStack_6c[(uint)bVar19 * -2 + (uint)bVar19 * -2] =
                 afStack_264[(uint)bVar19 * -2 + (uint)bVar19 * -2];
            pfStack_60 = &this_ptr->interact_blend;
            fStack_2fc = fStack_74 - (this_ptr->base).base.base.location.position.x;
            afStack_2f8[0] = (float)pCStack_70 - (this_ptr->base).base.base.location.position.y;
            afStack_2f8[1] = afStack_6c[0] - (this_ptr->base).base.base.location.position.z;
            in_stack_fffffb28 = __BITCAST_DOUBLE(CONCAT44(uVar22,afStack_2f8 + 2));
            afStack_2f8[2] = fStack_2fc;
            afStack_2f8[(uint)bVar19 * -2 + 3] = afStack_2f8[(uint)bVar19 * -2];
            afStack_2f8[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 4] =
                 afStack_2f8[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1];
            core_actor_cpp_CDemonActor_inverseTransformVector_FUN_00408b00
                      ((CDemonActor *)this_ptr,SUB84(__BITCAST_UINT64(in_stack_fffffb28),0),
                       (CVector3f *)(auStack_244 + 8));
            fStack_194 = (float)auStack_244._8_4_;
            afStack_190[(uint)bVar19 * -2] = *(float *)((int)aCStack_238 + (uint)bVar19 * -8);
            afStack_190[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1] =
                 *(float *)((int)aCStack_238 + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 4);
            pCVar20 = &(this_ptr->base).base.model.accumulated_root_motion;
            afStack_264[1] = fStack_194 * *pfStack_60;
            afStack_264[2] = afStack_190[0] * *pfStack_60;
            afStack_264[3] = afStack_190[1] * *pfStack_60;
            fStack_2e4 = fStack_194 * *pfStack_60;
            afStack_2f8[(uint)bVar19 * -2 + 6] = afStack_264[(uint)bVar19 * -2 + 2];
            afStack_2f8[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 7] =
                 afStack_264[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 3];
            if (pCVar20 != (CVector3f *)(afStack_2f8 + 5)) {
              pCVar20->x = fStack_2e4;
              (this_ptr->base).base.model.accumulated_root_motion.y = fStack_2e0;
              (this_ptr->base).base.model.accumulated_root_motion.z = fStack_2dc;
            }
            (this_ptr->base).base.model.accumulated_root_motion.y = 0.0;
          }
        }
      }
    }
    else {
      pCStack_18 = (CCharacter_full_vtable *)
                   core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40
                             (&(this_ptr->base).base.model.base,0x30);
      if (0.0 < (float)pCStack_18) {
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
          fStack_49c = 1.0;
        }
        else {
          fStack_49c = delta_time / this_ptr->ladder_blend_time;
          this_ptr->ladder_blend_time = this_ptr->ladder_blend_time - delta_time;
        }
        pCVar20 = &this_ptr->ladder_offset;
        afStack_264[2] = pCVar20->x * fStack_49c;
        pCVar1 = &(this_ptr->base).base.base.location;
        pfVar18 = (float *)(1.0 - fStack_49c);
        afStack_264[3] = (this_ptr->ladder_offset).y * fStack_49c;
        fStack_254 = (this_ptr->ladder_offset).z * fStack_49c;
        fStack_3d0 = afStack_264[2];
        afStack_3cc[(uint)bVar19 * -2] = afStack_264[(uint)bVar19 * -2 + 3];
        afStack_3cc[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1] =
             afStack_264[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 4];
        fVar10 = (this_ptr->base).base.base.location.position.y;
        fVar3 = (this_ptr->base).base.base.location.position.z;
        (pCVar1->position).x = (pCVar1->position).x + fStack_3d0;
        (this_ptr->base).base.base.location.position.y = fVar10 + afStack_3cc[0];
        (this_ptr->base).base.base.location.position.z = fVar3 + afStack_3cc[1];
        pCVar20->x = pCVar20->x * (float)pfVar18;
        (this_ptr->ladder_offset).y = (this_ptr->ladder_offset).y * (float)pfVar18;
        (this_ptr->ladder_offset).z = (this_ptr->ladder_offset).z * (float)pfVar18;
        pfStack_60 = pfVar18;
        pCStack_18 = (CCharacter_full_vtable *)
                     core_actor_cpp_normalizeAngleToPi_FUN_0040cd60
                               (this_ptr->ladder_facing_angle -
                                (this_ptr->base).base.base.orient.vec.y);
        (this_ptr->base).base.turn_angle_accumulator = (float)pCStack_18 * fStack_49c;
      }
      fVar10 = (*((this_ptr->base).base.base.vtable._ub)->cylinderGroundCheck)
                         ((CDemonActor *)this_ptr,(this_ptr->base).base.collision_cylinder_height,
                          (CVector3f *)0x0);
      (this_ptr->base).base.closest_distance_threshold = fVar10;
    }
  }
  else {
    pCStack_18 = (CCharacter_full_vtable *)
                 core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40
                           (&(this_ptr->base).base.model.base,0x2f);
    if (0.0 < (float)pCStack_18) {
      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                (&((this_ptr->base).ladder_to_climb)->base,
                 &((this_ptr->base).ladder_to_climb)->ladder_size,aCStack_118);
      afStack_390[2] = aCStack_118[0].x;
      afStack_390[(uint)bVar19 * -2 + 3] = *(float *)((int)aCStack_118 + (uint)bVar19 * -8 + 4);
      afStack_390[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 4] =
           *(float *)((int)aCStack_118 + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 8);
      if (afStack_390[3] + (float)-4 < (this_ptr->base).base.base.location.position.y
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
        fStack_494 = 1.0;
      }
      else {
        fStack_494 = delta_time / this_ptr->ladder_blend_time;
        this_ptr->ladder_blend_time = this_ptr->ladder_blend_time - delta_time;
      }
      pCVar20 = &this_ptr->ladder_offset;
      afStack_190[0] = pCVar20->x * fStack_494;
      pCVar1 = &(this_ptr->base).base.base.location;
      fVar8 = 1.0 - fStack_494;
      afStack_190[1] = (this_ptr->ladder_offset).y * fStack_494;
      afStack_190[2] = (this_ptr->ladder_offset).z * fStack_494;
      fStack_28c = afStack_190[0];
      afStack_288[(uint)bVar19 * -2] = afStack_190[(uint)bVar19 * -2 + 1];
      afStack_288[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1] =
           afStack_190[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 2];
      fVar10 = (this_ptr->base).base.base.location.position.y;
      fVar3 = (this_ptr->base).base.base.location.position.z;
      (pCVar1->position).x = (pCVar1->position).x + fStack_28c;
      (this_ptr->base).base.base.location.position.y = fVar10 + afStack_288[0];
      (this_ptr->base).base.base.location.position.z = fVar3 + afStack_288[1];
      pCVar20->x = pCVar20->x * fVar8;
      (this_ptr->ladder_offset).y = (this_ptr->ladder_offset).y * fVar8;
      (this_ptr->ladder_offset).z = (this_ptr->ladder_offset).z * fVar8;
      fStack_5c = fVar8;
      pCStack_18 = (CCharacter_full_vtable *)
                   core_actor_cpp_normalizeAngleToPi_FUN_0040cd60
                             (this_ptr->ladder_facing_angle -
                              (this_ptr->base).base.base.orient.vec.y);
      (this_ptr->base).base.turn_angle_accumulator = (float)pCStack_18 * fStack_494;
    }
  }
LAB_00469e25:
  if (0.0 < this_ptr->door_align_timer) {
    if (this_ptr->door_align_timer <= delta_time) {
      this_ptr->door_align_timer = 0.0;
      pCStack_490 = (CCharacter_full_vtable *)0x3f800000;
    }
    else {
      pCStack_490 = (CCharacter_full_vtable *)(delta_time / this_ptr->door_align_timer);
      this_ptr->door_align_timer = this_ptr->door_align_timer - delta_time;
    }
    pCVar20 = &this_ptr->door_align_offset;
    fStack_2dc = pCVar20->x * (float)pCStack_490;
    pCVar21 = (CVector3f *)(auStack_100 + 4);
    fStack_2d8 = (this_ptr->door_align_offset).y * (float)pCStack_490;
    fStack_2d4 = (this_ptr->door_align_offset).z * (float)pCStack_490;
    auStack_100._4_4_ = fStack_2dc;
    afStack_f8[(uint)bVar19 * -2] = afStack_2f8[(uint)bVar19 * -2 + 8];
    afStack_f8[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1] =
         afStack_2f8[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 9];
    core_actor_cpp_CDemonActor_inverseTransformVector_FUN_00408b00
              ((CDemonActor *)this_ptr,pCVar21,(CVector3f *)auStack_3a8);
    pCVar21 = &(this_ptr->base).base.model.accumulated_root_motion;
    afStack_1e0[0] = (float)auStack_3a8._0_4_;
    afStack_1e0[(uint)bVar19 * -2 + 1] = *(float *)(auStack_3a8 + (uint)bVar19 * -8 + 4);
    afStack_1e0[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 2] =
         *(float *)(auStack_3a8 + ((uint)bVar19 * -2 + (uint)bVar19 * -2) * 4 + 8);
    fVar10 = (this_ptr->base).base.model.accumulated_root_motion.y;
    fVar3 = (this_ptr->base).base.model.accumulated_root_motion.z;
    pCStack_40 = (CMotionController *)(1.0 - (float)pCStack_490);
    pCVar21->x = pCVar21->x + afStack_1e0[0];
    (this_ptr->base).base.model.accumulated_root_motion.y = fVar10 + afStack_1e0[1];
    (this_ptr->base).base.model.accumulated_root_motion.z = fVar3 + afStack_1e0[2];
    pCVar20->x = pCVar20->x * (float)pCStack_40;
    (this_ptr->door_align_offset).y = (this_ptr->door_align_offset).y * (float)pCStack_40;
    (this_ptr->door_align_offset).z = (this_ptr->door_align_offset).z * (float)pCStack_40;
    fVar10 = core_actor_cpp_normalizeAngleToPi_FUN_0040cd60
                       (this_ptr->door_align_yaw - (this_ptr->base).base.base.orient.vec.y);
    (this_ptr->base).base.turn_angle_accumulator = fVar10 * (float)pCStack_490;
  }
  pCVar2 = &(this_ptr->base).base.model;
  pSVar11 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_00524770(&pCVar2->base);
  if ((pSVar11->state_index == 0x1e) &&
     (this_ptr_02 = (CAmmoBox *)
                    core_actor_cpp_castToClassHash_FUN_0040c600
                              ((this_ptr->base).object_to_pick_up,g_CAmmoBoxClassInfo.name_hash),
     this_ptr_02 != (CAmmoBox *)0x0)) {
    fVar10 = core_motion_cpp_CMotionController_frameToMarkerPosition_FUN_00525020(&pCVar2->base);
    core_ammobox_cpp_CAmmoBox_openBox_FUN_0040e1a0(this_ptr_02,fVar10);
  }
  core_charactr_cpp_CCharacter_preProcess_FUN_0042e160((CCharacter *)this_ptr);
  core_doc_cpp_CDoc_updateTurnBlending_FUN_0046e730(this_ptr,delta_time);
  if (fStack_5c != 0.0) {
    (this_ptr->pending_velocity).z = 0.0;
    (this_ptr->pending_velocity).y = (this_ptr->pending_velocity).z;
    (this_ptr->pending_velocity).x = (this_ptr->pending_velocity).y;
  }
  if (((this_ptr->base).ladder_to_climb == (CLadder *)0x0) &&
     (this_ptr->ladder_to_descend == (CLadder *)0x0)) {
    if (local_28 == 0) goto LAB_0046a09c;
    pSVar11 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_00524770
                        (&(this_ptr->base).base.model.base);
    pCVar20 = &(this_ptr->base).base.model.accumulated_root_motion;
    fVar10 = (float)pSVar11->state_index;
    pCVar21 = &(this_ptr->base).base.position_delta;
    CStack_13c.y = pCVar20->x + pCVar21->x;
    CStack_13c.z = (this_ptr->base).base.model.accumulated_root_motion.y +
                   (this_ptr->base).base.position_delta.y;
    CStack_130.x = (this_ptr->base).base.model.accumulated_root_motion.z +
                   (this_ptr->base).base.position_delta.z;
    CStack_2b8.x = CStack_13c.y;
    afStack_2ac[(uint)bVar19 * -2 + -2] = *(float *)((int)&CStack_13c + (uint)bVar19 * -8 + 8);
    afStack_2ac[(uint)bVar19 * -2 + (uint)bVar19 * -2 + -1] =
         *(float *)((int)&CStack_130 + (uint)bVar19 * -8 + (uint)bVar19 * -8);
    (this_ptr->base).base.model.accumulated_root_motion.z = 0.0;
    (this_ptr->base).base.model.accumulated_root_motion.y =
         (this_ptr->base).base.model.accumulated_root_motion.z;
    pCVar20->x = (this_ptr->base).base.model.accumulated_root_motion.y;
    (this_ptr->base).base.position_delta.z = 0.0;
    (this_ptr->base).base.position_delta.y = (this_ptr->base).base.position_delta.z;
    pCVar21->x = (this_ptr->base).base.position_delta.y;
    if (fVar10 == 2.52234e-44) {
      CStack_2b8.z = 0.0;
      CStack_2b8.y = 0.0;
      CStack_2b8.x = 0.0;
      fVar3 = (this_ptr->base).base.velocity.y - delta_time * (float)32;
      this_ptr->airborne_timer = 9999.9;
    }
    else {
      if (fVar10 == 2.66247e-44) {
        CStack_2b8.z = 0.0;
        CStack_2b8.y = 0.0;
        CStack_2b8.x = 0.0;
      }
      fVar3 = (this_ptr->base).base.velocity.y - delta_time * (float)32;
    }
    (this_ptr->base).base.velocity.y = fVar3;
    fStack_34 = fVar10;
    core_actor_cpp_CDemonActor_inverseTransformVector_FUN_00408b00
              ((CDemonActor *)this_ptr,&this_ptr->pending_velocity,(CVector3f *)(auStack_ac + 4));
    CStack_e8.y = (float)auStack_ac._4_4_;
    afStack_dc[(uint)bVar19 * -2 + -1] = afStack_a4[(uint)bVar19 * -2];
    afStack_dc[(uint)bVar19 * -2 + (uint)bVar19 * -2] =
         afStack_a4[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1];
    afStack_288[0] = (this_ptr->base).base.velocity.x * delta_time;
    pCVar20 = &CStack_2b8;
    afStack_288[1] = (this_ptr->base).base.velocity.y * delta_time;
    afStack_288[2] = (this_ptr->base).base.velocity.z * delta_time;
    afStack_2ac[0] = afStack_288[0];
    afStack_2ac[(uint)bVar19 * -2 + 1] = afStack_288[(uint)bVar19 * -2 + 1];
    afStack_2ac[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 2] =
         afStack_288[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 2];
    afStack_190[1] = afStack_2ac[0] + CStack_e8.y;
    afStack_190[2] = afStack_2ac[1] + CStack_e8.z;
    afStack_190[3] = afStack_2ac[2] + afStack_dc[0];
    fStack_2c4 = afStack_2ac[0] + CStack_e8.y;
    afStack_2c0[(uint)bVar19 * -2] = afStack_190[(uint)bVar19 * -2 + 2];
    afStack_2c0[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1] =
         afStack_190[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 3];
    CStack_2b8.x = CStack_2b8.x + fStack_2c4;
    CStack_2b8.y = CStack_2b8.y + afStack_2c0[0];
    CStack_2b8.z = CStack_2b8.z + afStack_2c0[1];
    this_ptr->fall_velocity_snapshot = (this_ptr->base).base.velocity.y;
    core_charactr_cpp_CCharacter_moveAndCollide_FUN_0042d750((CCharacter *)this_ptr,pCVar20);
    if ((this_ptr->base).base.base.location.position.y <
        (this_ptr->base).base.closest_distance_threshold + (float)0.10000000000000001) {
      (this_ptr->base).base.is_on_ground = 1;
    }
    if ((fStack_34 == 2.52234e-44) && ((this_ptr->base).base.is_on_ground != 0)) {
      engine_console_cpp_CConsole_printf_FUN_00445430
                (g_CConsolePtr,"Splat at %3.2f fps\n",(double)(this_ptr->base).base.velocity.y
                );
      fVar10 = -this_ptr->fall_velocity_snapshot;
      if (fVar10 < (float)20) {
        if (fStack_34 == 2.52234e-44) goto LAB_0046b941;
LAB_0046b950:
        (*((this_ptr->base).base.base.vtable._ub)->processFootstepAtOffset)
                  ((CDemonActor *)this_ptr,&g_ZeroVector,fVar10 * 0.025f + 1.0);
        goto LAB_0046b976;
      }
      core_charactr_cpp_SDamageInfo_ctor_FUN_0042c010((SDamageInfo *)auStack_47c);
      fVar3 = (fVar10 + (float)-20) * (float)0.050000000000000003 *
              (float)100;
      auStack_47c._4_4_ = fVar3;
      if (0x42c80000 < (int)fVar3) {
        auStack_47c._4_4_ = 9999.0;
      }
      pCVar7 = (this_ptr->base).base.base.vtable._uc;
      (this_ptr->base).invincibility_timer = 0.0;
      (*(pCVar7->_uc).processDamage)((CCharacter *)this_ptr,(SDamageInfo *)auStack_47c);
      if ((0.0 < (this_ptr->base).base.hit_points) && ((int)fVar3 < 0x42c80001)) {
        in_stack_fffffb28 = 2.12199580084659e-314;
LAB_0046b941:
        core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                  (&(this_ptr->base).base.model.base,SUB84(__BITCAST_UINT64(in_stack_fffffb28),0),
                   (int)((ulonglong)in_stack_fffffb28 >> 0x20));
        goto LAB_0046b950;
      }
      core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                (&(this_ptr->base).base.model.base,0x15,1);
      (*((this_ptr->base).base.base.vtable._ub)->playSound)
                ((CDemonActor *)this_ptr,"fall-?.wav");
      iVar14 = (this_ptr->base).base.is_on_ground;
      fStack_488 = 0x3F000000;
    }
    else {
LAB_0046b976:
      iVar14 = (this_ptr->base).base.is_on_ground;
      fStack_488 = 0x3F000000;
    }
    0x3F000000 = fStack_488;
    if (iVar14 == 0) {
      this_ptr->airborne_timer = this_ptr->airborne_timer + delta_time;
      if (iStack_24 == 4) {
        fStack_488 = fStack_488 * (float)2;
      }
      if ((fStack_488 < this_ptr->airborne_timer) ||
         (this_ptr->fall_velocity_snapshot < (float)-20)) {
        if (iStack_24 != 0x12) {
          core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                    (&(this_ptr->base).base.model.base,0x12,1);
        }
        (this_ptr->base).base.is_on_ground = 0;
      }
      goto LAB_0046a09c;
    }
  }
  else {
    pCVar20 = &(this_ptr->base).base.model.accumulated_root_motion;
    core_actor_cpp_CDemonActor_transformVector_FUN_00408ac0
              ((CDemonActor *)this_ptr,pCVar20,&CStack_33c);
    pCVar1 = &(this_ptr->base).base.base.location;
    fStack_21c = CStack_33c.x;
    afStack_218[(uint)bVar19 * -2] = *(float *)((int)&CStack_33c + (uint)bVar19 * -8 + 4);
    afStack_218[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1] =
         *(float *)((int)&CStack_33c + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 8);
    fVar10 = (this_ptr->base).base.base.location.position.y;
    fVar3 = (this_ptr->base).base.base.location.position.z;
    (pCVar1->position).x = (pCVar1->position).x + fStack_21c;
    (this_ptr->base).base.base.location.position.y = fVar10 + afStack_218[0];
    (this_ptr->base).base.base.location.position.z = fVar3 + afStack_218[1];
    (this_ptr->base).base.model.accumulated_root_motion.z = 0.0;
    (this_ptr->base).base.model.accumulated_root_motion.y =
         (this_ptr->base).base.model.accumulated_root_motion.z;
    pCVar20->x = (this_ptr->base).base.model.accumulated_root_motion.y;
  }
  this_ptr->airborne_timer = 0.0;
LAB_0046a09c:
  (this_ptr->pending_velocity).z = 0.0;
  (this_ptr->pending_velocity).y = (this_ptr->pending_velocity).z;
  (this_ptr->pending_velocity).x = (this_ptr->pending_velocity).y;
  pCVar9 = g_CGamePtr;
  if (iStack_20 != 0) {
    if ((this_ptr->base).player_input.action_state.draw != 0) {
      if (this_ptr->guns_drawn == 0) {
        this_ptr->guns_drawn = 1;
      }
      else {
        this_ptr->guns_drawn = 0;
        if (pCVar9->flashlight_active != 0) {
          pCVar9->flashlight_active = 0;
          (*((this_ptr->base).base.base.vtable._ub)->playSound)
                    ((CDemonActor *)this_ptr,"flashlit.wav");
        }
      }
    }
    if (((this_ptr->base).player_input.action_state.light != 0) &&
       (this_ptr_00 = &(this_ptr->base).inventory,
       (this_ptr->base).inventory.selected_weapon != (CWeapon *)0x0)) {
      if (this_ptr->guns_drawn == 1) {
        iVar14 = core_actor_cpp_isOfClass_FUN_0040c550
                           (&this_ptr->weapon->base,"CFlashlight");
        if ((iVar14 == 0) || (g_CGamePtr->flashlight_active != 1)) {
          if (((this_ptr->base).inventory.selected_weapon)->can_attach_light != 0) {
            uVar13 = (uint)(g_CGamePtr->flashlight_active == 0);
            g_CGamePtr->flashlight_active = uVar13;
            if (uVar13 != 0) {
              this_ptr->guns_drawn = 1;
            }
            (*((this_ptr->base).base.base.vtable._ub)->playSound)
                      ((CDemonActor *)this_ptr,"flashlit.wav");
          }
        }
        else {
          g_CGamePtr->flashlight_active = 0;
          this_ptr->guns_drawn = 0;
        }
      }
      else {
        iVar14 = core_inv_cpp_CInventory_hasItemOfClass_FUN_004f8ce0
                           (this_ptr_00,"CFlashlight");
        if (iVar14 == 0) {
          if (((this_ptr->base).inventory.selected_weapon)->can_attach_light != 0) {
            uVar13 = (uint)(g_CGamePtr->flashlight_active == 0);
            g_CGamePtr->flashlight_active = uVar13;
            if (uVar13 != 0) {
              this_ptr->guns_drawn = 1;
            }
            (*((this_ptr->base).base.base.vtable._ub)->playSound)
                      ((CDemonActor *)this_ptr,"flashlit.wav");
          }
        }
        else {
          pCVar17 = this_ptr_00;
          for (iVar14 = 0; iVar14 < (this_ptr->base).inventory.item_count; iVar14 = iVar14 + 1) {
            pCVar12 = core_actor_cpp_castToClassHash_FUN_0040c600
                                (pCVar17->items[0],g_CFlashlightClassInfo.name_hash);
            if (pCVar12 != (CDemonActor *)0x0) {
              core_inv_cpp_CInventory_selectWeapon_FUN_004f8dc0(this_ptr_00,pCVar12,5,1);
              break;
            }
            pCVar17 = (CInventory *)&pCVar17->owner;
          }
          uVar13 = (uint)(g_CGamePtr->flashlight_active == 0);
          g_CGamePtr->flashlight_active = uVar13;
          if (uVar13 != 0) {
            this_ptr->guns_drawn = 1;
          }
          (*((this_ptr->base).base.base.vtable._ub)->playSound)
                    ((CDemonActor *)this_ptr,"flashlit.wav");
        }
      }
    }
  }
  pCVar5 = (this_ptr->base).inventory.selected_weapon;
  if (pCVar5 == (CWeapon *)0x0) {
    g_CGamePtr->flashlight_active = 0;
  }
  else if (pCVar5->can_attach_light == 0) {
    g_CGamePtr->flashlight_active = 0;
  }
  if ((g_CGamePtr->letterbox_mode != 0) &&
     (((this_ptr->base).is_wearing_goggles != 0 || (g_CGamePtr->goggles_active != 0)))) {
    (*(((this_ptr->base).base.base.vtable._uh)->_uh).toggleGoggles)(&this_ptr->base);
  }
  if (iStack_24 != 0) {
    core_doc_cpp_CDoc_updateWeaponLayerActions_FUN_00474400(this_ptr,delta_time);
  }
  if (this_ptr->guns_drawn == 0) {
    fVar10 = this_ptr->guns_drawn_blend - delta_time / 1.2f;
    this_ptr->guns_drawn_blend = fVar10;
    if (fVar10 < 0.0) {
      this_ptr->guns_drawn_blend = 0.0;
    }
  }
  else {
    fVar10 = delta_time / 1.1f + this_ptr->guns_drawn_blend;
    this_ptr->guns_drawn_blend = fVar10;
    if (1.0 < fVar10) {
      this_ptr->guns_drawn_blend = 1.0;
    }
  }
  fVar10 = (this_ptr->right_arm_aim).recoil_timer - delta_time / 0.2f;
  (this_ptr->right_arm_aim).recoil_timer = fVar10;
  if (fVar10 <= 0.0) {
    (this_ptr->right_arm_aim).recoil_timer = 0.0;
  }
  fVar10 = (this_ptr->left_arm_aim).recoil_timer - delta_time / 0.2f;
  (this_ptr->left_arm_aim).recoil_timer = fVar10;
  if (fVar10 <= 0.0) {
    (this_ptr->left_arm_aim).recoil_timer = 0.0;
  }
  if (unaff_EBP != 0.0) {
    core_doc_cpp_CDoc_handleActionButton_FUN_00474ef0(this_ptr);
  }
  core_doc_cpp_CDoc_updateProceduralAnimation_FUN_0046caa0(this_ptr);
  if ((((this_ptr->base).aim_mode == AIM_MODE_MANUAL) && (this_ptr->weapon != (CWeapon *)0x0)) &&
     (this_ptr->weapon->weapon_type == WEAPON_TYPE_GUN)) {
    core_skeleton_cpp_CDeformableModelInstance_computeBoneTransforms_FUN_00569180
              (&(this_ptr->base).base.model);
    core_doc_cpp_CDoc_updateWeaponPosition_FUN_0046f610(this_ptr,0);
    core_doc_cpp_CDoc_aimLeftPistol_FUN_00473160(this_ptr);
    core_doc_cpp_CDoc_updateProceduralAnimation_FUN_0046caa0(this_ptr);
  }
  core_doc_cpp_CDoc_updateArmRecoilBlend_FUN_00473c10(this_ptr,delta_time,iStack_14);
  core_doc_cpp_CDoc_updateClothSimulation_FUN_00476080(this_ptr);
  core_charactr_cpp_CCharacter_applyGestureLookAt_FUN_00433e80((CCharacter *)this_ptr,delta_time);
  pCVar2 = &(this_ptr->base).base.model;
  fVar10 = core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40(&pCVar2->base,0x11);
  if (fVar10 <= 0.0) {
    core_hero_cpp_CHero_stopPushingBox_FUN_004ebbe0(&this_ptr->base);
  }
  else {
    fVar10 = core_motion_cpp_CMotionController_frameToMarkerPosition_FUN_00525020(&pCVar2->base);
    if ((1.0 < fVar10) &&
       (pCStack_58 = (CBoxActor *)
                     core_actor_cpp_castToClassHash_FUN_0040c600
                               (&((this_ptr->base).pushed_object)->base,
                                g_CBoxActorClassInfo.name_hash), pCStack_58 != (CBoxActor *)0x0)) {
      core_doc_cpp_CDoc_getHandsMidpoint_FUN_0046c9e0(this_ptr,(CVector3f *)(auStack_16c + 4));
      pCVar20 = (CVector3f *)(auStack_c4 + 4);
      auStack_c4._4_4_ = auStack_16c._4_4_;
      afStack_bc[(uint)bVar19 * -2] = afStack_164[(uint)bVar19 * -2];
      afStack_bc[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1] =
           afStack_164[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1];
      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                ((CDemonActor *)this_ptr,pCVar20,&CStack_354);
      pCVar20 = &CStack_1a4;
      fStack_348 = CStack_354.x;
      afStack_344[(uint)bVar19 * -2] = *(float *)((int)&CStack_354 + (uint)bVar19 * -8 + 4);
      afStack_344[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1] =
           *(float *)((int)&CStack_354 + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 8);
      afStack_218[2] = fStack_348 - (float)auStack_39c._0_4_;
      afStack_218[3] = afStack_344[0] - (float)auStack_39c._4_4_;
      fStack_208 = afStack_344[1] - (float)auStack_39c._8_4_;
      CStack_1a4.x = fStack_348 - (float)auStack_39c._0_4_;
      *(float *)((int)&CStack_1a4 + (uint)bVar19 * -8 + 4) = afStack_218[(uint)bVar19 * -2 + 3];
      *(float *)((int)&CStack_1a4 + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 8) =
           afStack_218[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 4];
      CStack_1a4.y = 0.0;
      core_actor_cpp_CDemonActor_inverseTransformVector_FUN_00408b00
                ((CDemonActor *)this_ptr,pCVar20,(CVector3f *)(auStack_154 + 4));
      afStack_324[0] = (float)auStack_154._4_4_;
      afStack_324[(uint)bVar19 * -2 + 1] = afStack_14c[(uint)bVar19 * -2];
      *(float *)((int)aCStack_31c + (uint)bVar19 * -8 + (uint)bVar19 * -8) =
           afStack_14c[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1];
      if (0.0 < aCStack_31c[0].x) {
        core_boxactor_cpp_CBoxActor_resolveRayPush_FUN_00422ab0
                  (pCStack_58,(CVector3f *)auStack_39c,&CStack_1a4);
      }
    }
  }
  core_doc_cpp_CDoc_updateWeaponPosition_FUN_0046f610(this_ptr,0);
  core_doc_cpp_CDoc_autoAimAtThreat_FUN_004724a0(this_ptr,0,delta_time);
  core_doc_cpp_CDoc_autoAimAtThreat_FUN_004724a0(this_ptr,1,delta_time);
  core_doc_cpp_CDoc_handleFireButton_FUN_00475920(this_ptr,delta_time);
  core_inv_cpp_CInventory_updateInventory_FUN_004f9f10(&(this_ptr->base).inventory);
  core_doc_cpp_CDoc_processWeaponTick_FUN_00476150(this_ptr,delta_time);
  if (unaff_EBP == 0.0) {
    core_hero_cpp_CHero_clearHeroAction_FUN_004eb5b0(&this_ptr->base);
  }
  else {
    fVar10 = (this_ptr->base).hero_action_range + delta_time;
    (this_ptr->base).hero_action_range = fVar10;
    if ((float)0.5 < fVar10) {
      core_hero_cpp_CHero_findHeroAction_FUN_004eca10(&this_ptr->base,1);
    }
  }
  if ((this_ptr->weapon != (CWeapon *)0x0) && ((this_ptr->weapon->base).is_transparent != 0)) {
    (this_ptr->base).base.base.is_transparent = 1;
  }
  iVar14 = sound_sndmain_cpp_isSfxPlaying_FUN_005735a0(this_ptr->goggle_sfx_handles[0]);
  if (iVar14 == 0) {
    if (g_CGamePtr->goggles_active != 0) {
      sound_sndmain_cpp_killSfx_FUN_00573a80(this_ptr->goggle_sfx_handles[1]);
      sound_sndmain_cpp_pushSfxOptions_FUN_00572ac0();
      sound_sndmain_cpp_setNextSfxFlagBits_FUN_00572a10(1);
      uVar13 = sound_sndmain_cpp_startSfx_FUN_00572d20("goggle-on.wav");
      this_ptr->goggle_sfx_handles[1] = uVar13;
      sound_sndmain_cpp_setNextSfxVolume_FUN_005728e0(0.0);
      uVar13 = sound_sndmain_cpp_startSfx_FUN_00572d20("goggle-loop.wav");
      this_ptr->goggle_sfx_handles[0] = uVar13;
      sound_sndmain_cpp_popSfxOptions_FUN_00572b40();
      sound_sndmain_cpp_setSfxFade_FUN_00573ab0(this_ptr->goggle_sfx_handles[0],0.333,1.0,0);
      if (g_CGamePtr->flashlight_active != 0) {
        g_CGamePtr->flashlight_active = 0;
        (*((this_ptr->base).base.base.vtable._ub)->playSound)
                  ((CDemonActor *)this_ptr,"flashlit.wav");
        return;
      }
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
