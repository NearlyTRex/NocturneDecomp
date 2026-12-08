// Name: core_dest.cpp_CActorDestination_getBoundingBox_FUN_00459410
// Address: 00459410
// Address Range: [[00459410, 00459493]]
// Convention: __stack_esi
// Signature: CBoundingBox3D * __stack_esi core_dest_cpp_CActorDestination_getBoundingBox_FUN_00459410(CActorDestination *this_ptr,CBoundingBox3D *out_box)

#include "nocturne.h"

CBoundingBox3D * __stack_esi core_dest_cpp_CActorDestination_getBoundingBox_FUN_00459410(CActorDestination *this_ptr,CBoundingBox3D *out_box)

{
  CDemonActor *this_ptr_00;
  int iVar1;
  CBoundingBox3D *pCVar2;
  float *pfVar3;
  byte bVar4;
  CBoundingBox3D CStack_54;
  float afStack_3c [6];
  CBoundingBox3D CStack_24;
  
  bVar4 = 0;
  this_ptr_00 = this_ptr->dest_actor;
  if (this_ptr_00 == (CDemonActor *)0x0) {
    iVar1 = 6;
    pCVar2 = &CStack_54;
    pfVar3 = afStack_3c;
  }
  else {
    pfVar3 = afStack_3c;
    (*((this_ptr_00->vtable)._ub)->getBoundingBox)(this_ptr_00,&CStack_24);
    iVar1 = 6;
    pCVar2 = &CStack_24;
  }
  for (; iVar1 != 0; iVar1 = iVar1 + -1) {
    *pfVar3 = (pCVar2->min).x;
    pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
    pfVar3 = pfVar3 + (uint)bVar4 * -2 + 1;
  }
  pfVar3 = afStack_3c;
  pCVar2 = out_box;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    (pCVar2->min).x = *pfVar3;
    pfVar3 = pfVar3 + (uint)bVar4 * -2 + 1;
    pCVar2 = (CBoundingBox3D *)((int)pCVar2 + (uint)bVar4 * -8 + 4);
  }
  return out_box;
}
