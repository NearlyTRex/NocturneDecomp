// Name: core_actor.cpp_CDemonActor_getWorldBoundingBox_FUN_00408ec0
// Address: 00408ec0
// Address Range: [[00408ec0, 004090ea]]
// Convention: __stack3_esi
// Signature: CBoundingBox3D * __stack3_esi core_actor_cpp_CDemonActor_getWorldBoundingBox_FUN_00408ec0(CDemonActor *this_ptr,SCollisionInfo *collision_info,int bounding_box_type,CBoundingBox3D *output_bbox)

#include "nocturne.h"

CBoundingBox3D * __stack3_esi core_actor_cpp_CDemonActor_getWorldBoundingBox_FUN_00408ec0(CDemonActor *this_ptr,SCollisionInfo *collision_info,int bounding_box_type,CBoundingBox3D *output_bbox)

{
  int iVar1;
  uint corner_index;
  CBoundingBox3D *pCVar2;
  CBoundingBox3D *pCVar3;
  byte bVar4;
  float afStackY_1058 [998];
  CVector3f *pCVar5;
  CBoundingBox3D local_b8;
  CBoundingBox3D local_a0;
  CBoundingBox3D local_88;
  CVector3f CStack_70;
  CVector3f CStack_64;
  CVector3f CStack_58;
  CVector3f CStack_4c;
  CVector3f CStack_40;
  CVector3f CStack_34;
  float fStack_28;
  float afStack_24 [2];
  CVector3f CStack_1c;
  CBoundingBox3D *local_10;
  
  bVar4 = 0;
  local_10 = output_bbox;
  if ((uint)bounding_box_type < 2) {
    if (bounding_box_type != 1) {
LAB_004090bc:
      local_b8.min.y = 1e+08;
      local_b8.min.x = 1e+08;
      local_b8.min.z = 1e+08;
      if ((CBoundingBox3D *)&local_b8.max != &local_b8) {
        local_b8.max.y = 1e+08;
        local_b8.max.z = 1e+08;
        local_b8.max.x = 1e+08;
      }
      goto LAB_0040903e;
    }
LAB_00408ef7:
    (*((this_ptr->vtable)._ub)->getBoundingBox)(this_ptr,&local_a0);
    pCVar2 = &local_a0;
    pCVar3 = &local_88;
    for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
      (pCVar3->min).x = (pCVar2->min).x;
      pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
      pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar4 * -2 + 1) * 4);
    }
    core_box_cpp_CBoundingBox3D_getCorner_FUN_00420570(&local_88,0,&CStack_70);
    pCVar5 = &CStack_34;
    CStack_34.x = CStack_70.x;
    *(uint *)((int)&CStack_34 + (uint)bVar4 * -8 + 4) =
         *(uint *)((int)&CStack_70 + (uint)bVar4 * -8 + 4);
    *(uint *)((int)&CStack_34 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8) =
         *(uint *)((int)&CStack_70 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8);
    core_actor_cpp_CDemonActor_transformVector_FUN_00408ac0(this_ptr,pCVar5,&CStack_1c);
    fStack_28 = CStack_1c.x;
    afStack_24[(uint)bVar4 * -2] = *(float *)((int)&CStack_1c + (uint)bVar4 * -8 + 4);
    afStack_24[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1] =
         *(float *)((int)&CStack_1c + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8);
    if (&local_b8 != (CBoundingBox3D *)&fStack_28) {
      local_b8.min.x = fStack_28;
      local_b8.min.y = afStack_24[0];
      local_b8.min.z = afStack_24[1];
    }
    if (&local_b8.max != (CVector3f *)&fStack_28) {
      local_b8.max.x = fStack_28;
      local_b8.max.y = afStack_24[0];
      local_b8.max.z = afStack_24[1];
    }
    corner_index = 1;
    do {
      pCVar2 = &local_b8;
      core_box_cpp_CBoundingBox3D_getCorner_FUN_00420570(&local_88,corner_index,&CStack_4c);
      pCVar5 = &CStack_64;
      CStack_64.x = CStack_4c.x;
      *(uint *)((int)&CStack_64 + (uint)bVar4 * -8 + 4) =
           *(uint *)((int)&CStack_4c + (uint)bVar4 * -8 + 4);
      *(uint *)((int)&CStack_64 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8) =
           *(uint *)((int)&CStack_4c + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8);
      core_actor_cpp_CDemonActor_transformVector_FUN_00408ac0(this_ptr,pCVar5,&CStack_40);
      pCVar5 = &CStack_58;
      corner_index = corner_index + 1;
      CStack_58.x = CStack_40.x;
      *(uint *)((int)&CStack_58 + (uint)bVar4 * -8 + 4) =
           *(uint *)((int)&CStack_40 + (uint)bVar4 * -8 + 4);
      *(uint *)((int)&CStack_58 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8) =
           *(uint *)((int)&CStack_40 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8);
      core_box_cpp_CBoundingBox3D_expand_FUN_00420500(pCVar2,pCVar5);
    } while ((int)corner_index < 8);
    local_b8.min.x = local_b8.min.x + (this_ptr->location).position.x;
    local_b8.min.y = local_b8.min.y + (this_ptr->location).position.y;
    local_b8.min.z = local_b8.min.z + (this_ptr->location).position.z;
    local_b8.max.x = local_b8.max.x + (this_ptr->location).position.x;
    local_b8.max.y = local_b8.max.y + (this_ptr->location).position.y;
    local_b8.max.z = local_b8.max.z + (this_ptr->location).position.z;
  }
  else {
    if (2 < (uint)bounding_box_type) {
      if (bounding_box_type != 3) goto LAB_004090bc;
      goto LAB_00408ef7;
    }
    local_b8.min.x = (this_ptr->location).position.x - collision_info->cylinder_radius;
    local_b8.min.y = (this_ptr->location).position.y + collision_info->cylinder_bottom_y;
    local_b8.min.z = (this_ptr->location).position.z - collision_info->cylinder_radius;
    local_b8.max.x = (this_ptr->location).position.x + collision_info->cylinder_radius;
    local_b8.max.y = (this_ptr->location).position.y + collision_info->cylinder_top_y;
    local_b8.max.z = (this_ptr->location).position.z + collision_info->cylinder_radius;
  }
LAB_0040903e:
  pCVar2 = &local_b8;
  pCVar3 = local_10;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    (pCVar3->min).x = *(float *)pCVar2;
    pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + (uint)bVar4 * -8 + 4);
  }
  return local_10;
}
