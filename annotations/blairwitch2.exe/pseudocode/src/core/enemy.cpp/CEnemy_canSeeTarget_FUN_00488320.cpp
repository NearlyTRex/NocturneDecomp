// Name: core_enemy.cpp_CEnemy_canSeeTarget_FUN_00488320
// Address: 00488320
// Address Range: [[00488320, 00488446]]
// Convention: __cdecl
// Signature: int __cdecl core_enemy_cpp_CEnemy_canSeeTarget_FUN_00488320(CEnemy *this_ptr,CDemonActor *target)

#include "nocturne.h"

int __cdecl core_enemy_cpp_CEnemy_canSeeTarget_FUN_00488320(CEnemy *this_ptr,CDemonActor *target)

{
  int iVar1;
  CBoundingBox3D *pCVar2;
  CBoundingBox3D *pCVar3;
  byte bVar4;
  uint auStackY_1068 [1001];
  CDemonSet *this_ptr_00;
  CVector3f *start_pos;
  CVector3f *pCVar5;
  CBoundingBox3D CStack_b0;
  CBoundingBox3D CStack_98;
  CVector3f CStack_80;
  CVector3f local_74;
  CVector3f CStack_68;
  CVector3f CStack_5c;
  CVector3f local_50;
  CVector3f CStack_44;
  CVector3f CStack_38;
  CVector3f CStack_2c;
  CVector3f CStack_20;
  CVector3f CStack_14;
  
  bVar4 = 0;
  if (target == (CDemonActor *)0x0) {
    return 0;
  }
  (*(((this_ptr->base).base.vtable._ue)->_ue).getTargetPoint)(this_ptr,&local_50);
  pCVar5 = &local_74;
  local_74.x = local_50.x;
  *(uint *)((int)&local_74 + (uint)bVar4 * -8 + 4) =
       *(uint *)((int)&local_50 + (uint)bVar4 * -8 + 4);
  *(uint *)((int)&local_74 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8) =
       *(uint *)((int)&local_50 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8);
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70
            ((CDemonActor *)this_ptr,pCVar5,&CStack_80);
  CStack_2c.x = CStack_80.x;
  *(uint *)((int)&CStack_2c + (uint)bVar4 * -8 + 4) =
       *(uint *)((int)&CStack_80 + (uint)bVar4 * -8 + 4);
  *(uint *)((int)&CStack_2c + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8) =
       *(uint *)((int)&CStack_80 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8);
  (*((target->vtable)._ub)->getBoundingBox)(target,&CStack_98);
  pCVar2 = &CStack_98;
  pCVar3 = &CStack_b0;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    (pCVar3->min).x = (pCVar2->min).x;
    pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar4 * -2 + 1) * 4);
  }
  core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408de0(target,&CStack_2c,&CStack_38);
  pCVar5 = &CStack_68;
  CStack_68.x = CStack_38.x;
  *(uint *)((int)&CStack_68 + (uint)bVar4 * -8 + 4) =
       *(uint *)((int)&CStack_38 + (uint)bVar4 * -8 + 4);
  *(uint *)((int)&CStack_68 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8) =
       *(uint *)((int)&CStack_38 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8);
  core_box_cpp_CBoundingBox3D_clampPoint_FUN_0041bb80(&CStack_b0,pCVar5,&CStack_14);
  pCVar5 = &CStack_44;
  CStack_44.x = CStack_14.x;
  *(uint *)((int)&CStack_44 + (uint)bVar4 * -8 + 4) =
       *(uint *)((int)&CStack_14 + (uint)bVar4 * -8 + 4);
  *(uint *)((int)&CStack_44 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8) =
       *(uint *)((int)&CStack_14 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8);
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70(target,pCVar5,&CStack_20);
  pCVar5 = &CStack_5c;
  start_pos = &CStack_2c;
  CStack_5c.x = CStack_20.x;
  *(uint *)((int)&CStack_5c + (uint)bVar4 * -8 + 4) =
       *(uint *)((int)&CStack_20 + (uint)bVar4 * -8 + 4);
  this_ptr_00 = g_CDemonSetPtr;
  *(uint *)((int)&CStack_5c + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8) =
       *(uint *)((int)&CStack_20 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8);
  iVar1 = core_setcolid_cpp_CDemonSet_testVoxelRaycast_FUN_00535ec0(this_ptr_00,start_pos,pCVar5);
  return (uint)(iVar1 == 0);
}
