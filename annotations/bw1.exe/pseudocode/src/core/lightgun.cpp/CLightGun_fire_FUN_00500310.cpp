// Name: core_lightgun.cpp_CLightGun_fire_FUN_00500310
// Address: 00500310
// Address Range: [[00500310, 00500d1b]]
// Convention: __cdecl
// Signature: int __cdecl core_lightgun_cpp_CLightGun_fire_FUN_00500310(CLightGun *this_ptr)

#include "nocturne.h"

int __cdecl core_lightgun_cpp_CLightGun_fire_FUN_00500310(CLightGun *this_ptr)

{
  float fVar1;
  CHero *this_ptr_00;
  CLightGun *pCVar2;
  bool bVar3;
  uint class_name_hash;
  int iVar4;
  float *pfVar5;
  EDeathState EVar6;
  CDemonActor *pCVar7;
  CLightGun *pCVar8;
  int iVar9;
  CLocation *position;
  uint *puVar10;
  uint *puVar11;
  CCharacter **ppCVar12;
  byte bVar13;
  int in_stack_00000054;
  float afStackY_1118 [21];
  CPlatform *apCStackY_10c4 [7];
  float afStackY_10a8 [928];
  CDemonSet *pCVar14;
  double dVar15;
  uint uVar16;
  float *hit_points;
  CVector3f *pCVar17;
  CDemonActor *in_stack_fffffe04;
  float in_stack_fffffe08;
  float fStack_1f4;
  EDamageType EStack_1c8;
  byte auStack_1b4 [8];
  float fStack_1ac;
  float fStack_1a8;
  float fStack_1a4;
  float fStack_1a0;
  EDamageType EStack_184;
  CCharacter *pCStack_180;
  CCharacter *pCStack_178;
  float fStack_174;
  float fStack_170;
  byte auStack_160 [28];
  byte auStack_144 [24];
  float afStack_12c [5];
  CVector3f CStack_118;
  CVector3f CStack_10c;
  CVector3f CStack_fc;
  float fStack_f0;
  float afStack_ec [2];
  CVector3f CStack_e4;
  float fStack_d8;
  CPlatform *apCStack_d4 [5];
  float fStack_c0;
  float fStack_bc;
  CVector3f aCStack_b8 [2];
  CVector3f CStack_a0;
  CVector3f CStack_94;
  byte auStack_84 [12];
  float afStack_78 [2];
  CVector3f aCStack_70 [3];
  CVector3f CStack_4c;
  float afStack_40 [4];
  CCharacter *pCStack_30;
  CLightGun *pCStack_2c;
  CVector3f CStack_28;
  CCharacter *pCStack_1c;
  CLightGun *pCStack_18;
  CCharacter *pCStack_14;
  
  bVar13 = 0;
  iVar4 = core_weapon_cpp_CWeapon_fire_FUN_005adde0(&this_ptr->base);
  if (iVar4 == 0) {
    core_sound_cpp_CSound_playActorSound_FUN_0057d8a0
              (g_CSound_PTR_006236b8,(CDemonActor *)this_ptr,"shotgun-noammo.wav",
               &(g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->base).base.location.position);
  }
  else if (2.0f <= this_ptr->charge_level) {
    fVar1 = (this_ptr->base).bolt_velocity;
    this_ptr->charge_level = 0.0;
    this_ptr->beam_length = fVar1;
    (*(((this_ptr->base).base.vtable._uc)->_uc).isInvulnerable)((CCharacter *)this_ptr);
    fStack_bc = CStack_10c.x;
    *(uint *)((int)aCStack_b8 + (uint)bVar13 * -8) =
         *(uint *)((int)&CStack_10c + (uint)bVar13 * -8 + 4);
    *(uint *)((int)aCStack_b8 + ((uint)bVar13 * -2 + (uint)bVar13 * -2 + -1) * 4 + 8) =
         *(uint *)(&stack0xffffff00 + (uint)bVar13 * -8 + (uint)bVar13 * -8 + -4);
    aCStack_b8[0].z = aCStack_b8[0].z + -4.0f;
    core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
              ((CDemonActor *)this_ptr,aCStack_b8,(CVector3f *)(auStack_144 + 0x14));
    CStack_a0.x = (float)auStack_144._20_4_;
    *(float *)((int)&CStack_a0 + (uint)bVar13 * -8 + 4) = afStack_12c[(uint)bVar13 * -2];
    *(float *)((int)&CStack_a0 + ((uint)bVar13 * -2 + (uint)bVar13 * -2) * 4 + 8) =
         afStack_12c[(uint)bVar13 * -2 + (uint)bVar13 * -2 + 1];
    CStack_94.z = (this_ptr->base).bolt_velocity;
    CStack_94.x = 0.0;
    CStack_94.y = 0.0;
    afStack_40[3] = CStack_94.z;
    core_actor_cpp_CDemonActor_transformVector_FUN_00408ac0
              ((CDemonActor *)this_ptr,&CStack_94,(CVector3f *)(auStack_84 + 8));
    fVar1 = CStack_a0.x;
    CStack_fc.z = (float)auStack_84._8_4_;
    afStack_ec[(uint)bVar13 * -2 + -1] = afStack_78[(uint)bVar13 * -2];
    afStack_ec[(uint)bVar13 * -2 + (uint)bVar13 * -2] =
         afStack_78[(uint)bVar13 * -2 + (uint)bVar13 * -2 + 1];
    CStack_e4.z = fVar1 + CStack_fc.z;
    fStack_d8 = CStack_a0.y + fStack_f0;
    apCStack_d4[0] = (CPlatform *)(CStack_a0.z + afStack_ec[0]);
    aCStack_70[0].x = fVar1 + CStack_fc.z;
    *(CPlatform **)((int)aCStack_70 + (uint)bVar13 * -8 + 4) = apCStack_d4[(uint)bVar13 * -2 + -1];
    *(CPlatform **)((int)aCStack_70 + (uint)bVar13 * -8 + (uint)bVar13 * -8 + 8) =
         apCStack_d4[(uint)bVar13 * -2 + (uint)bVar13 * -2];
    CStack_118.x = CStack_a0.x;
    *(uint *)((int)&CStack_118 + (uint)bVar13 * -8 + 4) =
         *(uint *)((int)&CStack_a0 + (uint)bVar13 * -8 + 4);
    pCVar14 = g_CDemonSetPtr;
    *(uint *)((int)&CStack_118 + (uint)bVar13 * -8 + (uint)bVar13 * -8 + 8) =
         *(uint *)((int)&CStack_a0 + ((uint)bVar13 * -2 + (uint)bVar13 * -2) * 4 + 8);
    core_setcolid_cpp_CDemonSet_init_FUN_00559220(pCVar14);
    core_setcolid_cpp_CDemonSet_setRayTypeLaser_FUN_00559310(g_CDemonSetPtr,1,0xff,0xff,0xff);
    core_setcolid_cpp_CDemonSet_skipExactCollisions_FUN_00559210(g_CDemonSetPtr);
    core_setcolid_cpp_CDemonSet_ignore_FUN_00559250(g_CDemonSetPtr,(CDemonActor *)this_ptr);
    pCVar7 = (this_ptr->base).carried_by_actor;
    if (pCVar7 != (CDemonActor *)0x0) {
      core_setcolid_cpp_CDemonSet_ignore_FUN_00559250(g_CDemonSetPtr,pCVar7);
    }
    core_setcolid_cpp_CDemonSet_pushRaytraceState_FUN_00558eb0(g_CDemonSetPtr);
    iVar4 = 0;
    do {
      pfVar5 = (float *)core_setcolid_cpp_CDemonSet_raycast_FUN_00557300
                                  (g_CDemonSetPtr,&CStack_118,aCStack_70);
      class_name_hash = g_CCharacterClassInfo.name_hash;
      dVar15 = (double)(float)pfVar5;
      hit_points = pfVar5;
      if ((dVar15 < 0.0) || (1.0 < dVar15)) break;
      this_ptr->beam_length = (this_ptr->base).bolt_velocity * (float)pfVar5;
      pCStack_1c = (CCharacter *)
                   core_actor_cpp_castToClassHash_FUN_0040c600
                             (g_CDemonSetPtr->collision_actor,class_name_hash);
      if ((pCStack_1c != (CCharacter *)0x0) &&
         (EVar6 = (*(((pCStack_1c->base).vtable._uc)->_uc).getDeathState)(pCStack_1c),
         0 < (int)EVar6)) {
        pCStack_18 = (CLightGun *)0x0;
      }
      pCVar7 = core_actor_cpp_castToClassHash_FUN_0040c600
                         (g_CDemonSetPtr->collision_actor,g_CGlassClassInfo.name_hash);
      pCVar8 = (CLightGun *)
               core_actor_cpp_castToClassHash_FUN_0040c600
                         (g_CDemonSetPtr->collision_actor,g_CTriggerClassInfo.name_hash);
      pCStack_2c = pCVar8;
      if (pCStack_1c != (CCharacter *)0x0) {
        iVar9 = (*(((pCStack_1c->base).vtable._uc)->_uc).isInvulnerable)(pCStack_1c);
        pCVar14 = g_CDemonSetPtr;
        if ((iVar9 != 0) && (iVar4 == 0)) {
          this_ptr->charge_level = 2.0f;
          core_setcolid_cpp_CDemonSet_popRaytraceState_FUN_00559060(pCVar14);
          core_setcolid_cpp_CDemonSet_init_FUN_00559220(g_CDemonSetPtr);
          return 0;
        }
        break;
      }
      if (pCVar7 == (CDemonActor *)0x0) {
        if (pCVar8 != (CLightGun *)0x0) {
          core_trigger_cpp_CTrigger_onProjectileHit_FUN_0059bdd0((CTrigger *)pCVar8);
          iVar4 = core_trigger_cpp_CTrigger_acceptsDamageFrom_FUN_0059bdf0
                            ((CTrigger *)pCVar8,(CDemonActor *)this_ptr);
          if (iVar4 != 0) {
            hit_points = (float *)(*(((this_ptr->base).base.vtable._uc)->_uc).getGrabbed)
                                            ((CCharacter *)this_ptr,SUB84(__BITCAST_UINT64(dVar15),0),
                                             (int)((ulonglong)dVar15 >> 0x20));
            dVar15 = __BITCAST_DOUBLE(CONCAT44(pCVar8,0x5007af));
            core_trigger_cpp_CTrigger_applyDamage_FUN_0059be30((CTrigger *)pCVar8,(float)hit_points)
            ;
          }
          core_setcolid_cpp_CDemonSet_ignore_FUN_00559250(g_CDemonSetPtr,(CDemonActor *)pCStack_2c);
          break;
        }
      }
      else {
        core_setcolid_cpp_CDemonSet_ignore_FUN_00559250(g_CDemonSetPtr,pCVar7);
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < 1);
    core_setcolid_cpp_CDemonSet_popRaytraceState_FUN_00559060(g_CDemonSetPtr);
    core_lightgun_cpp_CLightGun_updateBeamLight_FUN_00500090(this_ptr);
    CStack_28.z = 0.0;
    CStack_28.x = (float)&EStack_184;
    CStack_28.y = 0.0;
    do {
      uVar16 = (uint)((ulonglong)dVar15 >> 0x20);
      if (g_CDemonSetPtr->character_count <= (int)CStack_28.z) {
        core_setcolid_cpp_CDemonSet_init_FUN_00559220(g_CDemonSetPtr);
        core_sound_cpp_CSound_playActorSound_FUN_0057d8a0
                  (g_CSound_PTR_006236b8,(CDemonActor *)this_ptr,"cre-fire.wav",&CStack_a0)
        ;
        sound_sndmain_cpp_setSfxVolume_FUN_00573950(this_ptr->sfx_handle,2.0f);
        this_ptr->fire_flash_pending = 1;
        this_ptr->hit_enemy = 1;
        (this_ptr->base).fire_cooldown_timer = 2.0f;
        return 1;
      }
      pCStack_30 = *(CCharacter **)
                    ((int)((int)(g_CDemonSetPtr->cameras + 0xcc3) + 0x7e4) +
                    (int)((int)CStack_28.y + -0x728));
      iVar4 = (*(((pCStack_30->base).vtable._uc)->_uc).isInvulnerable)(pCStack_30);
      pCVar8 = pCStack_2c;
      if ((iVar4 == 0) &&
         ((((iVar4 = core_actor_cpp_isOfClass_FUN_0040c550
                               ((CDemonActor *)pCStack_2c,"CGhoul"), iVar4 != 0 ||
            (iVar4 = core_actor_cpp_isOfClass_FUN_0040c550((CDemonActor *)pCVar8,"CTVBat"),
            iVar4 != 0)) ||
           (iVar4 = core_actor_cpp_isOfClass_FUN_0040c550
                              ((CDemonActor *)pCVar8,"CBatCreature"), iVar4 != 0)) ||
          ((iVar4 = core_actor_cpp_isOfClass_FUN_0040c550
                              ((CDemonActor *)pCVar8,"CWerewolf"), iVar4 != 0 ||
           (iVar4 = core_actor_cpp_isOfClass_FUN_0040c550
                              ((CDemonActor *)pCVar8,"CSvetlana"), iVar4 != 0)))))) {
LAB_00500809:
        pCVar8 = pCStack_2c;
        (*((pCStack_2c->base).base.vtable._ub)->getBoundingBox)
                  ((CDemonActor *)pCStack_2c,(CBoundingBox3D *)auStack_144);
        dVar15 = __BITCAST_DOUBLE(CONCAT44(uVar16,(CVector3f *)(auStack_160 + 0x10)));
        position = &(pCVar8->base).base.location;
        puVar10 = (uint *)auStack_144;
        puVar11 = (uint *)(auStack_160 + 4);
        for (iVar4 = 6; iVar4 != 0; iVar4 = iVar4 + -1) {
          *puVar11 = *puVar10;
          puVar10 = puVar10 + (uint)bVar13 * -2 + 1;
          puVar11 = puVar11 + (uint)bVar13 * -2 + 1;
        }
        iVar4 = core_dcamera_cpp_CDemonCamera_isBoundingBoxVisible_FUN_00452de0
                          (&g_CDemonLightInstance.base,&position->position,
                           &(pCVar8->base).base.orient.vec,(CVector3f *)(auStack_160 + 4),
                           (CVector3f *)(auStack_160 + 0x10));
        if (iVar4 != 0) {
          dVar15 = __BITCAST_DOUBLE(CONCAT44((int)((ulonglong)dVar15 >> 0x20),pCStack_2c));
          engine_console_cpp_CConsole_printf_FUN_00445430
                    (g_CConsolePtr,"%s in volume\n",pCStack_2c);
          this_ptr_00 = g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4];
          fStack_c0 = (this_ptr_00->base).base.location.position.x - (position->position).x;
          fStack_bc = (this_ptr_00->base).base.location.position.y -
                      (pCVar8->base).base.location.position.y;
          aCStack_b8[0].x =
               (this_ptr_00->base).base.location.position.z -
               (pCVar8->base).base.location.position.z;
          CStack_4c.y = fStack_c0;
          afStack_40[(uint)bVar13 * -2 + -1] = (&fStack_bc)[(uint)bVar13 * -2];
          afStack_40[(uint)bVar13 * -2 + (uint)bVar13 * -2] =
               *(float *)((int)aCStack_b8 + ((uint)bVar13 * -2 + (uint)bVar13 * -2) * 4);
          if (SQRT(afStack_40[0] * afStack_40[0] +
                   CStack_4c.y * CStack_4c.y + CStack_4c.z * CStack_4c.z) < (float)4
             ) {
            pCVar7 = (CDemonActor *)((ulonglong)dVar15 >> 0x20);
            core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
                      ((CDemonActor *)this_ptr_00,&position->position,&CStack_fc);
            auStack_84._0_4_ = CStack_fc.x;
            *(uint *)(auStack_84 + (uint)bVar13 * -8 + 4) =
                 *(uint *)((int)&CStack_fc + (uint)bVar13 * -8 + 4);
            afStack_78[(uint)bVar13 * -2 + (uint)bVar13 * -2 + -1] =
                 *(float *)((int)&CStack_fc + ((uint)bVar13 * -2 + (uint)bVar13 * -2) * 4 + 8);
            auStack_84._4_4_ = 0.0;
            core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_005a7520
                      ((CVector3f *)auStack_84,&CStack_e4);
            core_charactr_cpp_SDamageInfo_ctor_FUN_0042c010((SDamageInfo *)&stack0xfffffdfc);
            fStack_1f4 = (float)(*(((this_ptr->base).base.vtable._uc)->_uc).getGrabbed)
                                          ((CCharacter *)this_ptr,pCVar7,(int)hit_points);
            EStack_1c8 = DAMAGE_TYPE_BURN;
            dVar15 = 3.570816427591253e-307;
            (*(((((CDemonActor *)CStack_28.z)->vtable)._uc)->_uc).processDamage)
                      ((CCharacter *)CStack_28.z,(SDamageInfo *)&stack0xfffffe08);
          }
          pCVar8 = pCStack_18;
          this_ptr = (CLightGun *)&stack0xffffff00;
          core_setcolid_cpp_CDemonSet_pushRaytraceState_FUN_00558eb0(g_CDemonSetPtr);
          (*((pCStack_18->base).base.vtable._ub)->getBoundingBox)
                    ((CDemonActor *)pCStack_18,(CBoundingBox3D *)auStack_160);
          puVar10 = (uint *)auStack_160;
          ppCVar12 = &pCStack_178;
          for (iVar4 = 6; iVar4 != 0; iVar4 = iVar4 + -1) {
            *ppCVar12 = (CCharacter *)*puVar10;
            puVar10 = puVar10 + (uint)bVar13 * -2 + 1;
            ppCVar12 = ppCVar12 + (uint)bVar13 * -2 + 1;
          }
          core_actor_cpp_CVector3f_ctor_FUN_0040cfe0(&CStack_10c);
          CStack_10c.x = (float)pCStack_178 + *pfVar5;
          CStack_10c.y = fStack_174 + pfVar5[1];
          pCVar17 = aCStack_b8;
          CStack_10c.z = fStack_170 + pfVar5[2];
          afStack_40[0] = (float)pCStack_178 + *pfVar5;
          afStack_40[(uint)bVar13 * -2 + 1] = *(float *)((int)&CStack_10c + (uint)bVar13 * -8 + 4);
          afStack_40[(uint)bVar13 * -2 + (uint)bVar13 * -2 + 2] =
               *(float *)(&stack0xffffff00 + (uint)bVar13 * -8 + (uint)bVar13 * -8 + -4);
          core_actor_cpp_CVector3f_ctor_FUN_0040cfe0(pCVar17);
          pCVar2 = pCStack_18;
          pCVar17 = &CStack_4c;
          aCStack_b8[0].x = afStack_40[0] * 0.5f;
          aCStack_b8[0].y = afStack_40[1] * 0.5f;
          aCStack_b8[0].z = afStack_40[2] * 0.5f;
          CStack_4c.x = afStack_40[0] * 0.5f;
          afStack_40[(uint)bVar13 * -2 + -2] =
               *(float *)((int)aCStack_b8 + ((uint)bVar13 * -2 + -1) * 4 + 8);
          afStack_40[(uint)bVar13 * -2 + (uint)bVar13 * -2 + -1] =
               *(float *)((int)aCStack_b8 + ((uint)bVar13 * -2 + (uint)bVar13 * -2) * 4 + 8);
          core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                    ((CDemonActor *)pCVar2,pCVar17,&CStack_94);
          CStack_28.x = CStack_94.x;
          *(uint *)((int)&CStack_28 + (uint)bVar13 * -8 + 4) =
               *(uint *)((int)&CStack_94 + ((uint)bVar13 * -2 + -1) * 4 + 8);
          *(uint *)((int)&CStack_28 + ((uint)bVar13 * -2 + (uint)bVar13 * -2) * 4 + 8) =
               *(uint *)((int)&CStack_94 + ((uint)bVar13 * -2 + (uint)bVar13 * -2) * 4 + 8);
          iVar4 = 0;
          bVar3 = false;
          do {
            hit_points = (float *)0x500a74;
            core_setcolid_cpp_CDemonSet_raycast_FUN_00557300
                      (g_CDemonSetPtr,(CVector3f *)this_ptr,&CStack_28);
            pCVar2 = (CLightGun *)g_CDemonSetPtr->collision_actor;
            if (pCVar2 == (CLightGun *)0x0) break;
            if (pCVar2 == pCVar8) {
              bVar3 = true;
              break;
            }
            iVar9 = core_actor_cpp_isOfClass_FUN_0040c550
                              ((CDemonActor *)pCVar2,"CTrigger || CGlass");
            if (iVar9 == 0) break;
            iVar4 = iVar4 + 1;
            core_setcolid_cpp_CDemonSet_ignore_FUN_00559250
                      (g_CDemonSetPtr,g_CDemonSetPtr->collision_actor);
          } while (iVar4 < 3);
          core_setcolid_cpp_CDemonSet_popRaytraceState_FUN_00559060(g_CDemonSetPtr);
          if (bVar3) {
            core_charactr_cpp_SDamageInfo_ctor_FUN_0042c010((SDamageInfo *)auStack_1b4);
            iVar4 = core_lightgun_cpp_CLightGun_isVampireType_FUN_004fff70(pCStack_18);
            if (iVar4 == 0) {
              auStack_1b4._4_4_ = 0.1;
            }
            else {
              (**(code **)(in_stack_00000054 + 0xec))
                        ((CCharacter *)this_ptr,in_stack_fffffe04,(int)in_stack_fffffe08);
            }
            EStack_184 = DAMAGE_TYPE_BURN;
            fStack_1ac = 0.0;
            fStack_1a0 = 0.0;
            fStack_1a4 = 0.0;
            fStack_1a8 = 0.0;
            pCStack_180 = (CCharacter *)this_ptr;
            pCStack_178 = (CCharacter *)
                          (**(code **)(in_stack_00000054 + 0x94))((CDemonActor *)this_ptr);
            in_stack_fffffe04 = (CDemonActor *)(auStack_1b4 + 4);
            (*(((pCStack_14->base).vtable._uc)->_uc).processDamage)
                      (pCStack_14,(SDamageInfo *)in_stack_fffffe04);
          }
        }
      }
      else {
        dVar15 = __BITCAST_DOUBLE(CONCAT44(uVar16,pCStack_2c));
        iVar4 = core_lightgun_cpp_CLightGun_isVampireType_FUN_004fff70(pCStack_2c);
        uVar16 = (uint)((ulonglong)dVar15 >> 0x20);
        if (iVar4 != 0) goto LAB_00500809;
      }
      CStack_28.z = (float)(((CDemonActor *)CStack_28.z)->actor_name + 1);
      CStack_28.y = (float)(((CDemonActor *)CStack_28.y)->actor_name + 4);
    } while( true );
  }
  return 0;
}
