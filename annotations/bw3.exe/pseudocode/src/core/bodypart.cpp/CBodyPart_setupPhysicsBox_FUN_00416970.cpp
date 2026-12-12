// Name: core_bodypart.cpp_CBodyPart_setupPhysicsBox_FUN_00416970
// Address: 00416970
// Address Range: [[00416970, 00416b16]]
// Convention: __cdecl
// Signature: void __cdecl core_bodypart_cpp_CBodyPart_setupPhysicsBox_FUN_00416970(CBodyPart *this_ptr)

#include "nocturne.h"

void __cdecl core_bodypart_cpp_CBodyPart_setupPhysicsBox_FUN_00416970(CBodyPart *this_ptr)

{
  int iVar1;
  CBoundingBox3D *pCVar2;
  float *pfVar3;
  byte bVar4;
  float afStackY_104c [999];
  CBox *this_ptr_00;
  CVector3f *position;
  CVector3f *pCVar5;
  CVector3f *extents;
  float volume;
  CBoundingBox3D local_94;
  float local_7c;
  float fStack_78;
  float fStack_74;
  float fStack_70;
  float fStack_6c;
  float fStack_68;
  CVector3f CStack_64;
  CVector3f CStack_58;
  float fStack_4c;
  float afStack_48 [2];
  CVector3f CStack_40;
  float fStack_34;
  float afStack_30 [2];
  CVector3f CStack_28;
  float fStack_1c;
  float afStack_18 [4];
  float fStack_8;
  
  bVar4 = 0;
  if ((2 < this_ptr->vertex_count) && (0 < this_ptr->tri_count)) {
    (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&local_94);
    pCVar2 = &local_94;
    pfVar3 = &local_7c;
    for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
      *pfVar3 = (pCVar2->min).x;
      pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
      pfVar3 = pfVar3 + (uint)bVar4 * -2 + 1;
    }
    fStack_34 = local_7c + fStack_70;
    afStack_30[0] = fStack_78 + fStack_6c;
    afStack_30[1] = fStack_74 + fStack_68;
    fStack_4c = local_7c + fStack_70;
    afStack_48[(uint)bVar4 * -2] = afStack_30[(uint)bVar4 * -2];
    afStack_48[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1] =
         afStack_30[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1];
    pCVar5 = &CStack_58;
    afStack_18[2] = fStack_4c * 0.5f;
    afStack_18[3] = afStack_48[0] * 0.5f;
    fStack_8 = afStack_48[1] * 0.5f;
    CStack_58.x = fStack_4c * 0.5f;
    *(float *)((int)&CStack_58 + (uint)bVar4 * -8 + 4) = afStack_18[(uint)bVar4 * -2 + 3];
    *(float *)((int)&CStack_58 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8) =
         afStack_18[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 4];
    core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80(&this_ptr->base,pCVar5,&CStack_64);
    extents = &CStack_28;
    volume = 5.0;
    CStack_40.x = CStack_64.x;
    *(uint *)((int)&CStack_40 + (uint)bVar4 * -8 + 4) =
         *(uint *)((int)&CStack_64 + (uint)bVar4 * -8 + 4);
    *(uint *)((int)&CStack_40 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8) =
         *(uint *)((int)&CStack_64 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8);
    fStack_1c = fStack_70 - local_7c;
    pCVar5 = (CVector3f *)&(this_ptr->base).orient;
    afStack_18[0] = fStack_6c - fStack_78;
    position = &CStack_40;
    this_ptr_00 = &this_ptr->physics_box;
    afStack_18[1] = fStack_68 - fStack_74;
    CStack_28.x = fStack_70 - local_7c;
    *(float *)((int)&CStack_28 + (uint)bVar4 * -8 + 4) = afStack_18[(uint)bVar4 * -2];
    *(float *)((int)&CStack_28 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8) =
         afStack_18[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1];
    core_box_cpp_CBox_setupCorners_FUN_0041ae00(this_ptr_00,position,pCVar5,extents,volume);
    return;
  }
  (this_ptr->base).lifecycle_state = ACTOR_DESTROYED;
  core_bodypart_cpp_CBodyPart_setCounts_FUN_00414910(this_ptr,0,0);
  pCVar5 = &(this_ptr->bounding_box).max;
  if (pCVar5 != &g_ZeroVector) {
    pCVar5->x = g_ZeroVector.x;
    (this_ptr->bounding_box).max.y = g_ZeroVector.y;
    (this_ptr->bounding_box).max.z = g_ZeroVector.z;
  }
  if (&this_ptr->bounding_box != (CBoundingBox3D *)pCVar5) {
    (this_ptr->bounding_box).min.x = pCVar5->x;
    (this_ptr->bounding_box).min.y = (this_ptr->bounding_box).max.y;
    (this_ptr->bounding_box).min.z = (this_ptr->bounding_box).max.z;
  }
  return;
}
