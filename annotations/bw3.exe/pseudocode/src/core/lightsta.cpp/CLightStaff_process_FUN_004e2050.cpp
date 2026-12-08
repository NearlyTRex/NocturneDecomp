// Name: core_lightsta.cpp_CLightStaff_process_FUN_004e2050
// Address: 004e2050
// Address Range: [[004e2050, 004e2d4e] [004e2eb9, 004e3daf]]
// Convention: __cdecl
// Signature: void __cdecl core_lightsta_cpp_CLightStaff_process_FUN_004e2050(CLightStaff *this_ptr,float delta_time)

#include "nocturne.h"

void __cdecl core_lightsta_cpp_CLightStaff_process_FUN_004e2050(CLightStaff *this_ptr,float delta_time)

{
  CDemonGlobe *this_ptr_00;
  CDemonSet *this_ptr_01;
  CDemonActor *pCVar1;
  float fVar2;
  int iVar3;
  uint uVar4;
  CCharacter *pCVar5;
  EDeathState EVar6;
  CSkeleton *this_ptr_02;
  int iVar7;
  CLightStaff *pCVar8;
  CBoundingBox3D *pCVar9;
  CDeformableModelInstance *this_ptr_03;
  CCharacter *unaff_EDI;
  float *pfVar10;
  byte bVar11;
  double dVar12;
  float afStackY_16f0 [38];
  CDemonActor *apCStackY_1658 [10];
  float afStackY_1630 [80];
  CCharacter *apCStackY_14f0 [2];
  float afStackY_14e8 [10];
  CCharacter *apCStackY_14c0 [2];
  float afStackY_14b8 [28];
  CCharacter *apCStackY_1448 [2];
  float afStackY_1440 [139];
  CCharacter *apCStackY_1214 [2];
  float afStackY_120c [21];
  CCharacter *apCStackY_11b8 [5];
  float afStackY_11a4 [14];
  CCharacter *apCStackY_116c [9];
  CDemonActor *apCStackY_1148 [9];
  float afStackY_1124 [32];
  CCharacter *apCStackY_10a4 [5];
  float afStackY_1090 [14];
  CCharacter *apCStackY_1058 [5];
  float afStackY_1044 [538];
  CVector3f *pCVar13;
  CDemonActor *in_stack_fffff848;
  CDemonActor *pCVar14;
  int in_stack_fffff84c;
  byte auStack_77c [52];
  CDemonActor *pCStack_748;
  float fStack_740;
  CLightStaff *pCStack_73c;
  float fStack_738;
  CDemonActor *pCStack_734;
  float fStack_730;
  float fStack_72c;
  CBoundingBox3D CStack_728;
  char acStack_708 [4];
  float afStack_704 [4];
  CVector3f CStack_6f4;
  float fStack_6e4;
  float afStack_6e0 [2];
  CPlatform *pCStack_6d8;
  float afStack_6d4 [2];
  byte auStack_6cc [8];
  float afStack_6c4 [6];
  CVector3f aCStack_6ac [2];
  CVector3f CStack_68c;
  CVector3f CStack_680;
  float fStack_670;
  CDemonActor *apCStack_66c [2];
  CVector3f CStack_664;
  CCharacter *pCStack_658;
  float fStack_654;
  float fStack_648;
  float afStack_644 [2];
  byte auStack_63c [12];
  uint uStack_630;
  float fStack_62c;
  CCharacter *pCStack_61c;
  float afStack_618 [5];
  float fStack_604;
  uint uStack_600;
  float afStack_5fc [5];
  CVector3f aCStack_5e8 [2];
  float fStack_5d0;
  float fStack_5cc;
  float afStack_5c8 [3];
  CDemonActor *pCStack_5bc;
  CVector3f CStack_5b8;
  float fStack_5ac;
  CVector3f CStack_5a8;
  byte auStack_598 [8];
  float afStack_590 [4];
  CVector3f aCStack_580 [2];
  CVector3f CStack_568;
  CVector3f CStack_55c;
  float fStack_550;
  float fStack_54c;
  float afStack_548 [4];
  CDemonActor *pCStack_538;
  CCharacter *pCStack_534;
  CVector3f CStack_530;
  float afStack_524 [2];
  CVector3f CStack_51c;
  float fStack_508;
  float fStack_504;
  CCharacter *pCStack_500;
  float fStack_4fc;
  float afStack_4f8 [2];
  CVector3f CStack_4f0;
  CDemonActor *pCStack_4e4;
  float afStack_4e0 [2];
  CDemonActor *pCStack_4d8;
  float fStack_4d4;
  CCharacter *pCStack_4d0;
  float fStack_4cc;
  float afStack_4c8 [4];
  float fStack_4b8;
  float fStack_4b4;
  float fStack_4b0;
  float fStack_4ac;
  float fStack_4a8;
  float fStack_4a4;
  float fStack_4a0;
  CVector3f CStack_49c;
  CCharacter *pCStack_488;
  float afStack_484 [4];
  float fStack_474;
  float fStack_470;
  CVector3f CStack_46c;
  CDemonActor *pCStack_460;
  float fStack_45c;
  CCharacter *pCStack_458;
  float afStack_454 [5];
  CVector3f CStack_440;
  float afStack_434 [2];
  CVector3f CStack_42c;
  CCharacter *pCStack_41c;
  float afStack_418 [4];
  float fStack_408;
  CVector3f CStack_400;
  CVector3f CStack_3f4;
  CDemonActor *pCStack_3e8;
  float fStack_3e4;
  float afStack_3e0 [4];
  float fStack_3d0;
  float fStack_3cc;
  float fStack_3c8;
  CVector3f CStack_3c4;
  float fStack_3b8;
  float afStack_3b4 [4];
  uint uStack_3a4;
  float afStack_3a0 [8];
  CCharacter *pCStack_380;
  CCharacter *pCStack_37c;
  float afStack_378 [4];
  CVector3f CStack_368;
  CVector3f CStack_35c;
  float fStack_34c;
  float fStack_348;
  float afStack_344 [2];
  CVector3f CStack_33c;
  CCharacter *pCStack_330;
  CVector3f CStack_32c;
  CPlatform *pCStack_31c;
  float afStack_318 [4];
  float fStack_308;
  float fStack_304;
  float afStack_300 [2];
  CVector3f CStack_2f8;
  uint uStack_2e4;
  float afStack_2e0 [2];
  CVector3f CStack_2d8;
  float fStack_2c8;
  float afStack_2c4 [5];
  CVector3f CStack_2b0;
  CVector3f CStack_29c;
  CVector3f CStack_290;
  float afStack_284 [4];
  float fStack_274;
  float afStack_270 [6];
  CVector3f CStack_258;
  float fStack_244;
  float afStack_240 [5];
  float fStack_22c;
  float fStack_228;
  CCharacter *pCStack_224;
  float afStack_220 [2];
  CVector3f CStack_218;
  float fStack_20c;
  CVector3f CStack_204;
  CVector3f CStack_1f4;
  CVector3f CStack_1e0;
  CCharacter *pCStack_1d0;
  CDemonActor *pCStack_1cc;
  CCharacter *pCStack_1c8;
  CCharacter *apCStack_1c4 [3];
  float afStack_1b8 [2];
  CCharacter *pCStack_1b0;
  float afStack_1ac [6];
  CVector3f CStack_194;
  CDemonActor *pCStack_184;
  float fStack_180;
  CCharacter *apCStack_17c [6];
  byte auStack_164 [12];
  float fStack_158;
  CDemonActor *apCStack_154 [4];
  uint uStack_144;
  float fStack_140;
  CVector3f aCStack_13c [2];
  byte auStack_124 [8];
  float fStack_11c;
  char acStack_118 [4];
  float fStack_114;
  float fStack_110;
  float fStack_10c;
  float fStack_108;
  float fStack_104;
  float fStack_100;
  float fStack_f8;
  float fStack_f4;
  CVector3f CStack_f0;
  byte auStack_e4 [12];
  float afStack_d8 [4];
  CCharacter *pCStack_c8;
  float afStack_c4 [2];
  CVector3f CStack_bc;
  CCharacter *apCStack_b0 [2];
  CVector3f CStack_a8;
  float afStack_9c [2];
  CVector3f CStack_94;
  float fStack_84;
  float fStack_80;
  float afStack_7c [3];
  CDemonActor *pCStack_70;
  CCharacter *apCStack_6c [2];
  CDemonActor *pCStack_64;
  CCharacter *apCStack_60 [2];
  float afStack_58 [4];
  float fStack_48;
  float fStack_44;
  int iStack_40;
  float fStack_3c;
  float fStack_38;
  CCharacter *pCStack_34;
  CCharacter *pCStack_30;
  float fStack_2c;
  float fStack_28;
  CCharacter *pCStack_24;
  int iStack_1c;
  int iStack_18;
  CVector3f *pCStack_14;
  
  bVar11 = 0;
  iStack_40 = 1;
  pCVar1 = core_actor_cpp_castToClassHash_FUN_0040c840
                     ((this_ptr->base).carried_by_actor,g_CHeroClassInfo.name_hash);
  if ((pCVar1 == (CDemonActor *)0x0) ||
     ((this_ptr->base).ammo_per_shot <= *(int *)(pCVar1[0x185].create_event + 0x50))) {
    if (iStack_40 != 0) goto LAB_004e20c0;
  }
  else {
    iStack_40 = 0;
  }
  sound_sndmain_cpp_killSfx_FUN_00556be0(this_ptr->sfx_handle);
  this_ptr->sfx_handle = 0;
LAB_004e20c0:
  core_weapon_cpp_CWeapon_process_FUN_0057b160(&this_ptr->base,delta_time);
  if ((fStack_38 != 0.0) &&
     (((this_ptr->base).weapon_state == WEAPON_STATE_IN_HAND ||
      (pCVar1 = core_actor_cpp_castToClassHash_FUN_0040c840
                          ((this_ptr->base).carried_by_actor,g_CEnemyClassInfo.name_hash),
      pCVar1 != (CDemonActor *)0x0)))) {
    afStack_58[3] = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(-0.25,0.25);
    fStack_44 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(-0.25,0.25);
    afStack_58[2] = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(-0.25,0.25);
    fStack_3c = fStack_44;
    fStack_48 = afStack_58[3];
    (*(((this_ptr->base).base.vtable._uc)->_uc).isInvulnerable)((CCharacter *)this_ptr);
    pCVar13 = &CStack_3c4;
    fStack_3c8 = afStack_590[1];
    *(float *)((int)&CStack_3c4 + (uint)bVar11 * -8) = afStack_590[(uint)bVar11 * -2 + 2];
    *(float *)((int)&CStack_3c4 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 4) =
         afStack_590[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 3];
    core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
              ((CDemonActor *)this_ptr,pCVar13,aCStack_580);
    afStack_4c8[2] = aCStack_580[0].x;
    afStack_4c8[(uint)bVar11 * -2 + 3] = *(float *)((int)aCStack_580 + (uint)bVar11 * -8 + 4);
    afStack_4c8[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 4] =
         *(float *)((int)aCStack_580 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
    fStack_3d0 = afStack_4c8[2] + afStack_58[3];
    fStack_3cc = afStack_4c8[3] + fStack_38;
    fStack_3c8 = fStack_4b8 + fStack_44;
    fStack_604 = afStack_4c8[2] + afStack_58[3];
    afStack_5fc[(uint)bVar11 * -2 + -1] = afStack_3e0[(uint)bVar11 * -2 + 5];
    afStack_5fc[(uint)bVar11 * -2 + (uint)bVar11 * -2] =
         afStack_3e0[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 6];
    if ((float *)(auStack_63c + 8) != &fStack_604) {
      auStack_63c._8_4_ = fStack_604;
      uStack_630 = uStack_600;
      fStack_62c = afStack_5fc[0];
    }
    this_ptr_00 = &this_ptr->globe;
    core_dglobe_cpp_CDemonGlobe_setPosition_FUN_0045aae0(this_ptr_00,(CVector3f *)(auStack_63c + 8))
    ;
    fVar2 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(7.5,8.5);
    core_dglobe_cpp_CDemonGlobe_precomputeAttenuation_FUN_0045ab30(this_ptr_00,fVar2);
    fVar2 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(20000.0,40000.0);
    in_stack_fffff848 = (CDemonActor *)0x4e22ae;
    dVar12 = round((double)fVar2);
    unaff_EDI = (CCharacter *)(int)ROUND(dVar12);
    (this_ptr->globe).intensity_multiplier = (int)unaff_EDI;
    this_ptr_01 = g_CDemonSetPtr;
    iVar3 = (int)unaff_EDI +
            (((int)unaff_EDI >> 0x1f) * -0x100 - (uint)(((int)unaff_EDI >> 0x1f) << 7 < 0));
    iVar7 = iVar3 >> 0x1f;
    (this_ptr->globe).intensity.bytes[0] =
         (uchar)((int)(((iVar3 >> 8) + iVar7 * -4) - (uint)(iVar7 << 1 < 0)) >> 2);
    core_set_cpp_CDemonSet_addCoronaGlobe_FUN_005372f0(this_ptr_01,this_ptr_00);
    if ((this_ptr->chain_active == 0) &&
       (iVar3 = sound_sndmain_cpp_isSfxPlaying_FUN_00556700(this_ptr->sfx_handle), iVar3 == 0)) {
      uVar4 = core_sound_cpp_CSound_playActorSound_FUN_005609d0
                        (g_CSound_PTR_006045f8,(CDemonActor *)this_ptr,
                         "wp_lightningstaff_loop.wav",
                         &(this_ptr->base).base.location.position);
      this_ptr->sfx_handle = uVar4;
    }
  }
  if (this_ptr->chain_active == 0) {
    if (fStack_38 != 0.0) {
      if (((this_ptr->base).weapon_state != WEAPON_STATE_IN_HAND) &&
         (pCVar1 = core_actor_cpp_castToClassHash_FUN_0040c840
                             ((this_ptr->base).carried_by_actor,g_CEnemyClassInfo.name_hash),
         pCVar1 == (CDemonActor *)0x0)) {
        return;
      }
      this_ptr->flicker_timer = this_ptr->flicker_timer - delta_time;
      if (this_ptr->flicker_timer <= 0.0) {
        this_ptr->flicker_timer = 0.1;
        iVar3 = this_ptr->flicker_frame + 1;
        this_ptr->flicker_frame = iVar3;
        if (4 < iVar3) {
          this_ptr->flicker_frame = 1;
        }
      }
      switch(this_ptr->flicker_frame) {
      case 0:
        (*(((this_ptr->base).base.vtable._uc)->_uc).isInvulnerable)((CCharacter *)this_ptr);
        pCVar13 = &CStack_55c;
        CStack_568.z = CStack_2f8.x;
        *(uint *)((int)&CStack_55c + (uint)bVar11 * -8) =
             *(uint *)((int)&CStack_2f8 + (uint)bVar11 * -8 + 4);
        *(uint *)((int)&CStack_55c + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 4) =
             *(uint *)((int)&CStack_2f8 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
        core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                  ((CDemonActor *)this_ptr,pCVar13,&CStack_94);
        CStack_bc.y = CStack_94.x;
        apCStack_b0[(uint)bVar11 * -2 + -1] =
             *(CCharacter **)((int)&CStack_94 + (uint)bVar11 * -8 + 4);
        apCStack_b0[(uint)bVar11 * -2 + (uint)bVar11 * -2] =
             *(CCharacter **)((int)&CStack_94 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
        if (&pCStack_5bc != (CDemonActor **)&CStack_bc.y) {
          pCStack_5bc = (CDemonActor *)CStack_bc.y;
          CStack_5b8.x = CStack_bc.z;
          CStack_5b8.y = (float)apCStack_b0[0];
        }
        (*(((this_ptr->base).base.vtable._uc)->_uc).isInvulnerable)((CCharacter *)this_ptr);
        pCVar13 = &CStack_51c;
        fStack_10c = CStack_530.z;
        (&fStack_11c)[(uint)bVar11 * -2 + 5] = afStack_524[(uint)bVar11 * -2];
        (&fStack_11c)[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 6] =
             afStack_524[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
        fStack_84 = fStack_108 + 0.73f;
        fStack_80 = fStack_104 + 0.28f;
        afStack_7c[0] = fStack_100 + -0.03f;
        CStack_51c.x = fStack_108 + 0.73f;
        *(float *)((int)&CStack_51c + (uint)bVar11 * -8 + 4) = afStack_7c[(uint)bVar11 * -2 + -1];
        *(float *)((int)&CStack_51c + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
             afStack_7c[(uint)bVar11 * -2 + (uint)bVar11 * -2];
        core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                  ((CDemonActor *)this_ptr,pCVar13,(CVector3f *)(auStack_124 + 4));
        CStack_4f0.y = (float)auStack_124._4_4_;
        *(float *)((int)&CStack_4f0 + (uint)bVar11 * -8 + 8) = (&fStack_11c)[(uint)bVar11 * -2];
        afStack_4e0[(uint)bVar11 * -2 + (uint)bVar11 * -2 + -1] =
             (&fStack_11c)[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
        if (&CStack_33c != (CVector3f *)&CStack_4f0.y) {
          CStack_33c.x = CStack_4f0.y;
          CStack_33c.y = CStack_4f0.z;
          CStack_33c.z = (float)pCStack_4e4;
        }
        break;
      case 1:
        (*(((this_ptr->base).base.vtable._uc)->_uc).isInvulnerable)((CCharacter *)this_ptr);
        pCVar13 = (CVector3f *)(auStack_e4 + 8);
        pCStack_458 = pCStack_61c;
        afStack_454[(uint)bVar11 * -2] = afStack_618[(uint)bVar11 * -2];
        afStack_454[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
             afStack_618[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
        pCStack_3e8 = (CDemonActor *)(afStack_454[0] + 0.73f);
        fStack_3e4 = afStack_454[1] + 0.28f;
        afStack_3e0[0] = afStack_454[2] + -0.03f;
        auStack_e4._8_4_ = (CDemonActor *)(afStack_454[0] + 0.73f);
        afStack_d8[(uint)bVar11 * -2] = afStack_3e0[(uint)bVar11 * -2 + -1];
        afStack_d8[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
             afStack_3e0[(uint)bVar11 * -2 + (uint)bVar11 * -2];
        core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                  ((CDemonActor *)this_ptr,pCVar13,&CStack_6f4);
        pCStack_4d8 = (CDemonActor *)CStack_6f4.x;
        (&fStack_4d4)[(uint)bVar11 * -2] = *(float *)((int)&CStack_6f4 + (uint)bVar11 * -8 + 4);
        (&pCStack_4d0)[(uint)bVar11 * -2 + (uint)bVar11 * -2] =
             *(CCharacter **)((int)&CStack_6f4 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
        if (&pCStack_5bc != &pCStack_4d8) {
          pCStack_5bc = pCStack_4d8;
          CStack_5b8.x = fStack_4d4;
          CStack_5b8.y = (float)pCStack_4d0;
        }
        (*(((this_ptr->base).base.vtable._uc)->_uc).isInvulnerable)((CCharacter *)this_ptr);
        pCVar13 = &CStack_a8;
        acStack_118[0] = acStack_708[0];
        acStack_118[1] = acStack_708[1];
        acStack_118[2] = acStack_708[2];
        acStack_118[3] = acStack_708[3];
        (&fStack_11c)[(uint)bVar11 * -2 + 2] = afStack_704[(uint)bVar11 * -2];
        (&fStack_11c)[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 3] =
             afStack_704[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
        fStack_5d0 = fStack_114 + -0.71f;
        fStack_5cc = fStack_110 + 0.5f;
        afStack_5c8[0] = fStack_10c + -0.03f;
        CStack_a8.x = fStack_114 + -0.71f;
        afStack_9c[(uint)bVar11 * -2 + -2] = afStack_5c8[(uint)bVar11 * -2 + -1];
        afStack_9c[(uint)bVar11 * -2 + (uint)bVar11 * -2 + -1] =
             afStack_5c8[(uint)bVar11 * -2 + (uint)bVar11 * -2];
        core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                  ((CDemonActor *)this_ptr,pCVar13,aCStack_5e8);
        CStack_258.x = aCStack_5e8[0].x;
        *(uint *)((int)&CStack_258 + ((uint)bVar11 * -2 + -1) * 4 + 8) =
             *(uint *)((int)aCStack_5e8 + (uint)bVar11 * -8 + 4);
        *(uint *)((int)&CStack_258 + ((uint)bVar11 * -2 + (uint)bVar11 * -2) * 4 + 8) =
             *(uint *)((int)aCStack_5e8 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
        if (&CStack_33c != (CVector3f *)(afStack_270 + 6)) {
          CStack_33c.x = CStack_258.x;
          CStack_33c.y = CStack_258.y;
          CStack_33c.z = CStack_258.z;
        }
        break;
      case 2:
        (*(((this_ptr->base).base.vtable._uc)->_uc).isInvulnerable)((CCharacter *)this_ptr);
        pCVar13 = &CStack_46c;
        afStack_1ac[0] = afStack_270[2];
        afStack_1ac[(uint)bVar11 * -2 + 1] = afStack_270[(uint)bVar11 * -2 + 3];
        afStack_1ac[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 2] =
             afStack_270[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 4];
        fStack_34c = afStack_1ac[1] + -0.71f;
        fStack_348 = afStack_1ac[2] + 0.5f;
        afStack_344[0] = afStack_1ac[3] + -0.03f;
        CStack_46c.x = afStack_1ac[1] + -0.71f;
        *(float *)((int)&CStack_46c + (uint)bVar11 * -8 + 4) = afStack_344[(uint)bVar11 * -2 + -1];
        *(float *)((int)&CStack_46c + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
             afStack_344[(uint)bVar11 * -2 + (uint)bVar11 * -2];
        core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                  ((CDemonActor *)this_ptr,pCVar13,&CStack_49c);
        pCStack_460 = (CDemonActor *)CStack_49c.x;
        (&fStack_45c)[(uint)bVar11 * -2] = *(float *)((int)&CStack_49c + (uint)bVar11 * -8 + 4);
        (&pCStack_458)[(uint)bVar11 * -2 + (uint)bVar11 * -2] =
             *(CCharacter **)((int)&CStack_49c + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
        if (&pCStack_5bc != &pCStack_460) {
          pCStack_5bc = pCStack_460;
          CStack_5b8.x = fStack_45c;
          CStack_5b8.y = (float)pCStack_458;
        }
        (*(((this_ptr->base).base.vtable._uc)->_uc).isInvulnerable)((CCharacter *)this_ptr);
        pCVar13 = &CStack_42c;
        pCStack_31c = pCStack_6d8;
        afStack_318[(uint)bVar11 * -2] = afStack_6d4[(uint)bVar11 * -2];
        afStack_318[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
             afStack_6d4[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
        fStack_6e4 = afStack_318[0] + 0.37f;
        afStack_6e0[0] = afStack_318[1] + -0.4f;
        afStack_6e0[1] = afStack_318[2] + -0.03f;
        CStack_42c.x = afStack_318[0] + 0.37f;
        *(float *)((int)&CStack_42c + (uint)bVar11 * -8 + 4) = afStack_6e0[(uint)bVar11 * -2];
        *(float *)((int)&CStack_42c + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
             afStack_6e0[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
        core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                  ((CDemonActor *)this_ptr,pCVar13,(CVector3f *)auStack_6cc);
        CStack_1e0.x = (float)auStack_6cc._0_4_;
        *(float *)((int)&CStack_1e0 + ((uint)bVar11 * -2 + -1) * 4 + 8) =
             afStack_6c4[(uint)bVar11 * -2 + -1];
        *(float *)((int)&CStack_1e0 + ((uint)bVar11 * -2 + (uint)bVar11 * -2) * 4 + 8) =
             afStack_6c4[(uint)bVar11 * -2 + (uint)bVar11 * -2];
        if (&CStack_33c != &CStack_1e0) {
          CStack_33c.x = CStack_1e0.x;
          CStack_33c.y = CStack_1e0.y;
          CStack_33c.z = CStack_1e0.z;
        }
        break;
      case 3:
        (*(((this_ptr->base).base.vtable._uc)->_uc).isInvulnerable)((CCharacter *)this_ptr);
        pCVar13 = &CStack_3f4;
        fStack_4b8 = afStack_6c4[3];
        afStack_4c8[(uint)bVar11 * -2 + 5] = afStack_6c4[(uint)bVar11 * -2 + 4];
        afStack_4c8[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 6] =
             afStack_6c4[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 5];
        CStack_400.x = fStack_4b4 + 0.37f;
        CStack_400.y = fStack_4b0 + -0.4f;
        CStack_400.z = fStack_4ac + -0.03f;
        CStack_3f4.x = fStack_4b4 + 0.37f;
        *(uint *)((int)&CStack_3f4 + (uint)bVar11 * -8 + 4) =
             *(uint *)((int)&CStack_400 + (uint)bVar11 * -8 + 4);
        *(uint *)((int)&CStack_3f4 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
             *(uint *)((int)&CStack_400 + ((uint)bVar11 * -2 + (uint)bVar11 * -2) * 4 + 8);
        core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                  ((CDemonActor *)this_ptr,pCVar13,aCStack_6ac);
        pCStack_184 = (CDemonActor *)aCStack_6ac[0].x;
        apCStack_17c[(uint)bVar11 * -2 + -1] =
             *(CCharacter **)((int)aCStack_6ac + (uint)bVar11 * -8 + 4);
        apCStack_17c[(uint)bVar11 * -2 + (uint)bVar11 * -2] =
             *(CCharacter **)((int)aCStack_6ac + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
        if (&pCStack_5bc != &pCStack_184) {
          pCStack_5bc = pCStack_184;
          CStack_5b8.x = fStack_180;
          CStack_5b8.y = (float)apCStack_17c[0];
        }
        (*(((this_ptr->base).base.vtable._uc)->_uc).isInvulnerable)((CCharacter *)this_ptr);
        pCVar13 = &CStack_f0;
        fStack_3b8 = CStack_568.y;
        afStack_3b4[(uint)bVar11 * -2] = *(float *)((int)&CStack_568 + (uint)bVar11 * -8 + 8);
        afStack_3b4[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
             *(float *)((int)&CStack_55c + (uint)bVar11 * -8 + (uint)bVar11 * -8);
        afStack_240[0] = afStack_3b4[0] + -0.76f;
        afStack_240[1] = afStack_3b4[1] + -0.63f;
        afStack_240[2] = afStack_3b4[2] + -0.05f;
        CStack_f0.x = afStack_3b4[0] + -0.76f;
        *(float *)((int)&CStack_f0 + (uint)bVar11 * -8 + 4) = afStack_240[(uint)bVar11 * -2 + 1];
        *(float *)((int)&CStack_f0 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
             afStack_240[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 2];
        core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                  ((CDemonActor *)this_ptr,pCVar13,&CStack_204);
        auStack_164._8_4_ = CStack_204.x;
        apCStack_154[(uint)bVar11 * -2 + -1] =
             *(CDemonActor **)((int)&CStack_204 + (uint)bVar11 * -8 + 4);
        apCStack_154[(uint)bVar11 * -2 + (uint)bVar11 * -2] =
             *(CDemonActor **)((int)&CStack_204 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
        if (&CStack_33c != (CVector3f *)(auStack_164 + 8)) {
          CStack_33c.x = (float)auStack_164._8_4_;
          CStack_33c.y = fStack_158;
          CStack_33c.z = (float)apCStack_154[0];
        }
        break;
      case 4:
        (*(((this_ptr->base).base.vtable._uc)->_uc).isInvulnerable)((CCharacter *)this_ptr);
        pCVar13 = aCStack_13c;
        afStack_484[2] = fStack_670;
        afStack_484[(uint)bVar11 * -2 + 3] = (float)apCStack_66c[(uint)bVar11 * -2];
        afStack_484[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 4] =
             (float)apCStack_66c[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
        CStack_440.y = afStack_484[3] + -0.76f;
        CStack_440.z = fStack_474 + -0.63f;
        afStack_434[0] = fStack_470 + -0.05f;
        aCStack_13c[0].x = afStack_484[3] + -0.76f;
        *(float *)((int)aCStack_13c + (uint)bVar11 * -8 + 4) = afStack_434[(uint)bVar11 * -2 + -1];
        *(float *)((int)aCStack_13c + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
             afStack_434[(uint)bVar11 * -2 + (uint)bVar11 * -2];
        core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                  ((CDemonActor *)this_ptr,pCVar13,&CStack_664);
        CStack_368.y = CStack_664.x;
        *(uint *)((int)&CStack_368 + (uint)bVar11 * -8 + 8) =
             *(uint *)((int)&CStack_664 + (uint)bVar11 * -8 + 4);
        *(uint *)((int)&CStack_35c + ((uint)bVar11 * -2 + (uint)bVar11 * -2) * 4) =
             *(uint *)((int)&CStack_664 + ((uint)bVar11 * -2 + (uint)bVar11 * -2) * 4 + 8);
        if (&pCStack_5bc != (CDemonActor **)&CStack_368.y) {
          pCStack_5bc = (CDemonActor *)CStack_368.y;
          CStack_5b8.x = CStack_368.z;
          CStack_5b8.y = CStack_35c.x;
        }
        (*(((this_ptr->base).base.vtable._uc)->_uc).isInvulnerable)((CCharacter *)this_ptr);
        pCVar13 = (CVector3f *)(auStack_598 + 4);
        CStack_a8.z = fStack_648;
        afStack_9c[(uint)bVar11 * -2] = afStack_644[(uint)bVar11 * -2];
        afStack_9c[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
             afStack_644[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
        afStack_3e0[2] = afStack_9c[0] + 0.73f;
        afStack_3e0[3] = afStack_9c[1] + 0.28f;
        fStack_3d0 = CStack_94.x + -0.03f;
        auStack_598._4_4_ = afStack_9c[0] + 0.73f;
        afStack_590[(uint)bVar11 * -2] = afStack_3e0[(uint)bVar11 * -2 + 3];
        afStack_590[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
             afStack_3e0[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 4];
        core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                  ((CDemonActor *)this_ptr,pCVar13,(CVector3f *)auStack_63c);
        auStack_e4._0_4_ = auStack_63c._0_4_;
        *(uint *)(auStack_e4 + (uint)bVar11 * -8 + 4) =
             *(uint *)(auStack_63c + (uint)bVar11 * -8 + 4);
        *(uint *)(auStack_e4 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
             *(uint *)(auStack_63c + ((uint)bVar11 * -2 + (uint)bVar11 * -2) * 4 + 8);
        if (&CStack_33c != (CVector3f *)auStack_e4) {
          CStack_33c.x = (float)auStack_e4._0_4_;
          CStack_33c.y = (float)auStack_e4._4_4_;
          CStack_33c.z = (float)auStack_e4._8_4_;
        }
      }
      core_fire_cpp_CFireEffect_createLightningBoltDirectional_FUN_004a3c50
                (g_CFireEffect_PTR_005fc5a0,&CStack_5b8,&CStack_33c,0,0.25,0.25,3,0.01,0xffff);
      iVar3 = this_ptr->flicker_frame;
      if ((iVar3 == 1) || (iVar3 - 1U < 5)) {
        switch(iVar3) {
        case 2:
          (*(((this_ptr->base).base.vtable._uc)->_uc).isInvulnerable)((CCharacter *)this_ptr);
          pCVar13 = &CStack_5a8;
          uStack_144 = apCStack_154[2];
          (&fStack_140)[(uint)bVar11 * -2] = (float)apCStack_154[(uint)bVar11 * -2 + 3];
          *(CDemonActor **)((int)aCStack_13c + ((uint)bVar11 * -2 + (uint)bVar11 * -2) * 4) =
               apCStack_154[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 4];
          fStack_308 = fStack_140 + 0.73f;
          fStack_304 = aCStack_13c[0].x + 0.28f;
          afStack_300[0] = aCStack_13c[0].y + -0.03f;
          CStack_5a8.x = fStack_140 + 0.73f;
          *(float *)((int)&CStack_5a8 + (uint)bVar11 * -8 + 4) = afStack_300[(uint)bVar11 * -2 + -1]
          ;
          *(float *)((int)&CStack_5a8 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
               afStack_300[(uint)bVar11 * -2 + (uint)bVar11 * -2];
          core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                    ((CDemonActor *)this_ptr,pCVar13,&CStack_368);
          pCStack_224 = (CCharacter *)CStack_368.x;
          afStack_220[(uint)bVar11 * -2] = *(float *)((int)&CStack_368 + (uint)bVar11 * -8 + 4);
          afStack_220[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
               *(float *)((int)&CStack_368 + ((uint)bVar11 * -2 + (uint)bVar11 * -2) * 4 + 8);
          if ((CCharacter **)&CStack_5b8.y != &pCStack_224) {
            CStack_5b8.y = (float)pCStack_224;
            CStack_5b8.z = afStack_220[0];
            fStack_5ac = afStack_220[1];
          }
          (*(((this_ptr->base).base.vtable._uc)->_uc).isInvulnerable)((CCharacter *)this_ptr);
          pCVar13 = &CStack_568;
          CStack_218.x = (float)pCStack_37c;
          *(float *)((int)&CStack_218 + (uint)bVar11 * -8 + 4) = afStack_378[(uint)bVar11 * -2];
          *(float *)((int)&CStack_218 + ((uint)bVar11 * -2 + (uint)bVar11 * -2 + 1) * 4 + 4) =
               afStack_378[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
          fStack_508 = CStack_218.y + -0.71f;
          fStack_504 = CStack_218.z + 0.5f;
          pCStack_500 = (CCharacter *)(fStack_20c + -0.03f);
          CStack_568.x = CStack_218.y + -0.71f;
          *(float *)((int)&CStack_568 + (uint)bVar11 * -8 + 4) = (&fStack_504)[(uint)bVar11 * -2];
          *(CCharacter **)((int)&CStack_568 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
               (&pCStack_500)[(uint)bVar11 * -2 + (uint)bVar11 * -2];
          core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                    ((CDemonActor *)this_ptr,pCVar13,(CVector3f *)auStack_598);
          pCStack_538 = (CDemonActor *)auStack_598._0_4_;
          (&pCStack_534)[(uint)bVar11 * -2] = (CCharacter *)afStack_590[(uint)bVar11 * -2 + -1];
          afStack_524[(uint)bVar11 * -2 + (uint)bVar11 * -2 + -3] =
               afStack_590[(uint)bVar11 * -2 + (uint)bVar11 * -2];
          if ((CDemonActor **)&CStack_33c.z != &pCStack_538) {
            CStack_33c.z = (float)pCStack_538;
            pCStack_330 = pCStack_534;
            CStack_32c.x = CStack_530.x;
          }
          break;
        case 3:
          (*(((this_ptr->base).base.vtable._uc)->_uc).isInvulnerable)((CCharacter *)this_ptr);
          pCVar13 = &CStack_530;
          pCStack_1b0 = (CCharacter *)CStack_32c.x;
          afStack_1ac[(uint)bVar11 * -2] =
               *(float *)((int)&CStack_32c + ((uint)bVar11 * -2 + -1) * 4 + 8);
          afStack_1ac[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
               *(float *)((int)&CStack_32c + ((uint)bVar11 * -2 + (uint)bVar11 * -2) * 4 + 8);
          CStack_1f4.x = afStack_1ac[0] + -0.71f;
          CStack_1f4.y = afStack_1ac[1] + 0.5f;
          CStack_1f4.z = afStack_1ac[2] + -0.03f;
          CStack_530.x = (float)(afStack_1ac[0] + -0.71f);
          afStack_524[(uint)bVar11 * -2 + -2] =
               *(float *)((int)&CStack_1f4 + ((uint)bVar11 * -2 + -1) * 4 + 8);
          afStack_524[(uint)bVar11 * -2 + (uint)bVar11 * -2 + -1] =
               *(float *)((int)&CStack_1f4 + ((uint)bVar11 * -2 + (uint)bVar11 * -2) * 4 + 8);
          core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                    ((CDemonActor *)this_ptr,pCVar13,&CStack_194);
          pCStack_500 = (CCharacter *)CStack_194.x;
          afStack_4f8[(uint)bVar11 * -2 + -1] = *(float *)((int)&CStack_194 + (uint)bVar11 * -8 + 4)
          ;
          afStack_4f8[(uint)bVar11 * -2 + (uint)bVar11 * -2] =
               *(float *)((int)&CStack_194 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
          if ((CCharacter **)&CStack_5b8.y != &pCStack_500) {
            CStack_5b8.y = (float)pCStack_500;
            CStack_5b8.z = fStack_4fc;
            fStack_5ac = afStack_4f8[0];
          }
          (*(((this_ptr->base).base.vtable._uc)->_uc).isInvulnerable)((CCharacter *)this_ptr);
          pCVar13 = &CStack_4f0;
          apCStack_60[1] = (CCharacter *)auStack_164._4_4_;
          afStack_58[(uint)bVar11 * -2] = *(float *)(auStack_164 + (uint)bVar11 * -8 + 8);
          afStack_58[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
               (float)apCStack_154[(uint)bVar11 * -2 + (uint)bVar11 * -2 + -1];
          fStack_22c = afStack_58[0] + 0.37f;
          fStack_228 = afStack_58[1] + -0.4f;
          pCStack_224 = (CCharacter *)(afStack_58[2] + -0.03f);
          CStack_4f0.x = afStack_58[0] + 0.37f;
          *(float *)((int)&CStack_4f0 + (uint)bVar11 * -8 + 4) = (&fStack_228)[(uint)bVar11 * -2];
          *(CCharacter **)((int)&CStack_4f0 + ((uint)bVar11 * -2 + (uint)bVar11 * -2) * 4 + 8) =
               (&pCStack_224)[(uint)bVar11 * -2 + (uint)bVar11 * -2];
          core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                    ((CDemonActor *)this_ptr,pCVar13,&CStack_2f8);
          pCStack_64 = (CDemonActor *)CStack_2f8.x;
          apCStack_60[(uint)bVar11 * -2] =
               *(CCharacter **)((int)&CStack_2f8 + (uint)bVar11 * -8 + 4);
          apCStack_60[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
               *(CCharacter **)((int)&CStack_2f8 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
          if ((CDemonActor **)&CStack_33c.z != &pCStack_64) {
            CStack_33c.z = (float)pCStack_64;
            pCStack_330 = apCStack_60[0];
            CStack_32c.x = (float)apCStack_60[1];
          }
          break;
        case 4:
          (*(((this_ptr->base).base.vtable._uc)->_uc).isInvulnerable)((CCharacter *)this_ptr);
          pCVar13 = &CStack_bc;
          apCStack_1c4[2] = (CCharacter *)uStack_2e4;
          afStack_1b8[(uint)bVar11 * -2] = afStack_2e0[(uint)bVar11 * -2];
          afStack_1b8[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
               afStack_2e0[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
          afStack_418[2] = afStack_1b8[0] + 0.37f;
          afStack_418[3] = afStack_1b8[1] + -0.4f;
          fStack_408 = (float)pCStack_1b0 + -0.03f;
          CStack_bc.x = afStack_1b8[0] + 0.37f;
          apCStack_b0[(uint)bVar11 * -2 + -2] = (CCharacter *)afStack_418[(uint)bVar11 * -2 + 3];
          apCStack_b0[(uint)bVar11 * -2 + (uint)bVar11 * -2 + -1] =
               (CCharacter *)afStack_418[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 4];
          core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                    ((CDemonActor *)this_ptr,pCVar13,&CStack_2d8);
          pCStack_488 = (CCharacter *)CStack_2d8.x;
          afStack_484[(uint)bVar11 * -2] = *(float *)((int)&CStack_2d8 + (uint)bVar11 * -8 + 4);
          afStack_484[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
               *(float *)((int)&CStack_2d8 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
          if ((CCharacter **)&CStack_5b8.y != &pCStack_488) {
            CStack_5b8.y = (float)pCStack_488;
            CStack_5b8.z = afStack_484[0];
            fStack_5ac = afStack_484[1];
          }
          (*(((this_ptr->base).base.vtable._uc)->_uc).isInvulnerable)((CCharacter *)this_ptr);
          pCVar13 = (CVector3f *)auStack_124;
          uStack_3a4 = afStack_2c4[2];
          afStack_3a0[(uint)bVar11 * -2] = afStack_2c4[(uint)bVar11 * -2 + 3];
          afStack_3a0[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
               afStack_2c4[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 4];
          fStack_244 = afStack_3a0[0] + -0.76f;
          afStack_240[0] = afStack_3a0[1] + -0.63f;
          afStack_240[1] = afStack_3a0[2] + -0.05f;
          auStack_124._0_4_ = afStack_3a0[0] + -0.76f;
          (&fStack_11c)[(uint)bVar11 * -2 + -1] = afStack_240[(uint)bVar11 * -2];
          (&fStack_11c)[(uint)bVar11 * -2 + (uint)bVar11 * -2] =
               afStack_240[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
          core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                    ((CDemonActor *)this_ptr,pCVar13,&CStack_2b0);
          pCStack_70 = (CDemonActor *)CStack_2b0.x;
          apCStack_6c[(uint)bVar11 * -2] =
               *(CCharacter **)((int)&CStack_2b0 + (uint)bVar11 * -8 + 4);
          apCStack_6c[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
               *(CCharacter **)((int)&CStack_2b0 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
          if ((CDemonActor **)&CStack_33c.z != &pCStack_70) {
            CStack_33c.z = (float)pCStack_70;
            pCStack_330 = apCStack_6c[0];
            CStack_32c.x = (float)apCStack_6c[1];
          }
          break;
        default:
          (*(((this_ptr->base).base.vtable._uc)->_uc).isInvulnerable)((CCharacter *)this_ptr);
          pCVar13 = &CStack_440;
          CStack_290.z = fStack_f8;
          afStack_284[(uint)bVar11 * -2] = (&fStack_f4)[(uint)bVar11 * -2];
          afStack_284[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
               *(float *)((int)&CStack_f0 + (uint)bVar11 * -8 + (uint)bVar11 * -8);
          afStack_284[3] = afStack_284[0] + -0.76f;
          fStack_274 = afStack_284[1] + -0.63f;
          afStack_270[0] = afStack_284[2] + -0.05f;
          CStack_440.x = afStack_284[0] + -0.76f;
          afStack_434[(uint)bVar11 * -2 + -2] = afStack_270[(uint)bVar11 * -2 + -1];
          afStack_434[(uint)bVar11 * -2 + (uint)bVar11 * -2 + -1] =
               afStack_270[(uint)bVar11 * -2 + (uint)bVar11 * -2];
          core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                    ((CDemonActor *)this_ptr,pCVar13,&CStack_68c);
          pCStack_41c = (CCharacter *)CStack_68c.x;
          afStack_418[(uint)bVar11 * -2] = *(float *)((int)&CStack_68c + (uint)bVar11 * -8 + 4);
          afStack_418[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
               *(float *)((int)&CStack_68c + ((uint)bVar11 * -2 + (uint)bVar11 * -2) * 4 + 8);
          if ((CCharacter **)&CStack_5b8.y != &pCStack_41c) {
            CStack_5b8.y = (float)pCStack_41c;
            CStack_5b8.z = afStack_418[0];
            fStack_5ac = afStack_418[1];
          }
          (*(((this_ptr->base).base.vtable._uc)->_uc).isInvulnerable)((CCharacter *)this_ptr);
          pCVar13 = &CStack_400;
          pCStack_c8 = (CCharacter *)CStack_290.y;
          afStack_c4[(uint)bVar11 * -2] = afStack_284[(uint)bVar11 * -2 + -1];
          afStack_c4[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
               afStack_284[(uint)bVar11 * -2 + (uint)bVar11 * -2];
          fStack_2c8 = afStack_c4[0] + 0.73f;
          afStack_2c4[0] = afStack_c4[1] + 0.28f;
          afStack_2c4[1] = CStack_bc.x + -0.03f;
          CStack_400.x = afStack_c4[0] + 0.73f;
          *(float *)((int)&CStack_400 + (uint)bVar11 * -8 + 4) = afStack_2c4[(uint)bVar11 * -2];
          *(float *)((int)&CStack_400 + ((uint)bVar11 * -2 + (uint)bVar11 * -2) * 4 + 8) =
               afStack_2c4[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
          core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                    ((CDemonActor *)this_ptr,pCVar13,&CStack_6f4);
          pCStack_1cc = (CDemonActor *)CStack_6f4.x;
          apCStack_1c4[(uint)bVar11 * -2 + -1] =
               *(CCharacter **)((int)&CStack_6f4 + (uint)bVar11 * -8 + 4);
          apCStack_1c4[(uint)bVar11 * -2 + (uint)bVar11 * -2] =
               *(CCharacter **)((int)&CStack_6f4 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
          if ((CDemonActor **)&CStack_33c.z != &pCStack_1cc) {
            CStack_33c.z = (float)pCStack_1cc;
            pCStack_330 = pCStack_1c8;
            CStack_32c.x = (float)apCStack_1c4[0];
          }
        }
      }
      core_fire_cpp_CFireEffect_createLightningBoltDirectional_FUN_004a3c50
                (g_CFireEffect_PTR_005fc5a0,&CStack_5b8,&CStack_33c,0,0.25,0.25,3,0.01,0xffff);
      return;
    }
  }
  else {
    this_ptr->chain_timer = this_ptr->chain_timer - delta_time;
    if (this_ptr->chain_timer <= 0.0) {
      if (2 < this_ptr->chain_count) {
        this_ptr->chain_active = 0;
        return;
      }
      pCStack_14 = &this_ptr->chain_pos;
      this_ptr->chain_timer = 0.1;
      fStack_2c = 15.0;
      pCStack_34 = (CCharacter *)0x0;
      iStack_1c = 0;
      iStack_18 = 0;
      this_ptr->chain_count = this_ptr->chain_count + 1;
      for (; iStack_1c < g_CDemonSetPtr->actor_count; iStack_1c = iStack_1c + 1) {
        pCVar5 = (CCharacter *)
                 core_actor_cpp_castToClassHash_FUN_0040c840
                           (*(CDemonActor **)((int)g_CDemonSetPtr->actors + iStack_18),
                            g_CCharacterClassInfo.name_hash);
        pCVar1 = core_actor_cpp_castToClassHash_FUN_0040c840
                           ((CDemonActor *)pCVar5,g_CTVBatClassInfo.name_hash);
        if (((pCVar1 == (CDemonActor *)0x0) && (pCVar5 != (CCharacter *)0x0)) &&
           (EVar6 = (*(((pCVar5->base).vtable._uc)->_uc).getDeathState)(pCVar5),
           EVar6 == DEATH_STATE_ALIVE)) {
          in_stack_fffff848 = (CDemonActor *)g_CEnemyClassInfo.name_hash;
          pCVar1 = core_actor_cpp_castToClassHash_FUN_0040c840
                             ((CDemonActor *)pCVar5,g_CEnemyClassInfo.name_hash);
          pCVar14 = (CDemonActor *)&stack0xfffff84c;
          if (pCVar1 != (CDemonActor *)0x0) {
            core_charactr_cpp_SDamageInfo_ctor_FUN_0042abb0((SDamageInfo *)&stack0xfffff84c);
            fStack_550 = *(float *)(pCVar5->base).actor_name - (pCVar5->base).location.position.x;
            fStack_54c = *(float *)((pCVar5->base).actor_name + 4) -
                         (pCVar5->base).location.position.y;
            afStack_548[0] =
                 *(float *)((pCVar5->base).actor_name + 8) - (pCVar5->base).location.position.z;
            afStack_484[0] = fStack_550;
            afStack_484[(uint)bVar11 * -2 + 1] = afStack_548[(uint)bVar11 * -2 + -1];
            afStack_484[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 2] =
                 afStack_548[(uint)bVar11 * -2 + (uint)bVar11 * -2];
            if (afStack_4c8 + 8 != afStack_484) {
              fStack_4a8 = afStack_484[0];
              fStack_4a4 = afStack_484[1];
              fStack_4a0 = afStack_484[2];
            }
            fStack_3c = SQRT(fStack_4a0 * fStack_4a0 +
                             fStack_4a8 * fStack_4a8 + fStack_4a4 * fStack_4a4);
            iVar3 = 0;
            pCVar8 = this_ptr;
            in_stack_fffff848 = pCVar14;
            fStack_2c = fStack_3c;
            if (0 < this_ptr->chain_count) {
              do {
                if (unaff_EDI == pCVar8->chain_targets[0]) goto LAB_004e25da;
                iVar3 = iVar3 + 1;
                pCVar8 = (CLightStaff *)((pCVar8->base).base.actor_name + 4);
              } while (iVar3 < this_ptr->chain_count);
            }
            if (fStack_3c < fStack_28) {
              pCStack_30 = unaff_EDI;
              fStack_28 = fStack_3c;
            }
          }
        }
LAB_004e25da:
        iStack_18 = iStack_18 + 4;
      }
      if (pCStack_34 == (CCharacter *)0x0) {
        this_ptr->chain_active = 0;
      }
      else {
        (*((pCStack_34->base).vtable._ub)->getBoundingBox)(&pCStack_34->base,&CStack_728);
        pCVar9 = &CStack_728;
        pfVar10 = &fStack_740;
        for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
          *pfVar10 = (pCVar9->min).x;
          pCVar9 = (CBoundingBox3D *)((int)pCVar9 + ((uint)bVar11 * -2 + 1) * 4);
          pfVar10 = pfVar10 + (uint)bVar11 * -2 + 1;
        }
        afStack_284[3] = fStack_740 + (float)pCStack_734;
        fStack_274 = (float)pCStack_73c + fStack_730;
        afStack_270[0] = fStack_738 + fStack_72c;
        CStack_4f0.z = fStack_740 + (float)pCStack_734;
        afStack_4e0[(uint)bVar11 * -2 + -1] = afStack_270[(uint)bVar11 * -2 + -1];
        afStack_4e0[(uint)bVar11 * -2 + (uint)bVar11 * -2] =
             afStack_270[(uint)bVar11 * -2 + (uint)bVar11 * -2];
        pCStack_4d0 = (CCharacter *)(CStack_4f0.z * 0.5f);
        fStack_4cc = (float)pCStack_4e4 * 0.5f;
        afStack_4c8[0] = afStack_4e0[0] * 0.5f;
        pCStack_380 = (CCharacter *)(CStack_4f0.z * 0.5f);
        (&pCStack_37c)[(uint)bVar11 * -2] = (CCharacter *)afStack_4c8[(uint)bVar11 * -2 + -1];
        afStack_378[(uint)bVar11 * -2 + (uint)bVar11 * -2] =
             afStack_4c8[(uint)bVar11 * -2 + (uint)bVar11 * -2];
        if ((CCharacter **)&CStack_664.z != &pCStack_380) {
          CStack_664.z = (float)pCStack_380;
          pCStack_658 = pCStack_37c;
          fStack_654 = afStack_378[0];
        }
        pCStack_1d0 = (CCharacter *)((pCStack_34->base).location.position.x + CStack_664.z);
        pCStack_1cc = (CDemonActor *)((pCStack_34->base).location.position.y + (float)pCStack_658);
        pCStack_1c8 = (CCharacter *)((pCStack_34->base).location.position.z + fStack_654);
        CStack_35c.x = (float)pCStack_1d0;
        *(CDemonActor **)((int)&CStack_35c + ((uint)bVar11 * -2 + -1) * 4 + 8) =
             (&pCStack_1cc)[(uint)bVar11 * -2];
        *(CCharacter **)((int)&CStack_35c + ((uint)bVar11 * -2 + (uint)bVar11 * -2) * 4 + 8) =
             apCStack_1c4[(uint)bVar11 * -2 + (uint)bVar11 * -2 + -1];
        if (&CStack_68c != &CStack_35c) {
          CStack_68c.x = CStack_35c.x;
          CStack_68c.y = CStack_35c.y;
          CStack_68c.z = CStack_35c.z;
        }
        CStack_68c.y = (float)pCStack_658 * 0.5f + CStack_68c.y;
        this_ptr_03 = &pCStack_34->model;
        if ((((pCStack_34->model).model_name[0] != '\0') &&
            (this_ptr_02 = core_skeleton_cpp_CDeformableModelInstance_getSkeletonPtr_FUN_0054eac0
                                     (this_ptr_03), this_ptr_02 != (CSkeleton *)0x0)) &&
           (iVar3 = core_skeleton_cpp_CSkeleton_findBone_FUN_00548090
                              (this_ptr_02,"Bip01 Head",1), -1 < iVar3)) {
          core_skeleton_cpp_CDeformableModelInstance_getBoneCachedModelPosition_FUN_0054dcc0
                    (this_ptr_03,iVar3,&CStack_1f4);
          pCVar5 = pCStack_34;
          pCVar13 = (CVector3f *)(auStack_6cc + 4);
          auStack_6cc._4_4_ = CStack_1f4.x;
          afStack_6c4[(uint)bVar11 * -2] =
               *(float *)((int)&CStack_1f4 + ((uint)bVar11 * -2 + -1) * 4 + 8);
          afStack_6c4[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
               *(float *)((int)&CStack_1f4 + ((uint)bVar11 * -2 + (uint)bVar11 * -2) * 4 + 8);
          core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                    (&pCVar5->base,pCVar13,&CStack_680);
          CStack_218.x = CStack_680.x;
          *(uint *)((int)&CStack_218 + (uint)bVar11 * -8 + 4) =
               *(uint *)((int)&CStack_680 + (uint)bVar11 * -8 + 4);
          *(uint *)((int)&CStack_218 + ((uint)bVar11 * -2 + (uint)bVar11 * -2 + 1) * 4 + 4) =
               *(uint *)((int)&CStack_680 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
          if (&CStack_32c != &CStack_218) {
            CStack_32c.x = CStack_218.x;
            CStack_32c.y = CStack_218.y;
            CStack_32c.z = CStack_218.z;
          }
          if ((CStack_32c.y < CStack_68c.y) && (&CStack_68c != &CStack_32c)) {
            CStack_68c.x = CStack_32c.x;
            CStack_68c.y = CStack_32c.y;
            CStack_68c.z = CStack_32c.z;
          }
        }
        pCVar13 = &this_ptr->chain_pos;
        core_fire_cpp_CFireEffect_createLightningBoltDirectional_FUN_004a3c50
                  (g_CFireEffect_PTR_005fc5a0,pCVar13,&CStack_68c,0,0.75,0.75,3,0.25,0xffff);
        core_sound_cpp_CSound_playActorSound_FUN_005609d0
                  (g_CSound_PTR_006045f8,(CDemonActor *)this_ptr,"wp_lightningstaff_arc.wav"
                   ,pCVar13);
        pCStack_34->bind_time = 1.0;
        pCStack_34->bind_type = 1;
        this_ptr->chain_targets[this_ptr->chain_count] = pCStack_34;
        if (pCVar13 != &CStack_68c) {
          pCVar13->x = CStack_68c.x;
          (this_ptr->chain_pos).y = CStack_68c.y;
          (this_ptr->chain_pos).z = CStack_68c.z;
        }
        core_charactr_cpp_SDamageInfo_ctor_FUN_0042abb0((SDamageInfo *)auStack_77c);
        auStack_77c._16_4_ =
             (*(((this_ptr->base).base.vtable._uc)->_uc).getGrabbed)
                       ((CCharacter *)this_ptr,in_stack_fffff848,in_stack_fffff84c);
        pCStack_748 = (CDemonActor *)(this_ptr->base).ammo_type;
        pCStack_73c = this_ptr;
        pCStack_734 = (*((this_ptr->base).base.vtable._ub)->getCarrier)((CDemonActor *)this_ptr);
        (*(((pCStack_24->base).vtable._uc)->_uc).processDamage)
                  (pCStack_24,(SDamageInfo *)(auStack_77c + 0x10));
        iVar3 = 0;
        do {
          fStack_2c = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(-5.0,5.0);
          pCStack_34 = (CCharacter *)core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(0.0,10.0);
          auStack_164._0_4_ = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(-5.0,5.0);
          auStack_164._4_4_ = pCStack_34;
          auStack_164._8_4_ = fStack_2c;
          if (&CStack_290 != (CVector3f *)auStack_164) {
            CStack_290.y = (float)pCStack_34;
            CStack_290.z = fStack_2c;
            CStack_290.x = (float)auStack_164._0_4_;
          }
          iVar3 = iVar3 + 1;
          core_fire_cpp_CFireEffect_createSpark_FUN_004a23c0
                    (g_CFireEffect_PTR_005fc5a0,&CStack_29c,&CStack_290,0x20000,0x10000,1,0xffff);
        } while (iVar3 < 0x10);
      }
    }
  }
  return;
}
