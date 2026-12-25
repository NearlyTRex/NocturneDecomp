// Name: core_lightgun.cpp_CLightGun_fire_FUN_004e2e70
// Address: 004e2e70
// Address Range: [[004e2e70, 004e38cc]]
// Convention: __cdecl
// Signature: int __cdecl core_lightgun_cpp_CLightGun_fire_FUN_004e2e70(CLightGun *this_ptr)

#include "nocturne.h"

/* WARNING: Type propagation algorithm not settling */

int __cdecl core_lightgun_cpp_CLightGun_fire_FUN_004e2e70(CLightGun *this_ptr)

{
  CCharacter *this_ptr_00;
  CHero *this_ptr_01;
  CDemonActor *actor_ptr;
  bool bVar1;
  float fVar2;
  float fVar3;
  EDeathState EVar4;
  CDemonActor *pCVar5;
  CTrigger *this_ptr_02;
  int iVar6;
  CLocation *position;
  float *unaff_EBP;
  CBoundingBox3D *pCVar7;
  int iVar8;
  CVector3f *pCVar9;
  CDemonActor **ppCVar10;
  byte bVar11;
  float afStackY_110c [953];
  CDemonSet *pCVar12;
  uint uVar14;
  double dVar13;
  CDemonActor *in_stack_fffffe04;
  float in_stack_fffffe08;
  float fStack_1f4;
  SDamageInfo SStack_1b4;
  CDemonActor *pCStack_178;
  CVector3f CStack_174;
  CVector3f CStack_168;
  CBoundingBox3D CStack_15c;
  CBoundingBox3D CStack_130;
  CVector3f CStack_118;
  CVector3f aCStack_10c [2];
  CVector3f CStack_f4;
  CVector3f CStack_e8;
  CVector3f CStack_dc;
  CVector3f CStack_cc;
  CVector3f aCStack_c0 [2];
  byte auStack_a8 [12];
  float afStack_9c [2];
  CVector3f CStack_94;
  CVector3f CStack_88;
  float afStack_7c [3];
  CVector3f CStack_70;
  float fStack_64;
  float fStack_60;
  float afStack_5c [4];
  float afStack_4c [6];
  CVector3f CStack_34;
  CVector3f CStack_28;
  CDemonActor *pCStack_1c;
  CCharacter *pCStack_18;
  float fStack_14;
  
  bVar11 = 0;
  if (this_ptr->charge_level < 2.0f) {
    return 0;
  }
  fVar3 = (this_ptr->base).bolt_velocity;
  this_ptr->charge_level = 0.0;
  this_ptr->beam_length = fVar3;
  (*(((this_ptr->base).base.vtable._uc)->_uc).isInvulnerable)((CCharacter *)this_ptr);
  afStack_9c[1] = CStack_130.max.x;
  *(uint *)((int)&CStack_94 + (uint)bVar11 * -8) =
       *(uint *)((int)&CStack_130 + (uint)bVar11 * -8 + 0x10);
  *(uint *)((int)&CStack_94 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 4) =
       *(uint *)((int)&CStack_130 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 0x14);
  CStack_94.z = CStack_94.z + -4.0f;
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70
            ((CDemonActor *)this_ptr,&CStack_94,&CStack_118);
  CStack_e8.x = CStack_118.x;
  *(uint *)((int)&CStack_e8 + (uint)bVar11 * -8 + 4) =
       *(uint *)((int)aCStack_10c + (uint)bVar11 * -8 + -8);
  *(uint *)((int)&CStack_e8 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
       *(uint *)((int)aCStack_10c + (uint)bVar11 * -8 + (uint)bVar11 * -8 + -4);
  CStack_130.min.z = (this_ptr->base).bolt_velocity;
  CStack_130.min.x = 0.0;
  CStack_130.min.y = 0.0;
  core_actor_cpp_CDemonActor_transformVector_FUN_00408cf0
            ((CDemonActor *)this_ptr,&CStack_130.min,&CStack_70);
  fVar3 = CStack_e8.x;
  fStack_64 = CStack_70.x;
  afStack_5c[(uint)bVar11 * -2 + -1] = *(float *)((int)&CStack_70 + (uint)bVar11 * -8 + 4);
  afStack_5c[(uint)bVar11 * -2 + (uint)bVar11 * -2] =
       *(float *)((int)&CStack_70 + ((uint)bVar11 * -2 + (uint)bVar11 * -2 + 1) * 4 + 4);
  afStack_7c[0] = fVar3 + fStack_64;
  afStack_7c[1] = CStack_e8.y + fStack_60;
  afStack_7c[2] = CStack_e8.z + afStack_5c[0];
  aCStack_10c[0].x = fVar3 + fStack_64;
  *(float *)((int)aCStack_10c + (uint)bVar11 * -8 + 4) = afStack_7c[(uint)bVar11 * -2 + 1];
  *(uint *)((int)aCStack_10c + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
       *(uint *)((int)&CStack_70 + ((uint)bVar11 * -2 + (uint)bVar11 * -2 + -2) * 4 + 4);
  CStack_f4.x = CStack_e8.x;
  *(uint *)((int)&CStack_f4 + (uint)bVar11 * -8 + 4) =
       *(uint *)((int)&CStack_e8 + (uint)bVar11 * -8 + 4);
  pCVar12 = g_CDemonSetPtr;
  *(uint *)((int)&CStack_f4 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
       *(uint *)((int)&CStack_e8 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
  core_setcolid_cpp_CDemonSet_init_FUN_00537e00(pCVar12);
  core_setcolid_cpp_CDemonSet_setRayTypeLaser_FUN_00537ef0(g_CDemonSetPtr,1,0xff,0xff,0xff);
  core_setcolid_cpp_CDemonSet_skipExactCollisions_FUN_00537df0(g_CDemonSetPtr);
  core_setcolid_cpp_CDemonSet_ignore_FUN_00537e30(g_CDemonSetPtr,(CDemonActor *)this_ptr);
  pCVar5 = (this_ptr->base).carried_by_actor;
  if (pCVar5 != (CDemonActor *)0x0) {
    core_setcolid_cpp_CDemonSet_ignore_FUN_00537e30(g_CDemonSetPtr,pCVar5);
  }
  iVar8 = 0;
  core_setcolid_cpp_CDemonSet_pushRaytraceState_FUN_00537a90(g_CDemonSetPtr);
  do {
    fVar3 = core_setcolid_cpp_CDemonSet_raycast_FUN_00535ee0(g_CDemonSetPtr,&CStack_f4,aCStack_10c);
    dVar13 = (double)fVar3;
    fStack_14 = fVar3;
    if ((dVar13 < 0.0) || (1.0 < dVar13)) break;
    this_ptr->beam_length = (this_ptr->base).bolt_velocity * fVar3;
    CStack_28.z = (float)core_actor_cpp_castToClassHash_FUN_0040c8f0
                                   (g_CDemonSetPtr->collision_actor,g_CCharacterClassInfo.name_hash)
    ;
    if (((CCharacter *)CStack_28.z != (CCharacter *)0x0) &&
       (EVar4 = (*(((((CCharacter *)CStack_28.z)->base).vtable._uc)->_uc).getDeathState)
                          ((CCharacter *)CStack_28.z), 0 < (int)EVar4)) {
      pCStack_1c = (CDemonActor *)0x0;
    }
    pCVar5 = core_actor_cpp_castToClassHash_FUN_0040c8f0
                       (g_CDemonSetPtr->collision_actor,g_CGlassClassInfo.name_hash);
    this_ptr_02 = (CTrigger *)
                  core_actor_cpp_castToClassHash_FUN_0040c8f0
                            (g_CDemonSetPtr->collision_actor,g_CTriggerClassInfo.name_hash);
    CStack_34.y = (float)this_ptr_02;
    if ((CCharacter *)CStack_28.z != (CCharacter *)0x0) {
      iVar6 = (*(((((CDemonActor *)CStack_28.z)->vtable)._uc)->_uc).isInvulnerable)
                        ((CCharacter *)CStack_28.z);
      pCVar12 = g_CDemonSetPtr;
      if ((iVar6 != 0) && (iVar8 == 0)) {
        this_ptr->charge_level = 2.0f;
        core_setcolid_cpp_CDemonSet_popRaytraceState_FUN_00537c40(pCVar12);
        core_setcolid_cpp_CDemonSet_init_FUN_00537e00(g_CDemonSetPtr);
        return 0;
      }
      break;
    }
    if (pCVar5 == (CDemonActor *)0x0) {
      if (this_ptr_02 != (CTrigger *)0x0) {
        core_trigger_cpp_CTrigger_onProjectileHit_FUN_00578550(this_ptr_02);
        iVar8 = core_trigger_cpp_CTrigger_acceptsDamageFrom_FUN_00578570
                          (this_ptr_02,(CDemonActor *)this_ptr);
        if (iVar8 != 0) {
          fVar3 = (float)(*(((this_ptr->base).base.vtable._uc)->_uc).getGrabbed)
                                   ((CCharacter *)this_ptr,SUB84(__BITCAST_UINT64(dVar13),0),
                                    (int)((ulonglong)dVar13 >> 0x20));
          dVar13 = __BITCAST_DOUBLE(CONCAT44(this_ptr_02,0x4e331b));
          core_trigger_cpp_CTrigger_applyDamage_FUN_005785b0(this_ptr_02,fVar3);
        }
        core_setcolid_cpp_CDemonSet_ignore_FUN_00537e30(g_CDemonSetPtr,(CDemonActor *)CStack_34.y);
        break;
      }
    }
    else {
      core_setcolid_cpp_CDemonSet_ignore_FUN_00537e30(g_CDemonSetPtr,pCVar5);
    }
    iVar8 = iVar8 + 1;
  } while (iVar8 < 1);
  core_setcolid_cpp_CDemonSet_popRaytraceState_FUN_00537c40(g_CDemonSetPtr);
  core_lightgun_cpp_CLightGun_updateBeamLight_FUN_004e2bf0(this_ptr);
  CStack_28.y = 0.0;
  CStack_28.x = (float)&SStack_1b4.damage_type;
  CStack_34.z = 0.0;
  do {
    uVar14 = (uint)((ulonglong)dVar13 >> 0x20);
    if (g_CDemonSetPtr->character_count <= (int)CStack_28.y) {
      core_setcolid_cpp_CDemonSet_init_FUN_00537e00(g_CDemonSetPtr);
      core_sound_cpp_CSound_playActorSound_FUN_0055ae50
                (g_CSound_PTR_0061c068,(CDemonActor *)this_ptr,"cre-fire.wav",&CStack_e8);
      sound_sndmain_cpp_setSfxVolume_FUN_00550f20(this_ptr->sfx_handle,2.0f);
      this_ptr->fire_flash_pending = 1;
      this_ptr->hit_enemy = 1;
      core_weapon_cpp_CWeapon_fire_FUN_0058a290(&this_ptr->base);
      return 1;
    }
    this_ptr_00 = *(CCharacter **)((int)g_CDemonSetPtr->characters + (int)CStack_34.z);
    CStack_34.x = (float)this_ptr_00;
    iVar8 = (*(((this_ptr_00->base).vtable._uc)->_uc).isInvulnerable)(this_ptr_00);
    if (((iVar8 == 0) &&
        ((((iVar8 = core_actor_cpp_isOfClass_FUN_0040c840(&this_ptr_00->base,"CGhoul"),
           iVar8 != 0 ||
           (iVar8 = core_actor_cpp_isOfClass_FUN_0040c840(&this_ptr_00->base,"CTVBat"),
           iVar8 != 0)) ||
          (iVar8 = core_actor_cpp_isOfClass_FUN_0040c840(&this_ptr_00->base,"CBatCreature")
          , iVar8 != 0)) ||
         ((iVar8 = core_actor_cpp_isOfClass_FUN_0040c840(&this_ptr_00->base,"CWerewolf"),
          iVar8 != 0 ||
          (iVar8 = core_actor_cpp_isOfClass_FUN_0040c840(&this_ptr_00->base,"CSvetlana"),
          iVar8 != 0)))))) ||
       (((fVar2 = CStack_34.y,
         iVar8 = core_actor_cpp_isOfClass_FUN_0040c840
                           ((CDemonActor *)CStack_34.y,"CDraculaBride"), iVar8 != 0 ||
         ((iVar8 = core_actor_cpp_isOfClass_FUN_0040c840((CDemonActor *)fVar2,"CBatman"),
          iVar8 != 0 ||
          (iVar8 = core_actor_cpp_isOfClass_FUN_0040c840
                             ((CDemonActor *)fVar2,"CBatCreature"), iVar8 != 0)))) ||
        (iVar8 = core_actor_cpp_isOfClass_FUN_0040c840((CDemonActor *)fVar2,"CBride"),
        iVar8 != 0)))) {
LAB_004e312d:
      fVar2 = CStack_34.y;
      (*((((CDemonActor *)CStack_34.y)->vtable)._ub)->getBoundingBox)
                ((CDemonActor *)CStack_34.y,&CStack_15c);
      dVar13 = __BITCAST_DOUBLE(CONCAT44(uVar14,&CStack_168));
      position = &((CDemonActor *)fVar2)->location;
      pCVar7 = &CStack_15c;
      pCVar9 = &CStack_174;
      for (iVar8 = 6; iVar8 != 0; iVar8 = iVar8 + -1) {
        pCVar9->x = (pCVar7->min).x;
        pCVar7 = (CBoundingBox3D *)((int)pCVar7 + ((uint)bVar11 * -2 + 1) * 4);
        pCVar9 = (CVector3f *)((int)pCVar9 + ((uint)bVar11 * -2 + 1) * 4);
      }
      iVar8 = core_dcamera_cpp_CDemonCamera_isBoundingBoxVisible_FUN_00441720
                        (&g_CDemonLightInstance.base,&position->position,
                         &(((CDemonActor *)fVar2)->orient).vec,&CStack_174,&CStack_168);
      if (iVar8 != 0) {
        dVar13 = __BITCAST_DOUBLE(CONCAT44((int)((ulonglong)dVar13 >> 0x20),CStack_34.y));
        engine_console_cpp_CConsole_printf_FUN_00436710
                  (g_CConsolePtr,"%s in volume\n",CStack_34.y);
        this_ptr_01 = g_CHero_PTR_ARRAY_01cedee4[g_INT_01cedef4];
        CStack_88.y = (this_ptr_01->base).base.location.position.x - (position->position).x;
        CStack_88.z = (this_ptr_01->base).base.location.position.y -
                      (((CDemonActor *)fVar2)->location).position.y;
        afStack_7c[0] =
             (this_ptr_01->base).base.location.position.z -
             (((CDemonActor *)fVar2)->location).position.z;
        afStack_5c[2] = CStack_88.y;
        afStack_4c[(uint)bVar11 * -2 + -1] = *(float *)((int)&CStack_88 + (uint)bVar11 * -8 + 8);
        afStack_4c[(uint)bVar11 * -2 + (uint)bVar11 * -2] =
             afStack_7c[(uint)bVar11 * -2 + (uint)bVar11 * -2];
        if (SQRT(afStack_4c[0] * afStack_4c[0] +
                 afStack_5c[2] * afStack_5c[2] + afStack_5c[3] * afStack_5c[3]) <
            (float)4) {
          pCVar5 = (CDemonActor *)((ulonglong)dVar13 >> 0x20);
          core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408de0
                    ((CDemonActor *)this_ptr_01,&position->position,&CStack_cc);
          auStack_a8._0_4_ = CStack_cc.x;
          *(uint *)(auStack_a8 + (uint)bVar11 * -8 + 4) =
               *(uint *)((int)aCStack_c0 + (uint)bVar11 * -8 + -8);
          afStack_9c[(uint)bVar11 * -2 + (uint)bVar11 * -2 + -1] =
               *(float *)((int)aCStack_c0 + ((uint)bVar11 * -2 + (uint)bVar11 * -2) * 4 + -4);
          auStack_a8._4_4_ = 0.0;
          core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_005838f0
                    ((CVector3f *)auStack_a8,aCStack_c0);
          core_charactr_cpp_SDamageInfo_ctor_FUN_004222d0((SDamageInfo *)&stack0xfffffdfc);
          fStack_1f4 = (float)(*(((this_ptr->base).base.vtable._uc)->_uc).getGrabbed)
                                        ((CCharacter *)this_ptr,pCVar5,(int)fVar3);
          dVar13 = 3.361801539777806e-307;
          (*(((((CDemonActor *)CStack_28.y)->vtable)._uc)->_uc).processDamage)
                    ((CCharacter *)CStack_28.y,(SDamageInfo *)&stack0xfffffe08);
        }
        pCVar5 = pCStack_1c;
        core_setcolid_cpp_CDemonSet_pushRaytraceState_FUN_00537a90(g_CDemonSetPtr);
        (*((pCStack_1c->vtable)._ub)->getBoundingBox)(pCStack_1c,&CStack_130);
        pCVar7 = &CStack_130;
        ppCVar10 = &pCStack_178;
        for (iVar8 = 6; iVar8 != 0; iVar8 = iVar8 + -1) {
          *ppCVar10 = (CDemonActor *)(pCVar7->min).x;
          pCVar7 = (CBoundingBox3D *)((int)pCVar7 + ((uint)bVar11 * -2 + 1) * 4);
          ppCVar10 = ppCVar10 + (uint)bVar11 * -2 + 1;
        }
        core_actor_cpp_CVector3f_ctor_FUN_0040d340(&CStack_34);
        CStack_34.x = (float)pCStack_178 + *unaff_EBP;
        CStack_34.y = (float)(CStack_174.x + unaff_EBP[1]);
        pCVar9 = &CStack_88;
        CStack_34.z = CStack_174.y + unaff_EBP[2];
        CStack_cc.z = (float)((float)pCStack_178 + *unaff_EBP);
        *(uint *)((int)aCStack_c0 + ((uint)bVar11 * -2 + -1) * 4 + 4) =
             *(uint *)((int)&CStack_34 + (uint)bVar11 * -8 + 4);
        *(uint *)((int)aCStack_c0 + ((uint)bVar11 * -2 + (uint)bVar11 * -2) * 4 + 4) =
             *(uint *)((int)&CStack_34 + ((uint)bVar11 * -2 + (uint)bVar11 * -2) * 4 + 8);
        core_actor_cpp_CVector3f_ctor_FUN_0040d340(pCVar9);
        CStack_88.x = CStack_cc.z * 0.5f;
        CStack_88.y = aCStack_c0[0].x * 0.5f;
        CStack_88.z = aCStack_c0[0].y * 0.5f;
        CStack_e8.x = CStack_cc.z * 0.5f;
        *(uint *)((int)&CStack_e8 + (uint)bVar11 * -8 + 4) =
             *(uint *)((int)&CStack_88 + (uint)bVar11 * -8 + 4);
        *(uint *)((int)&CStack_e8 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
             *(uint *)((int)&CStack_88 + ((uint)bVar11 * -2 + (uint)bVar11 * -2) * 4 + 8);
        core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70(pCStack_1c,&CStack_e8,&CStack_28);
        auStack_a8._8_4_ = CStack_28.x;
        afStack_9c[(uint)bVar11 * -2] = *(float *)((int)&CStack_28 + (uint)bVar11 * -8 + 4);
        afStack_9c[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
             *(float *)((int)&CStack_28 + ((uint)bVar11 * -2 + (uint)bVar11 * -2) * 4 + 8);
        iVar8 = 0;
        bVar1 = false;
        do {
          fVar3 = 7.182608e-39;
          core_setcolid_cpp_CDemonSet_raycast_FUN_00535ee0
                    (g_CDemonSetPtr,&CStack_dc,(CVector3f *)(auStack_a8 + 8));
          actor_ptr = g_CDemonSetPtr->collision_actor;
          if (actor_ptr == (CDemonActor *)0x0) break;
          if (actor_ptr == pCVar5) {
            bVar1 = true;
            break;
          }
          iVar6 = core_actor_cpp_isOfClass_FUN_0040c840(actor_ptr,"CTrigger || CGlass");
          if (iVar6 == 0) break;
          iVar8 = iVar8 + 1;
          core_setcolid_cpp_CDemonSet_ignore_FUN_00537e30
                    (g_CDemonSetPtr,g_CDemonSetPtr->collision_actor);
        } while (iVar8 < 3);
        core_setcolid_cpp_CDemonSet_popRaytraceState_FUN_00537c40(g_CDemonSetPtr);
        if (bVar1) {
          core_charactr_cpp_SDamageInfo_ctor_FUN_004222d0(&SStack_1b4);
          pCVar5 = pCStack_1c;
          iVar8 = core_actor_cpp_isOfClass_FUN_0040c840(pCStack_1c,"CDraculaBride");
          if ((((iVar8 == 0) &&
               (iVar8 = core_actor_cpp_isOfClass_FUN_0040c840(pCVar5,"CBatman"), iVar8 == 0
               )) && (iVar8 = core_actor_cpp_isOfClass_FUN_0040c840(pCVar5,"CBatCreature"),
                     iVar8 == 0)) &&
             ((iVar8 = core_actor_cpp_isOfClass_FUN_0040c840(pCVar5,"CBride"), iVar8 == 0
              && (iVar8 = core_actor_cpp_isOfClass_FUN_0040c840(pCVar5,"CShadow"),
                 iVar8 == 0)))) {
            SStack_1b4.damage_amount = 0.1;
          }
          else {
            (*(((this_ptr->base).base.vtable._uc)->_uc).getGrabbed)
                      ((CCharacter *)this_ptr,in_stack_fffffe04,(int)in_stack_fffffe08);
          }
          SStack_1b4.gore_multiplier = 0.0;
          SStack_1b4.impact_point.z = 0.0;
          SStack_1b4.impact_point.y = 0.0;
          SStack_1b4.impact_point.x = 0.0;
          SStack_1b4.damage_type = DAMAGE_TYPE_BURN;
          SStack_1b4.attacker = (CDemonActor *)this_ptr;
          pCStack_178 = (*((this_ptr->base).base.vtable._ub)->getCarrier)((CDemonActor *)this_ptr);
          in_stack_fffffe04 = (CDemonActor *)&SStack_1b4.damage_amount;
          (*(((pCStack_18->base).vtable._uc)->_uc).processDamage)
                    (pCStack_18,(SDamageInfo *)in_stack_fffffe04);
        }
      }
    }
    else {
      dVar13 = (double)((ulonglong)uVar14 << 0x20);
      iVar8 = core_actor_cpp_isOfClass_FUN_0040c840((CDemonActor *)fVar2,"CShadow");
      uVar14 = (uint)((ulonglong)dVar13 >> 0x20);
      if (iVar8 != 0) goto LAB_004e312d;
    }
    CStack_28.y = (float)(((CDemonActor *)CStack_28.y)->actor_name + 1);
    CStack_34.z = (float)((int)CStack_34.z + 4);
  } while( true );
}
