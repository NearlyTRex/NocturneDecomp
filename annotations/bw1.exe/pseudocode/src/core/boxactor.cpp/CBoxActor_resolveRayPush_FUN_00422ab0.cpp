// Name: core_boxactor.cpp_CBoxActor_resolveRayPush_FUN_00422ab0
// Address: 00422ab0
// Address Range: [[00422ab0, 00422c24]]
// Convention: __cdecl
// Signature: void __cdecl core_boxactor_cpp_CBoxActor_resolveRayPush_FUN_00422ab0(CBoxActor *this_ptr,CVector3f *ray_origin,CVector3f *ray_direction)

#include "nocturne.h"

void __cdecl core_boxactor_cpp_CBoxActor_resolveRayPush_FUN_00422ab0(CBoxActor *this_ptr,CVector3f *ray_origin,CVector3f *ray_direction)

{
  CLocation *pCVar1;
  float fVar2;
  float fVar3;
  int iVar4;
  CBoundingBox3D *pCVar5;
  CBoundingBox3D *pCVar6;
  byte bVar7;
  float afStackY_1058 [1000];
  CVector3f *input_vector;
  CBoundingBox3D CStack_a0;
  CBoundingBox3D local_88;
  CVector3f local_70;
  CVector3f CStack_64;
  CVector3f local_58;
  CVector3f local_4c;
  CVector3f local_40;
  float fStack_34;
  float afStack_30 [4];
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  
  bVar7 = 0;
  core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0(&this_ptr->base,ray_origin,&local_58);
  local_4c.x = local_58.x;
  *(uint *)((int)&local_4c + (uint)bVar7 * -8 + 4) =
       *(uint *)((int)&local_58 + (uint)bVar7 * -8 + 4);
  input_vector = ray_direction;
  *(uint *)((int)&local_4c + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
       *(uint *)((int)&local_58 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
  core_actor_cpp_CDemonActor_inverseTransformVector_FUN_00408b00
            (&this_ptr->base,input_vector,&local_40);
  local_70.x = local_40.x;
  *(uint *)((int)&local_70 + (uint)bVar7 * -8 + 4) =
       *(uint *)((int)&local_40 + (uint)bVar7 * -8 + 4);
  *(uint *)((int)&local_70 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
       *(uint *)((int)&local_40 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
  if (local_70.z * local_4c.z + local_70.x * local_4c.x + local_70.y * local_4c.y < 0.0) {
    (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&local_88);
    pCVar5 = &local_88;
    pCVar6 = &CStack_a0;
    for (iVar4 = 6; iVar4 != 0; iVar4 = iVar4 + -1) {
      (pCVar6->min).x = (pCVar5->min).x;
      pCVar5 = (CBoundingBox3D *)((int)pCVar5 + ((uint)bVar7 * -2 + 1) * 4);
      pCVar6 = (CBoundingBox3D *)((int)pCVar6 + ((uint)bVar7 * -2 + 1) * 4);
    }
    fStack_18 = core_box_cpp_CBoundingBox3D_doesRayIntersect_FUN_00420ee0
                          (&CStack_a0,&local_4c,&local_70,&CStack_64);
    if ((0.0 <= fStack_18) && (fStack_18 < 1.0)) {
      fStack_1c = (float)1.01 - fStack_18;
      afStack_30[2] = ray_direction->x * fStack_1c;
      pCVar1 = &(this_ptr->base).location;
      afStack_30[3] = ray_direction->y * fStack_1c;
      fStack_20 = ray_direction->z * fStack_1c;
      fStack_34 = afStack_30[2];
      afStack_30[(uint)bVar7 * -2] = afStack_30[(uint)bVar7 * -2 + 3];
      afStack_30[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1] =
           afStack_30[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 4];
      fVar2 = (this_ptr->base).location.position.y;
      fVar3 = (this_ptr->base).location.position.z;
      (pCVar1->position).x = (pCVar1->position).x + fStack_34;
      (this_ptr->base).location.position.y = fVar2 + afStack_30[0];
      (this_ptr->base).location.position.z = fVar3 + afStack_30[1];
      core_boxactor_cpp_CBoxActor_setupPhysicsBox_FUN_00421e80(this_ptr);
      core_boxactor_cpp_CBoxActor_constrainToExtents_FUN_00422d10(this_ptr);
      return;
    }
  }
  return;
}
