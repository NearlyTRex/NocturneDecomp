// Name: core_emitter.cpp_CEmitter_process_FUN_0049f310
// Address: 0049f310
// Address Range: [[0049f310, 0049fdef]]
// Convention: __cdecl
// Signature: void __cdecl core_emitter_cpp_CEmitter_process_FUN_0049f310(CEmitter *this_ptr,float delta_time)

#include "nocturne.h"

void __cdecl core_emitter_cpp_CEmitter_process_FUN_0049f310(CEmitter *this_ptr,float delta_time)

{
  CLocation *pCVar1;
  CDemonActor *pCVar2;
  CDemonSet *pCVar3;
  int iVar4;
  CKeyFramedModel *pCVar5;
  uint uVar6;
  int iVar7;
  uint *puVar8;
  CBoundingBox3D *pCVar9;
  float *pfVar10;
  byte bVar11;
  float10 fVar12;
  float10 fVar13;
  float10 fVar14;
  float10 fVar15;
  float afStackY_1158 [997];
  CHero *pCVar16;
  CFireEffect *this_ptr_00;
  CVector3f *position;
  ulonglong uVar17;
  CVector3f *euler_angles;
  ulonglong uVar18;
  float fVar19;
  CBoundingBox3D CStack_1a0;
  float fStack_188;
  float fStack_184;
  float fStack_180;
  float fStack_17c;
  float fStack_178;
  float fStack_174;
  CVector3f CStack_170;
  CVector3f CStack_164;
  CVector3f CStack_158;
  CVector3f CStack_14c;
  float fStack_140;
  float afStack_13c [2];
  CVector3f CStack_134;
  CVector3f CStack_128;
  CVector3f CStack_11c;
  CVector3f CStack_110;
  CVector3f CStack_104;
  float fStack_f8;
  float afStack_f4 [2];
  CVector3f CStack_ec;
  CVector3f CStack_e0;
  float fStack_d4;
  float afStack_d0 [4];
  float fStack_c0;
  float fStack_bc;
  float fStack_b8;
  float fStack_b4;
  CVector3f CStack_b0;
  CVector3f CStack_a4;
  CVector3f CStack_98;
  float fStack_8c;
  float fStack_88;
  float fStack_84;
  float fStack_80;
  float fStack_7c;
  float fStack_78;
  CVector3f CStack_74;
  float fStack_68;
  float afStack_64 [2];
  CVector3f aCStack_5c [2];
  float fStack_3c;
  float fStack_38;
  float fStack_24;
  float fStack_20;
  float fStack_18;
  
  bVar11 = 0;
  iVar7 = this_ptr->was_on_screen;
  iVar4 = _strcmp(this_ptr->event_on,"none");
  if ((iVar4 != 0) &&
     (iVar4 = core_event_cpp_CEventList_evaluateCondition_FUN_004a6c30
                        (g_CEventListPtr,this_ptr->event_on), iVar4 != 0)) {
    iVar7 = 1;
    this_ptr->is_active = 1;
    pCVar3 = g_CDemonSetPtr;
    this_ptr->emitter_state = 1;
    this_ptr->state_timer = this_ptr->max_emit_time;
    core_set_cpp_CDemonSet_snapshotActorTransformState_FUN_0054f060(pCVar3,&this_ptr->base);
  }
  iVar4 = core_event_cpp_CEventList_evaluateCondition_FUN_004a6c30
                    (g_CEventListPtr,this_ptr->event_off);
  if (iVar4 != 0) {
    this_ptr->emitter_state = 0;
    this_ptr->is_active = 0;
  }
  if (this_ptr->emitter_type == EMITTER_TYPE_SOUND) {
    iVar7 = 0;
    iVar4 = sound_sndmain_cpp_isWithinListenerRadius_FUN_00574010
                      ((double)(this_ptr->base).location.position.x,
                       (double)(this_ptr->base).location.position.y,
                       (double)(this_ptr->base).location.position.z,this_ptr->sound_radius);
    if (((iVar4 == 0) || (iVar7 = 1, g_CGamePtr->foul_language_flag != 0)) ||
       (iVar4 = _strnicmp(this_ptr->wav_name,"mob",3), iVar4 != 0
       )) {
      if (iVar7 != 0) goto LAB_0049f3c7;
    }
    else {
      iVar7 = 0;
    }
    sound_sndmain_cpp_killSfx_FUN_00573a80(this_ptr->sfx_handle);
  }
LAB_0049f3c7:
  if (this_ptr->emitter_state == 0) {
    sound_sndmain_cpp_killSfx_FUN_00573a80(this_ptr->sfx_handle);
    goto LAB_0049f4cb;
  }
  fVar19 = this_ptr->emit_timer + delta_time;
  this_ptr->emit_timer = fVar19;
  if ((fVar19 < this_ptr->emit_period) ||
     (this_ptr->emit_timer = this_ptr->emit_timer - this_ptr->emit_period, iVar7 == 0))
  goto LAB_0049f4cb;
  switch(this_ptr->emitter_type) {
  case EMITTER_TYPE_SPARK:
    core_fire_cpp_CFireEffect_createSpark_FUN_004b59e0
              (g_CFireEffectPtr,&(this_ptr->base).location.position,(CVector3f *)0x0,0x4000,0x10000,
               0,0xffff);
    goto LAB_0049f448;
  case EMITTER_TYPE_SMOKE:
    pCVar1 = &(this_ptr->base).location;
    iVar7 = 0;
    do {
      if ((CLocation *)&CStack_128 != pCVar1) {
        CStack_128.x = (pCVar1->position).x;
        CStack_128.y = (this_ptr->base).location.position.y;
        CStack_128.z = (this_ptr->base).location.position.z;
      }
      fStack_18 = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(-0.5,0.5);
      CStack_128.x = fStack_18 * (this_ptr->emitter_size).x + CStack_128.x;
      fStack_18 = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(-0.5,0.5);
      CStack_128.z = fStack_18 * (this_ptr->emitter_size).z + CStack_128.z;
      CStack_134.x = 0.0;
      CStack_134.y = (this_ptr->emitter_size).y;
      iVar7 = iVar7 + 1;
      CStack_134.z = 0.0;
      core_fire_cpp_CFireEffect_createSmokeParticle_FUN_004b5b30
                (g_CFireEffectPtr,&CStack_128,1.0,&CStack_134,0xffff);
    } while (iVar7 < 4);
    break;
  case EMITTER_TYPE_ROCK:
    fStack_3c = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(0.7853982,1.5707964);
    fStack_18 = fStack_3c;
    fStack_18 = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(0.0,6.2831855);
    fStack_38 = this_ptr->rock_speed;
    fVar12 = (float10)fcos((float10)fStack_3c);
    fVar13 = (float10)fcos((float10)fStack_18);
    fVar14 = (float10)fsin((float10)fStack_3c);
    fVar15 = (float10)fsin((float10)fStack_18);
    CStack_14c.y = (float)((float10)fStack_38 * fVar14);
    CStack_14c.x = (float)((float10)fStack_38 * fVar13 * fVar12);
    CStack_14c.z = (float)(fVar15 * (float10)fStack_38 * fVar12);
    pCVar5 = core_dmodel_cpp_CKeyFramedModelInstance_getModelPtr_FUN_00468900(&this_ptr->model);
    core_fire_cpp_CFireEffect_createRock_FUN_004b5eb0
              (g_CFireEffectPtr,&(this_ptr->base).location.position,&CStack_14c,pCVar5);
    break;
  case EMITTER_TYPE_FLAME:
    core_emitter_cpp_CEmitter_getRandomBoundingBoxPoint_FUN_004a02e0(this_ptr,&CStack_74);
    iVar4 = 1;
    euler_angles = (CVector3f *)&(this_ptr->base).orient;
    iVar7 = 2;
    position = &CStack_b0;
    CStack_b0.x = CStack_74.x;
    *(uint *)((int)&CStack_b0 + (uint)bVar11 * -8 + 4) =
         *(uint *)((int)&CStack_74 + (uint)bVar11 * -8 + 4);
    this_ptr_00 = g_CFireEffectPtr;
    *(uint *)((int)&CStack_b0 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
         *(uint *)((int)&CStack_74 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
    core_fire_cpp_CFireEffect_createGunFlames_FUN_004b6f80
              (this_ptr_00,position,euler_angles,iVar7,iVar4);
    pCVar16 = g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4];
    pCVar1 = &(this_ptr->base).location;
    fStack_bc = (pCVar16->base).base.location.position.x - (pCVar1->position).x;
    fStack_b8 = (pCVar16->base).base.location.position.y - (this_ptr->base).location.position.y;
    fStack_b4 = (pCVar16->base).base.location.position.z - (this_ptr->base).location.position.z;
    fStack_8c = fStack_bc;
    *(float *)((int)&CStack_98 + ((uint)bVar11 * -2 + 3) * 4 + 4) =
         afStack_d0[(uint)bVar11 * -2 + 6];
    *(float *)((int)&CStack_98 + ((uint)bVar11 * -2 + (uint)bVar11 * -2 + 4) * 4 + 4) =
         afStack_d0[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 7];
    if (SQRT(fStack_84 * fStack_84 + fStack_8c * fStack_8c + fStack_88 * fStack_88) <
        (float)2.5) {
      core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
                ((CDemonActor *)pCVar16,&pCVar1->position,&CStack_ec);
      iVar7 = 1;
      uVar18 = 0x3f80000000000000;
      uVar17 = ZEXT48(&fStack_f8);
      pCVar16 = g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4];
      fStack_f8 = CStack_ec.x;
      afStack_f4[(uint)bVar11 * -2] = *(float *)((int)&CStack_ec + (uint)bVar11 * -8 + 4);
      afStack_f4[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
           *(float *)((int)&CStack_ec + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
      core_charactr_cpp_CCharacter_igniteBone_FUN_004308a0
                (&pCVar16->base,(CVector3f *)uVar17,(int)(uVar17 >> 0x20),(int)uVar18,
                 (float)((ulonglong)uVar18 >> 0x20),iVar7);
    }
    break;
  case EMITTER_TYPE_POPCORN:
    pCVar1 = &(this_ptr->base).location;
    core_fire_cpp_CFireEffect_createPopcorn_FUN_004b72d0
              (g_CFireEffectPtr,&pCVar1->position,(CVector3f *)0x0);
    core_fire_cpp_CFireEffect_createPopcorn_FUN_004b72d0
              (g_CFireEffectPtr,&pCVar1->position,(CVector3f *)0x0);
    core_fire_cpp_CFireEffect_createPopcorn_FUN_004b72d0
              (g_CFireEffectPtr,&pCVar1->position,(CVector3f *)0x0);
    core_fire_cpp_CFireEffect_createPopcorn_FUN_004b72d0
              (g_CFireEffectPtr,&pCVar1->position,(CVector3f *)0x0);
    break;
  case EMITTER_TYPE_LIGHTNING:
    pCVar1 = &(this_ptr->base).location;
    core_fire_cpp_CFireEffect_createLightningBolt_FUN_004b6fe0
              (g_CFireEffectPtr,&pCVar1->position,(this_ptr->emitter_size).y,0,
               (this_ptr->emitter_size).x * (float)0.5);
    if ((CLocation *)&CStack_104 != pCVar1) {
      CStack_104.x = (pCVar1->position).x;
      CStack_104.y = (this_ptr->base).location.position.y;
      CStack_104.z = (this_ptr->base).location.position.z;
    }
    CStack_104.y = (this_ptr->emitter_size).y * (float)0.5 + CStack_104.y;
    core_dglobe_cpp_CDemonGlobe_setPosition_FUN_0045e970(&this_ptr->globe,&CStack_104);
    iVar7 = core_actor_cpp_getRandomInt_FUN_0040cc60(0,0x7fff);
    (this_ptr->globe).intensity_multiplier = iVar7;
    iVar7 = (iVar7 + (iVar7 >> 0x1f) * -0x100) - (uint)((iVar7 >> 0x1f) << 7 < 0);
    iVar4 = iVar7 >> 0x1f;
    (this_ptr->globe).intensity.bytes[0] =
         (uchar)((int)(((iVar7 >> 8) + iVar4 * -4) - (uint)(iVar4 << 1 < 0)) >> 2);
    fVar19 = (this_ptr->emitter_size).y;
    goto LAB_0049f48d;
  case EMITTER_TYPE_BLUE_SPARK:
    core_fire_cpp_CFireEffect_createSpark_FUN_004b59e0
              (g_CFireEffectPtr,&(this_ptr->base).location.position,(CVector3f *)0x0,0x4000,0x10000,
               1,0xffff);
    break;
  case EMITTER_TYPE_POINT_TO_POINT_LIGHTNING:
    pCVar2 = this_ptr->dest_actor;
    if (pCVar2 != (CDemonActor *)0x0) {
      (*((pCVar2->vtable)._ub)->getBoundingBox)(pCVar2,&CStack_1a0);
      pCVar9 = &CStack_1a0;
      pfVar10 = &fStack_188;
      for (iVar7 = 6; iVar7 != 0; iVar7 = iVar7 + -1) {
        *pfVar10 = *(float *)pCVar9;
        pCVar9 = (CBoundingBox3D *)((int)pCVar9 + ((uint)bVar11 * -2 + 1) * 4);
        pfVar10 = pfVar10 + (uint)bVar11 * -2 + 1;
      }
      fStack_d4 = fStack_188 + fStack_17c;
      afStack_d0[0] = fStack_184 + fStack_178;
      afStack_d0[1] = fStack_180 + fStack_174;
      fStack_80 = fStack_188 + fStack_17c;
      *(float *)((int)&CStack_98 + ((uint)bVar11 * -2 + 6) * 4 + 4) = afStack_d0[(uint)bVar11 * -2];
      *(float *)((int)&CStack_98 + ((uint)bVar11 * -2 + (uint)bVar11 * -2 + 7) * 4 + 4) =
           afStack_d0[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
      fStack_68 = fStack_80 * 0.5f;
      afStack_64[0] = fStack_7c * 0.5f;
      afStack_64[1] = fStack_78 * 0.5f;
      aCStack_5c[0].x = fStack_80 * 0.5f;
      *(float *)((int)aCStack_5c + (uint)bVar11 * -8 + 4) = afStack_64[(uint)bVar11 * -2];
      *(float *)((int)aCStack_5c + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
           afStack_64[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
      core_actor_cpp_CDemonActor_transformVector_FUN_00408ac0
                (this_ptr->dest_actor,aCStack_5c,&CStack_170);
      fStack_140 = CStack_170.x;
      afStack_13c[(uint)bVar11 * -2] = *(float *)((int)&CStack_170 + (uint)bVar11 * -8 + 4);
      afStack_13c[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
           *(float *)((int)&CStack_170 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
      pCVar2 = this_ptr->dest_actor;
      afStack_d0[2] = (pCVar2->location).position.x + fStack_140;
      afStack_d0[3] = (pCVar2->location).position.y + afStack_13c[0];
      fStack_c0 = (pCVar2->location).position.z + afStack_13c[1];
      CStack_98.x = afStack_d0[2];
      *(float *)((int)&CStack_98 + (uint)bVar11 * -8 + 4) = afStack_d0[(uint)bVar11 * -2 + 3];
      *(float *)((int)&CStack_98 + ((uint)bVar11 * -2 + (uint)bVar11 * -2 + 1) * 4 + 4) =
           afStack_d0[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 4];
      if (&CStack_e0 != &CStack_98) {
        CStack_e0.x = CStack_98.x;
        CStack_e0.y = CStack_98.y;
        CStack_e0.z = CStack_98.z;
      }
      core_fire_cpp_CFireEffect_createLightningBoltDirectional_FUN_004b7060
                (g_CFireEffectPtr,&(this_ptr->base).location.position,&CStack_e0,0,0.0,4.0);
    }
    break;
  case EMITTER_TYPE_LEAF:
    CStack_164.z = 0.0;
    CStack_164.y = 0.0;
    CStack_164.x = 0.0;
    fStack_18 = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00
                          (0.0,this_ptr->emit_radius * 2.0f);
    fStack_20 = fStack_18 - this_ptr->emit_radius;
    fStack_18 = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00
                          (0.0,this_ptr->emit_radius * 2.0f);
    CStack_11c.x = (this_ptr->base).location.position.x + fStack_20;
    CStack_11c.y = (this_ptr->base).location.position.y;
    CStack_11c.z = (fStack_18 - this_ptr->emit_radius) + (this_ptr->base).location.position.z;
    fVar19 = this_ptr->wind_resist;
    pCVar5 = core_dmodel_cpp_CKeyFramedModelInstance_getModelPtr_FUN_00468900(&this_ptr->model);
    core_fire_cpp_CFireEffect_createLeaf_FUN_004b5f00
              (g_CFireEffectPtr,&CStack_11c,&CStack_164,pCVar5,fVar19);
    CStack_11c.x = (this_ptr->base).location.position.x;
    CStack_11c.y = (this_ptr->base).location.position.z;
    CStack_11c.z = CStack_11c.y;
    break;
  case EMITTER_TYPE_FIREFLY:
    CStack_110.z = 0.0;
    CStack_110.x = 0.0;
    CStack_110.y = 32.0;
    core_fire_cpp_CFireEffect_createFirefly_FUN_004b5fa0
              (g_CFireEffectPtr,&(this_ptr->base).location.position,&CStack_110,this_ptr->fizzle,
               this_ptr->bright,this_ptr->firefly_type,this_ptr->delta_mult,this_ptr->max_speed,
               this_ptr->ff_size);
LAB_0049f448:
    core_dglobe_cpp_CDemonGlobe_setPosition_FUN_0045e970
              (&this_ptr->globe,&(this_ptr->base).location.position);
    iVar7 = core_actor_cpp_getRandomInt_FUN_0040cc60(0,0x7fff);
    (this_ptr->globe).intensity_multiplier = iVar7;
    iVar7 = (iVar7 + (iVar7 >> 0x1f) * -0x100) - (uint)((iVar7 >> 0x1f) << 7 < 0);
    iVar4 = iVar7 >> 0x1f;
    fVar19 = 10.0;
    (this_ptr->globe).intensity.bytes[0] =
         (uchar)((int)(((iVar7 >> 8) + iVar4 * -4) - (uint)(iVar4 << 1 < 0)) >> 2);
LAB_0049f48d:
    core_dglobe_cpp_CDemonGlobe_precomputeAttenuation_FUN_0045e9c0(&this_ptr->globe,fVar19);
    pCVar3 = g_CDemonSetPtr;
    (this_ptr->globe).corona_mode = 0;
    core_set_cpp_CDemonSet_addCoronaGlobe_FUN_00551960(pCVar3,&this_ptr->globe);
    break;
  case EMITTER_TYPE_BLOOD:
    puVar8 = (uint *)((int)this_ptr + (uint)bVar11 * -8 + 0x24);
    CStack_158.x = (this_ptr->base).location.position.x;
    *(uint *)((int)&CStack_158 + (uint)bVar11 * -8 + 4) = *puVar8;
    *(uint *)((int)&CStack_158 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
         puVar8[(uint)bVar11 * -2 + 1];
    puVar8 = (uint *)((int)this_ptr + (uint)bVar11 * -8 + 0x34);
    CStack_a4.x = (this_ptr->base).orient.vec.x;
    *(uint *)((int)&CStack_a4 + (uint)bVar11 * -8 + 4) = *puVar8;
    *(uint *)((int)&CStack_a4 + ((uint)bVar11 * -2 + (uint)bVar11 * -2) * 4 + 8) =
         puVar8[(uint)bVar11 * -2 + 1];
    fStack_24 = this_ptr->blood_velocity * 10.0f;
    CStack_a4.x = CStack_a4.x * fStack_24;
    CStack_a4.y = CStack_a4.y * fStack_24;
    CStack_a4.z = CStack_a4.z * fStack_24;
    core_gore_cpp_CGore_spawnBloodBurst_FUN_004e6060
              (g_CGorePtr,&CStack_158,&CStack_a4,3,BLOOD_TYPE_RED);
  }
  if (((this_ptr->wav_name[0] != '\0') &&
      (iVar7 = sound_sndmain_cpp_isSfxPlaying_FUN_005735a0(this_ptr->sfx_handle), iVar7 == 0)) &&
     ((this_ptr->sfx_type != EMITTER_SOUND_ONE_SHOT || (this_ptr->prev_emitter_state == 0)))) {
    uVar6 = (*((this_ptr->base).vtable._ub)->playSound)(&this_ptr->base,this_ptr->wav_name);
    this_ptr->sfx_handle = uVar6;
  }
LAB_0049f4cb:
  this_ptr->prev_emitter_state = this_ptr->emitter_state;
  if (this_ptr->is_active != 0) {
    if (this_ptr->periodic_flag == 0) {
      if ((0.0 < this_ptr->max_emit_time) &&
         (fVar19 = this_ptr->state_timer - delta_time, this_ptr->state_timer = fVar19, fVar19 <= 0.0
         )) {
        this_ptr->state_timer = 0.0;
        this_ptr->emitter_state = 0;
        return;
      }
    }
    else if (this_ptr->emitter_state == 0) {
      fVar19 = this_ptr->state_timer - delta_time;
      this_ptr->state_timer = fVar19;
      if (fVar19 <= 0.0) {
        this_ptr->emitter_state = 1;
        this_ptr->state_timer = this_ptr->max_emit_time;
        return;
      }
    }
    else {
      fVar19 = this_ptr->state_timer - delta_time;
      this_ptr->state_timer = fVar19;
      if (fVar19 <= 0.0) {
        this_ptr->emitter_state = 0;
        this_ptr->state_timer = this_ptr->max_wait_time;
        return;
      }
    }
  }
  return;
}
