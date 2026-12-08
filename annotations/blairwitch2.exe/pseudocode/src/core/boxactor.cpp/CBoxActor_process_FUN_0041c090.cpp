// Name: core_boxactor.cpp_CBoxActor_process_FUN_0041c090
// Address: 0041c090
// Address Range: [[0041c090, 0041c57c]]
// Convention: __cdecl
// Signature: void __cdecl core_boxactor_cpp_CBoxActor_process_FUN_0041c090(CBoxActor *this_ptr,float delta_time)

#include "nocturne.h"

void __cdecl core_boxactor_cpp_CBoxActor_process_FUN_0041c090(CBoxActor *this_ptr,float delta_time)

{
  UOrientationVector *pUVar1;
  CLocation *actor_position;
  float fVar2;
  float fVar3;
  float fVar4;
  char cVar5;
  int iVar6;
  CKeyFramedModel *pCVar7;
  int iVar8;
  uint uVar9;
  float *pfVar10;
  CBoundingBox3D *pCVar11;
  byte bVar12;
  double dVar13;
  float afStackY_10cc [987];
  CBox *this_ptr_00;
  CVector3f *pCVar14;
  float fStack_14c;
  SDamageInfo SStack_148;
  float fStack_10c;
  float fStack_108;
  float fStack_104;
  float fStack_100;
  float fStack_fc;
  float fStack_f8;
  CBoundingBox3D CStack_f4;
  float afStack_dc [3];
  CVector3f CStack_d0;
  float afStack_c4 [3];
  CVector3f CStack_b8;
  float afStack_ac [4];
  float afStack_9c [5];
  float fStack_88;
  float afStack_84 [4];
  float fStack_74;
  float fStack_70;
  float fStack_6c;
  float fStack_68;
  CVector3f CStack_64;
  float fStack_58;
  float afStack_54 [4];
  float fStack_44;
  float fStack_40;
  float fStack_3c;
  float fStack_38;
  float fStack_34;
  float fStack_30;
  ulonglong uStack_2c;
  int iStack_24;
  int iStack_20;
  float fStack_1c;
  
  bVar12 = 0;
  pCVar7 = core_dmodel_cpp_CKeyFramedModelInstance_getModelPtr_FUN_0044fd20(&this_ptr->model);
  iVar6 = pCVar7->frame_count;
  fVar2 = this_ptr->fps + this_ptr->anim_frame;
  this_ptr->anim_frame = fVar2;
  uStack_2c = floor((double)fVar2);
  dVar13 = round(uStack_2c);
  iVar8 = (int)ROUND(dVar13);
  fVar2 = this_ptr->anim_frame - (float)iVar8;
  uStack_2c = __BITCAST_DOUBLE(CONCAT44(fVar2,(uint)uStack_2c));
  if (iVar8 < 0) {
    iStack_24 = iVar6 - -iVar8 % iVar6;
  }
  else {
    iStack_24 = iVar8 % iVar6;
  }
  iStack_20 = iStack_24;
  fStack_1c = (float)iVar6;
  this_ptr->anim_frame = (float)iStack_24 + fVar2;
  if ((float)iVar6 <= this_ptr->anim_frame) {
    this_ptr->anim_frame = 0.0;
  }
  CStack_d0.y = (this_ptr->rpm).x * delta_time;
  CStack_d0.z = (this_ptr->rpm).y * delta_time;
  afStack_c4[0] = (this_ptr->rpm).z * delta_time;
  afStack_9c[0] = CStack_d0.y;
  afStack_9c[(uint)bVar12 * -2 + 1] = afStack_c4[(uint)bVar12 * -2 + -1];
  afStack_9c[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 2] =
       afStack_c4[(uint)bVar12 * -2 + (uint)bVar12 * -2];
  pUVar1 = &(this_ptr->base).orient;
  CStack_f4.max.y = afStack_9c[0] * 0.1047198f;
  CStack_f4.max.z = afStack_9c[1] * 0.1047198f;
  afStack_dc[0] = afStack_9c[2] * 0.1047198f;
  CStack_b8.y = afStack_9c[0] * 0.1047198f;
  afStack_ac[(uint)bVar12 * -2 + -1] = afStack_dc[(uint)bVar12 * -2 + -1];
  afStack_ac[(uint)bVar12 * -2 + (uint)bVar12 * -2] =
       afStack_dc[(uint)bVar12 * -2 + (uint)bVar12 * -2];
  fVar2 = (this_ptr->base).orient.vec.y;
  fVar3 = (this_ptr->base).orient.vec.z;
  (pUVar1->vec).x = (pUVar1->vec).x + CStack_b8.y;
  (this_ptr->base).orient.vec.y = fVar2 + CStack_b8.z;
  (this_ptr->base).orient.vec.z = fVar3 + afStack_ac[0];
  fStack_1c = core_actor_cpp_normalizeAngleToPi_FUN_0040d0c0((this_ptr->base).orient.vec.x);
  fVar2 = (this_ptr->base).orient.vec.z;
  (this_ptr->base).orient.vec.x = fStack_1c;
  fStack_1c = core_actor_cpp_normalizeAngleToPi_FUN_0040d0c0(fVar2);
  fVar2 = (this_ptr->base).orient.vec.y;
  (this_ptr->base).orient.vec.z = fStack_1c;
  fStack_1c = core_actor_cpp_normalizeAngleToPi_FUN_0040d0c0(fVar2);
  cVar5 = this_ptr->loop_wav_name[0];
  (this_ptr->base).orient.vec.y = fStack_1c;
  if (cVar5 != '\0') {
    iVar8 = core_sound_cpp_CSound_isSoundPlaying_FUN_0055af70
                      (g_CSound_PTR_0061c068,this_ptr->sfx_handle);
    if (iVar8 == 0) {
      sound_sndmain_cpp_pushSfxOptions_FUN_00550450();
      iVar8 = 2;
      fStack_1c = core_actor_cpp_getRandomFloatFromRange_FUN_0040cf60(0.0,1.0);
      sound_sndmain_cpp_setNextSfxTriggerTime_FUN_005503e0((double)fStack_1c,iVar8);
      uVar9 = (*((this_ptr->base).vtable._ub)->playSound)(&this_ptr->base,this_ptr->loop_wav_name);
      this_ptr->sfx_handle = uVar9;
      sound_sndmain_cpp_popSfxOptions_FUN_005504d0();
    }
  }
  if ((this_ptr->carrier_actor == (CDemonActor *)0x0) && (0.0 < this_ptr->weight_in_pounds)) {
    this_ptr_00 = &this_ptr->physics_box;
    pfVar10 = (float *)((int)this_ptr + (uint)bVar12 * -8 + 0x24);
    CStack_b8.x = (this_ptr->base).location.position.x;
    afStack_ac[(uint)bVar12 * -2 + -2] = *pfVar10;
    afStack_ac[(uint)bVar12 * -2 + (uint)bVar12 * -2 + -1] = pfVar10[(uint)bVar12 * -2 + 1];
    core_box_cpp_CBox_process_FUN_005b2290(this_ptr_00,delta_time);
    pUVar1 = &(this_ptr->base).orient;
    pCVar14 = &(this_ptr->physics_box).orientation;
    if ((CVector3f *)pUVar1 != pCVar14) {
      (pUVar1->vec).x = pCVar14->x;
      (this_ptr->base).orient.vec.y = (this_ptr->physics_box).orientation.y;
      (this_ptr->base).orient.vec.z = (this_ptr->physics_box).orientation.z;
    }
    core_actor_cpp_CDemonActor_updateOrientationMatrix_FUN_00408ae0(&this_ptr->base);
    (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_f4);
    pCVar11 = &CStack_f4;
    pfVar10 = &fStack_10c;
    for (iVar8 = 6; iVar8 != 0; iVar8 = iVar8 + -1) {
      *pfVar10 = (pCVar11->min).x;
      pCVar11 = (CBoundingBox3D *)((int)pCVar11 + ((uint)bVar12 * -2 + 1) * 4);
      pfVar10 = pfVar10 + (uint)bVar12 * -2 + 1;
    }
    afStack_54[2] = fStack_10c + fStack_100;
    afStack_54[3] = fStack_108 + fStack_fc;
    fStack_44 = fStack_104 + fStack_f8;
    fStack_58 = fStack_10c + fStack_100;
    afStack_54[(uint)bVar12 * -2] = afStack_54[(uint)bVar12 * -2 + 3];
    afStack_54[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1] =
         afStack_54[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 4];
    pCVar14 = &CStack_d0;
    fStack_70 = fStack_58 * 0.5f;
    fStack_6c = afStack_54[0] * 0.5f;
    fStack_68 = afStack_54[1] * 0.5f;
    fStack_40 = fStack_58 * 0.5f;
    afStack_54[(uint)bVar12 * -2 + 6] = afStack_84[(uint)bVar12 * -2 + 6];
    afStack_54[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 7] =
         afStack_84[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 7];
    fStack_34 = -fStack_40;
    fStack_30 = -fStack_3c;
    uStack_2c = __BITCAST_DOUBLE(CONCAT44(uStack_2c._4_4_,-fStack_38));
    CStack_d0.x = -fStack_40;
    afStack_c4[(uint)bVar12 * -2 + -2] = afStack_54[(uint)bVar12 * -2 + 9];
    afStack_c4[(uint)bVar12 * -2 + (uint)bVar12 * -2 + -1] =
         *(float *)(&uStack_2c + (-(uint)bVar12 - (uint)bVar12));
    core_actor_cpp_CDemonActor_transformVector_FUN_00408cf0(&this_ptr->base,pCVar14,&CStack_64);
    afStack_ac[3] = CStack_64.x;
    afStack_9c[(uint)bVar12 * -2] = *(float *)((int)&CStack_64 + (uint)bVar12 * -8 + 4);
    afStack_9c[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1] =
         *(float *)((int)&CStack_64 + (uint)bVar12 * -8 + (uint)bVar12 * -8 + 8);
    fStack_88 = (this_ptr->physics_box).position.x + afStack_ac[3];
    afStack_84[0] = (this_ptr->physics_box).position.y + afStack_9c[0];
    afStack_84[1] = (this_ptr->physics_box).position.z + afStack_9c[1];
    afStack_84[2] = fStack_88;
    afStack_84[(uint)bVar12 * -2 + 3] = afStack_84[(uint)bVar12 * -2];
    afStack_84[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 4] =
         afStack_84[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1];
    actor_position = &(this_ptr->base).location;
    (actor_position->position).x = afStack_84[2];
    (this_ptr->base).location.position.y = afStack_84[3];
    (this_ptr->base).location.position.z = fStack_74;
    fVar2 = (this_ptr->physics_box).linear_velocity.y;
    fVar3 = (this_ptr->physics_box).linear_velocity.x;
    fVar4 = (this_ptr->physics_box).linear_velocity.z;
    fStack_14c = SQRT(fVar4 * fVar4 + fVar3 * fVar3 + fVar2 * fVar2);
    if ((float)3 < fStack_14c) {
      core_charactr_cpp_SDamageInfo_ctor_FUN_004222d0(&SStack_148);
      SStack_148.damage_amount = fStack_14c * this_ptr->weight_in_pounds * 0.2f;
      SStack_148.attacker = &this_ptr->base;
      SStack_148.wielder = &this_ptr->base;
      core_setcolid_cpp_CDemonSet_notifyDamageListeners_FUN_00537f30
                (g_CDemonSetPtr,&CStack_b8,&actor_position->position,&SStack_148);
      return;
    }
  }
  return;
}
