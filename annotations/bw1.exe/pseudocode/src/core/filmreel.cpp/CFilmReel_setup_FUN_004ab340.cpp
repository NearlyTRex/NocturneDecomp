// Name: core_filmreel.cpp_CFilmReel_setup_FUN_004ab340
// Address: 004ab340
// Address Range: [[004ab340, 004ab3d6]]
// Convention: __cdecl
// Signature: void __cdecl core_filmreel_cpp_CFilmReel_setup_FUN_004ab340(CFilmReel *this_ptr)

#include "nocturne.h"

void __cdecl core_filmreel_cpp_CFilmReel_setup_FUN_004ab340(CFilmReel *this_ptr)

{
  float fVar1;
  float fVar2;
  int iVar3;
  CBoundingBox3D *pCVar4;
  float *pfVar5;
  byte bVar6;
  float afStack_44 [2];
  float fStack_3c;
  float fStack_38;
  float fStack_30;
  CBoundingBox3D CStack_2c;
  
  bVar6 = 0;
  core_actor_cpp_CDemonActor_setup_FUN_00408850(&this_ptr->base);
  core_dmodel_cpp_CKeyFramedModelInstance_preCache_FUN_004688e0(&this_ptr->model);
  (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_2c);
  pCVar4 = &CStack_2c;
  pfVar5 = afStack_44;
  for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
    *pfVar5 = (pCVar4->min).x;
    pCVar4 = (CBoundingBox3D *)((int)pCVar4 + ((uint)bVar6 * -2 + 1) * 4);
    pfVar5 = pfVar5 + (uint)bVar6 * -2 + 1;
  }
  fVar1 = (fStack_38 - afStack_44[0]) * (float)0.5;
  fVar2 = (fStack_30 - fStack_3c) * (float)0.5;
  if (fVar1 < fVar2) {
    fVar2 = fVar1;
  }
  this_ptr->pickup_radius = fVar2;
  this_ptr->carrier = (CDemonActor *)0x0;
  return;
}
