// Name: core_platfrm.cpp_CPlatform_updateAttachedActors_FUN_00512be0
// Address: 00512be0
// Address Range: [[00512be0, 00512ced]]
// Convention: __cdecl
// Signature: void __cdecl core_platfrm_cpp_CPlatform_updateAttachedActors_FUN_00512be0(CPlatform *this_ptr)

#include "nocturne.h"

void __cdecl core_platfrm_cpp_CPlatform_updateAttachedActors_FUN_00512be0(CPlatform *this_ptr)

{
  int iVar1;
  int iVar2;
  CMatrix3x4f *pCVar3;
  CMatrix3x4f *pCVar4;
  byte bVar5;
  uint auStackY_1034 [979];
  CVector3f *new_orientation;
  CMatrix3x4f local_dc;
  CMatrix3x4f local_ac;
  CMatrix3x4f local_7c;
  CVector3f local_4c;
  CVector3f local_40;
  CVector3f local_34;
  CVector3f local_28;
  CDemonActor *local_1c;
  CDemonActor_vtable *local_18;
  SPlatformAttachment *local_14;
  
  bVar5 = 0;
  core_xform_cpp_buildMatrixFromEulerAndPositionDirect_FUN_00583940
            (&local_dc,&(this_ptr->base).location.position,&(this_ptr->base).orient.vec);
  local_14 = this_ptr->attach_actors;
  iVar2 = 0;
  do {
    if (this_ptr->attach_actors[0].actor != (CDemonActor *)0x0) {
      core_xform_cpp_multiplyMatrix3x4_FUN_005833e0(&local_14[iVar2].matrix,&local_dc,&local_ac);
      pCVar3 = &local_ac;
      pCVar4 = &local_7c;
      for (iVar1 = 0xc; iVar1 != 0; iVar1 = iVar1 + -1) {
        pCVar4->m[0].w = pCVar3->m[0].w;
        pCVar3 = (CMatrix3x4f *)((int)pCVar3 + ((uint)bVar5 * -2 + 1) * 4);
        pCVar4 = (CMatrix3x4f *)((int)pCVar4 + ((uint)bVar5 * -2 + 1) * 4);
      }
      local_1c = this_ptr->attach_actors[0].actor;
      local_18 = (local_1c->vtable)._ub;
      core_xform_cpp_matrixToEulerAngles_FUN_00583b10(&local_7c,&local_40);
      local_34.x = local_40.x;
      *(uint *)((int)&local_34 + (uint)bVar5 * -8 + 4) =
           *(uint *)((int)&local_40 + (uint)bVar5 * -8 + 4);
      *(uint *)((int)&local_34 + ((uint)bVar5 * -2 + (uint)bVar5 * -2 + 1) * 4 + 4) =
           *(uint *)((int)&local_40 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
      new_orientation = &local_34;
      core_xform_cpp_getTranslation_FUN_00584450(&local_7c,&local_4c);
      local_28.x = local_4c.x;
      *(uint *)((int)&local_34 + ((uint)bVar5 * -2 + 3) * 4 + 4) =
           *(uint *)((int)&local_4c + (uint)bVar5 * -8 + 4);
      *(uint *)((int)&local_34 + ((uint)bVar5 * -2 + (uint)bVar5 * -2 + 4) * 4 + 4) =
           *(uint *)((int)&local_4c + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
      (*local_18->setPositionAndOrientation)(local_1c,&local_28,new_orientation);
    }
    iVar2 = iVar2 + 1;
    this_ptr = (CPlatform *)((int)&(this_ptr->base).orient + 4);
  } while (iVar2 < 10);
  return;
}
