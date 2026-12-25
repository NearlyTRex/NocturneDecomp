// Name: core_stranger.cpp_CStranger_updateWeaponPosition_FUN_005683d0
// Address: 005683d0
// Address Range: [[005683d0, 005684fa]]
// Convention: __cdecl
// Signature: void __cdecl core_stranger_cpp_CStranger_updateWeaponPosition_FUN_005683d0(CStranger *this_ptr,int hand_index)

#include "nocturne.h"

/* WARNING: Type propagation algorithm not settling */

void __cdecl core_stranger_cpp_CStranger_updateWeaponPosition_FUN_005683d0(CStranger *this_ptr,int hand_index)

{
  CWeapon *pCVar1;
  CDemonActor_vtable *pCVar2;
  int iVar3;
  CMatrix3x4f *pCVar4;
  CMatrix3x4f *pCVar5;
  byte bVar6;
  uint auStackY_1020 [953];
  CVector3f *new_orientation;
  CMatrix3x4f local_128;
  CMatrix3x4f local_f8;
  CMatrix3x4f local_c8;
  CMatrix3x4f local_98;
  CMatrix3x4f local_68;
  CVector3f local_38;
  CVector3f local_2c;
  CVector3f local_20;
  CVector3f local_14;
  
  bVar6 = 0;
  pCVar1 = this_ptr->weapon;
  if (((pCVar1 != (CWeapon *)0x0) &&
      (pCVar1 != (CWeapon *)(this_ptr->base).base.carry_hands[0].carry_actor)) &&
     (pCVar1 != (CWeapon *)(this_ptr->base).base.carry_hands[1].carry_actor)) {
    core_stranger_cpp_CStranger_computeWeaponAttachXForm_FUN_00568500
              (this_ptr,&this_ptr->weapon->base,(uint)(hand_index == 0),&local_128);
    pCVar4 = &local_128;
    pCVar5 = &local_c8;
    for (iVar3 = 0xc; iVar3 != 0; iVar3 = iVar3 + -1) {
      pCVar5->m[0].w = pCVar4->m[0].w;
      pCVar4 = (CMatrix3x4f *)((int)pCVar4 + ((uint)bVar6 * -2 + 1) * 4);
      pCVar5 = (CMatrix3x4f *)((int)pCVar5 + ((uint)bVar6 * -2 + 1) * 4);
    }
    core_xform_cpp_buildMatrixFromEulerAndPositionDirect_FUN_00591c10
              (&local_98,&(this_ptr->base).base.base.location.position,
               &(this_ptr->base).base.base.orient.vec);
    core_xform_cpp_multiplyMatrix3x4_FUN_005916b0(&local_c8,&local_98,&local_68);
    pCVar4 = &local_68;
    pCVar5 = &local_f8;
    for (iVar3 = 0xc; iVar3 != 0; iVar3 = iVar3 + -1) {
      pCVar5->m[0].w = pCVar4->m[0].w;
      pCVar4 = (CMatrix3x4f *)((int)pCVar4 + ((uint)bVar6 * -2 + 1) * 4);
      pCVar5 = (CMatrix3x4f *)((int)pCVar5 + ((uint)bVar6 * -2 + 1) * 4);
    }
    pCVar1 = this_ptr->weapon;
    pCVar2 = (pCVar1->base).vtable._ub;
    core_xform_cpp_matrixToEulerAngles_FUN_00591de0(&local_f8,&local_38);
    local_2c.x = local_38.x;
    *(uint *)((int)&local_2c + (uint)bVar6 * -8 + 4) =
         *(uint *)((int)&local_38 + (uint)bVar6 * -8 + 4);
    *(uint *)((int)&local_2c + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8) =
         *(uint *)((int)&local_38 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8);
    new_orientation = &local_2c;
    core_xform_cpp_getTranslation_FUN_00592720(&local_f8,&local_14);
    local_20.x = local_14.x;
    *(uint *)((int)&local_20 + (uint)bVar6 * -8 + 4) =
         *(uint *)((int)&local_14 + (uint)bVar6 * -8 + 4);
    *(uint *)((int)&local_20 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8) =
         *(uint *)((int)&local_14 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8);
    (*pCVar2->setPositionAndOrientation)(&pCVar1->base,&local_20,new_orientation);
  }
  return;
}
