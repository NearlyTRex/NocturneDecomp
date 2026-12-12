// Name: core_simbox.cpp_CSimBox_setup_FUN_00562660
// Address: 00562660
// Address Range: [[00562660, 0056279d]]
// Convention: __cdecl
// Signature: void __cdecl core_simbox_cpp_CSimBox_setup_FUN_00562660(CSimBox *this_ptr)

#include "nocturne.h"

void __cdecl core_simbox_cpp_CSimBox_setup_FUN_00562660(CSimBox *this_ptr)

{
  CLocation *position;
  UOrientationVector *pUVar1;
  int iVar2;
  CBoundingBox3D *pCVar3;
  float *pfVar4;
  byte bVar5;
  float afStackY_100c [995];
  float fStack_6c;
  float fStack_68;
  float fStack_64;
  float fStack_60;
  float fStack_5c;
  float fStack_58;
  CBoundingBox3D CStack_54;
  float fStack_3c;
  float fStack_38;
  float fStack_34;
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  CVector3f CStack_24;
  float fStack_18;
  float afStack_14 [2];
  
  bVar5 = 0;
  core_dmodel_cpp_CKeyFramedModelInstance_preCache_FUN_004688e0(&this_ptr->model);
  core_actor_cpp_CDemonActor_setup_FUN_00408850(&this_ptr->base);
  (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_54);
  pCVar3 = &CStack_54;
  pfVar4 = &stack0xffffff94;
  for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
    *pfVar4 = (pCVar3->min).x;
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar5 * -2 + 1) * 4);
    pfVar4 = pfVar4 + (uint)bVar5 * -2 + 1;
  }
  if (&fStack_3c != &stack0xffffff94) {
    fStack_3c = fStack_6c;
    fStack_38 = fStack_68;
    fStack_34 = fStack_64;
  }
  if (&fStack_30 != &stack0xffffffa0) {
    fStack_30 = fStack_60;
    fStack_2c = fStack_5c;
    fStack_28 = fStack_58;
  }
  fStack_18 = fStack_30 - fStack_3c;
  afStack_14[0] = fStack_2c - fStack_38;
  afStack_14[1] = fStack_28 - fStack_34;
  CStack_24.x = fStack_30 - fStack_3c;
  *(float *)((int)&CStack_24 + (uint)bVar5 * -8 + 4) = afStack_14[(uint)bVar5 * -2];
  *(float *)((int)&CStack_24 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8) =
       afStack_14[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1];
  position = &(this_ptr->base).location;
  core_box_cpp_CBox_setupCorners_FUN_0041dac0
            (&this_ptr->physics_box,&position->position,&(this_ptr->base).orient.vec,&CStack_24,
             this_ptr->weight);
  if ((CLocation *)&this_ptr->spawn_position != position) {
    (this_ptr->spawn_position).x = (position->position).x;
    (this_ptr->spawn_position).y = (this_ptr->base).location.position.y;
    (this_ptr->spawn_position).z = (this_ptr->base).location.position.z;
  }
  pUVar1 = &(this_ptr->base).orient;
  if (&this_ptr->spawn_orientation != (CVector3f *)pUVar1) {
    (this_ptr->spawn_orientation).x = (pUVar1->vec).x;
    (this_ptr->spawn_orientation).y = (this_ptr->base).orient.vec.y;
    (this_ptr->spawn_orientation).z = (this_ptr->base).orient.vec.z;
  }
  if (this_ptr->type != 1) {
    return;
  }
  (this_ptr->physics_box).is_valid = 0;
  return;
}
