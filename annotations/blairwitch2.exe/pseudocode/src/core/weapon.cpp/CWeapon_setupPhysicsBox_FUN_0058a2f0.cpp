// Name: core_weapon.cpp_CWeapon_setupPhysicsBox_FUN_0058a2f0
// Address: 0058a2f0
// Address Range: [[0058a2f0, 0058a43e]]
// Convention: __cdecl
// Signature: void __cdecl core_weapon_cpp_CWeapon_setupPhysicsBox_FUN_0058a2f0(CWeapon *this_ptr)

#include "nocturne.h"

void __cdecl core_weapon_cpp_CWeapon_setupPhysicsBox_FUN_0058a2f0(CWeapon *this_ptr)

{
  int iVar1;
  CBoundingBox3D *pCVar2;
  float *pfVar3;
  byte bVar4;
  float afStackY_104c [999];
  CBoundingBox3D local_94;
  float local_7c;
  float fStack_78;
  float fStack_74;
  float fStack_70;
  float fStack_6c;
  float fStack_68;
  float fStack_64;
  float afStack_60 [2];
  CVector3f CStack_58;
  CVector3f CStack_4c;
  float fStack_40;
  float afStack_3c [2];
  CVector3f CStack_34;
  float fStack_28;
  float afStack_24 [4];
  float fStack_14;
  CVector3f CStack_10;
  
  bVar4 = 0;
  if (((this_ptr->model).model_ptr != (CKeyFramedModel *)0x0) &&
     ((byte *)(this_ptr->base).validation_magic == &DAT_0078a123)) {
    (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&local_94);
    pCVar2 = &local_94;
    pfVar3 = &local_7c;
    for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
      *pfVar3 = (pCVar2->min).x;
      pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
      pfVar3 = pfVar3 + (uint)bVar4 * -2 + 1;
    }
    fStack_40 = local_7c + fStack_70;
    afStack_3c[0] = fStack_78 + fStack_6c;
    afStack_3c[1] = fStack_74 + fStack_68;
    afStack_24[2] = local_7c + fStack_70;
    afStack_24[(uint)bVar4 * -2 + 3] = afStack_3c[(uint)bVar4 * -2];
    afStack_24[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 4] =
         afStack_3c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1];
    fStack_28 = afStack_24[2] * 0.5f;
    afStack_24[0] = afStack_24[3] * 0.5f;
    afStack_24[1] = fStack_14 * 0.5f;
    CStack_10.x = afStack_24[2] * 0.5f;
    *(float *)((int)&CStack_10 + (uint)bVar4 * -8 + 4) = afStack_24[(uint)bVar4 * -2];
    *(float *)((int)&CStack_10 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8) =
         afStack_24[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1];
    core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70(&this_ptr->base,&CStack_10,&CStack_4c)
    ;
    CStack_34.x = CStack_4c.x;
    *(uint *)((int)&CStack_34 + (uint)bVar4 * -8 + 4) =
         *(uint *)((int)&CStack_4c + (uint)bVar4 * -8 + 4);
    *(uint *)((int)&CStack_34 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8) =
         *(uint *)((int)&CStack_4c + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8);
    fStack_64 = fStack_70 - local_7c;
    afStack_60[0] = fStack_6c - fStack_78;
    afStack_60[1] = fStack_68 - fStack_74;
    CStack_58.x = fStack_70 - local_7c;
    *(float *)((int)&CStack_58 + (uint)bVar4 * -8 + 4) = afStack_60[(uint)bVar4 * -2];
    *(float *)((int)&CStack_58 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8) =
         afStack_60[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1];
    core_box_cpp_CBox_setupCorners_FUN_005b1c80
              (&this_ptr->physics_box,&CStack_34,&(this_ptr->base).orient.vec,&CStack_58,
               this_ptr->weight);
    return;
  }
  return;
}
