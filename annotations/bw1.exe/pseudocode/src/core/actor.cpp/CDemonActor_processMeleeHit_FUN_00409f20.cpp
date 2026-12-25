// Name: core_actor.cpp_CDemonActor_processMeleeHit_FUN_00409f20
// Address: 00409f20
// Address Range: [[00409f20, 0040aa5e]]
// Convention: __cdecl
// Signature: int __cdecl core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20(CDemonActor *this_ptr,int hit_type)

#include "nocturne.h"

/* WARNING: Type propagation algorithm not settling */

int __cdecl core_actor_cpp_CDemonActor_processMeleeHit_FUN_00409f20(CDemonActor *this_ptr,int hit_type)

{
  CDemonActor *pCVar1;
  CCharacter *this_ptr_00;
  EDeathState EVar2;
  CGlass *this_ptr_01;
  CTrigger *this_ptr_02;
  CFlameCan *this_ptr_03;
  int iVar3;
  CCharacter *unaff_ESI;
  uint *puVar4;
  CBoundingBox3D *pCVar5;
  CTrigger *unaff_EDI;
  uint *puVar6;
  float *pfVar7;
  CBoundingBox3D *pCVar8;
  byte bVar9;
  double dVar10;
  CGlass *unaff_retaddr;
  float afStackY_1138 [47];
  CDemonActor *apCStackY_107c [15];
  float afStackY_1040 [823];
  CVector3f *pCVar11;
  float fVar12;
  float in_stack_fffffcd0;
  byte auStack_308 [60];
  byte auStack_2cc [24];
  byte auStack_2b4 [52];
  byte auStack_280 [60];
  byte auStack_244 [20];
  float fStack_230;
  byte auStack_218 [20];
  float fStack_204;
  CBoundingBox3D CStack_1dc;
  CBoundingBox3D CStack_1c4;
  CBoundingBox3D CStack_1ac;
  byte auStack_194 [44];
  uint auStack_168 [5];
  float fStack_154;
  float fStack_150;
  float afStack_14c [2];
  CVector3f CStack_144;
  CVector3f CStack_138;
  float fStack_12c;
  CVector3f CStack_128;
  CVector3f CStack_11c;
  float fStack_110;
  CVector3f CStack_10c;
  byte auStack_100 [12];
  float fStack_f4;
  CVector3f CStack_f0;
  float fStack_e4;
  CVector3f aCStack_e0 [2];
  CVector3f CStack_c8;
  float afStack_bc [7];
  byte auStack_a0 [8];
  float afStack_98 [3];
  CDemonActor *apCStack_8c [3];
  byte auStack_80 [12];
  float fStack_74;
  CVector3f CStack_70;
  byte auStack_5c [12];
  float afStack_50 [3];
  CDemonActor *pCStack_44;
  CDemonActor *pCStack_40;
  CTrigger *pCStack_3c;
  CCrate *pCStack_38;
  CDemonActor *pCStack_34;
  CDemonActor *pCStack_30;
  float fStack_2c;
  int iStack_28;
  CDemonActor *pCStack_20;
  CTrigger *pCStack_1c;
  CCharacter *pCStack_18;
  float fStack_14;
  
  bVar9 = 0;
  pCStack_44 = (CDemonActor *)0x0;
  CStack_138.x = 0.0;
  CStack_138.y = 0.0;
  (*((this_ptr->vtable)._ub)->getBoundingBox)(this_ptr,(CBoundingBox3D *)(auStack_194 + 0x14));
  puVar4 = (uint *)(auStack_194 + 0x14);
  puVar6 = auStack_168;
  for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar6 = *puVar4;
    puVar4 = puVar4 + (uint)bVar9 * -2 + 1;
    puVar6 = puVar6 + (uint)bVar9 * -2 + 1;
  }
  CStack_138.z = fStack_154;
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40(this_ptr,&CStack_138,&CStack_144);
  pCVar1 = pCStack_44;
  CStack_128.z = CStack_144.x;
  *(uint *)((int)&CStack_11c + (uint)bVar9 * -8) =
       *(uint *)((int)&CStack_144 + (uint)bVar9 * -8 + 4);
  *(uint *)((int)&CStack_11c + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 4) =
       *(uint *)((int)&CStack_144 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
  if (pCVar1 == (CDemonActor *)0x1) {
    auStack_a0._4_4_ = 0.0;
    afStack_98[0] = 0.0;
    afStack_98[1] = -3.0;
    core_actor_cpp_CDemonActor_transformVector_FUN_00408ac0
              (this_ptr,(CVector3f *)(auStack_a0 + 4),(CVector3f *)(auStack_80 + 8));
    fVar12 = CStack_128.z;
    CStack_11c.z = (float)auStack_80._8_4_;
    (&fStack_110)[(uint)bVar9 * -2] = (&fStack_74)[(uint)bVar9 * -2];
    *(uint *)((int)&CStack_10c + (uint)bVar9 * -8 + (uint)bVar9 * -8) =
         *(uint *)((int)&CStack_70 + (uint)bVar9 * -8 + (uint)bVar9 * -8);
    fStack_150 = fVar12 + CStack_11c.z;
    afStack_14c[0] = CStack_11c.x + fStack_110;
    afStack_14c[1] = CStack_11c.y + CStack_10c.x;
    CStack_c8.z = fVar12 + CStack_11c.z;
    afStack_bc[(uint)bVar9 * -2] = afStack_14c[(uint)bVar9 * -2];
    afStack_bc[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1] =
         afStack_14c[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
    if (&fStack_12c != &CStack_c8.z) {
      fStack_12c = CStack_c8.z;
      CStack_128.x = afStack_bc[0];
      CStack_128.y = afStack_bc[1];
    }
  }
  pCStack_30 = (CDemonActor *)0x40000000;
  auStack_5c._8_4_ = 0.0;
  afStack_50[1] = 1.0;
  afStack_50[0] = 0.0;
  core_actor_cpp_CDemonActor_transformVector_FUN_00408ac0
            (this_ptr,(CVector3f *)(auStack_5c + 8),&CStack_f0);
  afStack_98[2] = CStack_f0.x;
  apCStack_8c[(uint)bVar9 * -2] = *(CDemonActor **)((int)&CStack_f0 + (uint)bVar9 * -8 + 4);
  apCStack_8c[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1] =
       *(CDemonActor **)((int)&CStack_f0 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
  pCStack_44 = (*((this_ptr->vtable)._ub)->getCarrier)(this_ptr);
  if (pCStack_40 == (CDemonActor *)0x0) {
    pCStack_30 = pCStack_40;
    for (pCStack_34 = pCStack_40; (int)pCStack_34 < g_CDemonSetPtr->actor_count;
        pCStack_34 = (CDemonActor *)(pCStack_34->actor_name + 1)) {
      pCVar1 = *(CDemonActor **)
                (pCStack_30[0xf7e].actor_name + (int)(g_CDemonSetPtr->cameras[0].name + 0x14));
      if ((pCVar1 != this_ptr) && (pCVar1 != pCStack_44)) {
        this_ptr_00 = (CCharacter *)
                      core_actor_cpp_castToClassHash_FUN_0040c600
                                (pCVar1,g_CCharacterClassInfo.name_hash);
        if (this_ptr_00 == (CCharacter *)0x0) {
          pCStack_1c = (CTrigger *)
                       core_actor_cpp_castToClassHash_FUN_0040c600
                                 (pCVar1,g_CTriggerClassInfo.name_hash);
          if (pCStack_1c == (CTrigger *)0x0) {
            pCStack_20 = core_actor_cpp_castToClassHash_FUN_0040c600
                                   (pCVar1,g_CGlassClassInfo.name_hash);
            if (pCStack_20 != (CDemonActor *)0x0) {
              fVar12 = fStack_2c;
              core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
                        (pCStack_20,&CStack_11c,&CStack_c8);
              pCVar11 = aCStack_e0;
              aCStack_e0[0].x = CStack_c8.x;
              *(float *)((int)aCStack_e0 + (uint)bVar9 * -8 + 4) = afStack_bc[(uint)bVar9 * -2 + -2]
              ;
              *(float *)((int)aCStack_e0 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8) =
                   afStack_bc[(uint)bVar9 * -2 + (uint)bVar9 * -2 + -1];
              (*((pCStack_20->vtable)._ub)->getBoundingBox)(pCStack_20,&CStack_1dc);
              pCVar5 = &CStack_1dc;
              pCVar8 = &CStack_1ac;
              for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
                (pCVar8->min).x = (pCVar5->min).x;
                pCVar5 = (CBoundingBox3D *)((int)pCVar5 + ((uint)bVar9 * -2 + 1) * 4);
                pCVar8 = (CBoundingBox3D *)((int)pCVar8 + ((uint)bVar9 * -2 + 1) * 4);
              }
              iVar3 = core_box_cpp_CBoundingBox3D_doesSphereIntersect_FUN_00421b90
                                (&CStack_1ac,pCVar11,fVar12);
              if (iVar3 != 0) {
                core_charactr_cpp_SDamageInfo_ctor_FUN_0042c010((SDamageInfo *)auStack_308);
                pCVar1 = pCStack_20;
                (*((this_ptr->vtable)._ub)->fillAttackDamageInfo)
                          (this_ptr,hit_type,(SDamageInfo *)auStack_308,pCStack_20);
                (*((this_ptr->vtable)._ub)->playAttackHitEffects)
                          (this_ptr,hit_type,(SDamageInfo *)(auStack_308 + 0x10),pCVar1);
                iVar3 = core_glass_cpp_CGlass_checkBreakableCondition_FUN_004e3a40(unaff_retaddr);
                if (iVar3 != 0) {
                  core_glass_cpp_CGlass_shatter_FUN_004e34b0
                            (unaff_retaddr,(CVector3f *)(auStack_100 + 4));
                }
              }
            }
          }
          else {
            iVar3 = core_trigger_cpp_CTrigger_acceptsDamageFrom_FUN_0059bdf0(pCStack_1c,this_ptr);
            if (iVar3 != 0) {
              fVar12 = fStack_2c;
              core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
                        (&pCStack_1c->base,&CStack_11c,(CVector3f *)auStack_80);
              pCVar11 = (CVector3f *)auStack_5c;
              auStack_5c._0_4_ = auStack_80._0_4_;
              *(uint *)(auStack_5c + (uint)bVar9 * -8 + 4) =
                   *(uint *)(auStack_80 + (uint)bVar9 * -8 + 4);
              *(uint *)(auStack_5c + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8) =
                   *(uint *)(auStack_80 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
              (*((pCStack_1c->base).vtable._ub)->getBoundingBox)(&pCStack_1c->base,&CStack_1c4);
              pCVar5 = &CStack_1c4;
              pfVar7 = (float *)auStack_194;
              for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
                *pfVar7 = (pCVar5->min).x;
                pCVar5 = (CBoundingBox3D *)((int)pCVar5 + ((uint)bVar9 * -2 + 1) * 4);
                pfVar7 = pfVar7 + (uint)bVar9 * -2 + 1;
              }
              iVar3 = core_box_cpp_CBoundingBox3D_doesSphereIntersect_FUN_00421b90
                                ((CBoundingBox3D *)auStack_194,pCVar11,fVar12);
              if (iVar3 != 0) {
                core_charactr_cpp_SDamageInfo_ctor_FUN_0042c010((SDamageInfo *)&stack0xfffffcbc);
                (*((this_ptr->vtable)._ub)->fillAttackDamageInfo)
                          (this_ptr,hit_type,(SDamageInfo *)&stack0xfffffcbc,&pCStack_1c->base);
                engine_console_cpp_CConsole_printf_FUN_00445430
                          (g_CConsolePtr,"%s causing %5.2f damage to %s\n",this_ptr,
                           SUB84(__BITCAST_UINT64((double)in_stack_fffffcd0),0),
                           (int)((ulonglong)(double)in_stack_fffffcd0 >> 0x20),unaff_EDI);
                core_trigger_cpp_CTrigger_applyDamage_FUN_0059be30(unaff_EDI,in_stack_fffffcd0);
                (*((this_ptr->vtable)._ub)->playAttackHitEffects)
                          (this_ptr,hit_type,(SDamageInfo *)&stack0xfffffccc,&unaff_EDI->base);
              }
            }
          }
        }
        else if (((pCStack_44 == (CDemonActor *)0x0) ||
                 (iVar3 = (*(((this_ptr_00->base).vtable._uc)->_uc).isInvulnerable)(this_ptr_00),
                 iVar3 == 0)) ||
                (iVar3 = core_actor_cpp_isOfClass_FUN_0040c550(pCStack_40,"CHero"),
                iVar3 == 0)) {
          fStack_2c = 2.0;
          core_charactr_cpp_SDamageInfo_ctor_FUN_0042c010((SDamageInfo *)(auStack_280 + 0x2c));
          (*((this_ptr->vtable)._ub)->fillAttackDamageInfo)
                    (this_ptr,hit_type,(SDamageInfo *)(auStack_280 + 0x2c),
                     (CDemonActor *)this_ptr_00);
          (*(((this_ptr_00->base).vtable._uc)->_uc).checkCylinderCollisionWorld)
                    (this_ptr_00,&CStack_10c,2.0,(SDamageInfo *)auStack_244);
          if (0.0 < (double)fStack_230) {
            fVar12 = 5.935704e-39;
            dVar10 = round((double)fStack_230 * 0.5 + 1.0);
            hit_type = (int)ROUND(dVar10);
            core_gore_cpp_CGore_spawnBloodBurst_FUN_004e6060
                      (g_CGorePtr,(CVector3f *)auStack_100,&CStack_70,hit_type,(EBloodType)fVar12);
            (*((this_ptr->vtable)._ub)->playAttackHitEffects)
                      (this_ptr,hit_type,(SDamageInfo *)(auStack_244 + 0xc),
                       (CDemonActor *)this_ptr_00);
          }
        }
      }
      pCStack_30 = (CDemonActor *)(pCStack_30->actor_name + 4);
    }
  }
  if (pCStack_40 == (CDemonActor *)0x1) {
    core_setcolid_cpp_CDemonSet_setRayType_FUN_005592d0(g_CDemonSetPtr,1);
    core_setcolid_cpp_CDemonSet_ignore_FUN_00559250(g_CDemonSetPtr,this_ptr);
    core_setcolid_cpp_CDemonSet_skipExactCollisions_FUN_00559210(g_CDemonSetPtr);
    if (pCStack_44 != (CDemonActor *)0x0) {
      core_setcolid_cpp_CDemonSet_ignore_FUN_00559250(g_CDemonSetPtr,pCStack_44);
    }
    iStack_28 = 0;
    while ((fStack_14 = core_setcolid_cpp_CDemonSet_raycast_FUN_00557300
                                  (g_CDemonSetPtr,&CStack_128,&CStack_11c), 0.0 <= fStack_14 &&
           (fStack_14 <= 1.0))) {
      pCStack_18 = (CCharacter *)
                   core_actor_cpp_castToClassHash_FUN_0040c600
                             (g_CDemonSetPtr->collision_actor,g_CCharacterClassInfo.name_hash);
      if ((pCStack_18 != (CCharacter *)0x0) &&
         (EVar2 = (*(((pCStack_18->base).vtable._uc)->_uc).getDeathState)(pCStack_18),
         0 < (int)EVar2)) {
        fStack_14 = 0.0;
      }
      this_ptr_01 = (CGlass *)
                    core_actor_cpp_castToClassHash_FUN_0040c600
                              (g_CDemonSetPtr->collision_actor,g_CGlassClassInfo.name_hash);
      this_ptr_02 = (CTrigger *)
                    core_actor_cpp_castToClassHash_FUN_0040c600
                              (g_CDemonSetPtr->collision_actor,g_CTriggerClassInfo.name_hash);
      pCStack_3c = this_ptr_02;
      pCStack_38 = (CCrate *)
                   core_actor_cpp_castToClassHash_FUN_0040c600
                             (g_CDemonSetPtr->collision_actor,g_CCrateClassInfo.name_hash);
      this_ptr_03 = (CFlameCan *)
                    core_actor_cpp_castToClassHash_FUN_0040c600
                              (g_CDemonSetPtr->collision_actor,g_CFlameCanClassInfo.name_hash);
      pCVar1 = pCStack_44;
      if (pCStack_18 == (CCharacter *)0x0) {
        if (this_ptr_01 == (CGlass *)0x0) {
          if (this_ptr_02 == (CTrigger *)0x0) {
            if (pCStack_38 == (CCrate *)0x0) {
              if (this_ptr_03 == (CFlameCan *)0x0) {
                return 0;
              }
              core_flamecan_cpp_CFlameCan_ignite_FUN_004b9180(this_ptr_03);
            }
            else {
              core_crate_cpp_CCrate_explode_FUN_00449600(pCStack_38);
            }
          }
          else {
            iVar3 = core_trigger_cpp_CTrigger_acceptsDamageFrom_FUN_0059bdf0(this_ptr_02,this_ptr);
            if (iVar3 != 0) {
              core_charactr_cpp_SDamageInfo_ctor_FUN_0042c010((SDamageInfo *)auStack_218);
              (*((this_ptr->vtable)._ub)->fillAttackDamageInfo)
                        (this_ptr,hit_type,(SDamageInfo *)auStack_218,(CDemonActor *)this_ptr_02);
              engine_console_cpp_CConsole_printf_FUN_00445430
                        (g_CConsolePtr,"%s causing %5.2f damage to %s\n",this_ptr,
                         SUB84(__BITCAST_UINT64((double)fStack_204),0),(int)((ulonglong)(double)fStack_204 >> 0x20),
                         this_ptr_02);
              core_trigger_cpp_CTrigger_applyDamage_FUN_0059be30(this_ptr_02,fStack_204);
              (*((this_ptr->vtable)._ub)->playAttackHitEffects)
                        (this_ptr,hit_type,(SDamageInfo *)(auStack_218 + 0x10),(CDemonActor *)0x0);
            }
            core_setcolid_cpp_CDemonSet_ignore_FUN_00559250(g_CDemonSetPtr,&pCStack_3c->base);
          }
        }
        else {
          core_charactr_cpp_SDamageInfo_ctor_FUN_0042c010((SDamageInfo *)(auStack_2b4 + 0x24));
          (*((this_ptr->vtable)._ub)->fillAttackDamageInfo)
                    (this_ptr,hit_type,(SDamageInfo *)(auStack_2b4 + 0x24),
                     (CDemonActor *)this_ptr_01);
          (*((this_ptr->vtable)._ub)->playAttackHitEffects)
                    (this_ptr,hit_type,(SDamageInfo *)auStack_280,(CDemonActor *)this_ptr_01);
          iVar3 = core_glass_cpp_CGlass_checkBreakableCondition_FUN_004e3a40(this_ptr_01);
          if (iVar3 == 0) {
            return 0;
          }
          core_glass_cpp_CGlass_shatter_FUN_004e34b0
                    (this_ptr_01,&g_CDemonSetPtr->collision_impact_position);
        }
      }
      else if (((pCStack_44 == (CDemonActor *)0x0) ||
               (iVar3 = (*(((pCStack_18->base).vtable._uc)->_uc).isInvulnerable)(pCStack_18),
               iVar3 == 0)) ||
              (iVar3 = core_actor_cpp_isOfClass_FUN_0040c550(pCVar1,"CHero"), iVar3 == 0))
      {
        core_charactr_cpp_SDamageInfo_ctor_FUN_0042c010((SDamageInfo *)auStack_2cc);
        auStack_2cc._0_4_ = g_CDemonSetPtr->collision_part_index;
        (*((this_ptr->vtable)._ub)->fillAttackDamageInfo)
                  (this_ptr,hit_type,(SDamageInfo *)auStack_2cc,&pCStack_18->base);
        CStack_c8.y = (g_CDemonSetPtr->ray_target).x - (g_CDemonSetPtr->ray_origin).x;
        CStack_c8.z = (g_CDemonSetPtr->ray_target).y - (g_CDemonSetPtr->ray_origin).y;
        afStack_bc[0] = (g_CDemonSetPtr->ray_target).z - (g_CDemonSetPtr->ray_origin).z;
        fStack_f4 = CStack_c8.y;
        *(float *)((int)&CStack_f0 + (uint)bVar9 * -8) = afStack_bc[(uint)bVar9 * -2 + -1];
        *(float *)((int)&CStack_f0 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 4) =
             afStack_bc[(uint)bVar9 * -2 + (uint)bVar9 * -2];
        fStack_14 = (float)10 /
                    SQRT(CStack_f0.y * CStack_f0.y +
                         fStack_f4 * fStack_f4 + CStack_f0.x * CStack_f0.x);
        auStack_5c._4_4_ = fStack_f4 * fStack_14;
        auStack_5c._8_4_ = CStack_f0.x * fStack_14;
        afStack_50[0] = CStack_f0.y * fStack_14;
        CStack_f0.z = fStack_f4 * fStack_14;
        (&fStack_e4)[(uint)bVar9 * -2] = *(float *)(auStack_5c + (uint)bVar9 * -8 + 8);
        *(float *)((int)aCStack_e0 + (uint)bVar9 * -8 + (uint)bVar9 * -8) =
             afStack_50[(uint)bVar9 * -2 + (uint)bVar9 * -2];
        if ((float *)(auStack_2b4 + 4) != &CStack_f0.z) {
          auStack_2b4._4_4_ = CStack_f0.z;
          auStack_2b4._8_4_ = fStack_e4;
          auStack_2b4._12_4_ = aCStack_e0[0].x;
        }
        core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
                  (&unaff_ESI->base,&g_CDemonSetPtr->collision_impact_position,
                   (CVector3f *)auStack_a0);
        afStack_98[1] = (float)auStack_a0._0_4_;
        apCStack_8c[(uint)bVar9 * -2 + -1] = *(CDemonActor **)(auStack_a0 + (uint)bVar9 * -8 + 4);
        apCStack_8c[(uint)bVar9 * -2 + (uint)bVar9 * -2] =
             (CDemonActor *)afStack_98[(uint)bVar9 * -2 + (uint)bVar9 * -2];
        if ((float *)(auStack_2b4 + 0x14) != afStack_98 + 1) {
          auStack_2b4._20_4_ = afStack_98[1];
          auStack_2b4._24_4_ = afStack_98[2];
          auStack_2b4._28_4_ = apCStack_8c[0];
        }
        (*(((unaff_ESI->base).vtable._uc)->_uc).processDamage)
                  (unaff_ESI,(SDamageInfo *)(auStack_2cc + 0x10));
        (*((this_ptr->vtable)._ub)->playAttackHitEffects)
                  (this_ptr,hit_type,(SDamageInfo *)auStack_2b4,&unaff_ESI->base);
        core_setcolid_cpp_CDemonSet_ignore_FUN_00559250
                  (g_CDemonSetPtr,g_CDemonSetPtr->collision_actor);
      }
      iStack_28 = iStack_28 + 1;
      if (3 < iStack_28) {
        return 0;
      }
    }
  }
  return 0;
}
