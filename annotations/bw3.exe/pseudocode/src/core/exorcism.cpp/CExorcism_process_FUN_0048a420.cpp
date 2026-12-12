// Name: core_exorcism.cpp_CExorcism_process_FUN_0048a420
// Address: 0048a420
// Address Range: [[0048a420, 0048b011]]
// Convention: __cdecl
// Signature: void __cdecl core_exorcism_cpp_CExorcism_process_FUN_0048a420(CExorcism *this_ptr,float delta_time)

#include "nocturne.h"

void __cdecl core_exorcism_cpp_CExorcism_process_FUN_0048a420(CExorcism *this_ptr,float delta_time)

{
  float fVar1;
  CCharacter *pCVar2;
  int iVar3;
  int unaff_ESI;
  CBoundingBox3D *pCVar4;
  float *pfVar5;
  byte bVar6;
  float in_stack_0000000c;
  int in_stack_00000010;
  float in_stack_00000014;
  float in_stack_00000018;
  float afStackY_11d4 [982];
  CExorcism *this_ptr_00;
  CVector3f *pCVar7;
  int iVar8;
  float flame_type;
  float flame_style;
  float fStack_230;
  float fStack_228;
  CBoundingBox3D CStack_220;
  float fStack_208;
  float fStack_204;
  float fStack_200;
  float fStack_1fc;
  float fStack_1f8;
  float fStack_1f4;
  float fStack_1ec;
  float afStack_1e8 [4];
  float fStack_1d8;
  CVector3f CStack_1d4;
  float fStack_1c8;
  float fStack_1c4;
  float fStack_1bc;
  float fStack_1b8;
  float fStack_1b4;
  float afStack_1b0 [4];
  float fStack_1a0;
  CVector3f CStack_19c;
  CVector3f CStack_18c;
  CVector3f CStack_180;
  CVector3f CStack_174;
  float fStack_168;
  float afStack_164 [2];
  CVector3f aCStack_15c [2];
  float fStack_144;
  float fStack_140;
  byte auStack_13c [8];
  float afStack_134 [4];
  CVector3f CStack_124;
  float fStack_114;
  float afStack_110 [2];
  byte auStack_108 [12];
  float afStack_fc [6];
  CVector3f CStack_e4;
  float afStack_d8 [5];
  float fStack_c4;
  float afStack_c0 [4];
  float fStack_b0;
  CVector3f aCStack_ac [2];
  float fStack_94;
  float afStack_90 [4];
  float fStack_80;
  CVector3f CStack_7c;
  float fStack_6c;
  float fStack_68;
  float fStack_64;
  float fStack_60;
  float fStack_5c;
  float fStack_58;
  CVector3f CStack_40;
  CVector3f CStack_34;
  float afStack_28 [4];
  float fStack_18;
  float fStack_14;
  
  bVar6 = 0;
  (*(((this_ptr->base).base.vtable._uc)->_uc).isInvulnerable)((CCharacter *)this_ptr);
  pCVar7 = aCStack_ac;
  fStack_b0 = CStack_e4.z;
  *(float *)((int)aCStack_ac + (uint)bVar6 * -8) = afStack_d8[(uint)bVar6 * -2];
  *(float *)((int)aCStack_ac + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 4) =
       afStack_d8[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1];
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
            ((CDemonActor *)this_ptr,pCVar7,(CVector3f *)(auStack_108 + 8));
  fStack_1d8 = (float)auStack_108._8_4_;
  *(float *)((int)&CStack_1d4 + (uint)bVar6 * -8) = afStack_fc[(uint)bVar6 * -2];
  this_ptr_00 = this_ptr;
  *(float *)((int)&CStack_1d4 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 4) =
       afStack_fc[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1];
  core_weapon_cpp_CWeapon_process_FUN_0057b160(&this_ptr_00->base,in_stack_0000000c);
  this_ptr->fire_cooldown = this_ptr->fire_cooldown - in_stack_00000014;
  if (this_ptr->fire_cooldown <= 0.0) {
    this_ptr->fire_cooldown = 0.0;
  }
  if (this_ptr->is_firing == 0) {
    if (this_ptr->was_firing_prev_frame != 0) {
      sound_sndmain_cpp_killSfx_FUN_00556be0(g_UINT_01c6e35c);
      g_UINT_01c6e35c = 0;
    }
  }
  else {
    core_actor_cpp_castToClassHash_FUN_0040c840
              ((this_ptr->base).carried_by_actor,g_CAsgayaClassInfo.name_hash);
    (*(((this_ptr->base).base.vtable._uc)->_uc).isInvulnerable)((CCharacter *)this_ptr);
    pCVar7 = &CStack_124;
    afStack_134[3] = fStack_c4;
    *(float *)((int)&CStack_124 + (uint)bVar6 * -8) = afStack_c0[(uint)bVar6 * -2];
    *(float *)((int)&CStack_124 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 4) =
         afStack_c0[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1];
    core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
              ((CDemonActor *)this_ptr,pCVar7,&CStack_40);
    auStack_108._8_4_ = CStack_40.x;
    afStack_fc[(uint)bVar6 * -2] = *(float *)((int)&CStack_40 + (uint)bVar6 * -8 + 4);
    afStack_fc[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1] =
         *(float *)((int)&CStack_40 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8);
    if (&CStack_19c != (CVector3f *)(auStack_108 + 8)) {
      CStack_19c.x = (float)auStack_108._8_4_;
      CStack_19c.y = afStack_fc[0];
      CStack_19c.z = afStack_fc[1];
    }
    if (unaff_ESI == 0) {
      core_fire_cpp_CFireEffect_createGunFlames_FUN_004a3af0
                (g_CFireEffect_PTR_005fc5a0,&CStack_19c,&g_ZeroVector,1,0,2);
      iVar8 = 7;
      iVar3 = 4;
    }
    else {
      iVar8 = 4;
      iVar3 = 3;
    }
    core_fire_cpp_CFireEffect_createGunFlames_FUN_004a3af0
              (g_CFireEffect_PTR_005fc5a0,&CStack_19c,&g_ZeroVector,1,0,iVar8);
    this_ptr->zap_timer = this_ptr->zap_timer - in_stack_00000018;
    if (this_ptr->zap_timer <= 0.0) {
      if (&CStack_180.z != &CStack_1d4.z) {
        CStack_180.z = CStack_1d4.z;
        CStack_174.x = fStack_1c8;
        CStack_174.y = fStack_1c4;
      }
      pCVar2 = this_ptr->target;
      if ((pCVar2 == (CCharacter *)0x0) || (pCVar2->hit_points <= 0.0)) {
        (*(((this_ptr->base).base.vtable._uc)->_uc).isInvulnerable)((CCharacter *)this_ptr);
        afStack_134[1] = fStack_144;
        afStack_134[(uint)bVar6 * -2 + 2] = (&fStack_140)[(uint)bVar6 * -2];
        afStack_134[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 3] =
             *(float *)(auStack_13c + (uint)bVar6 * -8 + (uint)bVar6 * -8);
        CStack_34.y = afStack_134[2];
        afStack_28[0] = CStack_124.x;
        pCVar7 = &CStack_18c;
        CStack_34.z = afStack_134[3] + 20.0f;
        CStack_18c.x = afStack_134[2];
        *(float *)((int)&CStack_18c + (uint)bVar6 * -8 + 4) = afStack_28[(uint)bVar6 * -2 + -1];
        *(float *)((int)&CStack_18c + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8) =
             afStack_28[(uint)bVar6 * -2 + (uint)bVar6 * -2];
        core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                  ((CDemonActor *)this_ptr,pCVar7,&CStack_1d4);
        CStack_180.x = CStack_1d4.x;
        *(uint *)((int)&CStack_180 + (uint)bVar6 * -8 + 4) =
             *(uint *)((int)&CStack_1d4 + (uint)bVar6 * -8 + 4);
        *(uint *)((int)&CStack_180 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8) =
             *(uint *)((int)&CStack_1d4 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8);
        if (aCStack_15c != &CStack_180) {
          aCStack_15c[0].x = CStack_180.x;
          aCStack_15c[0].y = CStack_180.y;
          aCStack_15c[0].z = CStack_180.z;
        }
      }
      else {
        (*((pCVar2->base).vtable._ub)->getBoundingBox)(&pCVar2->base,&CStack_220);
        pCVar4 = &CStack_220;
        pfVar5 = &fStack_208;
        for (iVar8 = 6; iVar8 != 0; iVar8 = iVar8 + -1) {
          *pfVar5 = (pCVar4->min).x;
          pCVar4 = (CBoundingBox3D *)((int)pCVar4 + ((uint)bVar6 * -2 + 1) * 4);
          pfVar5 = pfVar5 + (uint)bVar6 * -2 + 1;
        }
        fStack_1b4 = fStack_208 + fStack_1fc;
        afStack_1b0[0] = fStack_204 + fStack_1f8;
        afStack_1b0[1] = fStack_200 + fStack_1f4;
        afStack_1e8[1] = fStack_208 + fStack_1fc;
        afStack_1e8[(uint)bVar6 * -2 + 2] = afStack_1b0[(uint)bVar6 * -2];
        afStack_1e8[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 3] =
             afStack_1b0[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1];
        afStack_1b0[2] = afStack_1e8[1] * 0.5f;
        afStack_1b0[3] = afStack_1e8[2] * 0.5f;
        fStack_1a0 = afStack_1e8[3] * 0.5f;
        CStack_7c.x = afStack_1e8[1] * 0.5f;
        afStack_90[(uint)bVar6 * -2 + 6] = afStack_1b0[(uint)bVar6 * -2 + 3];
        afStack_90[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 7] =
             afStack_1b0[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 4];
        if (aCStack_ac != (CVector3f *)(afStack_90 + 5)) {
          aCStack_ac[0].x = CStack_7c.x;
          aCStack_ac[0].y = CStack_7c.y;
          aCStack_ac[0].z = CStack_7c.z;
        }
        pCVar2 = this_ptr->target;
        fStack_94 = (pCVar2->base).location.position.x + aCStack_ac[0].x;
        afStack_90[0] = (pCVar2->base).location.position.y + aCStack_ac[0].y;
        afStack_90[1] = (pCVar2->base).location.position.z + aCStack_ac[0].z;
        afStack_90[2] = fStack_94;
        afStack_90[(uint)bVar6 * -2 + 3] = afStack_90[(uint)bVar6 * -2];
        afStack_90[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 4] =
             afStack_90[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1];
        if (afStack_164 + 1 != afStack_90 + 2) {
          afStack_164[1] = afStack_90[2];
          aCStack_15c[0].x = afStack_90[3];
          aCStack_15c[0].y = fStack_80;
        }
        aCStack_15c[0].x = aCStack_ac[0].y * 0.5f + aCStack_15c[0].x;
      }
      fStack_b0 = aCStack_15c[0].y - CStack_174.y;
      aCStack_ac[0].x = aCStack_15c[0].z - CStack_174.z;
      afStack_c0[3] = aCStack_15c[0].x - CStack_174.x;
      fStack_168 = aCStack_15c[0].x - CStack_174.x;
      afStack_164[(uint)bVar6 * -2] = afStack_c0[(uint)bVar6 * -2 + 4];
      *(uint *)((int)aCStack_15c + (uint)bVar6 * -8 + (uint)bVar6 * -8 + -4) =
           *(uint *)((int)aCStack_ac + (uint)bVar6 * -8 + (uint)bVar6 * -8);
      if (&fStack_1bc != &fStack_168) {
        fStack_1bc = fStack_168;
        fStack_1b8 = afStack_164[0];
        fStack_1b4 = afStack_164[1];
      }
      fStack_1bc = fStack_1bc * 0.33f;
      fStack_1b8 = fStack_1b8 * 0.33f;
      fStack_1b4 = fStack_1b4 * 0.33f;
      fStack_114 = CStack_174.x + fStack_1bc;
      afStack_110[0] = CStack_174.y + fStack_1b8;
      afStack_110[1] = CStack_174.z + fStack_1b4;
      afStack_d8[0] = fStack_114;
      afStack_d8[(uint)bVar6 * -2 + 1] = afStack_110[(uint)bVar6 * -2];
      afStack_d8[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 2] =
           afStack_110[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1];
      if ((float *)auStack_108 != afStack_d8) {
        auStack_108._0_4_ = afStack_d8[0];
        auStack_108._4_4_ = afStack_d8[1];
        auStack_108._8_4_ = afStack_d8[2];
      }
      fStack_14 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(-1.0,1.0);
      fStack_18 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(-1.0,1.0);
      fVar1 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(-1.0,1.0);
      afStack_28[2] = fStack_18;
      auStack_108._0_4_ = (float)auStack_108._0_4_ + fVar1;
      afStack_28[3] = fStack_14;
      auStack_108._4_4_ = (float)auStack_108._4_4_ + fStack_18;
      auStack_108._8_4_ = (float)auStack_108._8_4_ + fStack_14;
      core_fire_cpp_CFireEffect_createLightningBoltDirectional_FUN_004a3c50
                (g_CFireEffect_PTR_005fc5a0,&CStack_174,(CVector3f *)auStack_108,0,0.25,1.25,iVar3,
                 0.25,0xffff);
      fStack_60 = aCStack_15c[0].x - CStack_174.x;
      fStack_5c = aCStack_15c[0].y - CStack_174.y;
      fStack_58 = aCStack_15c[0].z - CStack_174.z;
      fStack_6c = aCStack_15c[0].x - CStack_174.x;
      afStack_90[(uint)bVar6 * -2 + 10] = afStack_90[(uint)bVar6 * -2 + 0xd];
      afStack_90[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 0xb] =
           afStack_90[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 0xe];
      if (&fStack_1bc != afStack_90 + 9) {
        fStack_1bc = fStack_6c;
        fStack_1b8 = fStack_68;
        fStack_1b4 = fStack_64;
      }
      fStack_1bc = fStack_1bc * 0.66f;
      fStack_1b8 = fStack_1b8 * 0.66f;
      fStack_1b4 = fStack_1b4 * 0.66f;
      fStack_1ec = CStack_174.x + fStack_1bc;
      afStack_1e8[0] = CStack_174.y + fStack_1b8;
      afStack_1e8[1] = CStack_174.z + fStack_1b4;
      auStack_13c._4_4_ = fStack_1ec;
      afStack_134[(uint)bVar6 * -2] = afStack_1e8[(uint)bVar6 * -2];
      afStack_134[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1] =
           afStack_1e8[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1];
      if (&CStack_e4 != (CVector3f *)(auStack_13c + 4)) {
        CStack_e4.x = (float)auStack_13c._4_4_;
        CStack_e4.y = afStack_134[0];
        CStack_e4.z = afStack_134[1];
      }
      fStack_18 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(-1.0,1.0);
      fStack_14 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(-1.0,1.0);
      fVar1 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(-1.0,1.0);
      CStack_e4.x = CStack_e4.x + fVar1;
      CStack_e4.y = CStack_e4.y + fStack_14;
      CStack_e4.z = CStack_e4.z + fStack_18;
      core_fire_cpp_CFireEffect_createLightningBoltDirectional_FUN_004a3c50
                (g_CFireEffect_PTR_005fc5a0,(CVector3f *)auStack_108,&CStack_e4,0,1.25,1.25,iVar3,
                 0.25,0xffff);
      core_fire_cpp_CFireEffect_createLightningBoltDirectional_FUN_004a3c50
                (g_CFireEffect_PTR_005fc5a0,&CStack_e4,aCStack_15c,0,1.25,0.25,iVar3,0.25,0xffff);
      this_ptr->zap_timer = 0.05;
      core_dglobe_cpp_CDemonGlobe_setPosition_FUN_0045aae0
                (this_ptr->globes,(CVector3f *)auStack_108);
      core_dglobe_cpp_CDemonGlobe_setPosition_FUN_0045aae0(this_ptr->globes + 1,&CStack_e4);
    }
    core_set_cpp_CDemonSet_addCoronaGlobe_FUN_005372f0(g_CDemonSetPtr,this_ptr->globes);
    core_set_cpp_CDemonSet_addCoronaGlobe_FUN_005372f0(g_CDemonSetPtr,this_ptr->globes + 1);
    if ((this_ptr->target != (CCharacter *)0x0) && (0.0 < this_ptr->target->hit_points)) {
      core_charactr_cpp_SDamageInfo_ctor_FUN_0042abb0((SDamageInfo *)&stack0xfffffda8);
      fStack_230 = 1.4013e-44;
      fStack_228 = 1.55544e-43;
      CStack_220.min.y =
           (float)(*((this_ptr->base).base.vtable._ub)->getCarrier)((CDemonActor *)this_ptr);
      (*(((this_ptr->target->base).vtable._uc)->_uc).processDamage)
                (this_ptr->target,(SDamageInfo *)&stack0xfffffdac);
      pCVar2 = (CCharacter *)
               core_actor_cpp_castToClassHash_FUN_0040c840
                         ((this_ptr->base).carried_by_actor,g_CHeroClassInfo.name_hash);
      if (pCVar2 != (CCharacter *)0x0) {
        (*(((pCVar2->base).vtable._uc)->_uc).processDamage)(pCVar2,(SDamageInfo *)&stack0xfffffdb4);
      }
      this_ptr->target->bind_time = 0.1;
      if (in_stack_00000010 == 0) {
        this_ptr->target->bind_type = 2;
      }
      else {
        this_ptr->target->bind_type = 1;
      }
      if (this_ptr->target->hit_points <= 0.0) {
        if ((pCVar2 != (CCharacter *)0x0) && (0.0 < pCVar2->hit_points)) {
          pCVar2->hit_points = this_ptr->hero_health;
        }
        flame_style = 8.40779e-45;
        pCVar2 = this_ptr->target;
        flame_type = 0.0;
        CStack_40.x = (pCVar2->base).location.position.x;
        fVar1 = 1.4013e-45;
        CStack_40.z = (pCVar2->base).location.position.z;
        pCVar7 = &CStack_34;
        CStack_40.y = (pCVar2->base).location.position.y + 3.0f;
        auStack_13c._0_4_ = CStack_40.x;
        *(uint *)(auStack_13c + (uint)bVar6 * -8 + 4) =
             *(uint *)((int)&CStack_40 + (uint)bVar6 * -8 + 4);
        afStack_134[(uint)bVar6 * -2 + (uint)bVar6 * -2] =
             *(float *)((int)&CStack_40 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8);
        CStack_34.x = 0.0;
        CStack_34.y = 3.0;
        CStack_34.z = 0.0;
        core_fire_cpp_CFireEffect_createGunFlames_FUN_004a3af0
                  (g_CFireEffect_PTR_005fc5a0,(CVector3f *)auStack_13c,pCVar7,(int)fVar1,
                   (int)flame_type,(int)flame_style);
        core_sound_cpp_CSound_playActorSound_FUN_005609d0
                  (g_CSound_PTR_006045f8,(CDemonActor *)this_ptr,"wp_exorcism_success.wav",
                   &(this_ptr->base).base.location.position);
        this_ptr->target = (CCharacter *)0x0;
      }
    }
  }
  iVar3 = this_ptr->is_firing;
  this_ptr->is_firing = 0;
  this_ptr->was_firing_prev_frame = iVar3;
  return;
}
