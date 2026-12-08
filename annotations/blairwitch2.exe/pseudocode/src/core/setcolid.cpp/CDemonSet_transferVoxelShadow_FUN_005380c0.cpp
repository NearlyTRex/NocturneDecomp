// Name: core_setcolid.cpp_CDemonSet_transferVoxelShadow_FUN_005380c0
// Address: 005380c0
// Address Range: [[005380c0, 00538156]]
// Convention: __cdecl
// Signature: void __cdecl core_setcolid_cpp_CDemonSet_transferVoxelShadow_FUN_005380c0(CDemonSet *this_ptr,CDemonActor *actor)

#include "nocturne.h"

void __cdecl core_setcolid_cpp_CDemonSet_transferVoxelShadow_FUN_005380c0(CDemonSet *this_ptr,CDemonActor *actor)

{
  int iVar1;
  CBoundingBox3D *pCVar2;
  float *pfVar3;
  byte bVar4;
  float local_54 [3];
  CVector3f CStack_48;
  CBoundingBox3D local_3c;
  CVector3f CStack_24;
  CVector3f CStack_18;
  
  bVar4 = 0;
  (*((actor->vtable)._ub)->getBoundingBox)(actor,&local_3c);
  pCVar2 = &local_3c;
  pfVar3 = local_54;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    *pfVar3 = (pCVar2->min).x;
    pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
    pfVar3 = pfVar3 + (uint)bVar4 * -2 + 1;
  }
  if (&CStack_18 != &CStack_48) {
    CStack_18.x = CStack_48.x;
    CStack_18.y = CStack_48.y;
    CStack_18.z = CStack_48.z;
  }
  core_dtrace_cpp_CDemonRaytrace_transferShadowVoxels_FUN_00477160
            (&g_CDemonRaytraceInstance,&(actor->location).position,&(actor->orient).vec,&CStack_24,
             &CStack_18);
  core_path_cpp_resetAllPathMaps_FUN_00513f30();
  return;
}
