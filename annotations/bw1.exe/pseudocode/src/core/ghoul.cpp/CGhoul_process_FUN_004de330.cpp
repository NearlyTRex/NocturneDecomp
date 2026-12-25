// Name: core_ghoul.cpp_CGhoul_process_FUN_004de330
// Address: 004de330
// Address Range: [[004de330, 004e00fa]]
// Convention: __cdecl
// Signature: void __cdecl core_ghoul_cpp_CGhoul_process_FUN_004de330(CGhoul *this_ptr,float delta_time)

#include "nocturne.h"

void __cdecl core_ghoul_cpp_CGhoul_process_FUN_004de330(CGhoul *this_ptr,float delta_time)

{
  CDeformableModelInstance *pCVar1;
  float fVar2;
  EWalkState EVar3;
  CCharacter *pCVar4;
  CDemonActor_vtable *pCVar5;
  CGame *pCVar6;
  int iVar7;
  SMotion *pSVar8;
  CGhoul *pCVar9;
  int iVar10;
  CPathMap *pCVar11;
  EDeathState EVar12;
  CDemonActor *pCVar13;
  uint uVar14;
  CLocation *pCVar15;
  CBoundingBox3D *pCVar16;
  uint *puVar17;
  char *pcVar18;
  float *pfVar19;
  char *pcVar20;
  char cVar21;
  byte bVar22;
  float10 fVar23;
  float10 fVar24;
  double dVar25;
  float afStackY_135c [920];
  CGore *this_ptr_00;
  float fVar26;
  CVector3f *pCVar27;
  char *in_stack_fffffb24;
  CGhoul *in_stack_fffffb28;
  CVector3f *pCVar28;
  EBloodType EVar29;
  float fVar30;
  CGhoul *in_stack_fffffb30;
  SDamageInfo SStack_478;
  SDamageInfo SStack_43c;
  SDamageInfo SStack_400;
  char acStack_3c4 [32];
  CBoundingBox3D CStack_3a4;
  float fStack_38c;
  float fStack_388;
  float fStack_37c;
  CVector3f CStack_374;
  CVector3f CStack_368;
  int iStack_35c;
  int iStack_358;
  float fStack_354;
  float fStack_350;
  float afStack_34c [2];
  CVector3f CStack_344;
  CVector3f CStack_338;
  CVector3f CStack_32c;
  CVector3f CStack_320;
  CVector3f CStack_314;
  CVector3f CStack_308;
  CVector3f CStack_2fc;
  CVector3f CStack_2f0;
  float fStack_2e4;
  float afStack_2e0 [2];
  CVector3f CStack_2d8;
  int iStack_2cc;
  int iStack_2c8;
  float fStack_2c4;
  CVector3f CStack_2c0;
  float fStack_2b4;
  float afStack_2b0 [4];
  float fStack_2a0;
  CVector3f CStack_29c;
  CVector3f CStack_290;
  CVector3f CStack_284;
  float fStack_278;
  float afStack_274 [2];
  CVector3f CStack_26c;
  CVector3f CStack_260;
  float fStack_254;
  float afStack_250 [2];
  CVector3f CStack_248;
  CVector3f CStack_23c;
  CVector3f CStack_230;
  float fStack_224;
  float afStack_220 [2];
  CVector3f CStack_218;
  float fStack_20c;
  float afStack_208 [2];
  CVector3f CStack_200;
  CVector3f CStack_1f4;
  CVector3f CStack_1e8;
  float fStack_1dc;
  float afStack_1d8 [4];
  float fStack_1c8;
  float fStack_1c4;
  float fStack_1c0;
  float fStack_1bc;
  CVector3f CStack_1b8;
  CVector3f CStack_1ac;
  CVector3f CStack_1a0;
  CVector3f CStack_194;
  CVector3f CStack_188;
  int iStack_17c;
  int iStack_178;
  float fStack_174;
  CVector3f CStack_170;
  float fStack_164;
  float afStack_160 [2];
  CVector3f CStack_158;
  CVector3f CStack_14c;
  float fStack_140;
  float fStack_13c;
  float fStack_138;
  float fStack_134;
  float afStack_130 [2];
  CVector3f CStack_128;
  CVector3f CStack_11c;
  float fStack_110;
  float afStack_10c [2];
  CVector3f CStack_104;
  CVector3f CStack_f8;
  float fStack_ec;
  float afStack_e8 [2];
  CVector3f CStack_e0;
  float fStack_d4;
  float afStack_d0 [2];
  double dStack_c8;
  double dStack_c0;
  double dStack_b8;
  double dStack_a8;
  double dStack_a0;
  int iStack_98;
  float fStack_94;
  float fStack_90;
  int iStack_8c;
  int iStack_80;
  float fStack_7c;
  float fStack_78;
  int iStack_74;
  float fStack_70;
  float fStack_6c;
  float fStack_68;
  float fStack_64;
  float fStack_60;
  float fStack_5c;
  int iStack_58;
  float fStack_54;
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  float fStack_40;
  float fStack_3c;
  float fStack_38;
  int iStack_34;
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  uint uStack_24;
  float fStack_20;
  int iStack_1c;
  CPathMap *pCStack_18;
  float fStack_14;
  
  bVar22 = 0;
  iVar7 = core_charactr_cpp_CCharacter_processCharacter_FUN_0042e1a0
                    ((CCharacter *)this_ptr,delta_time);
  if (iVar7 == 0) {
    return;
  }
  (this_ptr->base).base.model.accumulated_root_motion.z = 0.0;
  (this_ptr->base).base.model.accumulated_root_motion.y =
       (this_ptr->base).base.model.accumulated_root_motion.z;
  (this_ptr->base).base.model.accumulated_root_motion.x =
       (this_ptr->base).base.model.accumulated_root_motion.y;
  fStack_70 = delta_time * (this_ptr->base).speed;
  pCStack_18 = (CPathMap *)&(this_ptr->base).base.model;
switchD_004dedc4_caseD_e:
  if (0.0 < fStack_70) {
    iVar7 = core_motion_cpp_CMotionController_advance_FUN_00524270
                      ((CMotionController *)pCStack_18,&fStack_70);
    switch(iVar7) {
    case 5:
      pCVar4 = (this_ptr->base).victim;
      iStack_1c = 1;
      if ((pCVar4 != (CCharacter *)0x0) &&
         (EVar12 = (*(((pCVar4->base).vtable._uc)->_uc).getDeathState)(pCVar4),
         EVar12 == DEATH_STATE_ALIVE)) {
        in_stack_fffffb24 = (char *)(this_ptr->base).victim;
        pCVar13 = (**(code **)((int)(&((UOrientationVector *)
                                      ((CPathMap *)in_stack_fffffb24)->height_cache)->vec)[0x18].y +
                              0xf4))((CCharacter *)in_stack_fffffb24);
        if (pCVar13 == (CDemonActor *)0x0) {
          in_stack_fffffb28 = (CGhoul *)0x0;
          pCVar4 = (this_ptr->base).victim;
          in_stack_fffffb24 = (char *)this_ptr;
          iVar7 = (*(((pCVar4->base).vtable._uc)->_uc).canBeGrabbed)
                            (pCVar4,(CDemonActor *)this_ptr,0);
          if (iVar7 != 0) {
            fStack_64 = 2.5f;
            CStack_344.x = 0.0;
            CStack_344.y = 0.0;
            CStack_344.z = 2.5f;
            in_stack_fffffb30 = this_ptr;
            core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                      ((CDemonActor *)this_ptr,&CStack_344,&CStack_1f4);
            fStack_2b4 = CStack_1f4.x;
            afStack_2b0[(uint)bVar22 * -2] = *(float *)((int)&CStack_1f4 + (uint)bVar22 * -8 + 4);
            afStack_2b0[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
                 *(float *)((int)&CStack_1f4 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
            pCVar4 = (this_ptr->base).victim;
            fVar30 = fStack_2b4 - (pCVar4->base).location.position.x;
            fVar26 = afStack_2b0[1] - (pCVar4->base).location.position.z;
            if (1.0 < SQRT(fVar26 * fVar26 + fVar30 * fVar30)) {
              iStack_1c = 0;
            }
            pCVar4 = (this_ptr->base).victim;
            if (ABS(afStack_2b0[0] - (pCVar4->base).location.position.y) <= (float)4
               ) {
              if (iStack_1c != 0) {
                in_stack_fffffb28 = (CGhoul *)0x4de90a;
                in_stack_fffffb30 = this_ptr;
                iVar7 = (*(((pCVar4->base).vtable._uc)->_uc).getGrabbed)
                                  (pCVar4,(CDemonActor *)this_ptr,0);
                if (iVar7 == 0) goto LAB_004de7f3;
              }
              if (iStack_1c != 0) break;
            }
          }
        }
      }
LAB_004de7f3:
      core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                ((CMotionController *)pCStack_18,1,1);
      break;
    default:
      core_charactr_cpp_CCharacter_processMotion_FUN_00434a80((CCharacter *)this_ptr,iVar7);
      break;
    case 10:
      pCVar4 = (this_ptr->base).victim;
      if (pCVar4 == (CCharacter *)0x0) {
        core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                  ((CMotionController *)pCStack_18,1,1);
      }
      else {
        pCVar9 = (CGhoul *)(*(((pCVar4->base).vtable._uc)->_uc).getGrabber)(pCVar4);
        if (pCVar9 == this_ptr) {
          pCVar4 = (this_ptr->base).victim;
          EVar12 = (*(((pCVar4->base).vtable._uc)->_uc).getDeathState)(pCVar4);
          if (EVar12 == DEATH_STATE_ALIVE) {
            pCVar4 = (this_ptr->base).victim;
            (*((pCVar4->base).vtable._ub)->getBoundingBox)(&pCVar4->base,&CStack_3a4);
            pCVar16 = &CStack_3a4;
            pfVar19 = &fStack_38c;
            for (iVar7 = 6; iVar7 != 0; iVar7 = iVar7 + -1) {
              *pfVar19 = (pCVar16->min).x;
              pCVar16 = (CBoundingBox3D *)((int)pCVar16 + ((uint)bVar22 * -2 + 1) * 4);
              pfVar19 = pfVar19 + (uint)bVar22 * -2 + 1;
            }
            fVar30 = fStack_37c - fStack_388;
            pCVar4 = (this_ptr->base).victim;
            puVar17 = (uint *)((int)pCVar4 + (uint)bVar22 * -8 + 0x24);
            CStack_14c.x = (pCVar4->base).location.position.x;
            *(uint *)((int)&CStack_14c + (uint)bVar22 * -8 + 4) = *puVar17;
            *(uint *)((int)&CStack_14c + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
                 puVar17[(uint)bVar22 * -2 + 1];
            CStack_14c.y = fVar30 * (float)0.69999999999999996 + CStack_14c.y;
            core_charactr_cpp_SDamageInfo_ctor_FUN_0042c010(&SStack_400);
            SStack_400.damage_amount =
                 core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(15.0,25.0);
            fStack_14 = SStack_400.damage_amount;
            core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
                      (&((this_ptr->base).victim)->base,&CStack_14c,&CStack_104);
            fStack_d4 = CStack_104.x;
            afStack_d0[(uint)bVar22 * -2] = *(float *)((int)&CStack_104 + (uint)bVar22 * -8 + 4);
            afStack_d0[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
                 *(float *)((int)&CStack_104 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
            if (&SStack_400.impact_direction != (CVector3f *)&fStack_d4) {
              SStack_400.impact_direction.x = fStack_d4;
              SStack_400.impact_direction.y = afStack_d0[0];
              SStack_400.impact_direction.z = afStack_d0[1];
            }
            SStack_400.attacker = (CDemonActor *)this_ptr;
            SStack_400.wielder = (CDemonActor *)this_ptr;
            pCVar4 = (this_ptr->base).victim;
            (*(((pCVar4->base).vtable._uc)->_uc).processDamage)(pCVar4,&SStack_400);
            dStack_c8 = (double)SStack_400.damage_amount;
            if (0.0 < dStack_c8) {
              in_stack_fffffb30 = (CGhoul *)0x0;
              EVar29 = 0x4deaa9;
              dVar25 = round
                                 (dStack_c8 * 2.5 * 0.25);
              iStack_8c = (int)ROUND(dVar25);
              core_gore_cpp_CGore_spawnBloodBurst_FUN_004e6060
                        (g_CGorePtr,&CStack_14c,(CVector3f *)0x0,iStack_8c,EVar29);
            }
            pCVar4 = (this_ptr->base).victim;
            if (pCVar4->hit_points <= 0.0) {
              (*(((pCVar4->base).vtable._uc)->_uc).releaseFromGrab)(pCVar4);
              in_stack_fffffb30 = (CGhoul *)0x1;
              core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                        ((CMotionController *)pCStack_18,1,1);
            }
            in_stack_fffffb24 = (char *)0x4deb0c;
            in_stack_fffffb28 = this_ptr;
            (*((this_ptr->base).base.base.vtable._ub)->playSound)
                      ((CDemonActor *)this_ptr,"ghoul-eat-?.wav");
          }
          else {
            pCVar4 = (this_ptr->base).victim;
            (*(((pCVar4->base).vtable._uc)->_uc).releaseFromGrab)(pCVar4);
            in_stack_fffffb28 = (CGhoul *)0x1;
            in_stack_fffffb24 = (char *)pCStack_18;
            core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                      ((CMotionController *)pCStack_18,1,1);
          }
        }
        else {
          in_stack_fffffb24 = (char *)0x1;
          core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                    ((CMotionController *)pCStack_18,1,1);
        }
      }
      break;
    case 0xb:
    case 0xc:
      core_skeleton_cpp_CDeformableModelInstance_updateAnimation_FUN_005675a0
                ((CDeformableModelInstance *)pCStack_18);
      iVar10 = g_GhoulIndices[1];
      if (iVar7 == 0xc) {
        iVar10 = g_GhoulIndices[2];
      }
      core_skeleton_cpp_CDeformableModelInstance_getBoneModelPosition_FUN_00569040
                ((CDeformableModelInstance *)pCStack_18,iVar10,&CStack_1ac);
      pCVar28 = &CStack_128;
      CStack_128.x = CStack_1ac.x;
      *(uint *)((int)&CStack_128 + (uint)bVar22 * -8 + 4) =
           *(uint *)((int)&CStack_1ac + (uint)bVar22 * -8 + 4);
      *(uint *)((int)&CStack_128 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
           *(uint *)((int)&CStack_1ac + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                ((CDemonActor *)this_ptr,pCVar28,&CStack_e0);
      fVar26 = 12.0;
      fVar30 = 8.0;
      CStack_1e8.x = CStack_e0.x;
      *(uint *)((int)&CStack_1e8 + (uint)bVar22 * -8 + 4) =
           *(uint *)((int)&CStack_e0 + (uint)bVar22 * -8 + 4);
      *(uint *)((int)&CStack_1e8 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
           *(uint *)((int)&CStack_e0 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
      fStack_14 = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(fVar30,fVar26);
      EVar29 = 0x4debc0;
      dVar25 = round((double)(fStack_14 * (float)0.25));
      iStack_74 = (int)ROUND(dVar25);
      core_gore_cpp_CGore_spawnBloodBurst_FUN_004e6060
                (g_CGorePtr,&CStack_1e8,(CVector3f *)0x0,iStack_74,EVar29);
      (*((this_ptr->base).base.base.vtable._ub)->playSound)
                ((CDemonActor *)this_ptr,"ghoul-dig-?.wav @1.3");
      break;
    case 0xd:
      core_skeleton_cpp_CDeformableModelInstance_updateAnimation_FUN_005675a0
                ((CDeformableModelInstance *)pCStack_18);
      core_skeleton_cpp_CDeformableModelInstance_getBoneModelPosition_FUN_00569040
                ((CDeformableModelInstance *)pCStack_18,g_GhoulIndices[0],&CStack_2d8);
      pCVar28 = &CStack_368;
      CStack_368.x = CStack_2d8.x;
      *(uint *)((int)&CStack_368 + (uint)bVar22 * -8 + 4) =
           *(uint *)((int)&CStack_2d8 + (uint)bVar22 * -8 + 4);
      *(uint *)((int)&CStack_368 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
           *(uint *)((int)&CStack_2d8 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                ((CDemonActor *)this_ptr,pCVar28,&CStack_374);
      fVar26 = 12.0;
      fVar30 = 8.0;
      CStack_314.x = CStack_374.x;
      *(uint *)((int)&CStack_314 + (uint)bVar22 * -8 + 4) =
           *(uint *)((int)&CStack_374 + (uint)bVar22 * -8 + 4);
      *(uint *)((int)&CStack_314 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
           *(uint *)((int)&CStack_374 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
      fStack_14 = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(fVar30,fVar26);
      EVar29 = 0x4dec74;
      dVar25 = round((double)(fStack_14 * (float)0.25));
      iStack_80 = (int)ROUND(dVar25);
      core_gore_cpp_CGore_spawnBloodBurst_FUN_004e6060
                (g_CGorePtr,&CStack_314,(CVector3f *)0x0,iStack_80,EVar29);
      (*((this_ptr->base).base.base.vtable._ub)->playSound)
                ((CDemonActor *)this_ptr,"ghoul-eat-?.wav @1.3");
      break;
    case 0xe:
    case 0x11:
    case 0x12:
      break;
    case 0x10:
      core_skeleton_cpp_CDeformableModelInstance_updateAnimation_FUN_005675a0
                ((CDeformableModelInstance *)pCStack_18);
      core_skeleton_cpp_CDeformableModelInstance_getBoneModelPosition_FUN_00569040
                ((CDeformableModelInstance *)pCStack_18,g_GhoulIndices[0],&CStack_308);
      pCVar28 = &CStack_32c;
      CStack_32c.x = CStack_308.x;
      *(uint *)((int)&CStack_32c + (uint)bVar22 * -8 + 4) =
           *(uint *)((int)&CStack_308 + (uint)bVar22 * -8 + 4);
      *(uint *)((int)&CStack_32c + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
           *(uint *)((int)&CStack_308 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                ((CDemonActor *)this_ptr,pCVar28,&CStack_2fc);
      fVar26 = 12.0;
      fVar30 = 8.0;
      CStack_338.x = CStack_2fc.x;
      *(uint *)((int)&CStack_338 + (uint)bVar22 * -8 + 4) =
           *(uint *)((int)&CStack_2fc + (uint)bVar22 * -8 + 4);
      *(uint *)((int)&CStack_338 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
           *(uint *)((int)&CStack_2fc + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
      fStack_14 = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(fVar30,fVar26);
      EVar29 = 0x4ded27;
      dVar25 = round((double)(fStack_14 * (float)0.25));
      iStack_98 = (int)ROUND(dVar25);
      core_gore_cpp_CGore_spawnBloodBurst_FUN_004e6060
                (g_CGorePtr,&CStack_338,(CVector3f *)0x0,iStack_98,EVar29);
      iVar7 = core_actor_cpp_randomChance_FUN_0040cd00(0.5);
      if (iVar7 == 0) {
        pcVar18 = "ghoul-dig-?.wav @1.3";
      }
      else {
        pcVar18 = "ghoul-eat-?.wav @1.3";
      }
      pcVar20 = acStack_3c4;
      do {
        cVar21 = *pcVar18;
        *pcVar20 = cVar21;
        if (cVar21 == '\0') break;
        cVar21 = pcVar18[1];
        pcVar18 = pcVar18 + 2;
        pcVar20[1] = cVar21;
        pcVar20 = pcVar20 + 2;
      } while (cVar21 != '\0');
      (*((this_ptr->base).base.base.vtable._ub)->playSound)((CDemonActor *)this_ptr,acStack_3c4);
    }
    goto switchD_004dedc4_caseD_e;
  }
  fStack_14 = core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40
                        ((CMotionController *)pCStack_18,1);
  fVar30 = (this_ptr->base).speed;
  dStack_a0 = (double)delta_time;
  (this_ptr->base).base.walk_step_speed =
       fStack_14 * (float)3 * delta_time * (this_ptr->base).speed;
  core_charactr_cpp_CCharacter_updateTurnSpeed_FUN_00435320
            ((CCharacter *)this_ptr,delta_time * fVar30);
  pSVar8 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_00524770
                     ((CMotionController *)pCStack_18);
  iStack_34 = pSVar8->state_index;
  if (iStack_34 == 0x11) {
    fVar30 = (this_ptr->base).speed;
    fVar23 = (float10)8;
    (this_ptr->base).base.turn_speed = (this_ptr->base).base.turn_speed * (float)4;
    (this_ptr->base).base.walk_step_speed = (float)((float10)dStack_a0 * fVar23 * (float10)fVar30);
  }
  iVar7 = core_charactr_cpp_CCharacter_processWalking_FUN_00432240
                    ((CCharacter *)this_ptr,delta_time);
  if (iVar7 == 0) {
    fStack_28 = -1.0;
    pCVar11 = (CPathMap *)&(this_ptr->base).base.model;
    pSVar8 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_00524770
                       ((CMotionController *)pCVar11);
    switch(pSVar8->state_index) {
    case 0:
      if (this_ptr->stun_timer <= 0.0) {
        pCVar13 = this_ptr->dark_waypoint;
        if (pCVar13 == (CDemonActor *)0x0) {
          iVar7 = core_enemy_cpp_CEnemy_updatePatrol_FUN_004a0fe0(&this_ptr->base,delta_time);
          if (iVar7 != 0) goto LAB_004df445;
          (*(((this_ptr->base).base.base.vtable._ue)->_ue).updateVictim)(&this_ptr->base,delta_time)
          ;
          if ((this_ptr->base).victim != (CCharacter *)0x0) {
            core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                      (&(this_ptr->base).base.model.base,1,1);
            iVar7 = sound_sndmain_cpp_isSfxPlaying_FUN_005735a0(this_ptr->sfx_handles[0]);
            if (iVar7 != 0) {
              in_stack_fffffb24 = (char *)0x4df4b3;
              iVar7 = sound_sndmain_cpp_isSfxPlaying_FUN_005735a0(this_ptr->sfx_handles[1]);
              if (iVar7 != 0) break;
            }
            in_stack_fffffb24 = (char *)this_ptr;
            uVar14 = (*((this_ptr->base).base.base.vtable._ub)->playSound)
                               ((CDemonActor *)this_ptr,"ghoul-alert-?.wav");
            this_ptr->sfx_handles[0] = uVar14;
          }
        }
        else {
          afStack_2b0[2] =
               (pCVar13->location).position.x - (this_ptr->base).base.base.location.position.x;
          afStack_2b0[3] =
               (pCVar13->location).position.y - (this_ptr->base).base.base.location.position.y;
          fStack_2a0 = (pCVar13->location).position.z -
                       (this_ptr->base).base.base.location.position.z;
          fStack_224 = afStack_2b0[2];
          afStack_220[(uint)bVar22 * -2] = afStack_2b0[(uint)bVar22 * -2 + 3];
          afStack_220[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
               afStack_2b0[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 4];
          fStack_20c = fStack_224;
          afStack_208[(uint)bVar22 * -2] = afStack_220[(uint)bVar22 * -2];
          afStack_208[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
               afStack_220[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1];
          fStack_94 = afStack_208[1] * afStack_208[1] +
                      fStack_20c * fStack_20c + afStack_208[0] * afStack_208[0];
          if (SQRT(fStack_94) < (float)4) {
            fVar30 = (this_ptr->base).base.hit_points + delta_time;
            this_ptr->heal_timer = this_ptr->heal_timer - delta_time;
            (this_ptr->base).base.hit_points = fVar30;
            if ((float)100 < fVar30) {
              (this_ptr->base).base.hit_points = 100.0;
            }
            if (this_ptr->heal_timer < 0.0) {
              this_ptr->heal_timer = 0.0;
              this_ptr->dark_waypoint = (CDemonActor *)0x0;
            }
          }
        }
      }
      else {
        this_ptr->stun_timer = this_ptr->stun_timer - delta_time;
      }
      break;
    case 1:
    case 0x11:
      if ((this_ptr->is_berserk != 0) && (iStack_34 == 1)) {
        core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                  (&(this_ptr->base).base.model.base,0x11,1);
      }
      if (0.0 < this_ptr->stun_timer) {
        this_ptr->stun_timer = this_ptr->stun_timer - delta_time;
        core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                  (&(this_ptr->base).base.model.base,0,1);
      }
      else {
        (this_ptr->base).base.model.accumulated_root_motion.z = 0.0;
        (this_ptr->base).base.model.accumulated_root_motion.y =
             (this_ptr->base).base.model.accumulated_root_motion.z;
        (this_ptr->base).base.model.accumulated_root_motion.x =
             (this_ptr->base).base.model.accumulated_root_motion.y;
        uStack_24 = (uint)((this_ptr->base).base.model.part_data.visibility_flags
                           [this_ptr->part_indices[1]] != 0);
        if ((this_ptr->base).base.model.part_data.visibility_flags[this_ptr->part_indices[3]] != 0)
        {
          uStack_24 = uStack_24 + 1;
        }
        EVar12 = (*(((g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->base).base.vtable._uc)->_uc).
                   getDeathState)(&g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->base);
        pCVar6 = g_CGamePtr;
        if (EVar12 == DEATH_STATE_ALIVE) {
          (*(((this_ptr->base).base.base.vtable._ue)->_ue).updateVictim)(&this_ptr->base,delta_time)
          ;
          pCVar4 = (this_ptr->base).victim;
          if (pCVar4 == (CCharacter *)0x0) {
            in_stack_fffffb24 = (char *)0x4df6e8;
            iVar7 = core_enemy_cpp_CEnemy_updatePatrol_FUN_004a0fe0(&this_ptr->base,delta_time);
            if (iVar7 == 0) {
              in_stack_fffffb24 = (char *)&(this_ptr->base).base.model;
              core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                        ((CMotionController *)in_stack_fffffb24,0,1);
            }
          }
          else {
            fStack_254 = (pCVar4->base).location.position.x -
                         (this_ptr->base).base.base.location.position.x;
            afStack_250[0] =
                 (pCVar4->base).location.position.y - (this_ptr->base).base.base.location.position.y
            ;
            afStack_250[1] =
                 (pCVar4->base).location.position.z - (this_ptr->base).base.base.location.position.z
            ;
            fStack_350 = fStack_254;
            afStack_34c[(uint)bVar22 * -2] = afStack_250[(uint)bVar22 * -2];
            afStack_34c[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
                 afStack_250[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1];
            afStack_34c[0] = 0.0;
            if ((((this_ptr->base).base.hit_points < (float)25) &&
                (0 < (int)uStack_24)) && (this_ptr->dark_waypoint == (CDemonActor *)0x0)) {
              core_ghoul_cpp_CGhoul_findDarkWayPoint_FUN_004de100(this_ptr,delta_time);
            }
            pCVar13 = this_ptr->dark_waypoint;
            pCVar1 = &(this_ptr->base).base.model;
            if (pCVar13 == (CDemonActor *)0x0) {
              fVar30 = 0.17453292;
              pCVar28 = (CVector3f *)0x3f800000;
              iStack_17c = 0;
              fStack_174 = 2.5f;
              iStack_178 = 0;
              pCVar4 = (this_ptr->base).victim;
              in_stack_fffffb24 = (char *)(*((pCVar4->base).vtable._ub)->getPathMap)(&pCVar4->base);
              iVar7 = core_charactr_cpp_CCharacter_walkToPoint_FUN_0042ccf0
                                ((CCharacter *)this_ptr,
                                 &(((this_ptr->base).victim)->base).location.position,
                                 (CPathMap *)in_stack_fffffb24,pCVar28,fVar30,
                                 (float)in_stack_fffffb30);
              if (iVar7 < 0) {
                in_stack_fffffb24 = (char *)0x4df900;
                core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0(&pCVar1->base,0,1);
              }
              else if (((0 < iVar7) && (0 < (int)uStack_24)) &&
                      (((this_ptr->base).attack_cooldown <= 0.0 &&
                       ((pCVar4 = (this_ptr->base).victim,
                        pCVar13 = (*(((pCVar4->base).vtable._uc)->_uc).getGrabber)(pCVar4),
                        pCVar13 == (CDemonActor *)0x0 && (this_ptr->flinch_blend_weight <= 0.0))))))
              {
                fStack_48 = SQRT(afStack_34c[1] * afStack_34c[1] +
                                 fStack_350 * fStack_350 + afStack_34c[0] * afStack_34c[0]);
                fStack_30 = 0.0;
                fStack_40 = 0.0;
                fStack_54 = 0.0;
                if ((this_ptr->base).base.model.part_data.visibility_flags
                    [this_ptr->part_indices[3]] != 0) {
                  fStack_30 = (1.0 - ABS(fStack_48 - 3.4f) / 3.4f) *
                              (float)0.29999999999999999;
                }
                if ((this_ptr->base).base.model.part_data.visibility_flags
                    [this_ptr->part_indices[1]] != 0) {
                  fStack_40 = (1.0 - ABS(fStack_48 - 2.5f) / 2.5f) *
                              (float)0.40000000000000002;
                }
                pCVar4 = (this_ptr->base).victim;
                fStack_3c = fStack_48;
                iVar7 = (*(((pCVar4->base).vtable._uc)->_uc).canBeGrabbed)
                                  (pCVar4,(CDemonActor *)this_ptr,0);
                if (iVar7 != 0) {
                  fStack_54 = (1.0 - ABS(fStack_3c - 2.5f) / 2.5f) *
                              (float)0.29999999999999999;
                }
                fStack_50 = fStack_30 + fStack_40;
                fStack_4c = fStack_50 + fStack_54;
                if (0.0 < fStack_4c) {
                  fStack_44 = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(0.0,fStack_4c);
                  if (fStack_30 <= fStack_44) {
                    if (fStack_50 <= fStack_44) {
                      iVar7 = 0xb;
                    }
                    else {
                      iVar7 = 0xc;
                    }
                  }
                  else {
                    iVar7 = 2;
                  }
                  fStack_14 = fStack_44;
                  core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                            (&(this_ptr->base).base.model.base,iVar7,1);
                  (this_ptr->base).attack_cooldown = 0.7;
                }
              }
            }
            else {
              fVar30 = 0.0;
              pCVar28 = (CVector3f *)0x40400000;
              in_stack_fffffb24 = (char *)(*((pCVar13->vtable)._ub)->getPathMap)(pCVar13);
              iVar7 = core_charactr_cpp_CCharacter_walkToPoint_FUN_0042ccf0
                                ((CCharacter *)this_ptr,
                                 &(this_ptr->dark_waypoint->location).position,
                                 (CPathMap *)in_stack_fffffb24,pCVar28,fVar30,
                                 (float)in_stack_fffffb30);
              if (0 < iVar7) {
                in_stack_fffffb24 = (char *)0x4df66a;
                core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0(&pCVar1->base,0,1);
                fStack_14 = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(10.0,30.0);
                this_ptr->heal_timer = fStack_14;
              }
              if (iVar7 < 0) {
                this_ptr->heal_timer = 30.0;
                this_ptr->dark_waypoint = (CDemonActor *)0x0;
              }
              if (iStack_34 == 1) {
                in_stack_fffffb24 = (char *)0x4df6aa;
                core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                          (&(this_ptr->base).base.model.base,0x11,1);
              }
            }
          }
        }
        else {
          if (this_ptr->pending_eat_state < 0) {
            cVar21 = (this_ptr->base).base.model.part_data.visibility_flags
                     [this_ptr->part_indices[1]] != 0;
            if ((this_ptr->base).base.model.part_data.visibility_flags[this_ptr->part_indices[3]] !=
                0) {
              cVar21 = cVar21 + '\x01';
            }
            if (cVar21 != '\0') {
              if (cVar21 == '\x01') {
                this_ptr->pending_eat_state = 0xe;
                pCVar6->player_hit_flag = 1;
              }
              else {
                iVar7 = core_actor_cpp_randomChance_FUN_0040cd00(0.5);
                this_ptr->pending_eat_state = (iVar7 == 0) + 0xd;
                g_CGamePtr->player_hit_flag = 1;
              }
              goto LAB_004df92c;
            }
            this_ptr->pending_eat_state = 0;
          }
          else {
LAB_004df92c:
            if (this_ptr->pending_eat_state != 0) {
              fStack_38 = 0x40000000;
              if (this_ptr->pending_eat_state == 0xe) {
                fStack_38 = 5.5f;
              }
              in_stack_fffffb24 = (char *)0x3db2b8c2;
              fStack_2c4 = fStack_38;
              pCVar27 = (CVector3f *)0x3f000000;
              iStack_2cc = 0;
              iStack_2c8 = 0;
              pCVar11 = (*((g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->base).base.vtable._ub)->
                          getPathMap)((CDemonActor *)g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]);
              core_skeleton_cpp_CDeformableModelInstance_getBoneModelPosition_FUN_00569040
                        (&(g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->base).model,0,&CStack_1b8);
              pCVar28 = &CStack_2f0;
              CStack_2f0.x = CStack_1b8.x;
              *(uint *)((int)&CStack_2f0 + (uint)bVar22 * -8 + 4) =
                   *(uint *)((int)&CStack_1b8 + (uint)bVar22 * -8 + 4);
              *(uint *)((int)&CStack_2f0 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
                   *(uint *)((int)&CStack_1b8 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
              core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                        ((CDemonActor *)g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4],pCVar28,
                         &CStack_218);
              pCVar28 = &CStack_29c;
              CStack_29c.x = CStack_218.x;
              *(uint *)((int)&CStack_29c + (uint)bVar22 * -8 + 4) =
                   *(uint *)((int)&CStack_218 + (uint)bVar22 * -8 + 4);
              pCVar9 = this_ptr;
              *(uint *)((int)&CStack_29c + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
                   *(uint *)((int)&CStack_218 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
              iVar7 = core_charactr_cpp_CCharacter_walkToPoint_FUN_0042ccf0
                                ((CCharacter *)pCVar9,pCVar28,pCVar11,pCVar27,
                                 (float)in_stack_fffffb24,(float)in_stack_fffffb28);
              if (0 < iVar7) {
                in_stack_fffffb24 = (char *)0x4dfa27;
                EVar12 = (*(((g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->base).base.vtable._uc)->
                           _uc).getDeathState)(&g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->base);
                if (EVar12 == DEATH_STATE_DEAD) {
                  in_stack_fffffb24 = (char *)&(this_ptr->base).base.model;
                  core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                            ((CMotionController *)in_stack_fffffb24,this_ptr->pending_eat_state,1);
                  if (this_ptr->pending_eat_state == 0xd) {
                    pCVar5 = (this_ptr->base).base.base.vtable._ub;
                    fStack_14 = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(0.5,1.2);
                    in_stack_fffffb24 = (char *)this_ptr;
                    (*pCVar5->playSoundWithDelay)
                              ((CDemonActor *)this_ptr,"ghoul-scream-!-?.wav",fStack_14);
                  }
                }
              }
              break;
            }
          }
          in_stack_fffffb24 = (char *)0x1;
          core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                    (&(this_ptr->base).base.model.base,0,1);
        }
      }
      break;
    case 2:
      pCVar4 = (this_ptr->base).victim;
      if (pCVar4 == (CCharacter *)0x0) {
LAB_004df445:
        core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                  (&(this_ptr->base).base.model.base,1,1);
      }
      else {
        pCVar13 = (*(((pCVar4->base).vtable._uc)->_uc).getGrabber)(pCVar4);
        if (pCVar13 == (CDemonActor *)0x0) {
          in_stack_fffffb24 = (char *)0x3f000000;
          fStack_14 = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(0.2,0.5);
          iVar7 = this_ptr->part_indices[3];
          (this_ptr->base).attack_cooldown = fStack_14;
          if ((this_ptr->base).base.model.part_data.visibility_flags[iVar7] != 0) {
            fStack_5c = core_motion_cpp_CMotionController_frameToMarkerPosition_FUN_00525020
                                  ((CMotionController *)pCVar11);
            dStack_c0 = (double)fStack_5c;
            in_stack_fffffb24 = (char *)pCVar11;
            fStack_14 = fStack_5c;
            if ((fStack_5c <= (float)2) &&
               (fStack_28 = 3.4f, 1.0 <= dStack_c0)) {
              core_charactr_cpp_SDamageInfo_ctor_FUN_0042c010(&SStack_43c);
              fStack_14 = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(7.0,15.0);
              SStack_43c.damage_amount = fStack_14;
              if (this_ptr->is_berserk != 0) {
                SStack_43c.damage_amount = fStack_14 * (float)2;
              }
              in_stack_fffffb24 = (char *)&SStack_43c;
              SStack_43c.attacker = (CDemonActor *)this_ptr;
              SStack_43c.wielder = (CDemonActor *)this_ptr;
              fVar30 = 0.2;
              core_xform_cpp_transformVector3x4_FUN_005b5080
                        (&g_GhoulOffsetPlusX,
                         (CMatrix3x4f *)
                         (this_ptr->base).base.model.bone_transform.bone_model_matrices
                         [g_GhoulIndices[2]].m,&CStack_188);
              pCVar28 = &CStack_260;
              CStack_260.x = CStack_188.x;
              *(uint *)((int)&CStack_260 + (uint)bVar22 * -8 + 4) =
                   *(uint *)((int)&CStack_188 + (uint)bVar22 * -8 + 4);
              *(uint *)((int)&CStack_260 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
                   *(uint *)((int)&CStack_188 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
              core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                        ((CDemonActor *)this_ptr,pCVar28,&CStack_170);
              pCVar28 = &CStack_11c;
              CStack_11c.x = CStack_170.x;
              *(uint *)((int)&CStack_11c + (uint)bVar22 * -8 + 4) =
                   *(uint *)((int)&CStack_170 + (uint)bVar22 * -8 + 4);
              pCVar9 = this_ptr;
              *(uint *)((int)&CStack_11c + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
                   *(uint *)((int)&CStack_170 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
              iVar7 = core_enemy_cpp_CEnemy_testAttackRadius_FUN_004a0770
                                (&pCVar9->base,pCVar28,fVar30,(SDamageInfo *)in_stack_fffffb24);
              if (iVar7 != 0) {
                in_stack_fffffb24 = "gh-hits?.wav";
                (*((this_ptr->base).base.base.vtable._ub)->playSound)
                          ((CDemonActor *)this_ptr,"gh-hits?.wav");
              }
            }
          }
        }
        else {
          in_stack_fffffb24 = (char *)0x1;
          core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                    ((CMotionController *)pCVar11,1,1);
        }
      }
      break;
    case 10:
      if ((((this_ptr->base).pool_me == 0) && (this_ptr->lives_left < 1)) &&
         ((this_ptr->base).base.base.standing_platform == (CPlatform *)0x0)) {
        core_skeleton_cpp_CDeformableModelInstance_getBoneModelPosition_FUN_00569040
                  ((CDeformableModelInstance *)pCVar11,0,&CStack_23c);
        pCVar28 = &CStack_1a0;
        CStack_1a0.x = CStack_23c.x;
        *(uint *)((int)&CStack_1a0 + (uint)bVar22 * -8 + 4) =
             *(uint *)((int)&CStack_23c + (uint)bVar22 * -8 + 4);
        *(uint *)((int)&CStack_1a0 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
             *(uint *)((int)&CStack_23c + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
        core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                  ((CDemonActor *)this_ptr,pCVar28,&CStack_158);
        pCVar28 = &CStack_200;
        EVar29 = BLOOD_TYPE_RED;
        CStack_200.x = CStack_158.x;
        *(uint *)((int)&CStack_200 + (uint)bVar22 * -8 + 4) =
             *(uint *)((int)&CStack_158 + (uint)bVar22 * -8 + 4);
        this_ptr_00 = g_CGorePtr;
        *(uint *)((int)&CStack_200 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
             *(uint *)((int)&CStack_158 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
        core_gore_cpp_CGore_createBloodPool_FUN_004e62e0(this_ptr_00,pCVar28,EVar29);
        (this_ptr->base).pool_me = 1;
      }
      this_ptr->is_berserk = 0;
      if (((0 < this_ptr->spasm_count) || (0 < this_ptr->lives_left)) &&
         (iVar7 = this_ptr->spasm_timer - g_GlobalDeltaTimeInt, this_ptr->spasm_timer = iVar7,
         iVar7 < 1)) {
        if (this_ptr->lives_left < 1) {
          this_ptr->spasm_count = this_ptr->spasm_count + -1;
        }
        if ((0 < this_ptr->spasm_count) || (0 < this_ptr->lives_left)) {
          fStack_14 = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(1.0,12.0);
          iVar10 = 0xf;
          iVar7 = 0x4df059;
          dVar25 = round((double)(fStack_14 * (float)65536));
          this_ptr->spasm_timer = (int)ROUND(dVar25);
          core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                    (&(this_ptr->base).base.model.base,iVar7,iVar10);
        }
      }
      if (0 < this_ptr->lives_left) {
        iVar7 = this_ptr->arise_timer;
        if (iVar7 < 1) {
          iVar7 = iVar7 + g_GlobalDeltaTimeInt;
          iStack_58 = 0;
          this_ptr->arise_timer = iVar7;
          if (iVar7 < 0) {
            (*(((this_ptr->base).base.base.vtable._ue)->_ue).updateVictim)
                      (&this_ptr->base,delta_time);
            pCVar4 = (this_ptr->base).victim;
            if (pCVar4 != (CCharacter *)0x0) {
              fStack_2e4 = (this_ptr->base).base.base.location.position.x -
                           (pCVar4->base).location.position.x;
              afStack_2e0[0] =
                   (this_ptr->base).base.base.location.position.y -
                   (pCVar4->base).location.position.y;
              afStack_2e0[1] =
                   (this_ptr->base).base.base.location.position.z -
                   (pCVar4->base).location.position.z;
              fStack_110 = fStack_2e4;
              afStack_10c[(uint)bVar22 * -2] = afStack_2e0[(uint)bVar22 * -2];
              afStack_10c[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
                   afStack_2e0[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1];
              if (&fStack_140 != &fStack_110) {
                fStack_140 = fStack_110;
                fStack_13c = afStack_10c[0];
                fStack_138 = afStack_10c[1];
              }
              fStack_7c = fStack_138 * fStack_138 +
                          fStack_140 * fStack_140 + fStack_13c * fStack_13c;
              fStack_78 = (float)(((int)fStack_7c >> 1) + g_FastSqrtMagic);
              if (fStack_78 < (float)8) goto LAB_004df0bb;
            }
            if (iStack_58 == 0) break;
          }
          else {
            this_ptr->arise_timer = 0;
          }
LAB_004df0bb:
          fStack_20 = (this_ptr->base).base.collision_cylinder_top;
          if (fStack_20 < (this_ptr->base).base.collision_cylinder_bottom) {
            fStack_20 = (this_ptr->base).base.model.bounding_box.max.y;
          }
          if (fStack_20 < (this_ptr->base).base.collision_cylinder_bottom) {
            fStack_20 = (this_ptr->base).base.collision_cylinder_bottom + (float)0.5;
          }
          iVar7 = 0;
          do {
            fStack_90 = (float)iVar7 * 6.283185f * 0.25f;
            fStack_14 = (float)iVar7;
            core_setcolid_cpp_CDemonSet_init_FUN_00559220(g_CDemonSetPtr);
            core_setcolid_cpp_CDemonSet_ignore_FUN_00559250(g_CDemonSetPtr,(CDemonActor *)this_ptr);
            fVar23 = (float10)fcos((float10)fStack_90);
            fVar24 = (float10)fsin((float10)fStack_90);
            fStack_2c = core_setcolid_cpp_CDemonSet_testCylinderCollision_FUN_00558450
                                  (g_CDemonSetPtr,(this_ptr->base).base.base.location.position.x,
                                   (this_ptr->base).base.base.location.position.z,
                                   (float)(fVar24 * (float10)0.050000000000000003),
                                   (float)(fVar23 * (float10)0.050000000000000003),
                                   (this_ptr->base).base.collision_cylinder_radius,
                                   (this_ptr->base).base.base.location.position.y +
                                   (this_ptr->base).base.collision_cylinder_bottom,
                                   (this_ptr->base).base.base.location.position.y + fStack_20);
            fStack_14 = fStack_2c;
            core_setcolid_cpp_CDemonSet_init_FUN_00559220(g_CDemonSetPtr);
            if (fStack_2c < 1.0) break;
            iVar7 = iVar7 + 1;
          } while (iVar7 < 4);
          if (iVar7 < 4) {
            this_ptr->arise_timer = 3;
            (this_ptr->base).victim = (CCharacter *)0x0;
          }
          else {
            fStack_14 = (float)(this_ptr->lives_left + 1);
            fStack_14 = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00
                                  (10.0,(float)(int)fStack_14 * (float)10);
            (this_ptr->base).base.hit_points = fStack_14;
            core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                      (&(this_ptr->base).base.model.base,0x10,1);
          }
        }
        else {
          iVar7 = iVar7 - g_GlobalDeltaTimeInt;
          this_ptr->arise_timer = iVar7;
          if (iVar7 < 1) {
            fStack_14 = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(0.0,30.0);
            in_stack_fffffb24 = (char *)0x4df08f;
            dVar25 = round((double)(-fStack_14 * 65536.0f));
            this_ptr->arise_timer = (int)ROUND(dVar25);
          }
        }
      }
      break;
    case 0xb:
      pCVar4 = (this_ptr->base).victim;
      if (pCVar4 == (CCharacter *)0x0) {
LAB_004dfce9:
        core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                  ((CMotionController *)pCVar11,1,1);
      }
      else {
        pCVar13 = (*(((pCVar4->base).vtable._uc)->_uc).getGrabber)(pCVar4);
        if (pCVar13 == (CDemonActor *)0x0) {
          fStack_28 = 2.5f;
        }
        else {
          in_stack_fffffb24 = (char *)(this_ptr->base).victim;
          pCVar9 = (CGhoul *)
                   (**(code **)((int)(&((UOrientationVector *)
                                       ((CPathMap *)in_stack_fffffb24)->height_cache)->vec)[0x18].y
                               + 0xf4))((CCharacter *)in_stack_fffffb24);
          if (pCVar9 != this_ptr) {
            in_stack_fffffb24 = (char *)0x1;
            core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                      ((CMotionController *)pCVar11,1,1);
          }
        }
      }
      break;
    case 0xc:
      pCVar4 = (this_ptr->base).victim;
      if ((pCVar4 == (CCharacter *)0x0) ||
         (pCVar13 = (*(((pCVar4->base).vtable._uc)->_uc).getGrabber)(pCVar4),
         pCVar13 != (CDemonActor *)0x0)) goto LAB_004dfce9;
      in_stack_fffffb24 = (char *)0x3f000000;
      fStack_14 = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(0.2,0.5);
      iVar7 = this_ptr->part_indices[1];
      (this_ptr->base).attack_cooldown = fStack_14;
      if ((this_ptr->base).base.model.part_data.visibility_flags[iVar7] != 0) {
        fStack_60 = core_motion_cpp_CMotionController_frameToMarkerPosition_FUN_00525020
                              ((CMotionController *)pCVar11);
        dStack_a8 = (double)fStack_60;
        in_stack_fffffb24 = (char *)pCVar11;
        fStack_14 = fStack_60;
        if (fStack_60 <= (float)2) {
          fStack_28 = 2.5f;
          if (1.0 <= dStack_a8) {
            core_charactr_cpp_SDamageInfo_ctor_FUN_0042c010(&SStack_478);
            fStack_14 = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(7.0,15.0);
            SStack_478.damage_amount = fStack_14;
            if (this_ptr->is_berserk != 0) {
              SStack_478.damage_amount = fStack_14 * (float)2;
            }
            in_stack_fffffb24 = (char *)&SStack_478;
            SStack_478.attacker = (CDemonActor *)this_ptr;
            SStack_478.wielder = (CDemonActor *)this_ptr;
            fVar30 = 0.4;
            core_xform_cpp_transformVector3x4_FUN_005b5080
                      (&g_GhoulOffsetMinusX,
                       (CMatrix3x4f *)
                       (this_ptr->base).base.model.bone_transform.bone_model_matrices
                       [g_GhoulIndices[1]].m,&CStack_248);
            pCVar28 = &CStack_290;
            CStack_290.x = CStack_248.x;
            *(uint *)((int)&CStack_290 + (uint)bVar22 * -8 + 4) =
                 *(uint *)((int)&CStack_248 + (uint)bVar22 * -8 + 4);
            *(uint *)((int)&CStack_290 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
                 *(uint *)((int)&CStack_248 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
            core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                      ((CDemonActor *)this_ptr,pCVar28,&CStack_f8);
            pCVar28 = &CStack_284;
            CStack_284.x = CStack_f8.x;
            *(uint *)((int)&CStack_284 + (uint)bVar22 * -8 + 4) =
                 *(uint *)((int)&CStack_f8 + (uint)bVar22 * -8 + 4);
            pCVar9 = this_ptr;
            *(uint *)((int)&CStack_284 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
                 *(uint *)((int)&CStack_f8 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
            iVar7 = core_enemy_cpp_CEnemy_testAttackRadius_FUN_004a0770
                              (&pCVar9->base,pCVar28,fVar30,(SDamageInfo *)in_stack_fffffb24);
            if (iVar7 != 0) {
              in_stack_fffffb24 = "gh-hits?.wav";
              (*((this_ptr->base).base.base.vtable._ub)->playSound)
                        ((CDemonActor *)this_ptr,"gh-hits?.wav");
            }
          }
        }
      }
      break;
    case 0xd:
    case 0xe:
      iVar7 = this_ptr->burp_timer - g_GlobalDeltaTimeInt;
      this_ptr->burp_timer = iVar7;
      if (iVar7 < 1) {
        (*((this_ptr->base).base.base.vtable._ub)->playSound)
                  ((CDemonActor *)this_ptr,"burp[1,2].wav");
        in_stack_fffffb24 = (char *)0x41700000;
        fStack_14 = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(15.0,30.0);
        dVar25 = round((double)(fStack_14 * (float)65536));
        this_ptr->burp_timer = (int)ROUND(dVar25);
      }
      (*(((this_ptr->base).base.base.vtable._ue)->_ue).updateVictim)(&this_ptr->base,delta_time);
      if ((this_ptr->base).victim != (CCharacter *)0x0) {
        in_stack_fffffb24 = (char *)0x0;
        core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                  (&(this_ptr->base).base.model.base,0,1);
      }
    }
    if (((0.0 <= fStack_28) && (this_ptr->flinch_blend_weight <= 0.0)) &&
       ((this_ptr->base).victim != (CCharacter *)0x0)) {
      fVar30 = 0.5235988;
      pCVar27 = (CVector3f *)0x40400000;
      iStack_35c = 0;
      fStack_354 = fStack_28;
      iStack_358 = 0;
      pCVar4 = (this_ptr->base).victim;
      pCVar11 = (*((pCVar4->base).vtable._ub)->getPathMap)(&pCVar4->base);
      core_skeleton_cpp_CDeformableModelInstance_getBoneModelPosition_FUN_00569040
                (&((this_ptr->base).victim)->model,0,&CStack_320);
      CStack_26c.x = CStack_320.x;
      *(uint *)((int)&CStack_26c + (uint)bVar22 * -8 + 4) =
           *(uint *)((int)&CStack_320 + (uint)bVar22 * -8 + 4);
      *(uint *)((int)&CStack_26c + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
           *(uint *)((int)&CStack_320 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                (&((this_ptr->base).victim)->base,&CStack_26c,&CStack_194);
      pCVar28 = &CStack_2c0;
      CStack_2c0.x = CStack_194.x;
      *(uint *)((int)&CStack_2c0 + (uint)bVar22 * -8 + 4) =
           *(uint *)((int)&CStack_194 + (uint)bVar22 * -8 + 4);
      pCVar9 = this_ptr;
      *(uint *)((int)&CStack_2c0 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
           *(uint *)((int)&CStack_194 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
      iVar7 = core_charactr_cpp_CCharacter_walkToPoint_FUN_0042ccf0
                        ((CCharacter *)pCVar9,pCVar28,pCVar11,pCVar27,fVar30,
                         (float)in_stack_fffffb24);
      if (iVar7 != 1) {
        core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                  (&(this_ptr->base).base.model.base,1,1);
        (this_ptr->base).base.turn_angle_accumulator = 0.0;
      }
    }
    goto LAB_004de489;
  }
  EVar3 = (this_ptr->base).base.walk_state;
  if (EVar3 < 2) {
    if (EVar3 == WALK_STATE_WALKING) {
      iVar7 = 1;
    }
    else {
LAB_004dee06:
      iVar7 = 0;
    }
LAB_004de462:
    core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
              (&(this_ptr->base).base.model.base,iVar7,1);
  }
  else {
    if (EVar3 < WALK_STATE_NO_PATH) {
      iVar7 = 0x11;
      goto LAB_004de462;
    }
    if (EVar3 != WALK_STATE_NO_PATH) goto LAB_004dee06;
    core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
              (&(this_ptr->base).base.model.base,0,1);
    engine_console_cpp_CConsole_printf_FUN_00445430
              (g_CConsolePtr,"%s confused while walking to scriptDest!\n");
  }
  (this_ptr->base).base.model.accumulated_root_motion.z = 0.0;
  (this_ptr->base).base.model.accumulated_root_motion.y =
       (this_ptr->base).base.model.accumulated_root_motion.z;
  (this_ptr->base).base.model.accumulated_root_motion.x =
       (this_ptr->base).base.model.accumulated_root_motion.y;
LAB_004de489:
  if (0.0 < (this_ptr->base).attack_cooldown) {
    (this_ptr->base).attack_cooldown = (this_ptr->base).attack_cooldown - delta_time;
  }
  core_charactr_cpp_CCharacter_preProcess_FUN_0042e160((CCharacter *)this_ptr);
  iVar7 = core_charactr_cpp_CCharacter_needsPhysicsUpdate_FUN_0042e120((CCharacter *)this_ptr);
  if (iVar7 != 0) {
    pCVar4 = (this_ptr->base).victim;
    if ((pCVar4 != (CCharacter *)0x0) &&
       (pCVar9 = (CGhoul *)(*(((pCVar4->base).vtable._uc)->_uc).getGrabber)(pCVar4),
       pCVar9 == this_ptr)) {
      core_setcolid_cpp_CDemonSet_ignore_FUN_00559250
                (g_CDemonSetPtr,&((this_ptr->base).victim)->base);
    }
    core_charactr_cpp_CCharacter_applyGravity_FUN_0042d700((CCharacter *)this_ptr,delta_time);
    fStack_134 = (this_ptr->base).base.velocity.x * delta_time;
    afStack_130[0] = (this_ptr->base).base.velocity.y * delta_time;
    afStack_130[1] = (this_ptr->base).base.velocity.z * delta_time;
    fStack_1dc = fStack_134;
    afStack_1d8[(uint)bVar22 * -2] = afStack_130[(uint)bVar22 * -2];
    afStack_1d8[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
         afStack_130[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1];
    pCVar28 = &(this_ptr->base).base.position_delta;
    afStack_1d8[2] = fStack_1dc + pCVar28->x;
    afStack_1d8[3] = afStack_1d8[0] + (this_ptr->base).base.position_delta.y;
    fStack_1c8 = afStack_1d8[1] + (this_ptr->base).base.position_delta.z;
    fStack_ec = afStack_1d8[2];
    afStack_e8[(uint)bVar22 * -2] = afStack_1d8[(uint)bVar22 * -2 + 3];
    afStack_e8[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
         afStack_1d8[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 4];
    pCVar27 = &(this_ptr->base).base.model.accumulated_root_motion;
    fStack_1c4 = fStack_ec + pCVar27->x;
    fStack_1c0 = afStack_e8[0] + (this_ptr->base).base.model.accumulated_root_motion.y;
    fStack_1bc = afStack_e8[1] + (this_ptr->base).base.model.accumulated_root_motion.z;
    CStack_230.x = fStack_1c4;
    *(float *)((int)&CStack_230 + (uint)bVar22 * -8 + 4) = afStack_1d8[(uint)bVar22 * -2 + 6];
    *(float *)((int)&CStack_230 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
         afStack_1d8[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 7];
    (this_ptr->base).base.position_delta.z = 0.0;
    (this_ptr->base).base.position_delta.y = (this_ptr->base).base.position_delta.z;
    pCVar28->x = (this_ptr->base).base.position_delta.y;
    (this_ptr->base).base.model.accumulated_root_motion.z = 0.0;
    fVar30 = (this_ptr->base).base.model.accumulated_root_motion.z;
    (this_ptr->base).base.model.accumulated_root_motion.y = fVar30;
    pCVar27->x = fVar30;
    core_charactr_cpp_CCharacter_moveAndCollide_FUN_0042d750((CCharacter *)this_ptr,&CStack_230);
  }
  pCVar1 = &(this_ptr->base).base.model;
  core_skeleton_cpp_CDeformableModelInstance_updateAnimation_FUN_005675a0(pCVar1);
  dStack_b8 = (double)this_ptr->flinch_blend_weight;
  if (0.0 < dStack_b8) {
    fStack_6c = core_motion_cpp_CMotionController_markerPositionToFrame_FUN_00525110
                          (&pCVar1->base,this_ptr->flinch_motion_index,
                           1.0 - this_ptr->flinch_blend_weight);
    fVar30 = 1.0 - this_ptr->flinch_blend_weight;
    fStack_68 = 1.0 - fVar30 * fVar30 * fVar30;
    fStack_14 = fStack_6c;
    core_skeleton_cpp_CDeformableModelInstance_blendMotion_FUN_00568100
              (pCVar1,this_ptr->flinch_motion_index,fStack_6c,fStack_68,g_GhoulIndices[9],
               core_skeleton_cpp_blendWeightCallback_FUN_00567360);
    fVar30 = this_ptr->flinch_blend_weight - delta_time / 0.7f;
    this_ptr->flinch_blend_weight = fVar30;
    if (fVar30 < 0.0) {
      this_ptr->flinch_blend_weight = 0.0;
    }
  }
  core_charactr_cpp_CCharacter_applyGestureLookAt_FUN_00433e80((CCharacter *)this_ptr,delta_time);
  if (((float)0.01 < ABS((this_ptr->base).base.turn_angle_accumulator)) ||
     (fVar30 = (this_ptr->base).base.position_delta.y,
     fVar26 = (this_ptr->base).base.position_delta.x, fVar2 = (this_ptr->base).base.position_delta.z
     , (float)0.01 < SQRT(fVar2 * fVar2 + fVar26 * fVar26 + fVar30 * fVar30))) {
    iVar7 = core_sound_cpp_CSound_isSoundPlaying_FUN_0057d9c0
                      (g_CSound_PTR_006236b8,this_ptr->sfx_handle);
    if (iVar7 == 0) {
      _sprintf(&stack0xfffffb24,"ghoul-walk-?.wav *%f",(double)(this_ptr->base).speed);
      uVar14 = (*((this_ptr->base).base.base.vtable._ub)->playAmbientSound)
                         ((CDemonActor *)this_ptr,&stack0xfffffb24);
      this_ptr->sfx_handle = uVar14;
    }
  }
  else {
    core_sound_cpp_CSound_killSound_FUN_0057d9d0(g_CSound_PTR_006236b8,this_ptr->sfx_handle);
  }
  if ((this_ptr->base).pool_me == 0) {
    iVar7 = this_ptr->part_indices[9];
    if ((this_ptr->base).base.model.part_data.visibility_flags[iVar7] == 0) {
      fVar30 = 0.5;
      iVar10 = g_GhoulIndices[10];
    }
    else {
      core_charactr_cpp_CCharacter_spawnGoreAtBone_FUN_00430a90
                ((CCharacter *)this_ptr,this_ptr->part_indices[0],g_GhoulIndices[5],0.2);
      if ((this_ptr->base).base.model.part_data.visibility_flags[this_ptr->part_indices[0]] != 0) {
        core_charactr_cpp_CCharacter_spawnGoreAtBone_FUN_00430a90
                  ((CCharacter *)this_ptr,this_ptr->part_indices[1],g_GhoulIndices[3],0.2);
      }
      core_charactr_cpp_CCharacter_spawnGoreAtBone_FUN_00430a90
                ((CCharacter *)this_ptr,this_ptr->part_indices[2],g_GhoulIndices[6],0.2);
      if ((this_ptr->base).base.model.part_data.visibility_flags[this_ptr->part_indices[2]] != 0) {
        core_charactr_cpp_CCharacter_spawnGoreAtBone_FUN_00430a90
                  ((CCharacter *)this_ptr,this_ptr->part_indices[3],g_GhoulIndices[4],0.2);
      }
      fVar30 = 0.7;
      iVar7 = this_ptr->part_indices[10];
      iVar10 = g_GhoulIndices[0];
    }
    core_charactr_cpp_CCharacter_spawnBloodAtBone_FUN_00430b60
              ((CCharacter *)this_ptr,iVar7,iVar10,fVar30);
    core_charactr_cpp_CCharacter_processDamageDecals_FUN_00430960((CCharacter *)this_ptr);
  }
  if ((this_ptr->dark_waypoint != (CDemonActor *)0x0) && (iStack_34 == 0x11)) {
    fStack_278 = (this_ptr->base).base.base.location.position.x - (this_ptr->prev_position).x;
    afStack_274[0] = (this_ptr->base).base.base.location.position.y - (this_ptr->prev_position).y;
    afStack_274[1] = (this_ptr->base).base.base.location.position.z - (this_ptr->prev_position).z;
    fStack_164 = fStack_278;
    afStack_160[(uint)bVar22 * -2] = afStack_274[(uint)bVar22 * -2];
    afStack_160[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
         afStack_274[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1];
    if (delta_time * (float)0.5 <=
        SQRT(afStack_160[1] * afStack_160[1] + fStack_164 * fStack_164)) {
      this_ptr->stuck_timer = 1.0;
    }
    else {
      fVar30 = this_ptr->stuck_timer - delta_time;
      this_ptr->stuck_timer = fVar30;
      if (fVar30 < 0.0) {
        this_ptr->heal_timer = 30.0;
        this_ptr->dark_waypoint = (CDemonActor *)0x0;
        this_ptr->is_berserk = 0;
      }
    }
  }
  pCVar15 = &(this_ptr->base).base.base.location;
  if ((CLocation *)&this_ptr->prev_position == pCVar15) {
    return;
  }
  (this_ptr->prev_position).x = (pCVar15->position).x;
  (this_ptr->prev_position).y = (this_ptr->base).base.base.location.position.y;
  (this_ptr->prev_position).z = (this_ptr->base).base.base.location.position.z;
  return;
}
