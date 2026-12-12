// Name: core_crate.cpp_CCrate_process_FUN_00439f00
// Address: 00439f00
// Address Range: [[00439f00, 0043a12b]]
// Convention: __cdecl
// Signature: void __cdecl core_crate_cpp_CCrate_process_FUN_00439f00(CCrate *this_ptr,float delta_time)

#include "nocturne.h"

void __cdecl core_crate_cpp_CCrate_process_FUN_00439f00(CCrate *this_ptr,float delta_time)

{
  CLocation *pCVar1;
  UOrientationVector *pUVar2;
  CVector3f *pCVar3;
  CPlatform *pCVar4;
  int iVar5;
  UOrientationVector *pUVar6;
  CBoundingBox3D *pCVar7;
  uint *puVar8;
  byte bVar9;
  float unaff_retaddr;
  CBoundingBox3D CStack_30;
  uint uStack_18;
  float fStack_14;
  float fStack_c;
  float fStack_8;
  
  bVar9 = 0;
  if (this_ptr->carrier != (CDemonActor *)0x0) {
    this_ptr->last_platform = (CDemonActor *)0x0;
    return;
  }
  pCVar1 = &(this_ptr->base).location;
  pCVar3 = &(this_ptr->base).platform_position_delta;
  (pCVar1->position).x = pCVar3->x + (pCVar1->position).x;
  (this_ptr->base).location.position.y =
       (this_ptr->base).platform_position_delta.y + (this_ptr->base).location.position.y;
  (this_ptr->base).location.position.z =
       (this_ptr->base).platform_position_delta.z + (this_ptr->base).location.position.z;
  (this_ptr->base).platform_position_delta.z = 0.0;
  pUVar2 = &(this_ptr->base).orient;
  (this_ptr->base).platform_position_delta.y = (this_ptr->base).platform_position_delta.z;
  pCVar3->x = (this_ptr->base).platform_position_delta.y;
  pCVar3 = &(this_ptr->base).platform_orientation_delta;
  (pUVar2->vec).x = pCVar3->x + (pUVar2->vec).x;
  (this_ptr->base).orient.vec.y =
       (this_ptr->base).platform_orientation_delta.y + (this_ptr->base).orient.vec.y;
  (this_ptr->base).orient.vec.z =
       (this_ptr->base).platform_orientation_delta.z + (this_ptr->base).orient.vec.z;
  (this_ptr->base).platform_orientation_delta.z = 0.0;
  (this_ptr->base).platform_orientation_delta.y = (this_ptr->base).platform_orientation_delta.z;
  pCVar3->x = (this_ptr->base).platform_orientation_delta.y;
  if ((((((this_ptr->cached_position).x == (this_ptr->base).location.position.x) &&
        ((this_ptr->cached_position).y == (this_ptr->base).location.position.y)) &&
       ((this_ptr->cached_position).z == (this_ptr->base).location.position.z)) &&
      (((this_ptr->cached_orientation).vec.x == (this_ptr->base).orient.vec.x &&
       ((this_ptr->cached_orientation).vec.y == (this_ptr->base).orient.vec.y)))) &&
     ((this_ptr->cached_orientation).vec.z == (this_ptr->base).orient.vec.z)) {
    fStack_c = this_ptr->cached_ground_height;
  }
  else {
    unaff_retaddr =
         (*((this_ptr->base).vtable._ub)->cylinderGroundCheck)
                   (&this_ptr->base,this_ptr->ground_check_radius,(CVector3f *)0x0);
    pCVar1 = &(this_ptr->base).location;
    if ((CLocation *)&this_ptr->cached_position != pCVar1) {
      (this_ptr->cached_position).x = (pCVar1->position).x;
      (this_ptr->cached_position).y = (this_ptr->base).location.position.y;
      (this_ptr->cached_position).z = (this_ptr->base).location.position.z;
    }
    pUVar2 = &(this_ptr->base).orient;
    if (&this_ptr->cached_orientation != pUVar2) {
      (this_ptr->cached_orientation).vec.x = (pUVar2->vec).x;
      (this_ptr->cached_orientation).vec.y = (this_ptr->base).orient.vec.y;
      (this_ptr->cached_orientation).vec.z = (this_ptr->base).orient.vec.z;
    }
    this_ptr->cached_ground_height = unaff_retaddr;
  }
  if ((this_ptr->last_platform == (CDemonActor *)0x0) &&
     (pCVar4 = (this_ptr->base).standing_platform, pCVar4 != (CPlatform *)0x0)) {
    this_ptr->last_platform = &pCVar4->base;
  }
  pCVar4 = (CPlatform *)this_ptr->last_platform;
  if (pCVar4 != (CPlatform *)0x0) {
    (this_ptr->base).standing_platform = pCVar4;
    (this_ptr->base).location.position.x = (pCVar4->base).location.position.x;
    (this_ptr->base).location.position.y = (pCVar4->base).location.position.y;
    (this_ptr->base).location.position.z = (pCVar4->base).location.position.z;
    (this_ptr->base).location.area_id = (pCVar4->base).location.area_id;
    pCVar4 = (this_ptr->base).standing_platform;
    pUVar2 = &(this_ptr->base).orient;
    pUVar6 = &(pCVar4->base).orient;
    if (pUVar2 != pUVar6) {
      (pUVar2->vec).x = (pUVar6->vec).x;
      (this_ptr->base).orient.vec.y = (pCVar4->base).orient.vec.y;
      (this_ptr->base).orient.vec.z = (pCVar4->base).orient.vec.z;
    }
    pCVar4 = (this_ptr->base).standing_platform;
    (*((pCVar4->base).vtable._ub)->getBoundingBox)(&pCVar4->base,&CStack_30);
    pCVar7 = &CStack_30;
    puVar8 = &uStack_18;
    for (iVar5 = 6; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar8 = *(uint *)pCVar7;
      pCVar7 = (CBoundingBox3D *)((int)pCVar7 + ((uint)bVar9 * -2 + 1) * 4);
      puVar8 = puVar8 + (uint)bVar9 * -2 + 1;
    }
    (this_ptr->base).location.position.y =
         (fStack_8 - fStack_14) + (this_ptr->base).location.position.y;
    core_actor_cpp_CDemonActor_updateOrientationMatrix_FUN_00408ae0(&this_ptr->base);
    return;
  }
  (this_ptr->base).location.position.y = unaff_retaddr;
  core_actor_cpp_CDemonActor_updateOrientationMatrix_FUN_00408ae0(&this_ptr->base);
  return;
}
