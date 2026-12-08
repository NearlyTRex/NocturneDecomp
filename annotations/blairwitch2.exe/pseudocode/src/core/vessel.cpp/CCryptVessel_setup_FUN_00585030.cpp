// Name: core_vessel.cpp_CCryptVessel_setup_FUN_00585030
// Address: 00585030
// Address Range: [[00585030, 00585184]]
// Convention: __cdecl
// Signature: void __cdecl core_vessel_cpp_CCryptVessel_setup_FUN_00585030(CCryptVessel *this_ptr)

#include "nocturne.h"

void __cdecl core_vessel_cpp_CCryptVessel_setup_FUN_00585030(CCryptVessel *this_ptr)

{
  CLocation *pCVar1;
  CLocation *pCVar2;
  UOrientationVector *pUVar3;
  CActorDestination *pCVar4;
  UOrientationVector *pUVar5;
  byte bVar6;
  float afStackY_1010 [1011];
  CBoundingBox3D CStack_40;
  float fStack_28;
  float afStack_24 [4];
  float fStack_14;
  
  bVar6 = 0;
  core_actor_cpp_CDemonActor_setup_FUN_00408a80(&this_ptr->base);
  core_dmodel_cpp_CKeyFramedModelInstance_preCache_FUN_0044fd00(&this_ptr->model);
  core_dmodel_cpp_CKeyFramedModelInstance_preCache_FUN_0044fd00(&this_ptr->orb_model);
  (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_40);
  pCVar4 = this_ptr->start_loc;
  this_ptr->carrier = (CDemonActor *)0x0;
  if (pCVar4 != (CActorDestination *)0x0) {
    pCVar1 = &(pCVar4->base).location;
    pCVar2 = &(this_ptr->base).location;
    afStack_24[2] = (pCVar1->position).x - (pCVar2->position).x;
    afStack_24[3] = (pCVar4->base).location.position.y - (this_ptr->base).location.position.y;
    fStack_14 = (pCVar4->base).location.position.z - (this_ptr->base).location.position.z;
    fStack_28 = afStack_24[2];
    afStack_24[(uint)bVar6 * -2] = afStack_24[(uint)bVar6 * -2 + 3];
    afStack_24[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1] =
         afStack_24[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 4];
    if (SQRT(afStack_24[1] * afStack_24[1] + fStack_28 * fStack_28 + afStack_24[0] * afStack_24[0])
        < (float)0.5) {
      (pCVar2->position).x = (pCVar1->position).x;
      (this_ptr->base).location.position.y = (pCVar4->base).location.position.y;
      (this_ptr->base).location.position.z = (pCVar4->base).location.position.z;
      (this_ptr->base).location.area_id = (pCVar4->base).location.area_id;
      pCVar4 = this_ptr->start_loc;
      pUVar3 = &(this_ptr->base).orient;
      pUVar5 = &(pCVar4->base).orient;
      if (pUVar3 != pUVar5) {
        (pUVar3->vec).x = (pUVar5->vec).x;
        (this_ptr->base).orient.vec.y = (pCVar4->base).orient.vec.y;
        (this_ptr->base).orient.vec.z = (pCVar4->base).orient.vec.z;
      }
    }
  }
  this_ptr->init_frame = 1;
  (this_ptr->flame).which_flame = FLAME_TYPE_TORCH;
  (this_ptr->flame).flame_state = 1;
  (this_ptr->flame).globe_scalar = 0.0;
  (this_ptr->flame).flame_size.x = 0.5;
  (this_ptr->flame).flame_size.y = 1.0;
  (this_ptr->flame).flame_size.z = 0.5;
  core_flame_cpp_CFlame_setup_FUN_0049f270(&this_ptr->flame);
  (this_ptr->base).is_transparent = 1;
  return;
}
