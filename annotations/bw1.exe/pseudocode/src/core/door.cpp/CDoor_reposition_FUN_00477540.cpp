// Name: core_door.cpp_CDoor_reposition_FUN_00477540
// Address: 00477540
// Address Range: [[00477540, 00477a96]]
// Convention: __cdecl
// Signature: void __cdecl core_door_cpp_CDoor_reposition_FUN_00477540(CDoor *this_ptr)

#include "nocturne.h"

void __cdecl core_door_cpp_CDoor_reposition_FUN_00477540(CDoor *this_ptr)

{
  CLocation *pCVar1;
  float fVar2;
  float fVar3;
  int iVar4;
  CBoundingBox3D *pCVar5;
  float *pfVar6;
  byte bVar7;
  float afStackY_10fc [997];
  CVector3f *input_local_point;
  float local_150;
  float fStack_14c;
  float fStack_148;
  float fStack_144;
  float fStack_140;
  float fStack_13c;
  CBoundingBox3D local_138;
  CVector3f CStack_120;
  CVector3f CStack_114;
  float fStack_108;
  float afStack_104 [2];
  CVector3f CStack_fc;
  CVector3f CStack_f0;
  float fStack_e4;
  float afStack_e0 [4];
  float fStack_d0;
  float fStack_cc;
  float fStack_c8;
  float fStack_c4;
  CVector3f CStack_c0;
  float fStack_b4;
  float afStack_b0 [4];
  float fStack_a0;
  float fStack_9c;
  float fStack_98;
  float fStack_94;
  float fStack_90;
  float fStack_8c;
  float fStack_88;
  CVector3f CStack_84;
  float fStack_78;
  float afStack_74 [2];
  CVector3f CStack_6c;
  CVector3f CStack_60;
  CVector3f CStack_54;
  CVector3f CStack_48;
  CVector3f CStack_3c;
  CVector3f CStack_30;
  float fStack_24;
  float afStack_20 [2];
  CVector3f *pCStack_18;
  float fStack_14;
  
  bVar7 = 0;
  (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&local_138);
  pCVar5 = &local_138;
  pfVar6 = &stack0xfffffeb0;
  for (iVar4 = 6; iVar4 != 0; iVar4 = iVar4 + -1) {
    *pfVar6 = (pCVar5->min).x;
    pCVar5 = (CBoundingBox3D *)((int)pCVar5 + ((uint)bVar7 * -2 + 1) * 4);
    pfVar6 = pfVar6 + (uint)bVar7 * -2 + 1;
  }
  switch(this_ptr->door_type) {
  case DOOR_TYPE_SWING:
    (this_ptr->base).orient.vec.x = 0.0;
    (this_ptr->base).orient.vec.z = 0.0;
    (this_ptr->base).location.position.x = (this_ptr->orig_pos).x;
    (this_ptr->base).location.position.y = (this_ptr->orig_pos).y;
    (this_ptr->base).location.position.z = (this_ptr->orig_pos).z;
    if (this_ptr->door_swing == DOOR_SWING_CLOCKWISE) {
      fVar2 = this_ptr->param * (float)1.57079632675 + (this_ptr->orig_orient).y;
    }
    else {
      fVar2 = (this_ptr->orig_orient).y - this_ptr->param * (float)1.57079632675;
    }
    (this_ptr->base).orient.vec.y = fVar2;
    core_actor_cpp_CDemonActor_updateOrientationMatrix_FUN_004088b0(&this_ptr->base);
    if (ABS(local_150) <= ABS(fStack_144)) {
      local_150 = fStack_144 + (float)-0.29999999999999999;
    }
    else {
      local_150 = local_150 + (float)0.29999999999999999;
    }
    (this_ptr->open_position).x = local_150;
    pCStack_18 = &this_ptr->open_position;
    (this_ptr->open_position).y = 3.5;
    (this_ptr->open_position).z = 0.0;
    core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40(&this_ptr->base,pCStack_18,&CStack_48)
    ;
    CStack_84.x = CStack_48.x;
    *(uint *)((int)&CStack_84 + (uint)bVar7 * -8 + 4) =
         *(uint *)((int)&CStack_48 + (uint)bVar7 * -8 + 4);
    *(uint *)((int)&CStack_84 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
         *(uint *)((int)&CStack_48 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
    if (&CStack_84 != pCStack_18) {
      pCStack_18->x = CStack_84.x;
      pCStack_18->y = CStack_84.y;
      pCStack_18->z = CStack_84.z;
    }
    break;
  case DOOR_TYPE_VERTICAL:
    (this_ptr->base).location.position.y = (this_ptr->orig_pos).y + this_ptr->param;
    CStack_c0.y = 3.5;
    CStack_c0.x = 0.0;
    CStack_c0.z = 0.0;
    core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40(&this_ptr->base,&CStack_c0,&CStack_30)
    ;
    fStack_90 = CStack_30.x;
    afStack_b0[(uint)bVar7 * -2 + 9] = *(float *)((int)&CStack_30 + (uint)bVar7 * -8 + 4);
    afStack_b0[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 10] =
         *(float *)((int)&CStack_30 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
    if (&this_ptr->open_position != (CVector3f *)(afStack_b0 + 8)) {
      (this_ptr->open_position).x = fStack_90;
      (this_ptr->open_position).y = fStack_8c;
      (this_ptr->open_position).z = fStack_88;
    }
    break;
  case DOOR_TYPE_SLIDE:
    if (this_ptr->door_side == DOOR_SIDE_RIGHT) {
      CStack_120.x = this_ptr->param;
    }
    else {
      CStack_120.x = -this_ptr->param;
    }
    CStack_120.y = 0.0;
    CStack_120.z = 0.0;
    core_dirmat_cpp_CMatrix3x3f_transformVector_FUN_0045f690
              (&(this_ptr->base).orient_matrix,&CStack_120,&CStack_114);
    fStack_108 = CStack_114.x;
    afStack_104[(uint)bVar7 * -2] = *(float *)((int)&CStack_114 + (uint)bVar7 * -8 + 4);
    afStack_104[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1] =
         *(float *)((int)&CStack_114 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
    fStack_cc = (this_ptr->orig_pos).x + fStack_108;
    fStack_c8 = (this_ptr->orig_pos).y + afStack_104[0];
    fStack_c4 = (this_ptr->orig_pos).z + afStack_104[1];
    fStack_b4 = fStack_cc;
    afStack_b0[(uint)bVar7 * -2] = afStack_e0[(uint)bVar7 * -2 + 6];
    afStack_b0[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1] =
         afStack_e0[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 7];
    (this_ptr->base).location.position.x = fStack_b4;
    (this_ptr->base).location.position.y = afStack_b0[0];
    (this_ptr->base).location.position.z = afStack_b0[1];
    CStack_6c.y = 3.5;
    CStack_6c.x = 0.0;
    CStack_6c.z = 0.0;
    core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40(&this_ptr->base,&CStack_6c,&CStack_f0)
    ;
    afStack_e0[2] = CStack_f0.x;
    afStack_e0[(uint)bVar7 * -2 + 3] = *(float *)((int)&CStack_f0 + (uint)bVar7 * -8 + 4);
    afStack_e0[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 4] =
         *(float *)((int)&CStack_f0 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
    if (&this_ptr->open_position != (CVector3f *)(afStack_e0 + 2)) {
      (this_ptr->open_position).x = afStack_e0[2];
      (this_ptr->open_position).y = afStack_e0[3];
      (this_ptr->open_position).z = fStack_d0;
    }
    break;
  case DOOR_TYPE_TILT:
    (this_ptr->base).orient.vec.x = this_ptr->param * (float)1.57079632675;
    core_actor_cpp_CDemonActor_updateOrientationMatrix_FUN_004088b0(&this_ptr->base);
    fStack_9c = local_150 + fStack_144;
    fStack_98 = fStack_14c + fStack_140;
    fStack_94 = fStack_148 + fStack_13c;
    afStack_b0[2] = local_150 + fStack_144;
    afStack_b0[(uint)bVar7 * -2 + 3] = afStack_b0[(uint)bVar7 * -2 + 6];
    afStack_b0[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 4] =
         afStack_b0[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 7];
    input_local_point = &CStack_60;
    fStack_e4 = afStack_b0[2] * 0.5f;
    afStack_e0[0] = afStack_b0[3] * 0.5f;
    afStack_e0[1] = fStack_a0 * 0.5f;
    CStack_60.x = afStack_b0[2] * 0.5f;
    *(float *)((int)&CStack_60 + (uint)bVar7 * -8 + 4) = afStack_e0[(uint)bVar7 * -2];
    *(float *)((int)&CStack_60 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
         afStack_e0[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1];
    core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
              (&this_ptr->base,input_local_point,&CStack_54);
    fStack_24 = CStack_54.x;
    afStack_20[(uint)bVar7 * -2] = *(float *)((int)&CStack_54 + (uint)bVar7 * -8 + 4);
    afStack_20[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1] =
         *(float *)((int)&CStack_54 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
    if (&this_ptr->open_position != (CVector3f *)&fStack_24) {
      (this_ptr->open_position).x = fStack_24;
      (this_ptr->open_position).y = afStack_20[0];
      (this_ptr->open_position).z = afStack_20[1];
    }
    break;
  default:
    g_CurrentFilename = "..\\core\\door.cpp";
    g_CurrentLineNumber = 279;
    core_main_c_displayErrorAndQuit_FUN_005030e0("CDoor::reposition - Unknown type");
  }
  iVar4 = core_event_cpp_CEventList_evaluateCondition_FUN_004a6c30
                    (g_CEventListPtr,this_ptr->shake_me_event);
  if (iVar4 != 0) {
    this_ptr->swing_range = this_ptr->shake_me_strength;
  }
  if (0.0 < this_ptr->swing_range) {
    CStack_fc.x = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00
                            (-this_ptr->swing_range,this_ptr->swing_range);
    CStack_fc.y = 0.0;
    fStack_14 = CStack_fc.x;
    CStack_fc.z = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00
                            (-this_ptr->swing_range,this_ptr->swing_range);
    fStack_14 = CStack_fc.z;
    core_actor_cpp_CDemonActor_transformVector_FUN_00408ac0(&this_ptr->base,&CStack_fc,&CStack_3c);
    pCVar1 = &(this_ptr->base).location;
    fStack_78 = CStack_3c.x;
    afStack_74[(uint)bVar7 * -2] = *(float *)((int)&CStack_3c + (uint)bVar7 * -8 + 4);
    afStack_74[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1] =
         *(float *)((int)&CStack_3c + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
    fVar2 = (this_ptr->base).location.position.y;
    fVar3 = (this_ptr->base).location.position.z;
    (pCVar1->position).x = (pCVar1->position).x + fStack_78;
    (this_ptr->base).location.position.y = fVar2 + afStack_74[0];
    (this_ptr->base).location.position.z = fVar3 + afStack_74[1];
    this_ptr->swing_range = 0.0;
    return;
  }
  return;
}
