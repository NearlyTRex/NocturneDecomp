// Name: core_ghoul.cpp_CGhoul_process_FUN_004c6eb0
// Address: 004c6eb0
// Address Range: [[004c6eb0, 004c8c89]]
// Convention: __cdecl
// Signature: void __cdecl core_ghoul_cpp_CGhoul_process_FUN_004c6eb0(CGhoul *this_ptr,float delta_time)

#include "nocturne.h"

void __cdecl core_ghoul_cpp_CGhoul_process_FUN_004c6eb0(CGhoul *this_ptr,float delta_time)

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
  float afStackY_135c [921];
  CGore *this_ptr_00;
  float fVar26;
  CVector3f *pCVar27;
  char *in_stack_fffffb28;
  CGhoul *in_stack_fffffb2c;
  CVector3f *pCVar28;
  EBloodType EVar29;
  float fVar30;
  CGhoul *in_stack_fffffb34;
  SDamageInfo SStack_478;
  SDamageInfo SStack_43c;
  SDamageInfo SStack_400;
  char acStack_3c4 [32];
  CBoundingBox3D CStack_3a4;
  float fStack_38c;
  float fStack_388;
  float fStack_37c;
  float fStack_374;
  float afStack_370 [4];
  float fStack_360;
  CVector3f CStack_35c;
  float fStack_350;
  float afStack_34c [4];
  float fStack_33c;
  CVector3f CStack_338;
  CVector3f CStack_32c;
  CVector3f CStack_320;
  CVector3f CStack_314;
  float fStack_308;
  float afStack_304 [2];
  CVector3f CStack_2fc;
  CVector3f CStack_2f0;
  float fStack_2e4;
  float afStack_2e0 [4];
  float fStack_2d0;
  int iStack_2cc;
  int iStack_2c8;
  float fStack_2c4;
  CVector3f CStack_2c0;
  CVector3f CStack_2b4;
  float fStack_2a8;
  float afStack_2a4 [5];
  CVector3f CStack_290;
  CVector3f CStack_284;
  CVector3f CStack_278;
  CVector3f CStack_26c;
  CVector3f CStack_260;
  CVector3f CStack_254;
  float fStack_248;
  float afStack_244 [2];
  CVector3f CStack_23c;
  float fStack_230;
  float afStack_22c [2];
  CVector3f CStack_224;
  CVector3f CStack_218;
  CVector3f CStack_20c;
  float fStack_200;
  float afStack_1fc [4];
  float fStack_1ec;
  CVector3f CStack_1e8;
  float fStack_1dc;
  float afStack_1d8 [2];
  CVector3f CStack_1d0;
  float fStack_1c4;
  float afStack_1c0 [4];
  float fStack_1b0;
  CVector3f CStack_1ac;
  CVector3f CStack_1a0;
  CVector3f CStack_194;
  CVector3f CStack_188;
  CVector3f CStack_17c;
  CVector3f CStack_170;
  int iStack_164;
  int iStack_160;
  float fStack_15c;
  CVector3f CStack_158;
  CVector3f CStack_14c;
  CVector3f CStack_140;
  float fStack_134;
  float afStack_130 [2];
  CVector3f CStack_128;
  CVector3f CStack_11c;
  CVector3f CStack_110;
  float fStack_104;
  float afStack_100 [2];
  CVector3f CStack_f8;
  CVector3f CStack_ec;
  CVector3f CStack_e0;
  CVector3f CStack_d4;
  double dStack_c8;
  double dStack_c0;
  double dStack_b8;
  double dStack_b0;
  double dStack_a8;
  int iStack_98;
  float fStack_94;
  float fStack_90;
  float fStack_8c;
  int iStack_84;
  int iStack_7c;
  float fStack_78;
  float fStack_74;
  int iStack_70;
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
  iVar7 = (*(((this_ptr->base).base.base.vtable._ue)->_ue).randomize)(&this_ptr->base);
  if (iVar7 == 0) {
    return;
  }
  (this_ptr->base).base.model.accumulated_root_motion.z = 0.0;
  (this_ptr->base).base.model.accumulated_root_motion.y =
       (this_ptr->base).base.model.accumulated_root_motion.z;
  (this_ptr->base).base.model.accumulated_root_motion.x =
       (this_ptr->base).base.model.accumulated_root_motion.y;
  fStack_94 = delta_time * (this_ptr->base).speed;
  pCStack_18 = (CPathMap *)&(this_ptr->base).base.model;
