// Name: core_boxactor.cpp_CBoxActor_setupPhysicsBox_FUN_00421e80
// Address: 00421e80
// Address Range: [[00421e80, 00421ff7]]
// Convention: __cdecl
// Signature: void __cdecl core_boxactor_cpp_CBoxActor_setupPhysicsBox_FUN_00421e80(CBoxActor *this_ptr)

#include "nocturne.h"

void __cdecl core_boxactor_cpp_CBoxActor_setupPhysicsBox_FUN_00421e80(CBoxActor *this_ptr)

{
  float fVar1;
  int iVar2;
  CBoundingBox3D *pCVar3;
  float *pfVar4;
  byte bVar5;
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
  CVector3f CStack_40;
  float fStack_34;
  float afStack_30 [2];
  CVector3f CStack_28;
  float fStack_1c;
  float afStack_18 [4];
  float fStack_8;
  
  bVar5 = 0;
  fVar1 = this_ptr->weight_in_pounds;
  (this_ptr->physics_box).is_valid = 0;
  if ((0.0 < fVar1) && ((byte *)(this_ptr->base).validation_magic == &DAT_0078a123)) {
    if ((this_ptr->model).model_ptr != (CKeyFramedModel *)0x0) {
      (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&local_94);
      pCVar3 = &local_94;
      pfVar4 = &local_7c;
      for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
        *pfVar4 = (pCVar3->min).x;
        pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar5 * -2 + 1) * 4);
        pfVar4 = pfVar4 + (uint)bVar5 * -2 + 1;
      }
      afStack_18[2] = local_7c + fStack_70;
      afStack_18[3] = fStack_78 + fStack_6c;
      fStack_8 = fStack_74 + fStack_68;
      fStack_1c = local_7c + fStack_70;
      afStack_18[(uint)bVar5 * -2] = afStack_18[(uint)bVar5 * -2 + 3];
      afStack_18[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] =
           afStack_18[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 4];
      fStack_34 = fStack_1c * 0.5f;
      afStack_30[0] = afStack_18[0] * 0.5f;
      afStack_30[1] = afStack_18[1] * 0.5f;
      CStack_28.x = fStack_1c * 0.5f;
      *(float *)((int)&CStack_28 + (uint)bVar5 * -8 + 4) = afStack_30[(uint)bVar5 * -2];
      *(float *)((int)&CStack_28 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8) =
           afStack_30[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1];
      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                (&this_ptr->base,&CStack_28,&CStack_40);
      CStack_4c.x = CStack_40.x;
      *(uint *)((int)&CStack_4c + (uint)bVar5 * -8 + 4) =
           *(uint *)((int)&CStack_40 + (uint)bVar5 * -8 + 4);
      *(uint *)((int)&CStack_4c + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8) =
           *(uint *)((int)&CStack_40 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
      fStack_64 = fStack_70 - local_7c;
      afStack_60[0] = fStack_6c - fStack_78;
      afStack_60[1] = fStack_68 - fStack_74;
      CStack_58.x = fStack_70 - local_7c;
      *(float *)((int)&CStack_58 + (uint)bVar5 * -8 + 4) = afStack_60[(uint)bVar5 * -2];
      *(float *)((int)&CStack_58 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8) =
           afStack_60[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1];
      core_box_cpp_CBox_setupCorners_FUN_0041dac0
                (&this_ptr->physics_box,&CStack_4c,&(this_ptr->base).orient.vec,&CStack_58,
                 this_ptr->weight_in_pounds);
      return;
    }
    (this_ptr->physics_box).is_valid = -1;
  }
  return;
}
