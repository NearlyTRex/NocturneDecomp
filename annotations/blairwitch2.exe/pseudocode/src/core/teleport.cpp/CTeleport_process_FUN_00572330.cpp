// Name: core_teleport.cpp_CTeleport_process_FUN_00572330
// Address: 00572330
// Address Range: [[00572330, 0057240b]]
// Convention: __cdecl
// Signature: void __cdecl core_teleport_cpp_CTeleport_process_FUN_00572330(CTeleport *this_ptr,float delta_time)

#include "nocturne.h"

void __cdecl core_teleport_cpp_CTeleport_process_FUN_00572330(CTeleport *this_ptr,float delta_time)

{
  int iVar1;
  CBoundingBox3D *pCVar2;
  float *pfVar3;
  byte bVar4;
  float afStackY_100c [1004];
  float fStack_54;
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  float fStack_40;
  CBoundingBox3D CStack_3c;
  float fStack_24;
  float afStack_20 [2];
  CVector3f CStack_18;
  
  bVar4 = 0;
  if (this_ptr->destination != (CDemonActor *)0x0) {
    core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408de0
              (&this_ptr->base,
               &(g_CHero_PTR_ARRAY_01cedee4[g_INT_01cedef4]->base).base.location.position,&CStack_18
              );
    fStack_24 = CStack_18.x;
    afStack_20[(uint)bVar4 * -2] = *(float *)((int)&CStack_18 + (uint)bVar4 * -8 + 4);
    afStack_20[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1] =
         *(float *)((int)&CStack_18 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8);
    (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_3c);
    pCVar2 = &CStack_3c;
    pfVar3 = &stack0xffffffac;
    for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
      *pfVar3 = (pCVar2->min).x;
      pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
      pfVar3 = pfVar3 + (uint)bVar4 * -2 + 1;
    }
    if ((((fStack_54 <= fStack_24) && (fStack_50 <= afStack_20[0])) && (fStack_4c <= afStack_20[1]))
       && (((fStack_24 <= fStack_48 && (afStack_20[0] <= fStack_44)) && (afStack_20[1] <= fStack_40)
           ))) {
      core_mission_cpp_CDemonMission_setTeleportTarget_FUN_004fc780
                (g_CDemonMission_PTR_00618170,&this_ptr->destination->location);
      return;
    }
  }
  return;
}
