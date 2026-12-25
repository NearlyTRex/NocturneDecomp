// Name: core_actor.cpp_CDemonActor_processMeleeHit_FUN_0040a050
// Address: 0040a050
// Address Range: [[0040a050, 0040ad42]]
// Convention: __cdecl
// Signature: int __cdecl core_actor_cpp_CDemonActor_processMeleeHit_FUN_0040a050(CDemonActor *this_ptr,int hit_type)

#include "nocturne.h"

int __cdecl core_actor_cpp_CDemonActor_processMeleeHit_FUN_0040a050(CDemonActor *this_ptr,int hit_type)

{
  CDemonActor *pCVar1;
  CCharacter *this_ptr_00;
  EDeathState EVar2;
  CGlass *pCVar3;
  CTrigger *pCVar4;
  CFlameCan *this_ptr_01;
  int iVar5;
  CCharacter *unaff_ESI;
  uint *puVar6;
  CBoundingBox3D *pCVar7;
  uint *puVar8;
  EAmmoType *pEVar9;
  float *pfVar10;
  CBoundingBox3D *pCVar11;
  byte bVar12;
  double dVar13;
  float afStackY_1194 [870];
  CVector3f *pCVar14;
  EBloodType blood_type;
  float fVar15;
  float fStack_3b4;
  float fStack_3b0;
  float fStack_3a8;
  float fStack_3a4;
  double dStack_3a0;
  byte auStack_398 [20];
  CDemonActor *pCStack_384;
  byte auStack_35c [20];
  float fStack_348;
  byte auStack_320 [28];
  byte auStack_304 [28];
  byte auStack_2e8 [8];
  float fStack_2e0;
  byte auStack_2d4 [60];
  SDamageInfo SStack_298;
  float fStack_25c;
  uint auStack_258 [5];
  float fStack_244;
  CBoundingBox3D CStack_240;
  CBoundingBox3D CStack_224;
  byte auStack_20c [48];
  CBoundingBox3D CStack_1dc;
  CBoundingBox3D CStack_1c4;
  CVector3f CStack_1ac;
  CVector3f CStack_1a0;
  float afStack_194 [2];
  CVector3f CStack_18c;
  byte auStack_180 [12];
  CVector3f aCStack_174 [2];
  CVector3f CStack_15c;
  CVector3f CStack_150;
  CVector3f CStack_144;
  float fStack_138;
  byte auStack_134 [12];
  uint uStack_128;
  uint uStack_124;
  float fStack_120;
  float fStack_11c;
  uint uStack_118;
  byte auStack_114 [8];
  byte auStack_10c [12];
  byte auStack_100 [8];
  float afStack_f8 [2];
  CVector3f aCStack_f0 [2];
  float fStack_d8;
  float fStack_d4;
  byte auStack_d0 [8];
  float afStack_c8 [5];
  float fStack_b4;
  float afStack_b0 [2];
  CVector3f CStack_a8;
  CVector3f CStack_9c;
  float fStack_90;
  float afStack_8c [3];
  byte auStack_80 [20];
  CVector3f CStack_6c;
  float afStack_60 [4];
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  CTrigger *pCStack_40;
  CCrate *pCStack_3c;
  int iStack_38;
  float fStack_34;
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  CDemonActor *pCStack_24;
  CGlass *pCStack_20;
  CTrigger *pCStack_1c;
  CCharacter *pCStack_18;
  float fStack_14;
  
  bVar12 = 0;
  aCStack_f0[0].x = 0.0;
  aCStack_f0[0].y = 0.0;
  fStack_2c = 1.0;
  fStack_48 = 0.0;
  (*((this_ptr->vtable)._ub)->getBoundingBox)(this_ptr,(CBoundingBox3D *)(auStack_20c + 0x14));
  puVar6 = (uint *)(auStack_20c + 0x14);
  puVar8 = auStack_258;
  for (iVar5 = 6; iVar5 != 0; iVar5 = iVar5 + -1) {
    *puVar8 = *puVar6;
    puVar6 = puVar6 + (uint)bVar12 * -2 + 1;
    puVar8 = puVar8 + (uint)bVar12 * -2 + 1;
  }
  aCStack_f0[0].z = fStack_244;
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70
            (this_ptr,aCStack_f0,(CVector3f *)(auStack_100 + 4));
  aCStack_174[0].x = 0.0;
  aCStack_174[0].y = 0.0;
  fStack_138 = (float)auStack_100._4_4_;
  *(float *)(auStack_134 + (uint)bVar12 * -8) = afStack_f8[(uint)bVar12 * -2];
  *(float *)(auStack_134 + (uint)bVar12 * -8 + (uint)bVar12 * -8 + 4) =
       afStack_f8[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1];
  (*((this_ptr->vtable)._ub)->getBoundingBox)(this_ptr,&CStack_240);
  pCVar7 = &CStack_240;
  pEVar9 = &SStack_298.ammo_type;
  for (iVar5 = 6; iVar5 != 0; iVar5 = iVar5 + -1) {
    *pEVar9 = (EAmmoType)(pCVar7->min).x;
    pCVar7 = (CBoundingBox3D *)((int)pCVar7 + ((uint)bVar12 * -2 + 1) * 4);
    pEVar9 = pEVar9 + (uint)bVar12 * -2 + 1;
  }
  aCStack_174[0].z = fStack_25c + -1.0f;
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70(this_ptr,aCStack_174,&CStack_9c);
  CStack_15c.x = CStack_9c.x;
  *(uint *)((int)&CStack_15c + (uint)bVar12 * -8 + 4) =
       *(uint *)((int)&CStack_9c + (uint)bVar12 * -8 + 4);
  *(uint *)((int)&CStack_15c + (uint)bVar12 * -8 + (uint)bVar12 * -8 + 8) =
       *(uint *)((int)&CStack_9c + (uint)bVar12 * -8 + (uint)bVar12 * -8 + 8);
  if ((CVector3f *)(afStack_b0 + 2) != &CStack_15c) {
    CStack_a8.x = CStack_15c.x;
    CStack_a8.y = CStack_15c.y;
    CStack_a8.z = CStack_15c.z;
  }
  CStack_18c.z = fStack_2c;
  CStack_18c.x = 0.0;
  CStack_18c.y = 0.0;
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70
            (this_ptr,&CStack_18c,(CVector3f *)(auStack_d0 + 4));
  fStack_90 = (float)auStack_d0._4_4_;
  afStack_8c[(uint)bVar12 * -2] = afStack_c8[(uint)bVar12 * -2];
  afStack_8c[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1] =
       afStack_c8[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1];
  if (&fStack_120 != &fStack_90) {
    fStack_120 = fStack_90;
    fStack_11c = afStack_8c[0];
    uStack_118 = afStack_8c[1];
  }
  if (fStack_48 == 1.4013e-45) {
    auStack_180._0_4_ = 0.0;
    auStack_180._8_4_ = -3.0;
    auStack_180._4_4_ = 0.0;
    core_actor_cpp_CDemonActor_transformVector_FUN_00408cf0
              (this_ptr,(CVector3f *)auStack_180,&CStack_150);
    fVar15 = fStack_138;
    fStack_d8 = CStack_150.x;
    (&fStack_d4)[(uint)bVar12 * -2] = *(float *)((int)&CStack_150 + (uint)bVar12 * -8 + 4);
    *(uint *)(auStack_d0 + (uint)bVar12 * -8 + (uint)bVar12 * -8) =
         *(uint *)((int)&CStack_150 + (uint)bVar12 * -8 + (uint)bVar12 * -8 + 8);
    afStack_60[3] = fVar15 + fStack_d8;
    fStack_50 = (float)auStack_134._0_4_ + fStack_d4;
    fStack_4c = (float)auStack_134._4_4_ + (float)auStack_d0._0_4_;
    fStack_b4 = fVar15 + fStack_d8;
    afStack_b0[(uint)bVar12 * -2] = afStack_60[(uint)bVar12 * -2 + 4];
    afStack_b0[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1] =
         afStack_60[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 5];
    if (afStack_8c + 2 != &fStack_b4) {
      afStack_8c[2] = fStack_b4;
      auStack_80._0_4_ = afStack_b0[0];
      auStack_80._4_4_ = afStack_b0[1];
    }
  }
  auStack_134._8_4_ = 0.0;
  uStack_128 = 0;
  uStack_124 = 0x3f800000;
  core_actor_cpp_CDemonActor_transformVector_FUN_00408cf0
            (this_ptr,(CVector3f *)(auStack_134 + 8),&CStack_144);
  CStack_1a0.z = CStack_144.x;
  afStack_194[(uint)bVar12 * -2] = *(float *)((int)&CStack_144 + (uint)bVar12 * -8 + 4);
  afStack_194[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1] =
       *(float *)((int)&CStack_144 + (uint)bVar12 * -8 + (uint)bVar12 * -8 + 8);
  pCStack_24 = (*((this_ptr->vtable)._ub)->getCarrier)(this_ptr);
  if (fStack_44 == 0.0) {
    fStack_30 = fStack_44;
    for (fStack_34 = fStack_44; (int)fStack_34 < g_CDemonSetPtr->actor_count;
        fStack_34 = (float)((int)fStack_34 + 1)) {
      pCVar1 = *(CDemonActor **)((int)g_CDemonSetPtr->actors + (int)fStack_30);
      if ((pCVar1 != this_ptr) && (pCVar1 != pCStack_24)) {
        this_ptr_00 = (CCharacter *)
                      core_actor_cpp_castToClassHash_FUN_0040c8f0
                                (pCVar1,g_CCharacterClassInfo.name_hash);
        if (this_ptr_00 == (CCharacter *)0x0) {
          pCStack_1c = (CTrigger *)
                       core_actor_cpp_castToClassHash_FUN_0040c8f0
                                 (pCVar1,g_CTriggerClassInfo.name_hash);
          if (pCStack_1c == (CTrigger *)0x0) {
            pCStack_20 = (CGlass *)
                         core_actor_cpp_castToClassHash_FUN_0040c8f0
                                   (pCVar1,g_CGlassClassInfo.name_hash);
            if (pCStack_20 != (CGlass *)0x0) {
              fVar15 = fStack_28;
              core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408de0
                        ((CDemonActor *)pCStack_20,(CVector3f *)auStack_134,
                         (CVector3f *)(auStack_10c + 8));
              pCVar14 = &CStack_1a0;
              CStack_1a0.x = (float)auStack_10c._8_4_;
              afStack_194[(uint)bVar12 * -2 + -2] = *(float *)(auStack_100 + (uint)bVar12 * -8);
              afStack_194[(uint)bVar12 * -2 + (uint)bVar12 * -2 + -1] =
                   afStack_f8[(uint)bVar12 * -2 + (uint)bVar12 * -2 + -1];
              (*((pCStack_20->base).vtable._ub)->getBoundingBox)(&pCStack_20->base,&CStack_1c4);
              pCVar7 = &CStack_1c4;
              pCVar11 = &CStack_1dc;
              for (iVar5 = 6; iVar5 != 0; iVar5 = iVar5 + -1) {
                (pCVar11->min).x = (pCVar7->min).x;
                pCVar7 = (CBoundingBox3D *)((int)pCVar7 + ((uint)bVar12 * -2 + 1) * 4);
                pCVar11 = (CBoundingBox3D *)((int)pCVar11 + ((uint)bVar12 * -2 + 1) * 4);
              }
              iVar5 = core_box_cpp_CBoundingBox3D_doesSphereIntersect_FUN_0041bc20
                                (&CStack_1dc,pCVar14,fVar15);
              if (iVar5 != 0) {
                core_charactr_cpp_SDamageInfo_ctor_FUN_004222d0((SDamageInfo *)(auStack_2d4 + 0x2c))
                ;
                pCVar3 = pCStack_20;
                (*((this_ptr->vtable)._ub)->fillAttackDamageInfo)
                          (this_ptr,hit_type,(SDamageInfo *)(auStack_2d4 + 0x2c),&pCStack_20->base);
                (*((this_ptr->vtable)._ub)->playAttackHitEffects)
                          (this_ptr,hit_type,&SStack_298,&pCVar3->base);
                iVar5 = core_glass_cpp_CGlass_checkBreakableCondition_FUN_004c72d0(pCVar3);
                if (iVar5 != 0) {
                  core_glass_cpp_CGlass_shatter_FUN_004c6d40(pCVar3,(CVector3f *)auStack_114);
                }
              }
            }
          }
          else {
            iVar5 = core_trigger_cpp_CTrigger_acceptsDamageFrom_FUN_00578570(pCStack_1c,this_ptr);
            if (iVar5 != 0) {
              fVar15 = fStack_28;
              core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408de0
                        (&pCStack_1c->base,(CVector3f *)auStack_134,(CVector3f *)(auStack_114 + 4));
              pCVar4 = pCStack_1c;
              pCVar14 = &CStack_1ac;
              CStack_1ac.x = (float)auStack_114._4_4_;
              *(uint *)((int)&CStack_1ac + (uint)bVar12 * -8 + 4) =
                   *(uint *)(auStack_10c + (uint)bVar12 * -8);
              *(uint *)((int)&CStack_1ac + (uint)bVar12 * -8 + (uint)bVar12 * -8 + 8) =
                   *(uint *)(auStack_10c + (uint)bVar12 * -8 + (uint)bVar12 * -8 + 4);
              (*((pCVar4->base).vtable._ub)->getBoundingBox)(&pCVar4->base,&CStack_224);
              pCVar7 = &CStack_224;
              pfVar10 = (float *)auStack_20c;
              for (iVar5 = 6; iVar5 != 0; iVar5 = iVar5 + -1) {
                *pfVar10 = (pCVar7->min).x;
                pCVar7 = (CBoundingBox3D *)((int)pCVar7 + ((uint)bVar12 * -2 + 1) * 4);
                pfVar10 = pfVar10 + (uint)bVar12 * -2 + 1;
              }
              iVar5 = core_box_cpp_CBoundingBox3D_doesSphereIntersect_FUN_0041bc20
                                ((CBoundingBox3D *)auStack_20c,pCVar14,fVar15);
              if (iVar5 != 0) {
                core_charactr_cpp_SDamageInfo_ctor_FUN_004222d0((SDamageInfo *)auStack_35c);
                pCVar4 = pCStack_1c;
                (*((this_ptr->vtable)._ub)->fillAttackDamageInfo)
                          (this_ptr,hit_type,(SDamageInfo *)auStack_35c,&pCStack_1c->base);
                engine_console_cpp_CConsole_printf_FUN_00436710
                          (g_CConsolePtr,"%s causing %5.2f damage to %s\n",this_ptr,
                           SUB84(__BITCAST_UINT64((double)fStack_348),0),(int)((ulonglong)(double)fStack_348 >> 0x20),
                           pCVar4);
                core_trigger_cpp_CTrigger_applyDamage_FUN_005785b0(pCVar4,fStack_348);
                (*((this_ptr->vtable)._ub)->playAttackHitEffects)
                          (this_ptr,hit_type,(SDamageInfo *)(auStack_35c + 0x10),&pCVar4->base);
              }
            }
          }
        }
        else if (((pCStack_24 == (CDemonActor *)0x0) ||
                 (iVar5 = (*(((this_ptr_00->base).vtable._uc)->_uc).isInvulnerable)(this_ptr_00),
                 iVar5 == 0)) ||
                (iVar5 = core_actor_cpp_isOfClass_FUN_0040c840(&pCStack_20->base,"CHero"),
                iVar5 == 0)) {
          core_charactr_cpp_SDamageInfo_ctor_FUN_004222d0((SDamageInfo *)auStack_320);
          (*((this_ptr->vtable)._ub)->fillAttackDamageInfo)
                    (this_ptr,hit_type,(SDamageInfo *)auStack_320,(CDemonActor *)this_ptr_00);
          iVar5 = (*(((this_ptr_00->base).vtable._uc)->_uc).checkCylinderCollisionWorld)
                            (this_ptr_00,(CVector3f *)auStack_10c,(float)pCStack_18,
                             (SDamageInfo *)(auStack_320 + 0x10));
          if ((iVar5 != 0) && (0.0 < (double)(float)auStack_304._8_4_)) {
            blood_type = 0x40a4b3;
            dVar13 = round
                               ((double)(float)auStack_304._8_4_ * 0.5 + 1.0);
            hit_type = (int)ROUND(dVar13);
            core_gore_cpp_CGore_spawnBloodBurst_FUN_004c9850
                      (g_CGorePtr,(CVector3f *)auStack_100,(CVector3f *)(auStack_180 + 8),hit_type,
                       blood_type);
            (*((this_ptr->vtable)._ub)->playAttackHitEffects)
                      (this_ptr,hit_type,(SDamageInfo *)auStack_304,(CDemonActor *)this_ptr_00);
          }
          iVar5 = (*(((this_ptr_00->base).vtable._uc)->_uc).checkCylinderCollisionWorld)
                            (this_ptr_00,(CVector3f *)(auStack_80 + 8),(float)this_ptr,
                             (SDamageInfo *)(auStack_304 + 0x10));
          if ((iVar5 != 0) && (dStack_3a0 = (double)fStack_2e0, 0.0 < dStack_3a0)) {
            fStack_3b4 = (float)this_ptr_00->blood_type;
            fVar15 = 5.936801e-39;
            dVar13 = round(dStack_3a0 * 0.5 + 1.0);
            core_gore_cpp_CGore_spawnBloodBurst_FUN_004c9850
                      (g_CGorePtr,&CStack_6c,&CStack_15c,(int)ROUND(dVar13),(EBloodType)fVar15);
            (*((this_ptr->vtable)._ub)->playAttackHitEffects)
                      (this_ptr,hit_type,(SDamageInfo *)auStack_2e8,(CDemonActor *)this_ptr_00);
          }
        }
      }
      fStack_30 = (float)((int)fStack_30 + 4);
    }
  }
  if (fStack_44 == 1.4013e-45) {
    core_setcolid_cpp_CDemonSet_setRayType_FUN_00537eb0(g_CDemonSetPtr,1);
    core_setcolid_cpp_CDemonSet_ignore_FUN_00537e30(g_CDemonSetPtr,this_ptr);
    core_setcolid_cpp_CDemonSet_skipExactCollisions_FUN_00537df0(g_CDemonSetPtr);
    if (pCStack_24 != (CDemonActor *)0x0) {
      core_setcolid_cpp_CDemonSet_ignore_FUN_00537e30(g_CDemonSetPtr,pCStack_24);
    }
    iStack_38 = 0;
    while ((fStack_14 = core_setcolid_cpp_CDemonSet_raycast_FUN_00535ee0
                                  (g_CDemonSetPtr,(CVector3f *)auStack_80,(CVector3f *)auStack_134),
           0.0 <= fStack_14 && (fStack_14 <= 1.0))) {
      pCStack_18 = (CCharacter *)
                   core_actor_cpp_castToClassHash_FUN_0040c8f0
                             (g_CDemonSetPtr->collision_actor,g_CCharacterClassInfo.name_hash);
      if ((pCStack_18 != (CCharacter *)0x0) &&
         (EVar2 = (*(((pCStack_18->base).vtable._uc)->_uc).getDeathState)(pCStack_18),
         0 < (int)EVar2)) {
        fStack_14 = 0.0;
      }
      pCVar3 = (CGlass *)
               core_actor_cpp_castToClassHash_FUN_0040c8f0
                         (g_CDemonSetPtr->collision_actor,g_CGlassClassInfo.name_hash);
      pCVar4 = (CTrigger *)
               core_actor_cpp_castToClassHash_FUN_0040c8f0
                         (g_CDemonSetPtr->collision_actor,g_CTriggerClassInfo.name_hash);
      pCStack_40 = pCVar4;
      pCStack_3c = (CCrate *)
                   core_actor_cpp_castToClassHash_FUN_0040c8f0
                             (g_CDemonSetPtr->collision_actor,g_CCrateClassInfo.name_hash);
      this_ptr_01 = (CFlameCan *)
                    core_actor_cpp_castToClassHash_FUN_0040c8f0
                              (g_CDemonSetPtr->collision_actor,g_CFlameCanClassInfo.name_hash);
      pCVar1 = pCStack_24;
      if (pCStack_18 == (CCharacter *)0x0) {
        if (pCVar3 == (CGlass *)0x0) {
          if (pCVar4 == (CTrigger *)0x0) {
            if (pCStack_3c == (CCrate *)0x0) {
              if (this_ptr_01 == (CFlameCan *)0x0) {
                return 0;
              }
              core_flamecan_cpp_CFlameCan_ignite_FUN_004a08d0(this_ptr_01);
            }
            else {
              core_crate_cpp_CCrate_explode_FUN_0043a350(pCStack_3c);
            }
          }
          else {
            iVar5 = core_trigger_cpp_CTrigger_acceptsDamageFrom_FUN_00578570(pCVar4,this_ptr);
            if (iVar5 != 0) {
              core_charactr_cpp_SDamageInfo_ctor_FUN_004222d0((SDamageInfo *)auStack_398);
              (*((this_ptr->vtable)._ub)->fillAttackDamageInfo)
                        (this_ptr,hit_type,(SDamageInfo *)auStack_398,(CDemonActor *)pCVar4);
              engine_console_cpp_CConsole_printf_FUN_00436710
                        (g_CConsolePtr,"%s causing %5.2f damage to %s\n",this_ptr,
                         SUB84(__BITCAST_UINT64((double)(float)pCStack_384),0),
                         (int)((ulonglong)(double)(float)pCStack_384 >> 0x20),pCVar4);
              core_trigger_cpp_CTrigger_applyDamage_FUN_005785b0(pCVar4,(float)pCStack_384);
              (*((this_ptr->vtable)._ub)->playAttackHitEffects)
                        (this_ptr,hit_type,(SDamageInfo *)(auStack_398 + 0x10),(CDemonActor *)0x0);
            }
            core_setcolid_cpp_CDemonSet_ignore_FUN_00537e30(g_CDemonSetPtr,&pCStack_40->base);
          }
        }
        else {
          core_charactr_cpp_SDamageInfo_ctor_FUN_004222d0((SDamageInfo *)(auStack_2e8 + 4));
          (*((this_ptr->vtable)._ub)->fillAttackDamageInfo)
                    (this_ptr,hit_type,(SDamageInfo *)(auStack_2e8 + 4),(CDemonActor *)pCVar3);
          (*((this_ptr->vtable)._ub)->playAttackHitEffects)
                    (this_ptr,hit_type,(SDamageInfo *)auStack_2d4,(CDemonActor *)pCVar3);
          iVar5 = core_glass_cpp_CGlass_checkBreakableCondition_FUN_004c72d0(pCVar3);
          if (iVar5 == 0) {
            return 0;
          }
          core_glass_cpp_CGlass_shatter_FUN_004c6d40
                    (pCVar3,&g_CDemonSetPtr->collision_impact_position);
        }
      }
      else if (((pCStack_24 == (CDemonActor *)0x0) ||
               (iVar5 = (*(((pCStack_18->base).vtable._uc)->_uc).isInvulnerable)(pCStack_18),
               iVar5 == 0)) ||
              (iVar5 = core_actor_cpp_isOfClass_FUN_0040c840(pCVar1,"CHero"), iVar5 == 0))
      {
        core_charactr_cpp_SDamageInfo_ctor_FUN_004222d0((SDamageInfo *)&stack0xfffffc2c);
        (*((this_ptr->vtable)._ub)->fillAttackDamageInfo)
                  (this_ptr,hit_type,(SDamageInfo *)&stack0xfffffc2c,&pCStack_18->base);
        CStack_15c.z = (g_CDemonSetPtr->ray_target).x - (g_CDemonSetPtr->ray_origin).x;
        CStack_150.x = (g_CDemonSetPtr->ray_target).y - (g_CDemonSetPtr->ray_origin).y;
        CStack_150.y = (g_CDemonSetPtr->ray_target).z - (g_CDemonSetPtr->ray_origin).z;
        fStack_4c = CStack_15c.z;
        afStack_60[(uint)bVar12 * -2 + 6] = *(float *)((int)&CStack_150 + (uint)bVar12 * -8);
        afStack_60[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 7] =
             *(float *)((int)&CStack_150 + (uint)bVar12 * -8 + (uint)bVar12 * -8 + 4);
        pCStack_1c = (CTrigger *)
                     ((float)10 /
                     SQRT(fStack_44 * fStack_44 + fStack_4c * fStack_4c + fStack_48 * fStack_48));
        afStack_b0[1] = fStack_4c * (float)pCStack_1c;
        CStack_a8.x = fStack_48 * (float)pCStack_1c;
        CStack_a8.y = fStack_44 * (float)pCStack_1c;
        afStack_60[2] = fStack_4c * (float)pCStack_1c;
        afStack_60[(uint)bVar12 * -2 + 3] = afStack_b0[(uint)bVar12 * -2 + 2];
        afStack_60[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 4] =
             afStack_b0[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 3];
        if ((float *)&stack0xfffffc48 != afStack_60 + 2) {
          fStack_3b4 = afStack_60[3];
          fStack_3b0 = fStack_50;
        }
        core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408de0
                  (&unaff_ESI->base,&g_CDemonSetPtr->collision_impact_position,
                   (CVector3f *)auStack_d0);
        CStack_6c.z = (float)auStack_d0._0_4_;
        afStack_60[(uint)bVar12 * -2] = afStack_c8[(uint)bVar12 * -2 + -1];
        afStack_60[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1] =
             afStack_c8[(uint)bVar12 * -2 + (uint)bVar12 * -2];
        if (&fStack_3a8 != &CStack_6c.z) {
          fStack_3a8 = CStack_6c.z;
          fStack_3a4 = afStack_60[0];
          dStack_3a0 = __BITCAST_DOUBLE(CONCAT44(dStack_3a0._4_4_,afStack_60[1]));
        }
        (*(((unaff_ESI->base).vtable._uc)->_uc).processDamage)
                  (unaff_ESI,(SDamageInfo *)&stack0xfffffc3c);
        (*((this_ptr->vtable)._ub)->playAttackHitEffects)
                  (this_ptr,hit_type,(SDamageInfo *)&stack0xfffffc44,&unaff_ESI->base);
        core_setcolid_cpp_CDemonSet_ignore_FUN_00537e30
                  (g_CDemonSetPtr,g_CDemonSetPtr->collision_actor);
      }
      iStack_38 = iStack_38 + 1;
      if (3 < iStack_38) {
        return 0;
      }
    }
  }
  return 0;
}
