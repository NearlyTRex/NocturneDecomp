// Name: core_lightsta.cpp_CLightStaff_fire_FUN_004e1070
// Address: 004e1070
// Address Range: [[004e1070, 004e2027]]
// Convention: __cdecl
// Signature: int __cdecl core_lightsta_cpp_CLightStaff_fire_FUN_004e1070(CLightStaff *this_ptr)

#include "nocturne.h"

/* WARNING: Type propagation algorithm not settling */

int __cdecl core_lightsta_cpp_CLightStaff_fire_FUN_004e1070(CLightStaff *this_ptr)

{
  CDemonActor *pCVar1;
  int iVar2;
  CCharacter *actor_ptr;
  CDemonActor *pCVar3;
  CSkeleton *this_ptr_00;
  CDeformableModelInstance *this_ptr_01;
  CBoundingBox3D *pCVar4;
  uint *puVar5;
  float *pfVar6;
  byte bVar7;
  float afStackY_1270 [974];
  CVector3f *pCVar8;
  CLightStaff *this_ptr_02;
  CDemonSet *this_ptr_03;
  double in_stack_fffffcec;
  ulonglong uVar9;
  float fVar10;
  float fVar11;
  float lifetime;
  float render_alpha;
  SDamageInfo SStack_2fc;
  float fStack_2c0;
  float fStack_2bc;
  CBoundingBox3D aCStack_2b8 [2];
  CVector3f CStack_288;
  CVector3f CStack_27c;
  CVector3f aCStack_270 [2];
  float fStack_258;
  float afStack_254 [2];
  CVector3f CStack_24c;
  CVector3f CStack_240;
  float fStack_22c;
  CVector3f CStack_228;
  CVector3f CStack_21c;
  CVector3f CStack_210;
  CVector3f CStack_204;
  CVector3f aCStack_1f8 [2];
  CVector3f CStack_1e0;
  CVector3f CStack_1d4;
  float fStack_1c8;
  float afStack_1c4 [2];
  CVector3f CStack_1bc;
  CVector3f aCStack_1b0 [2];
  CVector3f CStack_198;
  CVector3f aCStack_18c [3];
  CVector3f CStack_168;
  CVector3f CStack_15c;
  CVector3f CStack_150;
  CVector3f aCStack_144 [2];
  CVector3f CStack_12c;
  CVector3f CStack_120;
  float fStack_114;
  float afStack_110 [4];
  float fStack_100;
  float fStack_e4;
  float afStack_e0 [2];
  CVector3f CStack_d8;
  CVector3f CStack_cc;
  CVector3f aCStack_c0 [2];
  CVector3f CStack_a8;
  CVector3f CStack_9c;
  float fStack_90;
  float afStack_8c [2];
  CVector3f aCStack_84 [3];
  CVector3f CStack_60;
  CVector3f CStack_54;
  CVector3f CStack_48;
  CVector3f CStack_3c;
  CVector3f CStack_30;
  float fStack_24;
  CCharacter *pCStack_20;
  int iStack_18;
  int iStack_14;
  
  bVar7 = 0;
  (*(((this_ptr->base).base.vtable._uc)->_uc).isInvulnerable)((CCharacter *)this_ptr);
  pCVar8 = &CStack_228;
  fStack_22c = CStack_21c.x;
  *(uint *)((int)&CStack_228 + (uint)bVar7 * -8) =
       *(uint *)((int)&CStack_21c + (uint)bVar7 * -8 + 4);
  *(uint *)((int)&CStack_228 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 4) =
       *(uint *)((int)&CStack_21c + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
            ((CDemonActor *)this_ptr,pCVar8,&CStack_27c);
  aCStack_144[0].x = CStack_27c.x;
  *(uint *)((int)aCStack_144 + (uint)bVar7 * -8 + 4) =
       *(uint *)((int)aCStack_270 + (uint)bVar7 * -8 + -8);
  this_ptr_02 = this_ptr;
  *(uint *)((int)aCStack_144 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
       *(uint *)((int)aCStack_270 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + -4);
  iVar2 = core_weapon_cpp_CWeapon_fire_FUN_0057b880(&this_ptr_02->base);
  if (iVar2 != 0) {
    CStack_30.x = 0.0;
    CStack_30.y = 30.0;
    CStack_3c.z = (float)core_actor_cpp_castToClassHash_FUN_0040c840
                                   ((this_ptr->base).carried_by_actor,g_CHeroClassInfo.name_hash);
    iVar2 = 0;
    if ((CDemonActor *)CStack_3c.z != (CDemonActor *)0x0) {
      iStack_18 = 0;
      for (iStack_14 = 0; iStack_14 < g_CDemonSetPtr->threat_count; iStack_14 = iStack_14 + 1) {
        pCVar1 = *(CDemonActor **)((int)g_CDemonSetPtr->threats + iStack_18);
        actor_ptr = (CCharacter *)
                    core_actor_cpp_castToClassHash_FUN_0040c840
                              (pCVar1,g_CCharacterClassInfo.name_hash);
        if (actor_ptr != (CCharacter *)0x0) {
          pCVar3 = core_actor_cpp_castToClassHash_FUN_0040c840
                             ((CDemonActor *)actor_ptr,g_CTVBatClassInfo.name_hash);
          fVar10 = CStack_3c.z;
          if (pCVar3 == (CDemonActor *)0x0) {
            pCVar8 = aCStack_270;
            puVar5 = (uint *)((int)pCVar1 + (uint)bVar7 * -8 + 0x24);
            aCStack_270[0].x = (pCVar1->location).position.x;
            *(uint *)((int)aCStack_270 + (uint)bVar7 * -8 + 4) = *puVar5;
            *(uint *)((int)aCStack_270 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
                 puVar5[(uint)bVar7 * -2 + 1];
            core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bf0
                      ((CDemonActor *)fVar10,pCVar8,&CStack_120);
            CStack_9c.x = CStack_120.x;
            *(uint *)((int)&CStack_9c + (uint)bVar7 * -8 + 4) =
                 *(uint *)((int)&CStack_120 + (uint)bVar7 * -8 + 4);
            *(uint *)((int)&CStack_9c + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
                 *(uint *)((int)&CStack_120 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
            in_stack_fffffcec = (double)CStack_9c.z;
            if ((0.0 < in_stack_fffffcec) && (in_stack_fffffcec <= 30)) {
              core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_00576250
                        (&CStack_9c,&CStack_1e0);
              CStack_12c.x = CStack_1e0.x;
              *(uint *)((int)&CStack_12c + (uint)bVar7 * -8 + 4) =
                   *(uint *)((int)&CStack_1e0 + (uint)bVar7 * -8 + 4);
              *(uint *)((int)&CStack_12c + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
                   *(uint *)((int)&CStack_1e0 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
              if ((-0.7853982f <= CStack_12c.y) &&
                 (((int)CStack_12c.y < 0x3f490fdc &&
                  (pCStack_20 = (CCharacter *)
                                SQRT(CStack_9c.z * CStack_9c.z +
                                     CStack_9c.x * CStack_9c.x + CStack_9c.y * CStack_9c.y),
                  (float)pCStack_20 < CStack_30.y)))) {
                CStack_30.x = (float)actor_ptr;
                CStack_30.y = (float)pCStack_20;
              }
            }
          }
        }
        iStack_18 = iStack_18 + 4;
      }
      if ((CCharacter *)CStack_30.x == (CCharacter *)0x0) {
        CStack_24c.z = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(0.95,1.05);
        CStack_24c.z = CStack_24c.z * (this_ptr->base).bolt_velocity;
        CStack_24c.x = 0.0;
        CStack_24c.y = 0.0;
        core_actor_cpp_CDemonActor_transformVector_FUN_00408b00
                  ((CDemonActor *)this_ptr,&CStack_24c,&CStack_a8);
        fVar11 = 1.05;
        fVar10 = 0.95;
        CStack_1bc.x = CStack_a8.x;
        *(uint *)((int)&CStack_1bc + (uint)bVar7 * -8 + 4) =
             *(uint *)((int)&CStack_a8 + (uint)bVar7 * -8 + 4);
        *(uint *)((int)&CStack_1bc + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
             *(uint *)((int)&CStack_a8 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
        fVar11 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(fVar10,fVar11);
        fVar10 = (this_ptr->base).bolt_velocity;
        CStack_198.x = aCStack_144[0].x;
        *(uint *)((int)&CStack_198 + (uint)bVar7 * -8 + 4) =
             *(uint *)((int)aCStack_144 + (uint)bVar7 * -8 + 4);
        *(uint *)((int)&CStack_198 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
             *(uint *)((int)aCStack_144 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
        CStack_1bc.y = CStack_1bc.y - fVar11 * fVar10;
        fStack_114 = CStack_198.x + CStack_1bc.x;
        afStack_110[1] = CStack_198.z + CStack_1bc.z;
        afStack_110[0] = CStack_198.y + CStack_1bc.y;
        CStack_cc.x = CStack_198.x + CStack_1bc.x;
        *(float *)((int)&CStack_cc + (uint)bVar7 * -8 + 4) = afStack_110[(uint)bVar7 * -2];
        this_ptr_03 = g_CDemonSetPtr;
        *(float *)((int)&CStack_cc + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
             afStack_110[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1];
        core_setcolid_cpp_CDemonSet_init_FUN_0053ebe0(this_ptr_03);
        core_setcolid_cpp_CDemonSet_setRayTypeLaser_FUN_0053ecd0(g_CDemonSetPtr,1,0xff,0xff,0xff);
        core_setcolid_cpp_CDemonSet_skipExactCollisions_FUN_0053ebd0(g_CDemonSetPtr);
        core_setcolid_cpp_CDemonSet_ignore_FUN_0053ec10(g_CDemonSetPtr,(CDemonActor *)this_ptr);
        pCVar1 = (this_ptr->base).carried_by_actor;
        if (pCVar1 != (CDemonActor *)0x0) {
          core_setcolid_cpp_CDemonSet_ignore_FUN_0053ec10(g_CDemonSetPtr,pCVar1);
        }
        core_setcolid_cpp_CDemonSet_pushRaytraceState_FUN_0053e870(g_CDemonSetPtr);
        core_setcolid_cpp_CDemonSet_raycast_FUN_0053ccc0(g_CDemonSetPtr,&CStack_198,&CStack_cc);
        core_fire_cpp_CFireEffect_createLightningBoltDirectional_FUN_004a3c50
                  (g_CFireEffect_PTR_005fc5a0,aCStack_144,&g_CDemonSetPtr->collision_impact_position
                   ,0,0.75,0.75,3,0.25,0xffff);
        core_fire_cpp_CFireEffect_createBulletImpact_FUN_004a2090
                  (g_CFireEffect_PTR_005fc5a0,&g_CDemonSetPtr->collision_impact_position,
                   &g_CDemonSetPtr->collision_normal,g_CDemonSetPtr->ground_type,
                   g_CDemonSetPtr->collision_actor,2);
        core_setcolid_cpp_CDemonSet_popRaytraceState_FUN_0053ea20(g_CDemonSetPtr);
        core_setcolid_cpp_CDemonSet_init_FUN_0053ebe0(g_CDemonSetPtr);
      }
      else {
        (*((((CDemonActor *)CStack_30.x)->vtable)._ub)->getBoundingBox)
                  ((CDemonActor *)CStack_30.x,aCStack_2b8);
        pCVar4 = aCStack_2b8;
        pfVar6 = &SStack_2fc.dismember_prob;
        for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
          *pfVar6 = (pCVar4->min).x;
          pCVar4 = (CBoundingBox3D *)((int)pCVar4 + ((uint)bVar7 * -2 + 1) * 4);
          pfVar6 = pfVar6 + (uint)bVar7 * -2 + 1;
        }
        fStack_90 = SStack_2fc.dismember_prob + (float)SStack_2fc.wielder;
        afStack_8c[0] = (float)SStack_2fc.damage_type + fStack_2c0;
        afStack_8c[1] = (float)SStack_2fc.attacker + fStack_2bc;
        fStack_1c8 = SStack_2fc.dismember_prob + (float)SStack_2fc.wielder;
        afStack_1c4[(uint)bVar7 * -2] = afStack_8c[(uint)bVar7 * -2];
        afStack_1c4[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1] =
             afStack_8c[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1];
        afStack_110[2] = fStack_1c8 * 0.5f;
        afStack_110[3] = afStack_1c4[0] * 0.5f;
        fStack_100 = afStack_1c4[1] * 0.5f;
        CStack_150.x = fStack_1c8 * 0.5f;
        *(float *)((int)aCStack_144 + (uint)bVar7 * -8 + -8) = afStack_110[(uint)bVar7 * -2 + 3];
        *(float *)((int)aCStack_144 + ((uint)bVar7 * -2 + (uint)bVar7 * -2 + 1) * 4 + -8) =
             afStack_110[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 4];
        if (aCStack_18c != &CStack_150) {
          aCStack_18c[0].x = CStack_150.x;
          aCStack_18c[0].y = CStack_150.y;
          aCStack_18c[0].z = CStack_150.z;
        }
        fStack_258 = (((CDemonActor *)CStack_30.x)->location).position.x + aCStack_18c[0].x;
        afStack_254[0] = (((CDemonActor *)CStack_30.x)->location).position.y + aCStack_18c[0].y;
        afStack_254[1] = (((CDemonActor *)CStack_30.x)->location).position.z + aCStack_18c[0].z;
        aCStack_84[0].x = fStack_258;
        afStack_8c[(uint)bVar7 * -2 + 3] = afStack_254[(uint)bVar7 * -2];
        afStack_8c[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 4] =
             afStack_254[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1];
        if (&CStack_48 != (CVector3f *)(afStack_8c + 2)) {
          CStack_48.x = aCStack_84[0].x;
          CStack_48.y = aCStack_84[0].y;
          CStack_48.z = aCStack_84[0].z;
        }
        CStack_48.y = aCStack_18c[0].y * 0.5f + CStack_48.y;
        this_ptr_01 = (CDeformableModelInstance *)((int)CStack_30.x + 0x158);
        if (((CDeformableModelInstance *)((int)CStack_30.x + 0x158))->model_name[0] != '\0') {
          this_ptr_00 = core_skeleton_cpp_CDeformableModelInstance_getSkeletonPtr_FUN_0054eac0
                                  (this_ptr_01);
          if (this_ptr_00 != (CSkeleton *)0x0) {
            iVar2 = core_skeleton_cpp_CSkeleton_findBone_FUN_00548090
                              (this_ptr_00,"Bip01 Head",1);
            if (-1 < iVar2) {
              core_skeleton_cpp_CDeformableModelInstance_getBoneCachedModelPosition_FUN_0054dcc0
                        (this_ptr_01,iVar2,&CStack_204);
              fVar10 = CStack_30.x;
              pCVar8 = &CStack_240;
              CStack_240.x = CStack_204.x;
              *(uint *)((int)&CStack_240 + (uint)bVar7 * -8 + 4) =
                   *(uint *)((int)aCStack_1f8 + (uint)bVar7 * -8 + -8);
              *(uint *)((int)&CStack_240 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
                   *(uint *)((int)aCStack_1f8 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + -4);
              core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                        ((CDemonActor *)fVar10,pCVar8,aCStack_1f8);
              CStack_210.x = aCStack_1f8[0].x;
              *(uint *)((int)&CStack_210 + (uint)bVar7 * -8 + 4) =
                   *(uint *)((int)aCStack_1f8 + (uint)bVar7 * -8 + 4);
              *(uint *)((int)&CStack_210 + ((uint)bVar7 * -2 + (uint)bVar7 * -2 + 1) * 4 + 4)
                   = *(uint *)((int)aCStack_1f8 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
              if (aCStack_1b0 != &CStack_210) {
                aCStack_1b0[0].x = CStack_210.x;
                aCStack_1b0[0].y = CStack_210.y;
                aCStack_1b0[0].z = CStack_210.z;
              }
              if ((aCStack_1b0[0].y < CStack_48.y) && (&CStack_48 != aCStack_1b0)) {
                CStack_48.x = aCStack_1b0[0].x;
                CStack_48.y = aCStack_1b0[0].y;
                CStack_48.z = aCStack_1b0[0].z;
              }
            }
          }
        }
        core_fire_cpp_CFireEffect_createLightningBoltDirectional_FUN_004a3c50
                  (g_CFireEffect_PTR_005fc5a0,aCStack_144,&CStack_48,0,0.75,0.75,3,0.25,0xffff);
        this_ptr->chain_active = 1;
        this_ptr->chain_count = 0;
        this_ptr->chain_timer = 0.1;
        *(float *)((int)CStack_30.x + 0x3254) = 1.0;
        *(int *)((int)CStack_30.x + 0x3258) = 1;
        iVar2 = 0;
        do {
          iVar2 = iVar2 + 1;
          this_ptr->chain_targets[iStack_14] = (CCharacter *)0x0;
        } while (iVar2 < 4);
        this_ptr->chain_targets[this_ptr->chain_count] = (CCharacter *)CStack_30.x;
        if (&this_ptr->chain_pos != &CStack_48) {
          (this_ptr->chain_pos).x = CStack_48.x;
          (this_ptr->chain_pos).y = CStack_48.y;
          (this_ptr->chain_pos).z = CStack_48.z;
        }
        core_charactr_cpp_SDamageInfo_ctor_FUN_0042abb0((SDamageInfo *)&stack0xfffffcf4);
        SStack_2fc.hit_part_index =
             (*(((this_ptr->base).base.vtable._uc)->_uc).getGrabbed)
                       ((CCharacter *)this_ptr,SUB84(__BITCAST_UINT64(in_stack_fffffcec),0),
                        (int)((ulonglong)in_stack_fffffcec >> 0x20));
        SStack_2fc.impact_direction.z = (float)(this_ptr->base).ammo_type;
        SStack_2fc.damage_type = (EDamageType)this_ptr;
        SStack_2fc.wielder =
             (*((this_ptr->base).base.vtable._ub)->getCarrier)((CDemonActor *)this_ptr);
        (*(((pCStack_20->base).vtable._uc)->_uc).processDamage)(pCStack_20,&SStack_2fc);
        if (&CStack_27c != &CStack_30) {
          CStack_27c.x = CStack_30.x;
          CStack_27c.y = CStack_30.y;
        }
        iVar2 = 0;
        do {
          fStack_24 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(-5.0,5.0);
          pCStack_20 = (CCharacter *)core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(0.0,10.0);
          CStack_54.x = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(-5.0,5.0);
          CStack_54.y = (float)pCStack_20;
          CStack_54.z = fStack_24;
          if (aCStack_270 != &CStack_54) {
            aCStack_270[0].y = (float)pCStack_20;
            aCStack_270[0].z = fStack_24;
            aCStack_270[0].x = CStack_54.x;
          }
          iVar2 = iVar2 + 1;
          core_fire_cpp_CFireEffect_createSpark_FUN_004a23c0
                    (g_CFireEffect_PTR_005fc5a0,&CStack_27c,aCStack_270,0x20000,0x10000,1,0xffff);
        } while (iVar2 < 0x10);
      }
      render_alpha = 9.18341e-41;
      lifetime = 0.25;
      CStack_48.x = CStack_12c.x;
      fVar11 = 4.2039e-45;
      fVar10 = 0.75;
      CStack_48.z = CStack_12c.z;
      uVar9 = 0x3f40000000000000;
      pCVar8 = &CStack_1bc;
      CStack_48.y = CStack_12c.y + 30.0f;
      CStack_1bc.x = CStack_12c.x;
      *(uint *)((int)&CStack_1bc + (uint)bVar7 * -8 + 4) =
           *(uint *)((int)&CStack_48 + (uint)bVar7 * -8 + 4);
      *(uint *)((int)&CStack_1bc + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
           *(uint *)((int)&CStack_48 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
      core_fire_cpp_CFireEffect_createLightningBoltDirectional_FUN_004a3c50
                (g_CFireEffect_PTR_005fc5a0,&CStack_12c,pCVar8,(int)uVar9,
                 (float)((ulonglong)uVar9 >> 0x20),fVar10,(int)fVar11,lifetime,(int)render_alpha);
      pCVar8 = &CStack_168;
      CStack_a8.x = CStack_210.x + 0.73f;
      CStack_a8.y = CStack_210.y + 0.28f;
      CStack_a8.z = CStack_210.z + -0.03f;
      CStack_168.x = CStack_210.x + 0.73f;
      *(uint *)((int)&CStack_168 + (uint)bVar7 * -8 + 4) =
           *(uint *)((int)&CStack_a8 + (uint)bVar7 * -8 + 4);
      *(uint *)((int)&CStack_168 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
           *(uint *)((int)&CStack_a8 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                ((CDemonActor *)this_ptr,pCVar8,&CStack_60);
      aCStack_144[0].x = CStack_60.x;
      *(uint *)((int)aCStack_144 + (uint)bVar7 * -8 + 4) =
           *(uint *)((int)&CStack_60 + (uint)bVar7 * -8 + 4);
      *(uint *)((int)aCStack_144 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
           *(uint *)((int)&CStack_60 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
      if (&CStack_21c != aCStack_144) {
        CStack_21c.x = aCStack_144[0].x;
        CStack_21c.y = aCStack_144[0].y;
        CStack_21c.z = aCStack_144[0].z;
      }
      core_fire_cpp_CFireEffect_createLightningBoltDirectional_FUN_004a3c50
                (g_CFireEffect_PTR_005fc5a0,&CStack_12c,&CStack_21c,0,0.25,0.25,3,0.25,0xffff);
      if (&CStack_15c != &CStack_21c) {
        CStack_15c.x = CStack_21c.x;
        CStack_15c.y = CStack_21c.y;
        CStack_15c.z = CStack_21c.z;
      }
      pCVar8 = &CStack_24c;
      CStack_120.x = CStack_210.x + -0.71f;
      CStack_120.y = CStack_210.y + 0.5f;
      CStack_120.z = CStack_210.z + -0.03f;
      CStack_24c.x = CStack_210.x + -0.71f;
      *(uint *)((int)&CStack_24c + (uint)bVar7 * -8 + 4) =
           *(uint *)((int)&CStack_120 + (uint)bVar7 * -8 + 4);
      *(uint *)((int)&CStack_24c + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
           *(uint *)((int)&CStack_120 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                ((CDemonActor *)this_ptr,pCVar8,&CStack_cc);
      aCStack_18c[0].x = CStack_cc.x;
      *(uint *)((int)aCStack_18c + (uint)bVar7 * -8 + 4) =
           *(uint *)((int)&CStack_cc + (uint)bVar7 * -8 + 4);
      *(uint *)((int)aCStack_18c + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
           *(uint *)((int)&CStack_cc + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
      if (&CStack_21c != aCStack_18c) {
        CStack_21c.x = aCStack_18c[0].x;
        CStack_21c.y = aCStack_18c[0].y;
        CStack_21c.z = aCStack_18c[0].z;
      }
      core_fire_cpp_CFireEffect_createLightningBoltDirectional_FUN_004a3c50
                (g_CFireEffect_PTR_005fc5a0,&CStack_15c,&CStack_21c,0,0.25,0.25,3,0.25,0xffff);
      if (&CStack_15c != &CStack_21c) {
        CStack_15c.x = CStack_21c.x;
        CStack_15c.y = CStack_21c.y;
        CStack_15c.z = CStack_21c.z;
      }
      fStack_e4 = CStack_210.x + 0.37f;
      afStack_e0[0] = CStack_210.y + -0.4f;
      afStack_e0[1] = CStack_210.z + -0.03f;
      CStack_d8.x = CStack_210.x + 0.37f;
      *(float *)((int)&CStack_d8 + (uint)bVar7 * -8 + 4) = afStack_e0[(uint)bVar7 * -2];
      *(float *)((int)&CStack_d8 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
           afStack_e0[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1];
      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                ((CDemonActor *)this_ptr,&CStack_d8,&CStack_3c);
      aCStack_c0[0].x = CStack_3c.x;
      *(uint *)((int)aCStack_c0 + (uint)bVar7 * -8 + 4) =
           *(uint *)((int)&CStack_3c + (uint)bVar7 * -8 + 4);
      *(uint *)((int)aCStack_c0 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
           *(uint *)((int)&CStack_3c + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
      if (&CStack_21c != aCStack_c0) {
        CStack_21c.x = aCStack_c0[0].x;
        CStack_21c.y = aCStack_c0[0].y;
        CStack_21c.z = aCStack_c0[0].z;
      }
      core_fire_cpp_CFireEffect_createLightningBoltDirectional_FUN_004a3c50
                (g_CFireEffect_PTR_005fc5a0,&CStack_15c,&CStack_21c,0,0.25,0.25,3,0.25,0xffff);
      if (&CStack_15c != &CStack_21c) {
        CStack_15c.x = CStack_21c.x;
        CStack_15c.y = CStack_21c.y;
        CStack_15c.z = CStack_21c.z;
      }
      pCVar8 = &CStack_9c;
      CStack_150.x = CStack_210.x + -0.76f;
      CStack_150.y = CStack_210.y + -0.63f;
      CStack_150.z = CStack_210.z + -0.05f;
      CStack_9c.x = CStack_210.x + -0.76f;
      *(uint *)((int)&CStack_9c + (uint)bVar7 * -8 + 4) =
           *(uint *)((int)aCStack_144 + (uint)bVar7 * -8 + -8);
      *(uint *)((int)&CStack_9c + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
           *(uint *)((int)aCStack_144 + ((uint)bVar7 * -2 + (uint)bVar7 * -2 + 1) * 4 + -8);
      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                ((CDemonActor *)this_ptr,pCVar8,&CStack_1d4);
      CStack_288.x = CStack_1d4.x;
      *(uint *)((int)&CStack_288 + (uint)bVar7 * -8 + 4) =
           *(uint *)((int)&CStack_1d4 + (uint)bVar7 * -8 + 4);
      *(uint *)((int)&CStack_288 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
           *(uint *)((int)&CStack_1d4 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
      if (&CStack_21c != &CStack_288) {
        CStack_21c.x = CStack_288.x;
        CStack_21c.y = CStack_288.y;
        CStack_21c.z = CStack_288.z;
      }
      core_fire_cpp_CFireEffect_createLightningBoltDirectional_FUN_004a3c50
                (g_CFireEffect_PTR_005fc5a0,&CStack_15c,&CStack_21c,0,0.25,0.25,3,0.25,0xffff);
      core_fire_cpp_CFireEffect_createLightningBoltDirectional_FUN_004a3c50
                (g_CFireEffect_PTR_005fc5a0,&CStack_15c,&CStack_12c,0,0.25,0.25,3,0.25,0xffff);
      core_sound_cpp_CSound_playActorSound_FUN_005609d0
                (g_CSound_PTR_006045f8,(CDemonActor *)this_ptr,"wp_lightningstaff.wav",
                 &CStack_12c);
      sound_sndmain_cpp_killSfx_FUN_00556be0(this_ptr->sfx_handle);
      iVar2 = 1;
      this_ptr->sfx_handle = 0;
      (this_ptr->base).fire_cooldown_timer = 1.0;
    }
    return iVar2;
  }
  core_sound_cpp_CSound_playActorSound_FUN_005609d0
            (g_CSound_PTR_006045f8,(CDemonActor *)this_ptr,"wp_nomana.wav",aCStack_144);
  (this_ptr->base).fire_cooldown_timer = 1.0;
  return 0;
}
