// Name: core_flamecan.cpp_CFlameCan_setup_FUN_004a0760
// Address: 004a0760
// Address Range: [[004a0760, 004a08c9]]
// Convention: __cdecl
// Signature: void __cdecl core_flamecan_cpp_CFlameCan_setup_FUN_004a0760(CFlameCan *this_ptr)

#include "nocturne.h"

void __cdecl core_flamecan_cpp_CFlameCan_setup_FUN_004a0760(CFlameCan *this_ptr)

{
  CVector3f *pCVar1;
  float fVar2;
  float fVar3;
  CDemonActor_vtable *pCVar4;
  int iVar5;
  CBoundingBox3D *pCVar6;
  float *pfVar7;
  byte bVar8;
  float afStackY_1030 [1001];
  float fStack_78;
  float fStack_74;
  float fStack_70;
  float fStack_6c;
  float fStack_68;
  float fStack_64;
  CBoundingBox3D CStack_60;
  float fStack_48;
  float afStack_44 [4];
  uint uStack_34;
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  float fStack_24;
  uint uStack_20;
  uint uStack_1c;
  float fStack_18;
  
  bVar8 = 0;
  core_actor_cpp_CDemonActor_setup_FUN_00408a80(&this_ptr->base);
  core_dmodel_cpp_CKeyFramedModelInstance_preCache_FUN_0044fd00(&this_ptr->model);
  pCVar4 = (this_ptr->base).vtable._ub;
  (this_ptr->flame).flame_state = 0;
  (*pCVar4->getBoundingBox)(&this_ptr->base,&CStack_60);
  pCVar6 = &CStack_60;
  pfVar7 = &stack0xffffff88;
  for (iVar5 = 6; iVar5 != 0; iVar5 = iVar5 + -1) {
    *pfVar7 = (pCVar6->min).x;
    pCVar6 = (CBoundingBox3D *)((int)pCVar6 + ((uint)bVar8 * -2 + 1) * 4);
    pfVar7 = pfVar7 + (uint)bVar8 * -2 + 1;
  }
  (this_ptr->flame).base.location.position.x = (this_ptr->base).location.position.x;
  fStack_18 = fStack_68 - fStack_74;
  (this_ptr->flame).base.location.position.y = (this_ptr->base).location.position.y;
  (this_ptr->flame).base.location.position.z = (this_ptr->base).location.position.z;
  fStack_30 = fStack_6c - fStack_78;
  (this_ptr->flame).base.location.area_id = (this_ptr->base).location.area_id;
  fStack_28 = fStack_64 - fStack_70;
  fStack_2c = fStack_18;
  (this_ptr->flame).base.location.position.y =
       (this_ptr->flame).base.location.position.y + fStack_18;
  afStack_44[2] = fStack_6c - fStack_78;
  afStack_44[(uint)bVar8 * -2 + 3] = afStack_44[(uint)bVar8 * -2 + 6];
  afStack_44[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 4] =
       afStack_44[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 7];
  pCVar1 = &(this_ptr->flame).flame_size;
  fStack_24 = afStack_44[2];
  uStack_20 = afStack_44[3];
  uStack_1c = uStack_34;
  fStack_48 = afStack_44[2];
  afStack_44[(uint)bVar8 * -2] = afStack_44[(uint)bVar8 * -2 + 9];
  afStack_44[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1] =
       afStack_44[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 10];
  if (pCVar1 != (CVector3f *)&fStack_48) {
    pCVar1->x = fStack_48;
    (this_ptr->flame).flame_size.y = afStack_44[0];
    (this_ptr->flame).flame_size.z = afStack_44[1];
  }
  fVar2 = (this_ptr->flame).flame_size.x;
  (this_ptr->flame).which_flame = FLAME_TYPE_TORCH;
  fVar2 = fVar2 * (float)2;
  fVar3 = (this_ptr->flame).flame_size.y;
  (this_ptr->flame).globe_scalar = 0.0;
  if (fVar3 < fVar2) {
    (this_ptr->flame).flame_size.y = fVar2;
  }
  this_ptr->is_visible = 0;
  (this_ptr->base).is_transparent = 1;
  return;
}
