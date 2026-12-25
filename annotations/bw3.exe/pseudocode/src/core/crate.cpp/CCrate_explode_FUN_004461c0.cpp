// Name: core_crate.cpp_CCrate_explode_FUN_004461c0
// Address: 004461c0
// Address Range: [[004461c0, 0044627d]]
// Convention: __cdecl
// Signature: void __cdecl core_crate_cpp_CCrate_explode_FUN_004461c0(CCrate *this_ptr)

#include "nocturne.h"

void __cdecl core_crate_cpp_CCrate_explode_FUN_004461c0(CCrate *this_ptr)

{
  CLocation *pCVar1;
  int iVar2;
  CBoundingBox3D *pCVar3;
  float *pfVar4;
  byte bVar5;
  CBoundingBox3D local_40;
  float local_28;
  float fStack_24;
  float fStack_18;
  CVector3f CStack_10;
  
  bVar5 = 0;
  if ((this_ptr->base).lifecycle_state != ACTOR_CREATED) {
    return;
  }
  engine_console_cpp_CConsole_printf_FUN_00441ff0(g_CConsolePtr,"%s exploding!\n",this_ptr);
  (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&local_40);
  pCVar1 = &(this_ptr->base).location;
  pCVar3 = &local_40;
  pfVar4 = &local_28;
  for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
    *pfVar4 = (pCVar3->min).x;
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar5 * -2 + 1) * 4);
    pfVar4 = pfVar4 + (uint)bVar5 * -2 + 1;
  }
  if ((CLocation *)&CStack_10 != pCVar1) {
    CStack_10.x = (pCVar1->position).x;
    CStack_10.y = (this_ptr->base).location.position.y;
    CStack_10.z = (this_ptr->base).location.position.z;
  }
  CStack_10.y = (fStack_18 - fStack_24) + CStack_10.y;
  core_fire_cpp_CFireEffect_createExplosion_FUN_004a36e0
            (g_CFireEffect_PTR_005fc5a0,&CStack_10,32.0,1500.0,4.0,0);
  core_mission_cpp_CDemonMission_markActorToDelete_FUN_004f6f10
            (g_CDemonMission_PTR_00600530,&this_ptr->base,1);
  (this_ptr->base).lifecycle_state = ACTOR_DESTROYED;
  return;
}