switchD_004c795a_caseD_e:
  if (0.0 < fStack_94) {
    iVar7 = core_motion_cpp_CMotionController_advance_FUN_004fbb70
                      ((CMotionController *)pCStack_18,&fStack_94);
    switch(iVar7) {
    case 5:
      pCVar4 = (this_ptr->base).victim;
      iStack_1c = 1;
      if ((pCVar4 != (CCharacter *)0x0) &&
         (EVar12 = (*(((pCVar4->base).vtable._uc)->_uc).getDeathState)(pCVar4),
         EVar12 == DEATH_STATE_ALIVE)) {
        in_stack_fffffb28 = (char *)(this_ptr->base).victim;
        pCVar13 = (**(code **)((int)(&((UOrientationVector *)
                                      ((CPathMap *)in_stack_fffffb28)->height_cache)->vec)[0x18].y +
                              0xf4))((CCharacter *)in_stack_fffffb28);
        if (pCVar13 == (CDemonActor *)0x0) {
          in_stack_fffffb2c = (CGhoul *)0x0;
          pCVar4 = (this_ptr->base).victim;
          in_stack_fffffb28 = (char *)this_ptr;
          iVar7 = (*(((pCVar4->base).vtable._uc)->_uc).canBeGrabbed)
                            (pCVar4,(CDemonActor *)this_ptr,0);
          if (iVar7 != 0) {
            fStack_64 = 2.5f;
            CStack_20c.x = 0.0;
            CStack_20c.y = 0.0;
            CStack_20c.z = 2.5f;
            in_stack_fffffb34 = this_ptr;
            core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                      ((CDemonActor *)this_ptr,&CStack_20c,&CStack_1e8);
            fStack_2a8 = CStack_1e8.x;
            afStack_2a4[(uint)bVar22 * -2] = *(float *)((int)&CStack_1e8 + (uint)bVar22 * -8 + 4);
            afStack_2a4[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
                 *(float *)((int)&CStack_1e8 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
            pCVar4 = (this_ptr->base).victim;
            fVar30 = fStack_2a8 - (pCVar4->base).location.position.x;
            fVar26 = afStack_2a4[1] - (pCVar4->base).location.position.z;
            if (1.0 < SQRT(fVar26 * fVar26 + fVar30 * fVar30)) {
              iStack_1c = 0;
            }
            pCVar4 = (this_ptr->base).victim;
            if (ABS(afStack_2a4[0] - (pCVar4->base).location.position.y) <= (float)4
               ) {
              if (iStack_1c != 0) {
                in_stack_fffffb2c = (CGhoul *)0x4c7491;
                in_stack_fffffb34 = this_ptr;
                iVar7 = (*(((pCVar4->base).vtable._uc)->_uc).getGrabbed)
                                  (pCVar4,(CDemonActor *)this_ptr,0);
                if (iVar7 == 0) goto LAB_004c737a;
              }
              if (iStack_1c != 0) break;
            }
          }
        }
      }
LAB_004c737a:
      core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                ((CMotionController *)pCStack_18,1,1);
      break;
    default:
      core_charactr_cpp_CCharacter_processMotion_FUN_00433fb0((CCharacter *)this_ptr,iVar7);
      break;
    case 10:
      pCVar4 = (this_ptr->base).victim;
      if (pCVar4 == (CCharacter *)0x0) {
        core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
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
            core_charactr_cpp_SDamageInfo_ctor_FUN_0042abb0(&SStack_478);
            SStack_478.damage_amount =
                 core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(15.0,25.0);
            fStack_14 = SStack_478.damage_amount;
            core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bf0
                      (&((this_ptr->base).victim)->base,&CStack_14c,&CStack_d4);
            fStack_2e4 = CStack_d4.x;
            afStack_2e0[(uint)bVar22 * -2] = *(float *)((int)&CStack_d4 + (uint)bVar22 * -8 + 4);
            afStack_2e0[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
                 *(float *)((int)&CStack_d4 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
            if (&SStack_478.impact_direction != (CVector3f *)&fStack_2e4) {
              SStack_478.impact_direction.x = fStack_2e4;
              SStack_478.impact_direction.y = afStack_2e0[0];
              SStack_478.impact_direction.z = afStack_2e0[1];
            }
            SStack_478.attacker = (CDemonActor *)this_ptr;
            SStack_478.wielder = (CDemonActor *)this_ptr;
            pCVar4 = (this_ptr->base).victim;
            (*(((pCVar4->base).vtable._uc)->_uc).processDamage)(pCVar4,&SStack_478);
            dStack_c8 = (double)SStack_478.damage_amount;
            if (0.0 < dStack_c8) {
              in_stack_fffffb34 = (CGhoul *)0x0;
              EVar29 = 0x4c763f;
              dVar25 = round
                                 (dStack_c8 * 2.5 * 0.25);
              iStack_84 = (int)ROUND(dVar25);
              core_gore_cpp_CGore_spawnBloodBurst_FUN_004ce9c0
                        (g_CGorePtr,&CStack_14c,(CVector3f *)0x0,iStack_84,EVar29);
            }
            pCVar4 = (this_ptr->base).victim;
            if (pCVar4->hit_points <= 0.0) {
              (*(((pCVar4->base).vtable._uc)->_uc).releaseFromGrab)(pCVar4);
              in_stack_fffffb34 = (CGhoul *)0x1;
              core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                        ((CMotionController *)pCStack_18,1,1);
            }
            in_stack_fffffb28 = (char *)0x4c76a2;
            in_stack_fffffb2c = this_ptr;
            (*((this_ptr->base).base.base.vtable._ub)->playSound)
                      ((CDemonActor *)this_ptr,"ghoul-eat-?.wav");
          }
          else {
            pCVar4 = (this_ptr->base).victim;
            (*(((pCVar4->base).vtable._uc)->_uc).releaseFromGrab)(pCVar4);
            in_stack_fffffb2c = (CGhoul *)0x1;
            in_stack_fffffb28 = (char *)pCStack_18;
            core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                      ((CMotionController *)pCStack_18,1,1);
          }
        }
        else {
          in_stack_fffffb28 = (char *)0x1;
          core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                    ((CMotionController *)pCStack_18,1,1);
        }
      }
      break;
    case 0xb:
    case 0xc:
      core_skeleton_cpp_CDeformableModelInstance_updateAnimation_FUN_0054c130
                ((CDeformableModelInstance *)pCStack_18);
      iVar10 = g_GhoulIndices[1];
      if (iVar7 == 0xc) {
        iVar10 = g_GhoulIndices[2];
      }
      core_skeleton_cpp_CDeformableModelInstance_getBoneModelPosition_FUN_0054dbd0
                ((CDeformableModelInstance *)pCStack_18,iVar10,&CStack_188);
      pCVar28 = &CStack_110;
      CStack_110.x = CStack_188.x;
      *(uint *)((int)&CStack_110 + (uint)bVar22 * -8 + 4) =
           *(uint *)((int)&CStack_188 + (uint)bVar22 * -8 + 4);
      *(uint *)((int)&CStack_110 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
           *(uint *)((int)&CStack_188 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                ((CDemonActor *)this_ptr,pCVar28,&CStack_ec);
      fVar26 = 12.0;
      fVar30 = 8.0;
      CStack_1ac.x = CStack_ec.x;
      *(uint *)((int)&CStack_1ac + (uint)bVar22 * -8 + 4) =
           *(uint *)((int)&CStack_ec + (uint)bVar22 * -8 + 4);
      *(uint *)((int)&CStack_1ac + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
           *(uint *)((int)&CStack_ec + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
      fStack_14 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(fVar30,fVar26);
      EVar29 = 0x4c7756;
      dVar25 = round((double)(fStack_14 * (float)0.25));
      iStack_70 = (int)ROUND(dVar25);
      core_gore_cpp_CGore_spawnBloodBurst_FUN_004ce9c0
                (g_CGorePtr,&CStack_1ac,(CVector3f *)0x0,iStack_70,EVar29);
      (*((this_ptr->base).base.base.vtable._ub)->playSound)
                ((CDemonActor *)this_ptr,"ghoul-dig-?.wav @1.3");
      break;
    case 0xd:
      core_skeleton_cpp_CDeformableModelInstance_updateAnimation_FUN_0054c130
                ((CDeformableModelInstance *)pCStack_18);
      core_skeleton_cpp_CDeformableModelInstance_getBoneModelPosition_FUN_0054dbd0
                ((CDeformableModelInstance *)pCStack_18,g_GhoulIndices[0],&CStack_26c);
      pCVar28 = &CStack_35c;
      CStack_35c.x = CStack_26c.x;
      *(uint *)((int)&CStack_35c + (uint)bVar22 * -8 + 4) =
           *(uint *)((int)&CStack_26c + (uint)bVar22 * -8 + 4);
      *(uint *)((int)&CStack_35c + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
           *(uint *)((int)&CStack_26c + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                ((CDemonActor *)this_ptr,pCVar28,&CStack_338);
      fVar26 = 12.0;
      fVar30 = 8.0;
      CStack_140.x = CStack_338.x;
      *(uint *)((int)&CStack_140 + (uint)bVar22 * -8 + 4) =
           *(uint *)((int)&CStack_338 + (uint)bVar22 * -8 + 4);
      *(uint *)((int)&CStack_140 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
           *(uint *)((int)&CStack_338 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
      fStack_14 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(fVar30,fVar26);
      EVar29 = 0x4c780a;
      dVar25 = round((double)(fStack_14 * (float)0.25));
      iStack_7c = (int)ROUND(dVar25);
      core_gore_cpp_CGore_spawnBloodBurst_FUN_004ce9c0
                (g_CGorePtr,&CStack_140,(CVector3f *)0x0,iStack_7c,EVar29);
      (*((this_ptr->base).base.base.vtable._ub)->playSound)
                ((CDemonActor *)this_ptr,"ghoul-eat-?.wav @1.3");
      break;
    case 0xe:
    case 0x11:
    case 0x12:
      break;
    case 0x10:
      core_skeleton_cpp_CDeformableModelInstance_updateAnimation_FUN_0054c130
                ((CDeformableModelInstance *)pCStack_18);
      core_skeleton_cpp_CDeformableModelInstance_getBoneModelPosition_FUN_0054dbd0
                ((CDeformableModelInstance *)pCStack_18,g_GhoulIndices[0],&CStack_2fc);
      pCVar28 = &CStack_320;
      CStack_320.x = CStack_2fc.x;
      *(uint *)((int)&CStack_320 + (uint)bVar22 * -8 + 4) =
           *(uint *)((int)&CStack_2fc + (uint)bVar22 * -8 + 4);
      *(uint *)((int)&CStack_320 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
           *(uint *)((int)&CStack_2fc + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                ((CDemonActor *)this_ptr,pCVar28,&CStack_2f0);
      fVar26 = 12.0;
      fVar30 = 8.0;
      CStack_32c.x = CStack_2f0.x;
      *(uint *)((int)&CStack_32c + (uint)bVar22 * -8 + 4) =
           *(uint *)((int)&CStack_2f0 + (uint)bVar22 * -8 + 4);
      *(uint *)((int)&CStack_32c + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
           *(uint *)((int)&CStack_2f0 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
      fStack_14 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(fVar30,fVar26);
      EVar29 = 0x4c78bd;
      dVar25 = round((double)(fStack_14 * (float)0.25));
      iStack_98 = (int)ROUND(dVar25);
      core_gore_cpp_CGore_spawnBloodBurst_FUN_004ce9c0
                (g_CGorePtr,&CStack_32c,(CVector3f *)0x0,iStack_98,EVar29);
      iVar7 = core_actor_cpp_randomChance_FUN_0040cf40(0.5);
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
    goto switchD_004c795a_caseD_e;
  }
  fStack_14 = core_motion_cpp_CMotionController_getStateBlendWeight_FUN_004fc350
                        ((CMotionController *)pCStack_18,1);
  fVar30 = (this_ptr->base).speed;
  dStack_a8 = (double)delta_time;
  (this_ptr->base).base.walk_step_speed =
       fStack_14 * (float)3 * delta_time * (this_ptr->base).speed;
  core_charactr_cpp_CCharacter_updateTurnSpeed_FUN_00434850
            ((CCharacter *)this_ptr,delta_time * fVar30);
  pSVar8 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_004fc070
                     ((CMotionController *)pCStack_18);
  iStack_34 = pSVar8->state_index;
  if (iStack_34 == 0x11) {
    fVar30 = (this_ptr->base).speed;
    fVar23 = (float10)8;
    (this_ptr->base).base.turn_speed = (this_ptr->base).base.turn_speed * (float)4;
    (this_ptr->base).base.walk_step_speed = (float)((float10)dStack_a8 * fVar23 * (float10)fVar30);
  }
  iVar7 = core_charactr_cpp_CCharacter_processWalking_FUN_00431660
                    ((CCharacter *)this_ptr,delta_time);
  if (iVar7 == 0) {
    fStack_28 = -1.0;
    pCVar11 = (CPathMap *)&(this_ptr->base).base.model;
    pSVar8 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_004fc070
                       ((CMotionController *)pCVar11);
    switch(pSVar8->state_index) {
    case 0:
      if (this_ptr->stun_timer <= 0.0) {
        pCVar13 = this_ptr->dark_waypoint;
        if (pCVar13 == (CDemonActor *)0x0) {
          iVar7 = core_enemy_cpp_CEnemy_updatePatrol_FUN_00489ff0(&this_ptr->base,delta_time);
          if (iVar7 != 0) goto LAB_004c7fd6;
          (*(((this_ptr->base).base.base.vtable._ue)->_ue).updateVictim)(&this_ptr->base,delta_time)
          ;
          if ((this_ptr->base).victim != (CCharacter *)0x0) {
            core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                      (&(this_ptr->base).base.model.base,1,1);
            iVar7 = sound_sndmain_cpp_isSfxPlaying_FUN_00556700(this_ptr->sfx_handles[0]);
            if (iVar7 != 0) {
              in_stack_fffffb28 = (char *)0x4c8044;
              iVar7 = sound_sndmain_cpp_isSfxPlaying_FUN_00556700(this_ptr->sfx_handles[1]);
              if (iVar7 != 0) break;
            }
            in_stack_fffffb28 = (char *)this_ptr;
            uVar14 = (*((this_ptr->base).base.base.vtable._ub)->playSound)
                               ((CDemonActor *)this_ptr,"ghoul-alert-?.wav");
            this_ptr->sfx_handles[0] = uVar14;
          }
        }
        else {
          fStack_230 = (pCVar13->location).position.x -
                       (this_ptr->base).base.base.location.position.x;
          afStack_22c[0] =
               (pCVar13->location).position.y - (this_ptr->base).base.base.location.position.y;
          afStack_22c[1] =
               (pCVar13->location).position.z - (this_ptr->base).base.base.location.position.z;
          fStack_350 = fStack_230;
          afStack_34c[(uint)bVar22 * -2] = afStack_22c[(uint)bVar22 * -2];
          afStack_34c[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
               afStack_22c[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1];
          afStack_34c[2] = fStack_350;
          afStack_34c[(uint)bVar22 * -2 + 3] = afStack_34c[(uint)bVar22 * -2];
          afStack_34c[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 4] =
               afStack_34c[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1];
          fStack_90 = fStack_33c * fStack_33c +
                      afStack_34c[2] * afStack_34c[2] + afStack_34c[3] * afStack_34c[3];
          if (SQRT(fStack_90) < (float)4) {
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
        core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                  (&(this_ptr->base).base.model.base,0x11,1);
      }
      if (0.0 < this_ptr->stun_timer) {
        this_ptr->stun_timer = this_ptr->stun_timer - delta_time;
        core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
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
        EVar12 = (*(((g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->base).base.vtable._uc)->_uc).
                   getDeathState)(&g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->base);
        pCVar6 = g_CGamePtr;
        if (EVar12 == DEATH_STATE_ALIVE) {
          (*(((this_ptr->base).base.base.vtable._ue)->_ue).updateVictim)(&this_ptr->base,delta_time)
          ;
          pCVar4 = (this_ptr->base).victim;
          if (pCVar4 == (CCharacter *)0x0) {
            in_stack_fffffb28 = (char *)0x4c8279;
            iVar7 = core_enemy_cpp_CEnemy_updatePatrol_FUN_00489ff0(&this_ptr->base,delta_time);
            if (iVar7 == 0) {
              in_stack_fffffb28 = (char *)&(this_ptr->base).base.model;
              core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                        ((CMotionController *)in_stack_fffffb28,0,1);
            }
          }
          else {
            fStack_248 = (pCVar4->base).location.position.x -
                         (this_ptr->base).base.base.location.position.x;
            afStack_244[0] =
                 (pCVar4->base).location.position.y - (this_ptr->base).base.base.location.position.y
            ;
            afStack_244[1] =
                 (pCVar4->base).location.position.z - (this_ptr->base).base.base.location.position.z
            ;
            fStack_308 = fStack_248;
            afStack_304[(uint)bVar22 * -2] = afStack_244[(uint)bVar22 * -2];
            afStack_304[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
                 afStack_244[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1];
            afStack_304[0] = 0.0;
            if ((((this_ptr->base).base.hit_points < (float)25) &&
                (0 < (int)uStack_24)) && (this_ptr->dark_waypoint == (CDemonActor *)0x0)) {
              core_ghoul_cpp_CGhoul_findDarkWayPoint_FUN_004c6c80(this_ptr,delta_time);
            }
            pCVar13 = this_ptr->dark_waypoint;
            pCVar1 = &(this_ptr->base).base.model;
            if (pCVar13 == (CDemonActor *)0x0) {
              fVar30 = 0.17453292;
              pCVar28 = (CVector3f *)0x3f800000;
              iStack_164 = 0;
              fStack_15c = 2.5f;
              iStack_160 = 0;
              pCVar4 = (this_ptr->base).victim;
              in_stack_fffffb28 = (char *)(*((pCVar4->base).vtable._ub)->getPathMap)(&pCVar4->base);
              iVar7 = core_charactr_cpp_CCharacter_walkToPoint_FUN_0042b9e0
                                ((CCharacter *)this_ptr,
                                 &(((this_ptr->base).victim)->base).location.position,
                                 (CPathMap *)in_stack_fffffb28,pCVar28,fVar30,
                                 (float)in_stack_fffffb34);
              if (iVar7 < 0) {
                in_stack_fffffb28 = (char *)0x4c8491;
                core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0(&pCVar1->base,0,1);
              }
              else if (((0 < iVar7) && (0 < (int)uStack_24)) &&
                      (((this_ptr->base).attack_cooldown <= 0.0 &&
                       ((pCVar4 = (this_ptr->base).victim,
                        pCVar13 = (*(((pCVar4->base).vtable._uc)->_uc).getGrabber)(pCVar4),
                        pCVar13 == (CDemonActor *)0x0 && (this_ptr->flinch_blend_weight <= 0.0))))))
              {
                fStack_44 = SQRT(afStack_304[1] * afStack_304[1] +
                                 fStack_308 * fStack_308 + afStack_304[0] * afStack_304[0]);
                fStack_2c = 0.0;
                fStack_40 = 0.0;
                fStack_48 = 0.0;
                if ((this_ptr->base).base.model.part_data.visibility_flags
                    [this_ptr->part_indices[3]] != 0) {
                  fStack_2c = (1.0 - ABS(fStack_44 - 3.4f) / 3.4f) *
                              (float)0.29999999999999999;
                }
                if ((this_ptr->base).base.model.part_data.visibility_flags
                    [this_ptr->part_indices[1]] != 0) {
                  fStack_40 = (1.0 - ABS(fStack_44 - 2.5f) / 2.5f) *
                              (float)0.40000000000000002;
                }
                pCVar4 = (this_ptr->base).victim;
                fStack_3c = fStack_44;
                iVar7 = (*(((pCVar4->base).vtable._uc)->_uc).canBeGrabbed)
                                  (pCVar4,(CDemonActor *)this_ptr,0);
                if (iVar7 != 0) {
                  fStack_48 = (1.0 - ABS(fStack_3c - 2.5f) / 2.5f) *
                              (float)0.29999999999999999;
                }
                fStack_4c = fStack_2c + fStack_40;
                fStack_54 = fStack_4c + fStack_48;
                if (0.0 < fStack_54) {
                  fStack_50 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(0.0,fStack_54);
                  if (fStack_2c <= fStack_50) {
                    if (fStack_4c <= fStack_50) {
                      iVar7 = 0xb;
                    }
                    else {
                      iVar7 = 0xc;
                    }
                  }
                  else {
                    iVar7 = 2;
                  }
                  fStack_14 = fStack_50;
                  core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                            (&(this_ptr->base).base.model.base,iVar7,1);
                  (this_ptr->base).attack_cooldown = 0.7;
                }
              }
            }
            else {
              fVar30 = 0.0;
              pCVar28 = (CVector3f *)0x40400000;
              in_stack_fffffb28 = (char *)(*((pCVar13->vtable)._ub)->getPathMap)(pCVar13);
              iVar7 = core_charactr_cpp_CCharacter_walkToPoint_FUN_0042b9e0
                                ((CCharacter *)this_ptr,
                                 &(this_ptr->dark_waypoint->location).position,
                                 (CPathMap *)in_stack_fffffb28,pCVar28,fVar30,
                                 (float)in_stack_fffffb34);
              if (0 < iVar7) {
                in_stack_fffffb28 = (char *)0x4c81fb;
                core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0(&pCVar1->base,0,1);
                fStack_14 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(10.0,30.0);
                this_ptr->heal_timer = fStack_14;
              }
              if (iVar7 < 0) {
                this_ptr->heal_timer = 30.0;
                this_ptr->dark_waypoint = (CDemonActor *)0x0;
              }
              if (iStack_34 == 1) {
                in_stack_fffffb28 = (char *)0x4c823b;
                core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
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
                iVar7 = core_actor_cpp_randomChance_FUN_0040cf40(0.5);
                this_ptr->pending_eat_state = (iVar7 == 0) + 0xd;
                g_CGamePtr->player_hit_flag = 1;
              }
              goto LAB_004c84bd;
            }
            this_ptr->pending_eat_state = 0;
          }
          else {
LAB_004c84bd:
            if (this_ptr->pending_eat_state != 0) {
              fStack_38 = 0x40000000;
              if (this_ptr->pending_eat_state == 0xe) {
                fStack_38 = 5.5f;
              }
              in_stack_fffffb28 = (char *)0x3db2b8c2;
              afStack_2a4[4] = fStack_38;
              pCVar27 = (CVector3f *)0x3f000000;
              afStack_2a4[2] = 0.0;
              afStack_2a4[3] = 0.0;
              pCVar11 = (*((g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->base).base.vtable._ub)->
                          getPathMap)((CDemonActor *)g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]);
              core_skeleton_cpp_CDeformableModelInstance_getBoneModelPosition_FUN_0054dbd0
                        (&(g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->base).model,0,&CStack_17c);
              pCVar28 = &CStack_218;
              CStack_218.x = CStack_17c.x;
              *(uint *)((int)&CStack_218 + (uint)bVar22 * -8 + 4) =
                   *(uint *)((int)&CStack_17c + (uint)bVar22 * -8 + 4);
              *(uint *)((int)&CStack_218 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
                   *(uint *)((int)&CStack_17c + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
              core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                        ((CDemonActor *)g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14],pCVar28,
                         &CStack_170);
              pCVar28 = &CStack_290;
              CStack_290.x = CStack_170.x;
              *(uint *)((int)&CStack_290 + (uint)bVar22 * -8 + 4) =
                   *(uint *)((int)&CStack_170 + (uint)bVar22 * -8 + 4);
              pCVar9 = this_ptr;
              *(uint *)((int)&CStack_290 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
                   *(uint *)((int)&CStack_170 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
              iVar7 = core_charactr_cpp_CCharacter_walkToPoint_FUN_0042b9e0
                                ((CCharacter *)pCVar9,pCVar28,pCVar11,pCVar27,
                                 (float)in_stack_fffffb28,(float)in_stack_fffffb2c);
              if (0 < iVar7) {
                in_stack_fffffb28 = (char *)0x4c85b8;
                EVar12 = (*(((g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->base).base.vtable._uc)->
                           _uc).getDeathState)(&g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->base);
                if (EVar12 == DEATH_STATE_DEAD) {
                  in_stack_fffffb28 = (char *)&(this_ptr->base).base.model;
                  core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                            ((CMotionController *)in_stack_fffffb28,this_ptr->pending_eat_state,1);
                  if (this_ptr->pending_eat_state == 0xd) {
                    pCVar5 = (this_ptr->base).base.base.vtable._ub;
                    fStack_14 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(0.5,1.2);
                    in_stack_fffffb28 = (char *)this_ptr;
                    (*pCVar5->playSoundWithDelay)
                              ((CDemonActor *)this_ptr,"ghoul-scream-!-?.wav",fStack_14);
                  }
                }
              }
              break;
            }
          }
          in_stack_fffffb28 = (char *)0x1;
          core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                    (&(this_ptr->base).base.model.base,0,1);
        }
      }
      break;
    case 2:
      pCVar4 = (this_ptr->base).victim;
      if (pCVar4 == (CCharacter *)0x0) {
LAB_004c7fd6:
        core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                  (&(this_ptr->base).base.model.base,1,1);
      }
      else {
        pCVar13 = (*(((pCVar4->base).vtable._uc)->_uc).getGrabber)(pCVar4);
        if (pCVar13 == (CDemonActor *)0x0) {
          in_stack_fffffb28 = (char *)0x3f000000;
          fStack_14 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(0.2,0.5);
          iVar7 = this_ptr->part_indices[3];
          (this_ptr->base).attack_cooldown = fStack_14;
          if ((this_ptr->base).base.model.part_data.visibility_flags[iVar7] != 0) {
            fStack_5c = core_motion_cpp_CMotionController_frameToMarkerPosition_FUN_004fc930
                                  ((CMotionController *)pCVar11);
            dStack_b8 = (double)fStack_5c;
            in_stack_fffffb28 = (char *)pCVar11;
            fStack_14 = fStack_5c;
            if ((fStack_5c <= (float)2) &&
               (fStack_28 = 3.4f, 1.0 <= dStack_b8)) {
              core_charactr_cpp_SDamageInfo_ctor_FUN_0042abb0(&SStack_43c);
              fStack_14 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(7.0,15.0);
              SStack_43c.damage_amount = fStack_14;
              if (this_ptr->is_berserk != 0) {
                SStack_43c.damage_amount = fStack_14 * (float)2;
              }
              in_stack_fffffb28 = (char *)&SStack_43c;
              SStack_43c.attacker = (CDemonActor *)this_ptr;
              SStack_43c.wielder = (CDemonActor *)this_ptr;
              fVar30 = 0.2;
              core_xform_cpp_transformVector3x4_FUN_00583260
                        (&g_GhoulOffsetPlusX,
                         (CMatrix3x4f *)
                         (this_ptr->base).base.model.bone_transform.bone_model_matrices
                         [g_GhoulIndices[2]].m,&CStack_11c);
              pCVar28 = &CStack_254;
              CStack_254.x = CStack_11c.x;
              *(uint *)((int)&CStack_254 + (uint)bVar22 * -8 + 4) =
                   *(uint *)((int)&CStack_11c + (uint)bVar22 * -8 + 4);
              *(uint *)((int)&CStack_254 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
                   *(uint *)((int)&CStack_11c + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
              core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                        ((CDemonActor *)this_ptr,pCVar28,&CStack_128);
              pCVar28 = &CStack_1d0;
              CStack_1d0.x = CStack_128.x;
              *(uint *)((int)&CStack_1d0 + (uint)bVar22 * -8 + 4) =
                   *(uint *)((int)&CStack_128 + (uint)bVar22 * -8 + 4);
              pCVar9 = this_ptr;
              *(uint *)((int)&CStack_1d0 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
                   *(uint *)((int)&CStack_128 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
              iVar7 = core_enemy_cpp_CEnemy_testAttackRadius_FUN_004893f0
                                (&pCVar9->base,pCVar28,fVar30,(SDamageInfo *)in_stack_fffffb28);
              if (iVar7 != 0) {
                in_stack_fffffb28 = "gh-hits?.wav";
                (*((this_ptr->base).base.base.vtable._ub)->playSound)
                          ((CDemonActor *)this_ptr,"gh-hits?.wav");
              }
            }
          }
        }
        else {
          in_stack_fffffb28 = (char *)0x1;
          core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                    ((CMotionController *)pCVar11,1,1);
        }
      }
      break;
    case 10:
      if ((((this_ptr->base).pool_me == 0) && (this_ptr->lives_left < 1)) &&
         ((this_ptr->base).base.base.standing_platform == (CPlatform *)0x0)) {
        core_skeleton_cpp_CDeformableModelInstance_getBoneModelPosition_FUN_0054dbd0
                  ((CDeformableModelInstance *)pCVar11,0,&CStack_2c0);
        pCVar28 = &CStack_194;
        CStack_194.x = CStack_2c0.x;
        *(uint *)((int)&CStack_194 + (uint)bVar22 * -8 + 4) =
             *(uint *)((int)&CStack_2c0 + (uint)bVar22 * -8 + 4);
        *(uint *)((int)&CStack_194 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
             *(uint *)((int)&CStack_2c0 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
        core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                  ((CDemonActor *)this_ptr,pCVar28,&CStack_f8);
        pCVar28 = &CStack_1a0;
        EVar29 = BLOOD_TYPE_RED;
        CStack_1a0.x = CStack_f8.x;
        *(uint *)((int)&CStack_1a0 + (uint)bVar22 * -8 + 4) =
             *(uint *)((int)&CStack_f8 + (uint)bVar22 * -8 + 4);
        this_ptr_00 = g_CGorePtr;
        *(uint *)((int)&CStack_1a0 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
             *(uint *)((int)&CStack_f8 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
        core_gore_cpp_CGore_createBloodPool_FUN_004cec40(this_ptr_00,pCVar28,EVar29);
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
          fStack_14 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(1.0,12.0);
          iVar10 = 0xf;
          iVar7 = 0x4c7be5;
          dVar25 = round((double)(fStack_14 * (float)65536));
          this_ptr->spasm_timer = (int)ROUND(dVar25);
          core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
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
              afStack_2e0[2] =
                   (this_ptr->base).base.base.location.position.x -
                   (pCVar4->base).location.position.x;
              afStack_2e0[3] =
                   (this_ptr->base).base.base.location.position.y -
                   (pCVar4->base).location.position.y;
              fStack_2d0 = (this_ptr->base).base.base.location.position.z -
                           (pCVar4->base).location.position.z;
              afStack_1fc[2] = afStack_2e0[2];
              afStack_1fc[(uint)bVar22 * -2 + 3] = afStack_2e0[(uint)bVar22 * -2 + 3];
              afStack_1fc[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 4] =
                   afStack_2e0[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 4];
              if (afStack_370 + 2 != afStack_1fc + 2) {
                afStack_370[2] = afStack_1fc[2];
                afStack_370[3] = afStack_1fc[3];
                fStack_360 = fStack_1ec;
              }
              fStack_78 = fStack_360 * fStack_360 +
                          afStack_370[2] * afStack_370[2] + afStack_370[3] * afStack_370[3];
              fStack_74 = (float)(((int)fStack_78 >> 1) + g_FastSqrtMagic);
              if (fStack_74 < (float)8) goto LAB_004c7c47;
            }
            if (iStack_58 == 0) break;
          }
          else {
            this_ptr->arise_timer = 0;
          }
LAB_004c7c47:
          fStack_20 = (this_ptr->base).base.collision_cylinder_top;
          if (fStack_20 < (this_ptr->base).base.collision_cylinder_bottom) {
            fStack_20 = (this_ptr->base).base.model.bounding_box.max.y;
          }
          if (fStack_20 < (this_ptr->base).base.collision_cylinder_bottom) {
            fStack_20 = (this_ptr->base).base.collision_cylinder_bottom + (float)0.5;
          }
          iVar7 = 0;
          do {
            fStack_8c = (float)iVar7 * 6.283185f * 0.25f;
            fStack_14 = (float)iVar7;
            core_setcolid_cpp_CDemonSet_init_FUN_0053ebe0(g_CDemonSetPtr);
            core_setcolid_cpp_CDemonSet_ignore_FUN_0053ec10(g_CDemonSetPtr,(CDemonActor *)this_ptr);
            fVar23 = (float10)fcos((float10)fStack_8c);
            fVar24 = (float10)fsin((float10)fStack_8c);
            fStack_30 = core_setcolid_cpp_CDemonSet_testCylinderCollision_FUN_0053de10
                                  (g_CDemonSetPtr,(this_ptr->base).base.base.location.position.x,
                                   (this_ptr->base).base.base.location.position.z,
                                   (float)(fVar24 * (float10)0.050000000000000003),
                                   (float)(fVar23 * (float10)0.050000000000000003),
                                   (this_ptr->base).base.collision_cylinder_radius,
                                   (this_ptr->base).base.base.location.position.y +
                                   (this_ptr->base).base.collision_cylinder_bottom,
                                   (this_ptr->base).base.base.location.position.y + fStack_20);
            fStack_14 = fStack_30;
            core_setcolid_cpp_CDemonSet_init_FUN_0053ebe0(g_CDemonSetPtr);
            if (fStack_30 < 1.0) break;
            iVar7 = iVar7 + 1;
          } while (iVar7 < 4);
          if (iVar7 < 4) {
            this_ptr->arise_timer = 3;
            (this_ptr->base).victim = (CCharacter *)0x0;
          }
          else {
            fStack_14 = (float)(this_ptr->lives_left + 1);
            fStack_14 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40
                                  (10.0,(float)(int)fStack_14 * (float)10);
            (this_ptr->base).base.hit_points = fStack_14;
            core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                      (&(this_ptr->base).base.model.base,0x10,1);
          }
        }
        else {
          iVar7 = iVar7 - g_GlobalDeltaTimeInt;
          this_ptr->arise_timer = iVar7;
          if (iVar7 < 1) {
            fStack_14 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(0.0,30.0);
            in_stack_fffffb28 = (char *)0x4c7c1b;
            dVar25 = round((double)(-fStack_14 * 65536.0f));
            this_ptr->arise_timer = (int)ROUND(dVar25);
          }
        }
      }
      break;
    case 0xb:
      pCVar4 = (this_ptr->base).victim;
      if (pCVar4 == (CCharacter *)0x0) {
LAB_004c887a:
        core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                  ((CMotionController *)pCVar11,1,1);
      }
      else {
        pCVar13 = (*(((pCVar4->base).vtable._uc)->_uc).getGrabber)(pCVar4);
        if (pCVar13 == (CDemonActor *)0x0) {
          fStack_28 = 2.5f;
        }
        else {
          in_stack_fffffb28 = (char *)(this_ptr->base).victim;
          pCVar9 = (CGhoul *)
                   (**(code **)((int)(&((UOrientationVector *)
                                       ((CPathMap *)in_stack_fffffb28)->height_cache)->vec)[0x18].y
                               + 0xf4))((CCharacter *)in_stack_fffffb28);
          if (pCVar9 != this_ptr) {
            in_stack_fffffb28 = (char *)0x1;
            core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                      ((CMotionController *)pCVar11,1,1);
          }
        }
      }
      break;
    case 0xc:
      pCVar4 = (this_ptr->base).victim;
      if ((pCVar4 == (CCharacter *)0x0) ||
         (pCVar13 = (*(((pCVar4->base).vtable._uc)->_uc).getGrabber)(pCVar4),
         pCVar13 != (CDemonActor *)0x0)) goto LAB_004c887a;
      in_stack_fffffb28 = (char *)0x3f000000;
      fStack_14 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(0.2,0.5);
      iVar7 = this_ptr->part_indices[1];
      (this_ptr->base).attack_cooldown = fStack_14;
      if ((this_ptr->base).base.model.part_data.visibility_flags[iVar7] != 0) {
        fStack_60 = core_motion_cpp_CMotionController_frameToMarkerPosition_FUN_004fc930
                              ((CMotionController *)pCVar11);
        dStack_b0 = (double)fStack_60;
        in_stack_fffffb28 = (char *)pCVar11;
        fStack_14 = fStack_60;
        if (fStack_60 <= (float)2) {
          fStack_28 = 2.5f;
          if (1.0 <= dStack_b0) {
            core_charactr_cpp_SDamageInfo_ctor_FUN_0042abb0(&SStack_400);
            fStack_14 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(7.0,15.0);
            SStack_400.damage_amount = fStack_14;
            if (this_ptr->is_berserk != 0) {
              SStack_400.damage_amount = fStack_14 * (float)2;
            }
            in_stack_fffffb28 = (char *)&SStack_400;
            SStack_400.attacker = (CDemonActor *)this_ptr;
            SStack_400.wielder = (CDemonActor *)this_ptr;
            fVar30 = 0.4;
            core_xform_cpp_transformVector3x4_FUN_00583260
                      (&g_GhoulOffsetMinusX,
                       (CMatrix3x4f *)
                       (this_ptr->base).base.model.bone_transform.bone_model_matrices
                       [g_GhoulIndices[1]].m,&CStack_23c);
            pCVar28 = &CStack_284;
            CStack_284.x = CStack_23c.x;
            *(uint *)((int)&CStack_284 + (uint)bVar22 * -8 + 4) =
                 *(uint *)((int)&CStack_23c + (uint)bVar22 * -8 + 4);
            *(uint *)((int)&CStack_284 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
                 *(uint *)((int)&CStack_23c + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
            core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                      ((CDemonActor *)this_ptr,pCVar28,&CStack_e0);
            pCVar28 = &CStack_278;
            CStack_278.x = CStack_e0.x;
            *(uint *)((int)&CStack_278 + (uint)bVar22 * -8 + 4) =
                 *(uint *)((int)&CStack_e0 + (uint)bVar22 * -8 + 4);
            pCVar9 = this_ptr;
            *(uint *)((int)&CStack_278 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
                 *(uint *)((int)&CStack_e0 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
            iVar7 = core_enemy_cpp_CEnemy_testAttackRadius_FUN_004893f0
                              (&pCVar9->base,pCVar28,fVar30,(SDamageInfo *)in_stack_fffffb28);
            if (iVar7 != 0) {
              in_stack_fffffb28 = "gh-hits?.wav";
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
        in_stack_fffffb28 = (char *)0x41700000;
        fStack_14 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(15.0,30.0);
        dVar25 = round((double)(fStack_14 * (float)65536));
        this_ptr->burp_timer = (int)ROUND(dVar25);
      }
      (*(((this_ptr->base).base.base.vtable._ue)->_ue).updateVictim)(&this_ptr->base,delta_time);
      if ((this_ptr->base).victim != (CCharacter *)0x0) {
        in_stack_fffffb28 = (char *)0x0;
        core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                  (&(this_ptr->base).base.model.base,0,1);
      }
    }
    if (((0.0 <= fStack_28) && (this_ptr->flinch_blend_weight <= 0.0)) &&
       ((this_ptr->base).victim != (CCharacter *)0x0)) {
      fVar30 = 0.5235988;
      pCVar27 = (CVector3f *)0x40400000;
      iStack_2cc = 0;
      fStack_2c4 = fStack_28;
      iStack_2c8 = 0;
      pCVar4 = (this_ptr->base).victim;
      pCVar11 = (*((pCVar4->base).vtable._ub)->getPathMap)(&pCVar4->base);
      core_skeleton_cpp_CDeformableModelInstance_getBoneModelPosition_FUN_0054dbd0
                (&((this_ptr->base).victim)->model,0,&CStack_314);
      CStack_260.x = CStack_314.x;
      *(uint *)((int)&CStack_260 + (uint)bVar22 * -8 + 4) =
           *(uint *)((int)&CStack_314 + (uint)bVar22 * -8 + 4);
      *(uint *)((int)&CStack_260 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
           *(uint *)((int)&CStack_314 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                (&((this_ptr->base).victim)->base,&CStack_260,&CStack_158);
      pCVar28 = &CStack_2b4;
      CStack_2b4.x = CStack_158.x;
      *(uint *)((int)&CStack_2b4 + (uint)bVar22 * -8 + 4) =
           *(uint *)((int)&CStack_158 + (uint)bVar22 * -8 + 4);
      pCVar9 = this_ptr;
      *(uint *)((int)&CStack_2b4 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
           *(uint *)((int)&CStack_158 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
      iVar7 = core_charactr_cpp_CCharacter_walkToPoint_FUN_0042b9e0
                        ((CCharacter *)pCVar9,pCVar28,pCVar11,pCVar27,fVar30,
                         (float)in_stack_fffffb28);
      if (iVar7 != 1) {
        core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                  (&(this_ptr->base).base.model.base,1,1);
        (this_ptr->base).base.turn_angle_accumulator = 0.0;
      }
    }
    goto LAB_004c7010;
  }
  EVar3 = (this_ptr->base).base.walk_state;
  if (EVar3 < 2) {
    if (EVar3 == WALK_STATE_WALKING) {
      iVar7 = 1;
    }
    else {
LAB_004c799c:
      iVar7 = 0;
    }
LAB_004c6fe9:
    core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
              (&(this_ptr->base).base.model.base,iVar7,1);
  }
  else {
    if (EVar3 < WALK_STATE_NO_PATH) {
      iVar7 = 0x11;
      goto LAB_004c6fe9;
    }
    if (EVar3 != WALK_STATE_NO_PATH) goto LAB_004c799c;
    core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
              (&(this_ptr->base).base.model.base,0,1);
    engine_console_cpp_CConsole_printf_FUN_00441ff0
              (g_CConsolePtr,"%s confused while walking to scriptDest!\n");
  }
  (this_ptr->base).base.model.accumulated_root_motion.z = 0.0;
  (this_ptr->base).base.model.accumulated_root_motion.y =
       (this_ptr->base).base.model.accumulated_root_motion.z;
  (this_ptr->base).base.model.accumulated_root_motion.x =
       (this_ptr->base).base.model.accumulated_root_motion.y;
LAB_004c7010:
  if (0.0 < (this_ptr->base).attack_cooldown) {
    (this_ptr->base).attack_cooldown = (this_ptr->base).attack_cooldown - delta_time;
  }
  core_charactr_cpp_CCharacter_preProcess_FUN_0042cd30((CCharacter *)this_ptr);
  iVar7 = core_charactr_cpp_CCharacter_needsPhysicsUpdate_FUN_0042ccf0((CCharacter *)this_ptr);
  if (iVar7 != 0) {
    pCVar4 = (this_ptr->base).victim;
    if ((pCVar4 != (CCharacter *)0x0) &&
       (pCVar9 = (CGhoul *)(*(((pCVar4->base).vtable._uc)->_uc).getGrabber)(pCVar4),
       pCVar9 == this_ptr)) {
      core_setcolid_cpp_CDemonSet_ignore_FUN_0053ec10
                (g_CDemonSetPtr,&((this_ptr->base).victim)->base);
    }
    core_charactr_cpp_CCharacter_applyGravity_FUN_0042c1e0((CCharacter *)this_ptr,delta_time);
    fStack_200 = (this_ptr->base).base.velocity.x * delta_time;
    afStack_1fc[0] = (this_ptr->base).base.velocity.y * delta_time;
    afStack_1fc[1] = (this_ptr->base).base.velocity.z * delta_time;
    fStack_104 = fStack_200;
    afStack_100[(uint)bVar22 * -2] = afStack_1fc[(uint)bVar22 * -2];
    afStack_100[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
         afStack_1fc[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1];
    pCVar28 = &(this_ptr->base).base.position_delta;
    fStack_134 = fStack_104 + pCVar28->x;
    afStack_130[0] = afStack_100[0] + (this_ptr->base).base.position_delta.y;
    afStack_130[1] = afStack_100[1] + (this_ptr->base).base.position_delta.z;
    fStack_1c4 = fStack_134;
    afStack_1c0[(uint)bVar22 * -2] = afStack_130[(uint)bVar22 * -2];
    afStack_1c0[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
         afStack_130[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1];
    pCVar27 = &(this_ptr->base).base.model.accumulated_root_motion;
    afStack_1c0[2] = fStack_1c4 + pCVar27->x;
    afStack_1c0[3] = afStack_1c0[0] + (this_ptr->base).base.model.accumulated_root_motion.y;
    fStack_1b0 = afStack_1c0[1] + (this_ptr->base).base.model.accumulated_root_motion.z;
    CStack_224.x = afStack_1c0[2];
    *(float *)((int)&CStack_224 + (uint)bVar22 * -8 + 4) = afStack_1c0[(uint)bVar22 * -2 + 3];
    *(float *)((int)&CStack_224 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
         afStack_1c0[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 4];
    (this_ptr->base).base.position_delta.z = 0.0;
    (this_ptr->base).base.position_delta.y = (this_ptr->base).base.position_delta.z;
    pCVar28->x = (this_ptr->base).base.position_delta.y;
    (this_ptr->base).base.model.accumulated_root_motion.z = 0.0;
    fVar30 = (this_ptr->base).base.model.accumulated_root_motion.z;
    (this_ptr->base).base.model.accumulated_root_motion.y = fVar30;
    pCVar27->x = fVar30;
    core_charactr_cpp_CCharacter_moveAndCollide_FUN_0042c230((CCharacter *)this_ptr,&CStack_224);
  }
  pCVar1 = &(this_ptr->base).base.model;
  core_skeleton_cpp_CDeformableModelInstance_updateAnimation_FUN_0054c130(pCVar1);
  dStack_c0 = (double)this_ptr->flinch_blend_weight;
  if (0.0 < dStack_c0) {
    fStack_6c = core_motion_cpp_CMotionController_markerPositionToFrame_FUN_004fca20
                          (&pCVar1->base,this_ptr->flinch_motion_index,
                           1.0 - this_ptr->flinch_blend_weight);
    fVar30 = 1.0 - this_ptr->flinch_blend_weight;
    fStack_68 = 1.0 - fVar30 * fVar30 * fVar30;
    fStack_14 = fStack_6c;
    core_skeleton_cpp_CDeformableModelInstance_blendMotion_FUN_0054cc90
              (pCVar1,this_ptr->flinch_motion_index,fStack_6c,fStack_68,g_GhoulIndices[9],
               core_skeleton_cpp_blendWeightCallback_FUN_0054bef0);
    fVar30 = this_ptr->flinch_blend_weight - delta_time / 0.7f;
    this_ptr->flinch_blend_weight = fVar30;
    if (fVar30 < 0.0) {
      this_ptr->flinch_blend_weight = 0.0;
    }
  }
  core_charactr_cpp_CCharacter_applyGestureLookAt_FUN_00433350((CCharacter *)this_ptr,delta_time);
  if (((float)0.01 < ABS((this_ptr->base).base.turn_angle_accumulator)) ||
     (fVar30 = (this_ptr->base).base.position_delta.y,
     fVar26 = (this_ptr->base).base.position_delta.x, fVar2 = (this_ptr->base).base.position_delta.z
     , (float)0.01 < SQRT(fVar2 * fVar2 + fVar26 * fVar26 + fVar30 * fVar30))) {
    iVar7 = core_sound_cpp_CSound_isSoundPlaying_FUN_00560af0
                      (g_CSound_PTR_006045f8,this_ptr->sfx_handle);
    if (iVar7 == 0) {
      _sprintf(&stack0xfffffb24,"ghoul-walk-?.wav *%f",(double)(this_ptr->base).speed);
      uVar14 = (*((this_ptr->base).base.base.vtable._ub)->playAmbientSound)
                         ((CDemonActor *)this_ptr,&stack0xfffffb24);
      this_ptr->sfx_handle = uVar14;
    }
  }
  else {
    core_sound_cpp_CSound_killSound_FUN_00560b00(g_CSound_PTR_006045f8,this_ptr->sfx_handle);
  }
  if ((this_ptr->base).pool_me == 0) {
    iVar7 = this_ptr->part_indices[9];
    if ((this_ptr->base).base.model.part_data.visibility_flags[iVar7] == 0) {
      fVar30 = 0.5;
      iVar10 = g_GhoulIndices[10];
    }
    else {
      core_charactr_cpp_CCharacter_spawnGoreAtBone_FUN_0042fdc0
                ((CCharacter *)this_ptr,this_ptr->part_indices[0],g_GhoulIndices[5],0.2);
      if ((this_ptr->base).base.model.part_data.visibility_flags[this_ptr->part_indices[0]] != 0) {
        core_charactr_cpp_CCharacter_spawnGoreAtBone_FUN_0042fdc0
                  ((CCharacter *)this_ptr,this_ptr->part_indices[1],g_GhoulIndices[3],0.2);
      }
      core_charactr_cpp_CCharacter_spawnGoreAtBone_FUN_0042fdc0
                ((CCharacter *)this_ptr,this_ptr->part_indices[2],g_GhoulIndices[6],0.2);
      if ((this_ptr->base).base.model.part_data.visibility_flags[this_ptr->part_indices[2]] != 0) {
        core_charactr_cpp_CCharacter_spawnGoreAtBone_FUN_0042fdc0
                  ((CCharacter *)this_ptr,this_ptr->part_indices[3],g_GhoulIndices[4],0.2);
      }
      fVar30 = 0.7;
      iVar7 = this_ptr->part_indices[10];
      iVar10 = g_GhoulIndices[0];
    }
    core_charactr_cpp_CCharacter_spawnBloodAtBone_FUN_0042fe90
              ((CCharacter *)this_ptr,iVar7,iVar10,fVar30);
    core_charactr_cpp_CCharacter_processDamageDecals_FUN_0042fc90((CCharacter *)this_ptr);
  }
  if ((this_ptr->dark_waypoint != (CDemonActor *)0x0) && (iStack_34 == 0x11)) {
    fStack_1dc = (this_ptr->base).base.base.location.position.x - (this_ptr->prev_position).x;
    afStack_1d8[0] = (this_ptr->base).base.base.location.position.y - (this_ptr->prev_position).y;
    afStack_1d8[1] = (this_ptr->base).base.base.location.position.z - (this_ptr->prev_position).z;
    fStack_374 = fStack_1dc;
    afStack_370[(uint)bVar22 * -2] = afStack_1d8[(uint)bVar22 * -2];
    afStack_370[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
         afStack_1d8[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1];
    if (delta_time * (float)0.5 <=
        SQRT(afStack_370[1] * afStack_370[1] + fStack_374 * fStack_374)) {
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
